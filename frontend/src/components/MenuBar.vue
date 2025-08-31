<template>
    <span class="genealogy-menubar__title">Genealogy 家谱可视化</span>
    <div class="genealogy-menubar__actions">
        <div class="genealogy-menubar__search-group">
            <div class="genealogy-menubar__person-select">
                <el-input v-model="inputValue" :placeholder="placeholder" @focus="showDropdown = true"
                    @input="showDropdown = true" @blur="handleBlur" @keyup.enter="handleEnter" clearable
                    class="genealogy-menubar__person-input" />
                <transition name="fade">
                    <div v-if="showDropdown" class="genealogy-menubar__dropdown" @mousedown.prevent>
                        <div v-if="filteredPeople.length > 0">
                            <div v-for="person in filteredPeople" :key="person.id"
                                class="genealogy-menubar__dropdown-item" @mousedown.prevent="selectPerson(person)">
                                {{ person.label || person.name }}
                            </div>
                        </div>
                        <div v-else class="genealogy-menubar__no-person">{{ noResultText }}</div>
                    </div>
                </transition>
            </div>
        </div>
        <el-button type="primary" :icon="Plus" size="default" class="genealogy-menubar__add-btn"
            @click="onAddPerson">添加成员</el-button>
    </div>
</template>


<script setup>
import { ref, computed, watch } from "vue";
import { storeToRefs } from 'pinia';
import { Plus } from '@element-plus/icons-vue';
import { usePersonsStore } from '../store/personStore';
import { useSignalStore } from '../store/signalStore';

const store = usePersonsStore();
const graphSignal = useSignalStore();
const { persons, selectedPersonId } = storeToRefs(store);

const inputValue = ref("");
const showDropdown = ref(false);
const placeholder = '搜索成员...';
const noResultText = '暂无成员，请添加成员';

const peopleArray = computed(() => {
    if (Array.isArray(persons.value)) return persons.value;
    if (persons.value && typeof persons.value === 'object') return Object.values(persons.value);
    return [];
});
const filteredPeople = computed(() => {
    if (!inputValue.value) return peopleArray.value;
    return peopleArray.value.filter((p) => (p.label || p.name || '').includes(inputValue.value));
});

watch(() => selectedPersonId.value, (v) => {
    if (!v) inputValue.value = "";
    else {
        const found = peopleArray.value.find((p) => p.id === v);
        if (found) inputValue.value = found.label || found.name;
    }
});

function selectPerson(person) {
    store.setSelectedPersonId(person.id);
    inputValue.value = person.label || person.name;
    showDropdown.value = false;
}
function handleBlur() {
    setTimeout(() => (showDropdown.value = false), 200);
}
function handleEnter() { }
function onAddPerson() {
    graphSignal.openDialog('add', {});
}
</script>

<style scoped>
.fade-enter-active,
.fade-leave-active {
    transition: opacity 0.2s;
}

.fade-enter-from,
.fade-leave-to {
    opacity: 0;
}

.genealogy-menubar__actions {
    align-items: center;
    display: flex;
    gap: 1rem;
    position: relative;
}

.genealogy-menubar__add-btn {
    align-items: center;
    display: flex;
    font-size: 15px !important;
    height: 32px !important;
    min-height: 32px !important;
}

.genealogy-menubar__dropdown {
    background: #fff;
    border: 1px solid #e4e7ed;
    border-radius: 4px;
    box-shadow: 0 2px 8px #0001;
    left: 0;
    max-height: 200px;
    overflow-y: auto;
    padding: 4px 0;
    position: absolute;
    top: 38px;
    width: 100%;
    z-index: 100;
}

.genealogy-menubar__dropdown-item {
    cursor: pointer;
    padding: 8px 16px;
    transition: background 0.2s;
}

.genealogy-menubar__dropdown-item:hover {
    background: #f5f7fa;
}

.genealogy-menubar__no-person {
    color: #aaa;
    font-size: 14px;
    padding: 16px 0;
    text-align: center;
}

.genealogy-menubar__person-input {
    width: 100%;
}

.genealogy-menubar__person-select {
    position: relative;
    width: 100%;
}

.genealogy-menubar__search-group {
    position: relative;
    width: 200px;
}

.genealogy-menubar__title {
    color: #42b983;
    font-size: 1.1rem;
    font-weight: bold;
}
</style>
