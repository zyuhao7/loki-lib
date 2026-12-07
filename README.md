最后更新：2026 年 12 月 07 日

使用说明：

要使用 Loki，只需解压文件，并让编译器能够访问其 include 路径：

- 如果你的编译器符合标准，请使用 "loki/include/loki"
  或 "loki/include"，以便通过 "#include <loki/HeaderFile.h>" 方式包含。

- 如果你的编译器不符合标准，请使用 "loki/include/noncc/loki"
  或 "loki/include/noncc"，以便通过 "#include <loki/HeaderFile.h>" 方式包含。
  noncc 下的文件已被标记为“废弃”，将在未来移除。它们也不会随 Loki 的
  新特性与 bug 修复而更新（除非由你自行处理）。


如果你直接或间接地使用了小对象分配器
（例如通过 Functor 类），必须把 src/SmallObj.cpp 加入你的
工程/构建文件。

如果你使用了带生命周期的 Singleton，必须把
src/Singleton.cpp 加入你的工程/构建文件。

如果你使用了 OrderedStatic.h，必须把
src/OrderedStatic.cpp 加入你的工程/构建文件。

或者直接使用由 make 或 cmake 生成的库。


兼容性：

支持的平台：
Linux + GCC + pthreads。



更多信息：

Andrei 的主页  ： http://erdani.org
SourceForge 页面： http://sourceforge.net/projects/loki-lib/
