import { defineStore } from 'pinia';

export const useSignalStore = defineStore('signal', {
    state: () => ({
        isDialogVisible: false,
        dialogType: '',
        dialogData: {} as Record<string, any>,
        personIdToUpdate: null as string | number | null,
        personIdToDelete: null as string | number | null,
        zoomIn: 0,
        zoomOut: 0,
        fitView: 0,
        rerender: 0,
    }),
    actions: {
        openDialog(type: string, data: Record<string, any> = {}) {
            this.isDialogVisible = true;
            this.dialogType = type;
            this.dialogData = { ...data };
        },
        closeDialog() {
            this.isDialogVisible = false;
            this.dialogType = '';
            this.dialogData = {};
        },
        triggerUpdatePerson(id: string | number) { this.personIdToUpdate = id; },
        clearUpdatePerson() { this.personIdToUpdate = null; },
        triggerDeletePerson(id: string | number) { this.personIdToDelete = id; },
        clearDeletePerson() { this.personIdToDelete = null; },
        triggerZoomIn() { this.zoomIn++; },
        triggerZoomOut() { this.zoomOut++; },
        triggerFitView() { this.fitView++; },
        triggerRerender() { this.rerender++; },
    },
});
