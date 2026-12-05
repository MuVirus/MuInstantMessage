# MuInstantMessage

MuInsatnceMessage 是一个 C++ 为主导的练手项目，目标是在做即时通讯的基础上，增加其他的功能（如视频通话，提供外部Agent接入等等功能）。

## 目录

- [项目目标](#项目目标)
- [运行方法](#运行方法)

---

## 项目目标

- **跨平台**: C++工程尽可能采用 CMake + vcpkg + ninja、C++ GUI工程尽可能使用 QT；其他工程尽可能使用类nodejs或者Rust/Moonbit（兼顾跨平台+性能+占用小+现代）。
- **易读性**: 不会为了极致的性能速度，而使用难以理解的”黑魔法“。


## 运行方法
### muchat
该子项目用到的Qt版本是5.15.2，构建项目用的是CMake，所以说打开整个项目只需要通过Qt Creator打开CMakeLists.txt即可。

### GateServer
该子项目是CMake生成项目，需要自己通过CMake生成，并通过编译器编译即可，还需要将该子项目根目录的config.ini移动到编译的目录。  
作者使用的是最新的VS2022环境进行编译，包含jsoncpp、boost、grpc、redis plus plus、libpqxx等C++相关库，可通过vcpkg进行安装并管理。

### VarfiyServer
该子项目用到的了Bun.js，主要用于提供验证服务。 
配置部分就将config-example.json复制一份成config.json，按照上面的修改成自己的配置即可，这里的redis密码其实还没有用到。
需要先添加包的依赖支持，然后运行即可
``` sh
bun install
```

``` sh
bun run server.ts
```

### VarifyServerRust
该子项目主要使用Rust重写了*VairfyServer*子项目，解决了Bun.js生成二进制可执行程序的问题(grpc的锅)。  
配置过程与运行方式可以查看该子项目目录下的*CLAUDE.md*文件，最后直接下面命令即可。
``` sh
cargo run
```
