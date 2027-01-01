# surf

零依赖 C++ 练手项目：手写 `Arr<T>` 动态数组、`Stack<T>` 栈、`Queue<T>` 队列、`List<T>` 双向链表、`BS_Tree<T>` 二叉搜索树与 `RB_Tree<T>` 红黑树。

## 项目简介

`surf` 是一个纯头文件的小型 C++ 练习项目，目标是不借助标准库容器、不引入任何第三方依赖，手工实现六个常用数据结构：

- **`Arr<T>`**：动态数组，使用 `new[]` / `delete[]` 管理连续内存，支持深拷贝、移动语义和下标访问。
- **`Stack<T>`**：基于**循环双向链表 + 哨兵节点**的栈，支持深拷贝、copy-and-swap 赋值以及 `noexcept` 交换。
- **`Queue<T>`**：基于**循环双向链表 + 哨兵节点**的队列，FIFO 先进先出，仅提供入队与出队。
- **`List<T>`**：带哨兵节点的**双向链表**，每个节点带一个整数 `key`（用于查找、插入定位与删除，链表本身不按 `key` 排序），支持按键插入、尾部追加、按键/按值查找、按键删除与清空。
- **`BS_Tree<T>`**：带父指针的**二叉搜索树**，提供按键查找、插入（已存在的键会更新值）与删除。
- **`RB_Tree<T>`**：基于红黑树（自平衡二叉搜索树）实现，节点带颜色与父指针，支持按键查找、插入与删除；相等 key 的节点会插入到右子树（允许重复 key）。

全部实现都在 `Surf.h` 中，**不 include 任何标准库头文件**（仅用 `#pragma once` 防止重复包含）；`size_t`、`swap`、`move` 均为手工编写（`swap` / `move` 位于 `detail` 命名空间）。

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
- `push(const T& val)`：压入栈顶（尾插）
- `T pop()`：弹出并返回栈顶元素；**空栈时返回 `T{}`**
- 拷贝构造：逐节点深拷贝，若中途抛异常会先清理已分配节点再重新抛出
- `operator=(Stack<T> other)`：copy-and-swap 实现赋值
- `swap(Stack& other) noexcept`：交换双方的哨兵指针
- 析构函数释放所有节点与哨兵

### Queue<T> 队列

- 内部为**循环双向链表 + 哨兵节点 `nil_`**（与 `Stack<T>` 相同的哨兵结构，`p` 仍表示 `prev`）
- 节点结构 `node { T val; node* p; node* next; }`
- `push(const T& val)`：在队尾插入（尾插）
- `T pop()`：从队头弹出并返回元素，**FIFO 先进先出**；空队列返回 `T{}`
- 析构函数释放所有节点与哨兵
- **暂未提供**：拷贝构造 / 拷贝赋值 / 移动构造 / 移动赋值 / `swap` / `clear` / `size` / `empty` / 遍历接口；该类**不要拷贝或按值传递**（详见"注意事项"）

### List<T> 双向链表

- 内部为**带哨兵节点 `nil_` 的双向链表**，`p` 表示 `prev`（前驱）
- 节点结构 `node { node* p; node* next; T val; int key; }`
- `key` 约定：`key < 0` 视为无意义或异常值，`-1` 用作失败返回标识
- `bool insert(const int& target_key, const T& val, const int& new_key)`：在 `target_key` 节点**之后**插入新节点；找到目标返回 `true`，找不到返回 `false`
- `void tail_push(const int& key, const T& val)`：在链表尾部追加节点
- `T search(const int& key)`：按键查找，返回对应值；未找到返回 `T{}`
- `int search_val(const T& val)`：按值查找（要求 `T` 支持 `==`），返回对应 `key`；未找到返回 `-1`
- `bool remove(const int& key)`：按键删除节点；删除成功返回 `true`，未找到返回 `false`
- `void clear()`：清空所有数据节点，保留哨兵节点
- `insert` 与 `tail_push` **均不检查 `key` 是否重复**，由调用方保证 `key` 唯一
- **暂未提供**：拷贝构造 / 拷贝赋值 / 移动构造 / 移动赋值 / `swap` / `size` / `empty` / 遍历接口；该类**不要拷贝或按值传递**

### BS_Tree<T> 二叉搜索树

- 内部为**带父指针的二叉搜索树**，私有根指针 `root`
- 节点结构 `node { node* p; T val; int key; node* right; node* left; }`，其中 `p` 表示 `parent`（父节点），与 `Stack` / `Queue` / `List` 中表示 `prev` 的 `p` 含义不同
- `BS_Tree()`：构造空树（`root = nullptr`）
- `~BS_Tree()`：释放全部节点（内部 `destroy`，迭代实现，深树也不会栈溢出）
- `T search(const int& key)`：按键查找，返回对应值；未找到返回 `T{}`
- `void insert(const int& key, const T& val)`：插入键值对；若 `key` 已存在则更新其值
- `bool remove(const int& key)`：按键删除；未找到返回 `false`，删除成功返回 `true`；被删节点有两个子节点时用右子树中的最小节点替换
- **暂未提供**：拷贝构造 / 拷贝赋值 / 移动构造 / 移动赋值 / `swap` / `clear` / `size` / `empty` / 遍历接口；该类**不要拷贝或按值传递**

### RB_Tree<T> 红黑树

- 内部为**带父指针的红黑树**，节点含 `key`、`val`、`color`（红/黑）、`p`（parent）、`left`、`right`
- 使用共享哨兵节点 `nil` 表示空节点，`nil` 为黑色，`root` 初始为 `nil`
- `RB_Tree()`：构造空树
- `~RB_Tree()`：递归释放所有节点，随后释放哨兵 `nil`
- `T search(const int& key)`：按键查找，返回对应值；未找到返回 `T{}`
- `void insert(const int& key, const T& val)`：插入键值对，插入后自动做红黑修复（旋转 + 变色）；**允许重复 `key`**（相等的 `key` 插入到右子树）
- `bool remove(const int& key)`：按键删除，删除后自动做红黑修复；未找到返回 `false`，删除成功返回 `true`
- 重复 `key` 时，`search` 与 `remove` 只会命中查找到的第一个同 `key` 节点，其余重复节点保留
- **暂未提供**：拷贝构造 / 拷贝赋值 / 移动构造 / 移动赋值 / `swap` / `clear` / `size` / `empty` / 遍历接口；该类**不要拷贝或按值传递**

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
| `void push(const T& val)` | 入栈 |
| `T pop()` | 出栈并返回；空栈返回 `T{}` |
| `void swap(Stack& other) noexcept` | 交换两个栈 |

#### `Queue<T>`

| 成员 | 说明 |
| --- | --- |
| `Queue()` | 构造空队列 |
| `~Queue()` | 释放所有节点 |
| `void push(const T& val)` | 入队（队尾插入） |
| `T pop()` | 出队并返回队头；空队列返回 `T{}` |

#### `List<T>`

| 成员 | 说明 |
| --- | --- |
| `List()` | 构造空链表 |
| `~List()` | 清空并释放哨兵 |
| `bool insert(const int& target_key, const T& val, const int& new_key)` | 在 `target_key` 节点后插入新节点；未找到目标返回 `false` |
| `void tail_push(const int& key, const T& val)` | 尾部追加节点 |
| `T search(const int& key)` | 按键查找；未找到返回 `T{}` |
| `int search_val(const T& val)` | 按值查找对应 `key`；未找到返回 `-1` |
| `bool remove(const int& key)` | 按键删除；未找到返回 `false` |
| `void clear()` | 清空数据节点（保留哨兵） |

#### `BS_Tree<T>`

| 成员 | 说明 |
| --- | --- |
| `BS_Tree()` | 构造空树 |
| `~BS_Tree()` | 释放全部节点 |
| `T search(const int& key)` | 按键查找；未找到返回 `T{}` |
| `void insert(const int& key, const T& val)` | 插入键值对；键已存在则更新其值 |
| `bool remove(const int& key)` | 按键删除；未找到返回 `false` |

#### `RB_Tree<T>`

| 成员 | 说明 |
| --- | --- |
| `RB_Tree()` | 构造空树 |
| `~RB_Tree()` | 释放全部节点与哨兵 |
| `T search(const int& key)` | 按键查找；未找到返回 `T{}` |
| `void insert(const int& key, const T& val)` | 插入键值对（允许重复 `key`）；插入后自动红黑修复 |
| `bool remove(const int& key)` | 按键删除；未找到返回 `false`；删除后自动红黑修复 |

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

    // Stack<T>：栈（后进先出）
    Stack<int> s;
    s.push(1);
    s.push(2);
    s.push(3);

    std::cout << s.pop() << '\n';          // 3
    std::cout << s.pop() << '\n';          // 2
    std::cout << s.pop() << '\n';          // 1

    // Queue<T>：队列（先进先出）
    Queue<int> q;
    q.push(1);
    q.push(2);
    q.push(3);

    std::cout << q.pop() << '\n';          // 1
    std::cout << q.pop() << '\n';          // 2
    std::cout << q.pop() << '\n';          // 3

    // List<T>：双向链表（按 int key 组织节点）
    List<int> lst;
    lst.tail_push(1, 10);                  // 尾部追加 key=1, val=10
    lst.tail_push(2, 20);                  // 尾部追加 key=2, val=20
    lst.insert(1, 15, 3);                  // 在 key=1 之后插入 key=3, val=15
    std::cout << lst.search(3) << '\n';    // 15
    std::cout << lst.search_val(20) << '\n'; // 2
    std::cout << lst.remove(2) << '\n';    // 1 (true)
    lst.clear();

    // BS_Tree<T>：二叉搜索树
    BS_Tree<int> t;
    t.insert(2, 20);
    t.insert(1, 10);
    t.insert(3, 30);
    std::cout << t.search(2) << '\n';      // 20
    std::cout << t.remove(2) << '\n';      // 1 (true)
    std::cout << t.search(2) << '\n';      // 0（已删除，未找到返回 T{}）

    // RB_Tree<T>：红黑树
    RB_Tree<int> rb;
    rb.insert(2, 20);
    rb.insert(1, 10);
    rb.insert(3, 30);
    std::cout << rb.search(2) << '\n';     // 20
    std::cout << rb.remove(2) << '\n';     // 1 (true)
    std::cout << rb.search(2) << '\n';     // 0（已删除，未找到返回 T{}）

    return 0;
}
```

在 Visual Studio 中的操作：解决方案资源管理器 → 右键项目 `surf` → **添加 → 新建项 → C++ 文件**，命名为 `main.cpp` 并加入上述内容，然后重新生成。

> 小提示：`README.md` 与 `Surf.h` 均为 UTF-8（带 BOM）；示例复制到 `main.cpp` 后建议同样保存为 UTF-8（带签名），避免中文注释乱码。

## 目录结构

```
surf/
├─ Surf.h                  # 头文件：Arr<T> / Stack<T> / Queue<T> / List<T> / BS_Tree<T> / RB_Tree<T> 的完整实现
├─ surf.sln                # Visual Studio 2022 解决方案
├─ surf.vcxproj            # C++ 项目文件（v143）
├─ surf.vcxproj.filters    # 项目筛选器
├─ Testing.cpp             # 性能对比（BST / RB_Tree / std::map）与随机对拍
├─ .gitignore              # 排除构建产物与 VS 私有文件
├─ LICENSE                 # MIT 许可证
└─ README.md               # 项目说明
```

`.vs/`、`x64/` 等为本地构建与 VS 缓存产物，已被 `.gitignore` 忽略，不纳入版本控制（`surf/` 目录下仅有构建输出 `surf/x64/...`，经 `x64/` 规则间接忽略）。

## 性能参考（实测）

测试环境：Intel Core i7-7820HK @ 2.90GHz · Windows 10 专业版 10.0.19045 · MSVC 19.44 (cl, x64) · `/EHsc /std:c++14 /O2` · 每项 3 轮取最小值。数据为升序插入 `1..N`（最坏情况）后，对 `1..N` 逐个查找、对 `N..1` 逐个删除的耗时。

| 结构 | N | 树高 | 查找最大 key 访问节点数 | 插入 N 个 | 查找 N 次 | 删除 N 次（倒序） |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| `BS_Tree<int>`（升序，最坏情况） | 5,000 | 5,000 | 5,000 | 69.6 ms | 64.0 ms | 64.1 ms |
| `RB_Tree<int>`（升序） | 50,000 | 29 | 29 | 8.0 ms | 1.5 ms | 4.1 ms |
| `std::map<int,int>`（升序） | 50,000 | — | — | 7.4 ms | 3.5 ms | 7.8 ms |

说明：

- `BS_Tree` 在有序数据下退化为单链（树高 = `N`），`insert` / `search` / `remove` 均为 O(N)，所以 BST 行只取 `N = 5000`；若取 `N = 50000`，实测每项约 7.5~8.8 秒（合计约 23~26 秒，O(N²)）。
- `RB_Tree` 与 `std::map` 都是红黑树，`N = 50000` 时树高 29（理论上界 `2·log2(N+1) ≈ 31`），升序插入不退化。同规模下本实现的 `search` 约为 `std::map` 的 2.4 倍速、`remove` 约 1.9 倍速，`insert` 基本持平。
- 在 Debug（`/Od`）下差距更明显（`N = 50000`）：`RB_Tree` 的 insert / search / remove 约 `11.7 / 4.6 / 5.3 ms`，`std::map` 约 `22.4 / 11.0 / 33.7 ms`。
- `std::map` 的树高与访问步数未单独测量，记为 `—`；数据随硬件、编译选项与数据顺序波动，仅供量级参考。
- `Testing.cpp` 包含上述基准以及随机对拍：`RB_Tree` 与 `std::map`、`BS_Tree` 与 `std::map` 在 20 个种子 × 2000 次随机操作下结果一致（全部 PASS），并在每 50 步检查红黑树不变量。

## 许可证

本项目采用 MIT 许可证，详见 [LICENSE](LICENSE)。Copyright (c) 2026 AT-ELECT。

## 注意事项

- `Surf.h` 为 UTF-8（带 BOM）编码，包含中文注释。
- `Surf.h` 仅含 `#pragma once`，**不 include 任何标准库头文件**；示例中用到的 `<iostream>`、`<utility>` 需要在使用方 `.cpp` 中自行包含。
- 当前只有头文件，没有 `main` 函数；直接生成会链接失败。
- 各容器对 `T` 的要求：
  - `Arr<T>` 在元素个数大于 0 时通过 `new T[n]` / `new T[o.n_]` 分配元素（要求 `T` 可默认构造）；拷贝构造通过 `p_[i] = o.p_[i]`、拷贝赋值通过 `np[i] = o.p_[i]` 复制元素（要求 `T` 可赋值）；
  - `Stack<T>` / `Queue<T>` / `List<T>` / `BS_Tree<T>` / `RB_Tree<T>` 用 `new node` 创建哨兵/节点时会默认初始化 `T val`（类类型 `T` 调用默认构造；内置类型不初始化），且失败返回值为 `T{}`，因此要求 `T` 可默认构造；`Queue`/`List` 的哨兵还会执行 `nil_->val = T{}`，`Queue::push`、`List::insert` / `tail_push`、`BS_Tree::insert`、`RB_Tree::insert` 会对节点 `val` 赋值，因此还要求 `T` 可从 `const T&` 赋值；`Stack::push` 使用 `new node{ val, nil_, tail }` 聚合初始化，要求 `T` 可拷贝构造；`List` / `BS_Tree` / `RB_Tree` 的 `search` 以 `return temp->val` 按值返回、`Stack::pop` / `Queue::pop` 以 `T v = detail::move(old->val)` 构造返回值，因此 `T` 还需可拷贝构造（`pop` 场景也可由可移动构造满足）；
  - `List<T>::search_val` 额外要求 `T` 支持 `operator==`。
- 失败返回值约定：
  - `Stack<T>::pop()`、`Queue<T>::pop()` 在容器为空时返回 `T{}`；
  - `List<T>::search`、`BS_Tree<T>::search`、`RB_Tree<T>::search` 未找到时返回 `T{}`；
  - `List<T>::search_val` 未找到时返回 `-1`；
  - `List<T>::insert` 未找到 `target_key` 时返回 `false`，插入成功返回 `true`；
  - `List<T>::remove`、`BS_Tree<T>::remove`、`RB_Tree<T>::remove` 未找到时返回 `false`，删除成功返回 `true`。
- `List<T>` 的 `key` 约定：`key < 0` 视为无意义或异常值，`-1` 用作失败返回标识；`insert` 与 `tail_push` 不检查 `key` 重复，由调用方保证唯一。
- `Arr<T>` 的 `operator[]` 不做越界检查，需由调用方保证下标合法。
- **`Queue<T>`、`List<T>`、`BS_Tree<T>`、`RB_Tree<T>` 未实现拷贝构造与拷贝赋值（也没有移动操作）**：编译器生成的隐式拷贝只复制内部指针，析构时会导致重复释放。请勿拷贝、按值传参或按值返回这些类型的对象，应使用引用或指针。
- `RB_Tree<T>::insert` 允许重复 `key`：相等的 `key` 会插入到右子树，`search` / `remove` 只命中查找到的第一个同 `key` 节点；如需“同 key 更新值”的语义，请使用 `BS_Tree<T>::insert`。
- `Arr<T>` 的拷贝赋值在 `T` 的赋值可能抛异常时不保证强异常安全（新分配的 `np` 可能泄漏），旧数组在复制完成后才释放。
- `detail::swap` / `detail::move` 为内部实现细节，不建议在外部直接使用；`detail::swap` 以移动构造 + 移动赋值实现，标注了 `noexcept` 但未对 `T` 做约束，若 `T` 的操作可能抛异常请勿依赖其 `noexcept` 承诺。
- `Arr<T>` / `Stack<T>` / `Queue<T>` / `List<T>` / `BS_Tree<T>` / `RB_Tree<T>` 均位于全局命名空间。
- `Arr<T>` 暂不提供迭代器、`reserve`、`at` 等功能；`Stack<T>` 暂不提供 `empty`、`size`、`top` 等成员；`Queue<T>` / `List<T>` / `BS_Tree<T>` / `RB_Tree<T>` 暂不提供 `size`、`empty` 及遍历接口，仅实现上表所列 API。
