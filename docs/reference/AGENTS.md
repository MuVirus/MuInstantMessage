# reference/ 参考信息规范

存放**客观、可查的事实信息**，不写操作步骤。

## 候选文件

| 文件 | 内容 |
|---|---|
| `architecture.md` | 服务拓扑、调用链、端口 |
| `dependencies.md` | C++ 依赖版本、vcpkg triplet、是否 header-only |
| `database.md` | `sql/` 脚本、表结构 |
| `configuration.md` | 各服务配置项汇总 |

## 约束

- 优先用**表格**，便于扫读。
- 写「是什么 / 有哪些」；「怎么做」放 `setup/` 或 `projects/`。
- 字段、端口、版本必须与代码/配置一致；代码变更时同步更新。
- 尽量引用具体文件路径，方便核对。
