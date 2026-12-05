# setup/ 平台环境规范

存放各操作系统**通用**的环境安装与前置条件，供所有子项目引用；**不写具体子项目的 configure/build/run**（那属于 `projects/`）。

## 文件命名

| 文件 | 内容 |
|---|---|
| `windows.md` | Windows 环境：VS2022 x64、CMake、Ninja、vcpkg、Qt、Bun、Rust 等 |
| `linux.md` | Linux 环境：GCC/Clang、CMake、Ninja、vcpkg、Qt、Bun、Rust 等 |
| `macos.md` | macOS 环境：Apple Clang、Homebrew、Qt、Bun、Rust 等 |

## 每篇必须包含

1. 适用平台 / 架构（如 Windows x64）。
2. 需要安装的工具及推荐版本。
3. 安装方式（命令或链接）。
4. 验证命令（`cmake --version`、`cl` 等）。
5. 与 vcpkg / Qt / Bun / Rust 的关系说明。
6. 该平台的常见坑（例如 VS 开发者终端会把 `VCPKG_ROOT` 指向自带的 `VC\vcpkg`）。

## 约束

- 只写「平台级」通用内容，具体子项目命令放 `projects/`。
- 命令一行一条，带语言标签。
- 版本写具体值，或注明「最低版本」。
- 被其它文档引用时使用相对链接。
