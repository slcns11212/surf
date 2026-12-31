# surf

零依赖 C++ 练手项目：手写 `Arr<T>` 动态数组与 `Stack<T>` 栈。

## 项目简介

`surf` 是一个纯头文件的小型 C++ 练习项目，目标是不借助标准库容器、不引入任何第三方依赖，手工实现两个常用数据结构：

- **`Arr<T>`**：动态数组，使用 `new[]` / `delete[]` 管理连续内存，支持深拷贝、移动语义和下标访问。
- **`Stack<T>`**：基于**循环双向链表 + 哨兵节点**的栈，支持深拷贝、copy-and-swap 赋值以及 `noexcept` 交换。

全部实现都在 `Surf.h` 中，**不 include 任何标准库头文件**；`size_t`、`swap`、`move` 均为手工编写（`swap` / `move` 位于 `detail` 命名空间）。

## 功能特性

### Arr<T> 动态数组

- `explicit Arr(size_t n = 0)`：按元素个数分配内存，`n == 0` 时不分配
- 析构函数自动 `delete[]`
- 深拷贝构造 / 深拷贝赋值：赋值时先分配新数组并复制，再释放旧数组；支持自赋值
- 移动构造 / 移动赋值：`noexcept`，直接接管原指针并将原对象置空
- `operator[]`：提供 const 与非 const 两个版本（不做越界检查）
- `size()`：返回元素个数
- `data()`：返回底层指针（const 与非 const 版本）

### Stack<T> 栈

- 内部为**循环双向链表 + 哨兵节点 `nil_`**
- 节点结构 `node { T val; node* next; node* p; }`，其中 `p` 表示 `prev`（前驱），**不是** `parent`
- `push(const T&)`：压入栈顶（尾插）
- `T pop()`：弹出并返回栈顶元素；**空栈时返回 `T{}`**
- 拷贝构造：逐节点深拷贝，若中途抛异常会先清理已分配节点再重新抛出
- `operator=(Stack<T> other)`：copy-and-swap 实现赋值
- `swap(Stack&) noexcept`：交换双方的哨兵指针
- 析构函数释放所有节点与哨兵

### API 简表

#### `Arr<T>`

| 成员 | 说明 |
| --- | --- |
| `explicit Arr(size_t n = 0)` | 构造，分配 `n` 个元素 |
| `~Arr()` | 释放内存 |
| `Arr(const Arr&)` / `Arr& operator=(const Arr&)` | 深拷贝构造 / 深拷贝赋值 |
| `Arr(Arr&&) noexcept` / `Arr& operator=(Arr&&) noexcept` | 移动构造 / 移动赋值 |
| `T& operator[](size_t)` / `const T& operator[](size_t) const` | 下标访问，不检查越界 |
| `size_t size() const` | 元素个数 |
| `T* data()` / `const T* data() const` | 底层数据指针 |

#### `Stack<T>`

| 成员 | 说明 |
| --- | --- |
| `Stack()` | 构造空栈 |
| `Stack(const Stack&)` | 深拷贝构造 |
| `Stack& operator=(Stack<T> other)` | copy-and-swap 赋值 |
| `~Stack()` | 释放所有节点 |
| `void push(const T&)` | 入栈 |
| `T pop()` | 出栈并返回；空栈返回 `T{}` |
| `void swap(Stack&) noexcept` | 交换两个栈 |

## 环境要求

- Windows + Visual Studio 2022（项目使用 `v143` 工具集）
- Windows SDK `10.0`
- C++11 及以上（VS 2022 默认配置即可）
- 项目类型为 C++ 控制台应用程序（Unicode 字符集），提供 `Debug` / `Release` × `x86` / `x64` 四种配置

## 构建方式

1. 使用 Visual Studio 2022 打开 `surf.sln`
2. 在工具栏选择配置（如 `Debug` + `x64`）
3. 生成解决方案

> **注意**：当前项目只有头文件 `Surf.h`，没有 `main` 入口，直接生成会因缺少入口点而链接失败。请先按下节说明添加自己的 `.cpp` 文件。

## 如何在自己的代码中使用

在项目中添加一个 `.cpp` 文件（例如 `main.cpp`），`#include "Surf.h"` 后即可使用。下面是一个完整示例（示例中的 `<iostream>`、`<utility>` 仅用于演示输出和移动，不是 `Surf.h` 的依赖）：

```cpp
#include <iostream>
#include <utility>
#include "Surf.h"

int main() {
    // Arr<T>：动态数组
    Arr<int> a(3);
    for (size_t i = 0; i < a.size(); ++i) {
        a[i] = static_cast<int>(i * 10);
    }
    a[1] = 99;

    Arr<int> b = a;                        // 深拷贝
    Arr<int> c = std::move(b);             // 移动构造

    std::cout << "size = " << a.size() << '\n';
    std::cout << "a[1] = " << a[1] << '\n';
    std::cout << "c[0..2] = " << c[0] << ' ' << c[1] << ' ' << c[2] << '\n';

    // Stack<T>：栈
    Stack<int> s;
    s.push(1);
    s.push(2);
    s.push(3);

    std::cout << s.pop() << '\n';          // 3
    std::cout << s.pop() << '\n';          // 2
    std::cout << s.pop() << '\n';          // 1
    return 0;
}
```

在 Visual Studio 中的操作：解决方案资源管理器 → 右键项目 `surf` → **添加 → 新建项 → C++ 文件**，命名为 `main.cpp` 并加入上述内容，然后重新生成。

## 目录结构

```
surf/
├─ Surf.h                  # 头文件：Arr<T> 与 Stack<T> 的完整实现
├─ surf.sln                # Visual Studio 2022 解决方案
├─ surf.vcxproj            # C++ 项目文件（v143）
├─ surf.vcxproj.filters    # 项目筛选器
├─ .gitignore              # 排除构建产物与 VS 私有文件
├─ LICENSE                 # MIT 许可证
└─ README.md               # 项目说明
```

`.vs/`、`x64/` 等为本地构建与 VS 缓存产物，已被 `.gitignore` 忽略，不纳入版本控制（`surf/` 目录下仅有构建输出 `surf/x64/...`，经 `x64/` 规则间接忽略）。

## 许可证

本项目采用 MIT 许可证，详见 [LICENSE](LICENSE)。Copyright (c) 2026 AT-ELECT。

## 注意事项

- `Surf.h` 为 GBK 编码，包含中文注释；不要随意转换其编码。
- 当前只有头文件，没有 `main` 函数；直接生成会链接失败。
- `Arr<T>` 的 `operator[]` 不做越界检查，需由调用方保证下标合法。
- `Stack<T>::pop()` 在空栈时返回 `T{}`（要求 `T` 可默认构造）。
- `Arr<T>` / `Stack<T>` 均位于全局命名空间；`detail::swap` / `detail::move` 为内部实现细节，不建议在外部直接使用。
- `Arr<T>` 暂不提供迭代器、`reserve`、`at` 等功能；`Stack<T>` 暂不提供 `empty`、`size`、`top` 等成员，仅实现上表所列 API。
