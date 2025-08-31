<template>
  <el-container class="genealogy-app">
    <el-header class="genealogy-app__header">
      <MenuBar />
    </el-header>

    <DetailsBar />
    <el-main class="genealogy-app__main">
      <GenealogyCanvas />
      <PersonDialog />
    </el-main>
  </el-container>
</template>


<script setup>
import DetailsBar from "./components/DetailsBar.vue";
import GenealogyCanvas from "./components/GenealogyCanvas.vue";
import MenuBar from "./components/MenuBar.vue";
import PersonDialog from "./components/PersonDialog.vue";
</script>


<style scoped>
.genealogy-app {
  width: 100vw;
  height: 100vh;
  min-height: 100vh;
  min-width: 100vw;
  overflow: hidden;
}

.genealogy-app__header {
  align-items: center;
  background: #fff;
  border-bottom: 1px solid #e4e7ed;
  box-shadow: 0 2px 8px 0 #0001;
  display: flex;
  height: 40px;
  justify-content: space-between;
  padding: 0 24px;
  z-index: 10;
}

.genealogy-app__main {
  align-items: stretch;
  background: #f8fafc;
  display: flex;
  height: calc(100vh - 40px - 36px);
  justify-content: stretch;
  overflow: hidden;
  padding: 0 !important;
  width: 100vw;
}
</style>
