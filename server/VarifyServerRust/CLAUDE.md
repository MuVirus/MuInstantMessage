# VarifyServerRust — 验证服务器 (Rust 重写)

原 Bun.js 项目 (`../VarifyServer`) 的 Rust 重写版本。

## 项目结构

```
VarifyServerRust/
├── Cargo.toml
├── build.rs                    # tonic-prost-build 编译 proto
├── .cargo/config.toml          # PROTOC 路径配置
├── .env.example                # 环境变量模板
├── .gitignore
├── proto/message.proto         # 从 ../VarifyServer 复制
├── src/
│   ├── main.rs                 # 启动 + 优雅关闭 (SIGINT/SIGTERM)
│   ├── lib.rs                  # 库根 + proto 生成模块 + 错误码
│   ├── config.rs               # 环境变量配置 + Config::new() 测试接口
│   ├── redis.rs                # Redis 异步客户端
│   ├── email.rs                # SMTP 邮件发送 (lettre)
│   └── service.rs              # VarifyService gRPC 实现
└── tests/
    └── integration_test.rs     # testcontainers Redis 集成测试
```

## 技术栈

| 用途 | Crate |
|------|-------|
| 异步运行时 | tokio |
| gRPC 框架 | tonic + prost |
| Proto 编译 | tonic-prost-build |
| Redis 客户端 | redis (tokio-comp, aio) |
| SMTP 邮件 | lettre (tokio1-rustls-tls, smtp-transport) |
| UUID 生成 | uuid (v4) |
| 环境变量 | dotenvy |
| 日志 | tracing + tracing-subscriber |
| 集成测试 | testcontainers |

## API

单 RPC: `message.VarifyService/GetVarifyCode`

- 接收 email，生成 UUID v4 验证码
- 存入 Redis（TTL 180 秒）
- 通过 SMTP 发送验证码邮件
- 如 Redis 已有未过期验证码，直接返回（不重复发邮件）

## 错误码

| 值 | 含义 |
|----|------|
| 0 | Success |
| 1 | RedisErr |
| 2 | Exception |

## 配置 (环境变量)

| 变量 | 默认值 | 说明 |
|------|--------|------|
| REDIS_HOST | 127.0.0.1 | Redis 主机 |
| REDIS_PORT | 6379 | Redis 端口 |
| REDIS_PASSWORD | (空) | Redis 密码 |
| SMTP_HOST | smtp.163.com | SMTP 服务器 |
| SMTP_PORT | 465 | SMTP 端口 |
| SMTP_USER | **必填** | SMTP 用户名(邮箱) |
| SMTP_PASS | **必填** | SMTP 授权码 |
| SERVER_ADDR | 0.0.0.0:50056 | gRPC 监听地址 |

## protoc

项目依赖 `protoc` 编译 `.proto` 文件，路径在 `.cargo/config.toml` 中配置：

```
F:/Environment/vcpkg/vcpkg/installed/x64-windows/tools/protobuf/protoc.exe
```

这是 vcpkg 安装的 protobuf，如果没有 vcpkg 或路径不同，可以：
- 修改 `.cargo/config.toml` 指向你的 protoc
- 或者安装 protoc: `winget install protoc` / `apt install protobuf-compiler`

## 构建 & 运行

```bash
# 1. 复制并编辑环境变量
cp .env.example .env

# 2. 构建
cargo build

# 3. 运行
cargo run

# 4. 测试 (需要 Docker 运行集成测试)
cargo test                        # 单元测试
cargo test -- --ignored           # 包含集成测试
```

## 代码质量

```bash
cargo clippy     # 零 warning
cargo fmt        # 格式化
```
