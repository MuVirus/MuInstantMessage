# docs/ 文档总规范

本目录存放 MuInstantMessage 的全部文档。所有文档遵循本文约定；各子目录另有自己的 `AGENTS.md`，进入该目录写作前先读对应文件。

## 目录职责

| 目录 | 放什么 | 目录内规范 |
|---|---|---|
| `setup/` | 各平台通用环境安装（Windows / Linux / macOS） | `setup/AGENTS.md` |
| `projects/` | 每个子项目一篇「构建 + 运行」文档 | `projects/AGENTS.md` |
| `reference/` | 客观信息：架构、依赖、数据库、配置字段 | `reference/AGENTS.md` |
| `explanation/` | 解释「为什么」：技术选型、权衡、被否决方案 | `explanation/AGENTS.md` |
| `troubleshooting/` | 排错：症状 → 原因 → 解决 | `troubleshooting/AGENTS.md` |
| `plan/` | 规划、里程碑、变更记录 | `plan/AGENTS.md` |

## 通用写作约定

1. **一文件一主题**，文件名用英文短横线（`gate-server.md`），标题用中文。
2. 文档开头用 `> 一句话：...` 说明这篇解决什么问题。
3. 命令统一放在代码块里并带语言标签（`powershell` / `cmd` / `bash`），**一行一条**，避免反引号/`^` 续行符。
4. 版本号、路径、triplet 写**具体值**；绝对路径标注「示例，按本机修改」。
5. 平台差异用**表格或小节**表达，不把三个平台各抄一遍全文。
6. 平台通用的前置条件**链接到 `setup/`**，不重复写。
7. 技术决策固定四段：**背景 / 方案 / 代价 / 结论**。
8. 排错固定三段：**症状 / 原因 / 解决**。
9. 不写未验证的命令；不复制大段源码；不记录与本机绑定的路径（除非明确标为示例）。
10. 新增文档后同步更新总索引（后续建立 `docs/README.md`）。

## 结构从哪来

文档结构**只由所在目录的 `AGENTS.md` 定义**，每一篇的章节列表就是那篇的模板；不另设模板文件，避免规范与模板两处维护、互相打架。

## 子项目与文档对应

| 子项目 | 文档 |
|---|---|
| `client/muchat` | `projects/muchat-client.md` |
| `server/GateServer` | `projects/gate-server.md` |
| `server/StateServer` | `projects/state-server.md` |
| `server/ChatServer` | `projects/chat-server.md` |
| `server/VarifyServer` | `projects/varify-server.md` |
| `server/VarifyServerRust` | `projects/varify-server-rust.md` |
