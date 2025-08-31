import { defineStore } from 'pinia';
import { useApiStore } from './apiStore.js';

export interface Person {
    id: string | number;
    name: string;
    gender?: 'male' | 'female';
    birth_date?: string;
    death_date?: string;
    deceased?: boolean;
    [key: string]: any;
}

export interface Edge {
    source: string | number;
    target: string | number;
    [key: string]: any;
}

export interface PersonsState {
    persons: Record<string | number, Person>;
    edges: Edge[];
    selectedPersonId: string | number | null;
}

export const usePersonsStore = defineStore('persons', {
    state: (): PersonsState => ({
        persons: {},
        selectedPersonId: null,
        edges: [],
    }),
    actions: {
        async addPerson(person: Person) {
            const api = useApiStore();
            try {
                await api.addPerson(person);
                this.persons = { ...api.persons };
            } catch (err) {
                console.error('添加成员失败', err);
            }
        },
        async fetchPersons() {
            const api = useApiStore();
            try {
                await api.loadPersons();
                this.persons = { ...api.persons };
                await api.loadEdges();
                this.edges = [...api.edges];
            } catch (err) {
                console.error('获取成员失败', err);
            }
        },
        async updatePerson(id: string | number, data: Partial<Person>) {
            const api = useApiStore();
            try {
                await api.updatePerson(id, data);
                this.persons = { ...api.persons };
            } catch (err) {
                console.error('更新成员失败', err);
            }
        },
        async removePerson(id: string | number) {
            const api = useApiStore();
            try {
                await api.removePerson(id);
                this.persons = { ...api.persons };
            } catch (err) {
                console.error('删除成员失败', err);
            }
        },
        async fetchEdges() {
            const api = useApiStore();
            await api.loadEdges();
            this.edges = [...api.edges];
        },
        setSelectedPersonId(id: string | number | null) {
            this.selectedPersonId = id;
        },
    },
});
