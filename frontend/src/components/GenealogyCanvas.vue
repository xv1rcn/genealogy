<template>
    <div class="genealogy-canvas">
        <div ref="container" class="genealogy-canvas__graph"></div>
    </div>
</template>


<script setup>
import { ref, shallowRef, onMounted, nextTick, provide, watch } from "vue";
import { usePersonsStore } from '../store/personStore';
import { useSignalStore } from '../store/signalStore';
import { storeToRefs } from 'pinia';
import { Graph } from "@antv/x6";
import dagre from 'dagre';

const store = usePersonsStore();
const { persons, edges, selectedPersonId } = storeToRefs(store);
const graphSignal = useSignalStore();
const container = ref(null);
const genealogyGraphRef = shallowRef(null);
let graph = null;

async function rerenderGraph() {
    await store.fetchPersons();
    store.setSelectedPersonId(null);
    if (!container.value) return;
    if (graph) {
        graph.dispose();
        graph = null;
        genealogyGraphRef.value = null;
    }
    const nodes = Object.values(persons.value).map((person) => ({
        id: String(person.id),
        shape: 'rect',
        width: 80,
        height: 40,
        label: person.name,
        attrs: {
            body: {
                stroke: getNodeColor(person.gender, selectedPersonId.value != null && String(selectedPersonId.value) === String(person.id), person.deceased),
                fill: person.deceased ? '#e5e7eb' : '#fff',
                strokeWidth: 3,
                rx: 10,
                ry: 10,
            },
            label: {
                fontSize: 16,
                fill: '#333',
            },
        },
    }));
    const nodeIdSet = new Set(nodes.map(n => n.id));
    let layoutEdges = Array.isArray(edges.value)
        ? edges.value.filter(e => {
            const s = persons.value[e.source];
            const t = persons.value[e.target];
            if (!s || !t) return false;
            return Array.isArray(t.parents) && t.parents.includes(s.id);
        })
            .map(e => ({ source: String(e.source), target: String(e.target) }))
            .filter(e => nodeIdSet.has(e.source) && nodeIdSet.has(e.target))
        : [];
    Object.values(persons.value).forEach(child => {
        if (!Array.isArray(child.parents)) return;
        child.parents.forEach(parentId => {
            const parent = persons.value[parentId];
            if (!parent || !Array.isArray(parent.spouses)) return;
            parent.spouses.forEach(spouseId => {
                if (spouseId === child.id) return;
                if (!child.parents.includes(spouseId) && nodeIdSet.has(String(spouseId))) {
                    layoutEdges.push({ source: String(spouseId), target: String(child.id) });
                }
            });
        });
    });
    const renderEdges = Array.isArray(edges.value)
        ? edges.value.map(e => {
            const s = persons.value[e.source];
            const t = persons.value[e.target];
            if (!s || !t) return null;
            const isSpouse = Array.isArray(s.spouses) && s.spouses.includes(t.id);
            const isParenthood = Array.isArray(t.parents) && t.parents.includes(s.id);
            if (isSpouse) {
                return {
                    source: String(e.source),
                    target: String(e.target),
                    attrs: {
                        line: {
                            stroke: '#aaa',
                            strokeWidth: 2,
                            targetMarker: null,
                            strokeDasharray: '6 4',
                        },
                    },
                };
            } else if (isParenthood) {
                return {
                    source: String(e.source),
                    target: String(e.target),
                    attrs: {
                        line: {
                            stroke: '#aaa',
                            strokeWidth: 2,
                            targetMarker: 'block',
                            strokeDasharray: '',
                        },
                    },
                };
            } else {
                return null;
            }
        }).filter(Boolean)
        : [];
    if (nodes.length > 0) {
        const g = new dagre.graphlib.Graph();
        g.setGraph({ rankdir: 'TB', nodesep: 40, ranksep: 80 });
        g.setDefaultEdgeLabel(() => ({}));
        for (const n of nodes) {
            g.setNode(n.id, { width: n.width, height: n.height });
        }
        for (const e of layoutEdges) {
            g.setEdge(e.source, e.target);
        }
        dagre.layout(g);
        for (const n of nodes) {
            const pos = g.node(n.id);
            if (pos) {
                n.x = pos.x;
                n.y = pos.y;
            }
        }
    }
    graph = new Graph({
        container: container.value,
        width: container.value.clientWidth,
        height: container.value.clientHeight,
        background: { color: "#f8fafc" },
        grid: true,
        panning: true,
        autoResize: true,
        interacting: { nodeMovable: false },
    });
    genealogyGraphRef.value = graph;
    graph.fromJSON({ nodes, edges: renderEdges });
    autoScaleGraph();
    graph.on("node:click", ({ node }) => {
        store.setSelectedPersonId(node.id);
    });
    graph.on("blank:click", () => {
        store.setSelectedPersonId(null);
    });
    window.addEventListener("resize", () => {
        if (graph && container.value) {
            graph.resize(container.value.clientWidth, container.value.clientHeight);
            autoScaleGraph();
        }
    });
}

function autoScaleGraph() {
    if (genealogyGraphRef.value) {
        genealogyGraphRef.value.zoomTo(1);
        genealogyGraphRef.value.centerContent();
    }
}

watch(() => graphSignal.zoomIn, () => {
    if (genealogyGraphRef.value) {
        const cur = genealogyGraphRef.value.zoom();
        if (cur < 2.5) genealogyGraphRef.value.zoom(0.1);
    }
});
watch(() => graphSignal.zoomOut, () => {
    if (genealogyGraphRef.value) {
        const cur = genealogyGraphRef.value.zoom();
        if (cur > 0.3) genealogyGraphRef.value.zoom(-0.1);
    }
});
watch(() => graphSignal.fitView, autoScaleGraph);
watch(() => graphSignal.rerender, rerenderGraph);
watch(() => graphSignal.personIdToDelete, async (id) => {
    if (!id) return;
    await store.removePerson(id);
    graphSignal.clearDeletePerson();
    graphSignal.triggerRerender();
});
watch(() => graphSignal.personIdToUpdate, (id) => {
    if (!id) return;
    const n = graph?.getCellById(String(id));
    const person = store.persons[id];
    if (n && person) {
        n.attr('label/text', person.name);
        n.attr('body/stroke', getNodeColor(person.gender, selectedPersonId.value != null && String(selectedPersonId.value) === String(person.id), person.deceased));
        n.attr('body/fill', person.deceased ? '#e5e7eb' : '#fff');
    }
    graphSignal.clearUpdatePerson();
});
watch(
    () => selectedPersonId.value,
    () => {
        if (!graph) return;
        const selectedId = selectedPersonId.value != null ? String(selectedPersonId.value) : null;
        Object.values(persons.value).forEach(person => {
            const n = graph.getCellById(String(person.id));
            if (n) {
                n.attr('body/stroke', getNodeColor(person.gender, selectedId === String(person.id), person.deceased));
                n.attr('body/fill', person.deceased ? '#e5e7eb' : '#fff');
            }
        });
    }
);

function getNodeColor(gender, selected, deceased = false) {
    if (deceased) {
        if (gender === 'male') return selected ? '#409EFF' : '#B3D8FF';
        if (gender === 'female') return selected ? '#F472B6' : '#FBCFE8';
        return selected ? '#bbb' : '#888';
    }
    if (gender === 'male') return selected ? '#409EFF' : '#B3D8FF';
    if (gender === 'female') return selected ? '#F472B6' : '#FBCFE8';
    return selected ? '#bbb' : '#eee';
}

provide('genealogyGraphRef', genealogyGraphRef);
onMounted(() => {
    nextTick(rerenderGraph);
});
</script>


<style scoped>
.genealogy-canvas {
    height: 100%;
    position: relative;
    width: 100%;
}

.genealogy-canvas__graph {
    background: #f8fafc;
    height: 100%;
    min-height: 400px;
    overflow: hidden;
    width: 100%;
}
</style>
