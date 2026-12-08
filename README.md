# Loki

Loki 是一个 C++ 模板库，收录常见设计模式与编程惯用法的灵活实现，大量使用模板元编程。它由 Andrei Alexandrescu 随《Modern C++ Design》一书发布。

本仓库仅保留 **Linux + GCC + pthreads** 支持：已移除 Visual Studio 工程与 Windows 专用代码，线程相关实现改用 POSIX pthreads。

## 组件

头文件位于 `include/loki/`，常用组件：

- **类型运算**：`Typelist`、`TypeManip`、`TypeTraits`、`Sequence`、`NullType`、`EmptyType`、`static_check`
- **小对象分配**：`SmallObj`、`Allocator`
- **单例**：`Singleton`（支持生命周期/longevity）
- **智能指针**：`SmartPtr`、`StrongPtr`、`LockingPtr`、`ConstPolicy`
- **工厂**：`Factory`、`AbstractFactory`、`CachedFactory`、`SPCachedFactory`
- **函数对象与回调**：`Functor`、`Function`、`RefToValue`、`DataGenerators`
- **作用域与断言**：`ScopeGuard`、`SmartAssert`、`Checker`、`CheckReturn`
- **多方法**：`MultiMethods`、`Visitor`、`HierarchyGenerators`
- **容器与字符串**：`AssocVector`、`flex_string`（`include/loki/flex/`）
- **并发**：`Threads`、`ThreadLocal`、`LevelMutex`
- **其他**：`Pimpl`、`OrderedStatic`、`SafeFormat`、`SafeBits`、`Tuple`、`yasli`

## 环境要求

- Linux
- GCC（支持 C++11）
- pthreads

构建使用 C++11（与 `src/Makefile` 的 `-std=c++0x` 一致）。部分旧代码在新标准下会产生弃用警告（`std::auto_ptr`、动态异常规范、`std::binary_function`），不影响编译。

## 构建

### Make

```sh
make                # 构建静态库、动态库并运行测试
make build-static   # 仅构建静态库 libloki.a
make build-shared   # 仅构建动态库 libloki.so
make check          # 运行测试
make install        # 安装库与头文件
```

产物位于 `src/`：`libloki.a`、`libloki.so`。

### CMake

```sh
cmake -S . -B build
cmake --build build -j
```

生成静态库 `build/libloki.a`。CMake 同时导出 `compile_commands.json`，便于 clangd 等工具解析包含路径。

## 使用

将 `include/` 加入头文件搜索路径，并链接 `libloki`：

```sh
g++ -std=c++11 -I /path/to/loki-lib/include your.cpp -L /path/to/libloki -lloki -pthread
```

```cpp
#include <loki/Typelist.h>
#include <loki/Singleton.h>
```

也可以不链接整库，只把用到的 `.cpp` 加进你的构建：

- 使用小对象分配器（直接使用，或经 `Functor` 间接使用）：加入 `src/SmallObj.cpp`
- 使用带生命周期的 `Singleton`：加入 `src/Singleton.cpp`
- 使用 `OrderedStatic.h`：加入 `src/OrderedStatic.cpp`

## 目录结构

```
include/loki/     头文件（含 flex_string 子目录）
src/              需单独编译的源文件
test/             单元测试与示例
doc/              文档
CMakeLists.txt    CMake 构建
Makefile*         GNU Make 构建
```

## 更多信息

- Andrei Alexandrescu：<http://erdani.org>
- 原始项目 SourceForge：<http://sourceforge.net/projects/loki-lib/>
- 各源文件头部包含其对应的版权与许可声明。
