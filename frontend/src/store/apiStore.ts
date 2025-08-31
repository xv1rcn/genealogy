import { defineStore } from 'pinia';
import type { Person } from './personStore.js';

const API_BASE = '/api';

async function apiAddPerson(person: Person): Promise<Person> {
    const res = await fetch(`${API_BASE}/person`, {
        method: 'POST',
        headers: { 'Content-Type': 'application/json' },
        body: JSON.stringify(person),
    });
    if (!res.ok) throw new Error('添加成员失败');
    return await res.json();
}

async function apiFetchPersons(): Promise<Person[]> {
    const res = await fetch(`${API_BASE}/person/all`, {
        method: 'GET',
    });
    if (!res.ok) throw new Error('获取成员列表失败');
    const data = await res.json();
    if (data && Array.isArray(data.members)) return data.members;
    return [];
}

function generateEdgesFromPersons(
    persons: Person[]
): { source: string | number; target: string | number }[] {
    const edges: { source: string | number; target: string | number }[] = [];
    persons.forEach((person) => {
        if (Array.isArray(person.parents)) {
            person.parents.forEach((pid) => {
                edges.push({ source: pid, target: person.id });
            });
        }
        if (Array.isArray(person.children)) {
            person.children.forEach((cid) => {
                edges.push({ source: person.id, target: cid });
            });
        }
        if (Array.isArray(person.spouses)) {
            person.spouses.forEach((sid) => {
                if (String(person.id) < String(sid)) {
                    edges.push({ source: person.id, target: sid });
                }
            });
        }
    });
    const seen = new Set<string>();
    return edges.filter((e) => {
        const key = `${e.source}->${e.target}`;
        if (seen.has(key)) return false;
        seen.add(key);
        return true;
    });
}

function computeAllEdges(persons: Record<string | number, Person>): { source: string | number; target: string | number }[] {
    return generateEdgesFromPersons(Object.values(persons));
}

export const useApiStore = defineStore('api', {
    state: () => ({
        persons: {} as Record<string | number, Person>,
        edges: [] as { source: string | number; target: string | number }[],
    }),
    actions: {
        async addPerson(person: Person) {
            const createdPerson = await apiAddPerson(person);
            this.persons[createdPerson.id] = createdPerson;
        },
        async loadPersons() {
            const persons = await apiFetchPersons();
            this.persons = Object.fromEntries(persons.map((p) => [p.id, p]));
        },
        async updatePerson(id: string | number, data: Partial<Person>) {
            const res = await fetch(`${API_BASE}/person?id=${id}`, {
                method: 'PATCH',
                headers: { 'Content-Type': 'application/json' },
                body: JSON.stringify(data),
            });
            if (!res.ok) throw new Error('更新成员失败');
            if (this.persons[id]) {
                Object.assign(this.persons[id] as object, data);
            }
        },
        async removePerson(id: string | number) {
            const res = await fetch(`${API_BASE}/person?id=${id}`, { method: 'DELETE' });
            if (!res.ok) throw new Error('删除成员失败');
            delete this.persons[id];
        },
        async loadEdges() {
            this.edges = computeAllEdges(this.persons);
        },
    },
});
