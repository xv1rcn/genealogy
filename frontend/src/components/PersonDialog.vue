<template>
    <el-dialog v-model="visible" :title="dialogTitle" width="480px" :close-on-click-modal="false" @close="onCancel">
        <el-form :model="form" label-width="80px" size="small">
            <el-form-item label="姓名" required>
                <el-input v-model="form.name" autocomplete="off" />
            </el-form-item>
            <el-form-item label="性别" required>
                <el-select v-model="genderDisplay" placeholder="请选择">
                    <el-option label="男" value="男" />
                    <el-option label="女" value="女" />
                </el-select>
            </el-form-item>
            <el-form-item label="出生日期">
                <div style="display: flex; align-items: center; gap: 12px; width: 100%">
                    <el-date-picker v-model="form.birth_date" type="date" placeholder="选择日期" style="flex: 1" />
                    <el-checkbox v-model="form.deceased">已故</el-checkbox>
                </div>
            </el-form-item>
            <el-form-item v-if="form.deceased" label="死亡日期">
                <el-date-picker v-model="form.death_date" type="date" placeholder="选择日期" style="width: 100%" />
            </el-form-item>
        </el-form>
        <template #footer>
            <el-button @click="onCancel">取消</el-button>
            <el-button type="primary" @click="onConfirm">确定</el-button>
        </template>
    </el-dialog>
</template>


<script setup>
import { ref, computed, watch } from "vue";
import { storeToRefs } from "pinia";
import { usePersonsStore } from "../store/personStore";
import { useSignalStore } from '../store/signalStore';

const store = usePersonsStore();
const graphSignal = useSignalStore();
const { isDialogVisible, dialogType, dialogData } = storeToRefs(graphSignal);

const visible = computed({
    get: () => isDialogVisible.value,
    set: v => (graphSignal.isDialogVisible = v)
});

const dialogTitle = computed(() => {
    if (dialogType.value === "add") return "添加成员";
    if (dialogType.value === "edit") return "编辑成员";
    return "成员信息";
});
const genderDisplay = computed({
    get() {
        if (form.value.gender === 'male') return '男';
        if (form.value.gender === 'female') return '女';
        return '';
    },
    set(val) {
        form.value.gender = val === '男' ? 'male' : val === '女' ? 'female' : '';
    }
});

function createFormModel(init = {}) {
    const form = ref({
        name: '',
        gender: '',
        birth_date: '',
        death_date: '',
        deceased: false,
        ...init
    });
    function parseChineseDate(str) {
        if (!str) return '';
        const match = str.match(/^(\d{4}) 年 (\d{1,2}) 月 (\d{1,2}) 日$/);
        if (match) {
            const [, y, m, d] = match;
            return `${y}-${m.padStart(2, '0')}-${d.padStart(2, '0')}`;
        }
        return str;
    }
    form.value.birth_date = parseChineseDate(form.value.birth_date);
    form.value.death_date = parseChineseDate(form.value.death_date);
    function updateFromProps(data) {
        Object.assign(form.value, data);
        form.value.birth_date = parseChineseDate(form.value.birth_date);
        form.value.death_date = parseChineseDate(form.value.death_date);
    }
    function setField(key, value) {
        form.value[key] = value;
    }
    function reset() {
        form.value = { name: '', gender: '', birth_date: '', death_date: '', deceased: false };
    }
    return { form, updateFromProps, setField, reset };
}
const { form, updateFromProps, setField, reset } = createFormModel(dialogData.value);

watch(
    [() => isDialogVisible.value, () => dialogType.value],
    ([visible, type]) => {
        if (visible && type === 'add') {
            reset();
        } else if (visible && type === 'edit') {
            updateFromProps(dialogData.value);
        }
    },
    { immediate: true }
);

async function onConfirm() {
    function formatDateToChinese(dateStr) {
        if (!dateStr) return '';
        const d = new Date(dateStr);
        if (isNaN(d.getTime())) return dateStr;
        return `${d.getFullYear()} 年 ${d.getMonth() + 1} 月 ${d.getDate()} 日`;
    }
    const payload = {
        ...form.value,
        birth_date: formatDateToChinese(form.value.birth_date),
        death_date: formatDateToChinese(form.value.death_date),
    };
    if (dialogType.value === "add") {
        await store.addPerson(payload);
        graphSignal.triggerRerender();
    } else if (dialogType.value === "edit") {
        await store.updatePerson(form.value.id, payload);
        graphSignal.triggerUpdatePerson(form.value.id);
    }
    visible.value = false;
    graphSignal.closeDialog();
}
function onCancel() {
    visible.value = false;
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
</style>
