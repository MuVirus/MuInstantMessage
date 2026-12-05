# projects/ 子项目文档规范

每个子项目（`client/` 或 `server/` 下的一个工程）**一篇**，覆盖构建与运行；**不合并多个子项目**。

## 文件命名

| 文件 | 子项目 |
|---|---|
| `muchat-client.md` | `client/muchat` |
| `gate-server.md` | `server/GateServer` |
| `state-server.md` | `server/StateServer` |
| `chat-server.md` | `server/ChatServer` |
| `varify-server.md` | `server/VarifyServer`（Bun） |
| `varify-server-rust.md` | `server/VarifyServerRust`（Rust） |

## 固定章节

1. `> 一句话：...`（这个子项目是干什么的）。
2. `## 技术栈`（表格：用途 / 技术 / 版本）。
3. `## 依赖`（系统依赖、语言依赖、vcpkg 包）。
4. `## 命令速查`（Windows / Linux / macOS 表格，一行给出 configure / build / run）。
5. `## 构建`（各平台步骤；通用前置条件链接到 `../setup/`）。
6. `## 运行`（工作目录、配置文件、端口、依赖的 Redis/PG 等）。
7. `## 配置`（字段较多时链接到 `../reference/`）。
8. `## 常见问题`（链接到 `../troubleshooting/`）。

## 约束

- 一个子项目一篇，绝不混写。
- 平台差异用表格或小节，不三份全文复制。
- 命令保持**单行可复制**。
- 明确该子项目的构建体系：vcpkg / Qt Kit / Bun / Cargo。
- 记录实际使用的关键版本（CMake、编译器、protobuf 等）。
