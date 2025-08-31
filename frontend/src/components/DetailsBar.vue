<template>
    <div class="genealogy-detailsbar">
        <div class="genealogy-detailsbar__main">
            <div class="genealogy-detailsbar__left">
                <template v-if="currentPerson">
                    <span class="genealogy-detailsbar__name">{{ currentPerson.name }}</span>
                    <span class="genealogy-detailsbar__gender">{{ genderText }}</span>
                    <span v-if="currentPerson.birth_date" class="genealogy-detailsbar__birth">
                        生于 {{ currentPerson.birth_date }}
                    </span>
                    <span v-if="currentPerson.deceased && currentPerson.death_date">
                        卒于 {{ currentPerson.death_date }}
                    </span>
                    <span v-else-if="currentPerson.deceased" class="genealogy-detailsbar__death">
                        已故
                    </span>
                </template>
                <template v-else>
                    <span class="genealogy-detailsbar__hint">请选择成员以查看详细信息</span>
                </template>
            </div>
            <div class="genealogy-detailsbar__actions">
                <div v-if="currentPerson">
                    <el-button size="small" :icon="Connection" @click="openRelationshipCard"
                        style="font-weight:bold;">关系</el-button>
                    <el-button size="small" :icon="Edit" class="genealogy-detailsbar__edit-btn"
                        @click="onEditPerson(currentPerson.id)">编辑</el-button>
                    <el-button size="small" type="danger" :icon="Delete" class="genealogy-detailsbar__delete-btn"
                        @click="onDeletePerson(currentPerson.id)">删除</el-button>
                </div>
                <span class="genealogy-detailsbar__actions-separator"></span>
                <el-button :icon="ZoomIn" @click="onZoomIn" circle title="放大" />
                <el-button :icon="ZoomOut" @click="onZoomOut" circle title="缩小" />
                <el-button :icon="Aim" @click="onFitView" circle title="适应视图" />
                <el-button :icon="RefreshRight" @click="onRerender" circle title="重渲染" />
            </div>
        </div>
    </div>
    <el-dialog v-if="relationDialogVisible"
        :title="'添加' + (relationType === 'parents' ? '父母' : relationType === 'spouses' ? '配偶' : '子女')"
        v-model="relationDialogVisible" width="400px" @close="closeRelationDialog">
        <el-input v-model="relationSearch" placeholder="搜索成员姓名或ID" clearable style="margin-bottom: 12px;" />
        <el-scrollbar height="200px">
            <el-checkbox-group v-model="relationSelected">
                <el-checkbox v-for="p in filteredPersonList" :key="p.id" :label="p.id">
                    {{ p.name }}<span style="color:#888;font-size:12px;">（ID:{{ p.id }}）</span>
                </el-checkbox>
            </el-checkbox-group>
        </el-scrollbar>
        <template #footer>
            <el-button @click="closeRelationDialog">取消</el-button>
            <el-button type="primary" @click="submitRelationDialog">提交</el-button>
        </template>
    </el-dialog>

    <el-dialog v-model="relationshipCardVisible" title="关系管理" width="500px" @close="closeRelationshipCard">
        <el-tabs v-model="relationshipTab">
            <el-tab-pane label="父母" name="parents">
                <el-input v-model="parentsSearch" placeholder="搜索成员姓名或 ID" clearable style="margin-bottom: 12px;" />
                <el-scrollbar height="180px">
                    <el-checkbox-group v-model="parentsSelected">
                        <el-checkbox v-for="p in filteredParentsList" :key="p.id" :label="p.id">
                            {{ p.name }}<span style="color:#888;font-size:12px;">（ID:{{ p.id }}）</span>
                        </el-checkbox>
                    </el-checkbox-group>
                </el-scrollbar>
            </el-tab-pane>
            <el-tab-pane label="配偶" name="spouses">
                <el-input v-model="spousesSearch" placeholder="搜索成员姓名或 ID" clearable style="margin-bottom: 12px;" />
                <el-scrollbar height="180px">
                    <el-checkbox-group v-model="spousesSelected">
                        <el-checkbox v-for="p in filteredSpousesList" :key="p.id" :label="p.id">
                            {{ p.name }}<span style="color:#888;font-size:12px;">（ID:{{ p.id }}）</span>
                        </el-checkbox>
                    </el-checkbox-group>
                </el-scrollbar>
            </el-tab-pane>
            <el-tab-pane label="子女" name="children">
                <el-input v-model="childrenSearch" placeholder="搜索成员姓名或 ID" clearable style="margin-bottom: 12px;" />
                <el-scrollbar height="180px">
                    <el-checkbox-group v-model="childrenSelected">
                        <el-checkbox v-for="p in filteredChildrenList" :key="p.id" :label="p.id">
                            {{ p.name }}<span style="color:#888;font-size:12px;">（ID:{{ p.id }}）</span>
                        </el-checkbox>
                    </el-checkbox-group>
                </el-scrollbar>
            </el-tab-pane>
        </el-tabs>
        <template #footer>
            <el-button @click="closeRelationshipCard">取消</el-button>
            <el-button type="primary" @click="submitRelationshipCard">确定</el-button>
        </template>
    </el-dialog>
</template>


<script setup>
import { ref, computed } from 'vue';
import { storeToRefs } from 'pinia';
import { usePersonsStore } from '../store/personStore';
import { useSignalStore } from '../store/signalStore';
import { Edit, Delete, ZoomIn, ZoomOut, Aim, RefreshRight, Connection } from '@element-plus/icons-vue';

const store = usePersonsStore();
const graphSignal = useSignalStore();
const { persons, selectedPersonId } = storeToRefs(store);

const relationDialogVisible = ref(false);
const relationType = ref('');
const relationSelected = ref([]);
const relationSearch = ref('');
const relationshipCardVisible = ref(false);
const relationshipTab = ref('parents');
const parentsSelected = ref([]);
const spousesSelected = ref([]);
const childrenSelected = ref([]);
const parentsSearch = ref('');
const spousesSearch = ref('');
const childrenSearch = ref('');

const currentPerson = computed(() => {
    if (!selectedPersonId.value) return null;
    return persons.value[selectedPersonId.value] || null;
});
const genderText = computed(() => {
    if (!currentPerson.value) return '';
    if (currentPerson.value.gender === 'male') return '男';
    if (currentPerson.value.gender === 'female') return '女';
    return '';
});
const filteredPersonList = computed(() => {
    const q = relationSearch.value.trim().toLowerCase();
    if (!q) return Object.values(persons.value).filter(p => p.id !== currentPerson.value?.id);
    return Object.values(persons.value).filter(p => p.id !== currentPerson.value?.id && (p.name?.toLowerCase().includes(q) || String(p.id).includes(q)));
});
const filteredParentsList = computed(() => {
    const q = parentsSearch.value.trim().toLowerCase();
    if (!q) return Object.values(persons.value).filter(p => p.id !== currentPerson.value?.id);
    return Object.values(persons.value).filter(p => p.id !== currentPerson.value?.id && (p.name?.toLowerCase().includes(q) || String(p.id).includes(q)));
});
const filteredSpousesList = computed(() => {
    const q = spousesSearch.value.trim().toLowerCase();
    if (!q) return Object.values(persons.value).filter(p => p.id !== currentPerson.value?.id);
    return Object.values(persons.value).filter(p => p.id !== currentPerson.value?.id && (p.name?.toLowerCase().includes(q) || String(p.id).includes(q)));
});
const filteredChildrenList = computed(() => {
    const q = childrenSearch.value.trim().toLowerCase();
    if (!q) return Object.values(persons.value).filter(p => p.id !== currentPerson.value?.id);
    return Object.values(persons.value).filter(p => p.id !== currentPerson.value?.id && (p.name?.toLowerCase().includes(q) || String(p.id).includes(q)));
});

function openRelationDialog(type) {
    relationType.value = type;
    relationDialogVisible.value = true;
    relationSelected.value = [];
    relationSearch.value = '';
}
function closeRelationDialog() {
    relationDialogVisible.value = false;
}
function submitRelationDialog() {
    relationDialogVisible.value = false;
}

function onZoomIn() { graphSignal.triggerZoomIn(); }
function onZoomOut() { graphSignal.triggerZoomOut(); }
function onFitView() { graphSignal.triggerFitView(); }
function onRerender() { graphSignal.triggerRerender(); }

function onDeletePerson(id) { graphSignal.triggerDeletePerson(id); }
function onEditPerson(id) {
    graphSignal.openDialog('edit', persons.value[id]);
}
function openRelationshipCard() {
    relationshipCardVisible.value = true;
    relationshipTab.value = 'parents';
    parentsSelected.value = currentPerson.value?.parents ? [...currentPerson.value.parents] : [];
    spousesSelected.value = currentPerson.value?.spouses ? [...currentPerson.value.spouses] : [];
    childrenSelected.value = currentPerson.value?.children ? [...currentPerson.value.children] : [];
    parentsSearch.value = '';
    spousesSearch.value = '';
    childrenSearch.value = '';
}
function closeRelationshipCard() {
    relationshipCardVisible.value = false;
}
async function submitRelationshipCard() {
    if (!currentPerson.value) return;
    const id = currentPerson.value.id;
    const oldParents = currentPerson.value.parents ? [...currentPerson.value.parents] : [];
    const newParents = [...parentsSelected.value];
    const toAddParents = newParents.filter(pid => !oldParents.includes(pid));
    const toDelParents = oldParents.filter(pid => !newParents.includes(pid));
    for (const pid of toAddParents) {
        await fetch(`/api/person/parenthood?parent=${pid}&child=${id}`, { method: 'PUT' });
    }
    for (const pid of toDelParents) {
        await fetch(`/api/person/parenthood?parent=${pid}&child=${id}`, { method: 'DELETE' });
    }
    const oldSpouses = currentPerson.value.spouses ? [...currentPerson.value.spouses] : [];
    const newSpouses = [...spousesSelected.value];
    const toAddSpouses = newSpouses.filter(sid => !oldSpouses.includes(sid));
    const toDelSpouses = oldSpouses.filter(sid => !newSpouses.includes(sid));
    for (const sid of toAddSpouses) {
        await fetch(`/api/person/marriage?spouse1=${id}&spouse2=${sid}`, { method: 'PUT' });
    }
    for (const sid of toDelSpouses) {
        await fetch(`/api/person/marriage?spouse1=${id}&spouse2=${sid}`, { method: 'DELETE' });
    }
    const oldChildren = currentPerson.value.children ? [...currentPerson.value.children] : [];
    const newChildren = [...childrenSelected.value];
    const toAddChildren = newChildren.filter(cid => !oldChildren.includes(cid));
    const toDelChildren = oldChildren.filter(cid => !newChildren.includes(cid));
    for (const cid of toAddChildren) {
        await fetch(`/api/person/parenthood?parent=${id}&child=${cid}`, { method: 'PUT' });
    }
    for (const cid of toDelChildren) {
        await fetch(`/api/person/parenthood?parent=${id}&child=${cid}`, { method: 'DELETE' });
    }
    await store.fetchPersons();
    graphSignal.triggerRerender();
    relationshipCardVisible.value = false;
}
</script>


<style scoped>
.genealogy-detailsbar {
    align-items: center;
    background: #f5f7fa;
    border-bottom: 1px solid #e4e7ed;
    display: flex;
    font-size: 15px;
    gap: 1.5rem;
    min-height: 36px;
    padding: 0 2rem;
    width: 100vw;
}

.genealogy-detailsbar__actions {
    align-items: center;
    display: flex;
    gap: 0.5rem;
}

.genealogy-detailsbar__actions-separator {
    background: #e4e7ed;
    display: inline-block;
    height: 22px;
    margin: 0 10px;
    vertical-align: middle;
    width: 1px;
}

.genealogy-detailsbar__birth,
.genealogy-detailsbar__death {
    color: #666;
    margin-right: 16px;
}

.genealogy-detailsbar__edit-btn {
    margin-right: 0;
    position: static;
    transform: none;
}

.genealogy-detailsbar__gender {
    color: #888;
    margin-right: 16px;
}

.genealogy-detailsbar__hint {
    color: #aaa;
    font-style: italic;
}

.genealogy-detailsbar__left {
    align-items: center;
    display: flex;
    gap: 0.5rem;
}

.genealogy-detailsbar__main {
    align-items: center;
    display: flex;
    justify-content: space-between;
    width: 100%;
}

.genealogy-detailsbar__name {
    color: #222;
    font-weight: bold;
    margin-right: 16px;
}
</style>
