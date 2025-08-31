# Genealogy 家谱管理系统

Genealogy 是一个前后端分离的家谱管理与可视化系统，后端基于 C++20 + Crow，前端采用 Vue 3 + TypeScript + Element Plus + AntV X6 + dagre，支持家族成员管理、亲属关系维护、现代化交互与自动布局。

---

## 主要特性

- 家谱数据集中存储于 SQLite3，支持事务与并发
- RESTful API，支持成员与关系的增删查改
- 前端可视化，交互友好，自动布局
- 代码结构清晰，易于维护与扩展

---

## 技术架构

- **后端**：C++20、Crow、SQLite3、CMake
- **前端**：Vue 3、TypeScript、Element Plus、AntV X6、dagre、Pinia、Vite

---

## 目录结构

- `src/`         C++ 源文件（API、数据管理、静态资源服务等）
- `include/`     头文件
- `frontend/`    前端源码（Vue 3 + TS）
- `public/`      前端构建产物，由 Crow 托管
- `sqlite3.db`   SQLite3 数据库文件（自动生成）
- `CMakeLists.txt` 构建配置

---

## 快速开始

### 后端

```sh
sudo apt install libsqlite3-dev
cmake . && make
./genealogy
```

### 前端

```sh
cd frontend
npm install
npm run dev
```

生产构建：`npm run build`，产物自动拷贝到 `public/` 目录。

---

## 前端说明

- 技术栈：Vue 3、TypeScript、Element Plus、AntV X6、dagre、Pinia、Vite
- 入口：`frontend/src/main.ts`（全局注册 Pinia 和 Element Plus）
- 类型声明：`frontend/src/types.d.ts`
- 依赖管理：`npm`，所有依赖已在 `package.json` 声明
- 组件、store 命名需与文件名严格一致
- 可自定义主题于 `src/assets/main.css`

---

## 后端说明

- 技术栈：C++20、Crow、SQLite3、CMake
- 主要模块：
  - `src/api.cpp`：RESTful API 路由与业务逻辑
  - `src/data_manager.cpp`：数据管理与 SQLite3 操作
  - `src/static.cpp`：静态资源服务
  - `main.cpp`：服务入口
- 依赖通过系统包管理器或源码集成，CMake 自动检测
- 数据库文件 `sqlite3.db` 自动生成，无需手动创建
- 静态资源自动托管于 `/public` 路径

---

## API 文档与示例

- `POST   /api/person`  添加成员

  ```sh
  curl -X POST http://localhost:4000/api/person \
    -H 'Content-Type: application/json' \
    -d '{"name":"张三","gender":"male"}'
  ```

- `GET    /api/person?id=<id>` 查询成员

  ```sh
  curl "http://localhost:4000/api/person?id=1"
  ```

- `PATCH  /api/person?id=<id>` 局部更新成员

  ```sh
  curl -X PATCH http://localhost:4000/api/person?id=1 \
    -H 'Content-Type: application/json' \
    -d '{"name":"新名字"}'
  ```

- `DELETE /api/person?id=<id>` 删除成员

  ```sh
  curl -X DELETE "http://localhost:4000/api/person?id=1"
  ```

- `PUT    /api/person/parenthood?parent=<id1>&child=<id2>` 添加亲子关系

  ```sh
  curl -X PUT "http://localhost:4000/api/person/parenthood?parent=1&child=2"
  ```

- `DELETE /api/person/parenthood?parent=<id1>&child=<id2>` 删除亲子关系

  ```sh
  curl -X DELETE "http://localhost:4000/api/person/parenthood?parent=1&child=2"
  ```

- `PUT    /api/person/marriage?spouse1=<id1>&spouse2=<id2>` 添加配偶关系

  ```sh
  curl -X PUT "http://localhost:4000/api/person/marriage?spouse1=1&spouse2=2"
  ```

- `DELETE /api/person/marriage?spouse1=<id1>&spouse2=<id2>` 删除配偶关系

  ```sh
  curl -X DELETE "http://localhost:4000/api/person/marriage?spouse1=1&spouse2=2"
  ```

- `GET    /api/person/all` 查询所有成员

  ```sh
  curl http://localhost:4000/api/person/all
  ```
