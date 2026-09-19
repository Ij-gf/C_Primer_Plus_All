# C Primer Plus 全语法学习系统

一个以 **《C Primer Plus》(第6版)** 为纲、覆盖全书 **全部语法知识点** 的 C 语言交互式学习项目。每章一个源文件，知识点成体系、讲解带真实运行示例，终端排版精美、自适应宽度。

## 特性

- **全部语法知识**：按原书 17 章目录编排，从预备知识到高级数据结构，一网打尽
- **交互式逐章学习**：输入章节号直接跳转学习，每章学完后由你决定是否继续下一章
- **学习进度记忆**：进度自动保存到 `learn_progress.txt`，下次运行会显示上次学到哪一章
- **每章完整示例**：每章末尾都有把本章知识点组合起来的"完整小程序"（可直接复制学习）
- **终端排版自适应**：ANSI 颜色 + box-drawing 表格，自动适配终端宽度，支持 Windows / Linux / macOS
- **严格规范**：C11 编译，`-Wall -Wextra -pedantic` 零警告

## 目录结构

```
C_Primer_Plus_All/
├── include/
│   └── demo.h            # 公共头文件（终端渲染/排版工具 API）
├── src/
│   ├── main.c            # 主程序：章节菜单 + 进度记忆 + 逐章询问
│   ├── demo_render.c     # 渲染工具实现（颜色/CJK宽度/折行/表格）
│   ├── ch01_intro.c      # 第1章  预备知识（编译流程/关键字全表）
│   ├── ch02_intro.c      # 第2章  初步认识C语言
│   ├── ch03_data.c       # 第3章  数据和C（全部数据类型）
│   ├── ch04_string_io.c  # 第4章  字符串和格式化输入/输出
│   ├── ch05_operators.c  # 第5章  运算符、表达式和语句
│   ├── ch06_loops.c      # 第6章  C控制语句：循环
│   ├── ch07_branch.c     # 第7章  C控制语句：分支和跳转
│   ├── ch08_char_io.c    # 第8章  字符输入/输出和输入验证
│   ├── ch09_functions.c  # 第9章  函数
│   ├── ch10_arrays.c     # 第10章 数组和指针
│   ├── ch11_strings.c    # 第11章 字符串和字符串函数（argc/argv）
│   ├── ch12_storage.c    # 第12章 存储类别、链接和内存管理
│   ├── ch13_files.c      # 第13章 文件输入/输出
│   ├── ch14_struct.c     # 第14章 结构和其他数据形式
│   ├── ch15_bitfield.c   # 第15章 位操作
│   ├── ch16_preprocess.c # 第16章 C预处理器和C库
│   └── ch17_adt.c        # 第17章 高级数据表示（链表/栈/BST）
├── Makefile              # make 构建（跨平台）
├── build.bat             # Windows 一键构建脚本
└── README.md
```

## 编译运行

环境要求：`gcc`（MinGW / Linux / macOS 均可），支持 C11。

### 方式一：Windows 一键脚本

```bat
build.bat
cpp_demo.exe
```

### 方式二：make

```bash
make          # 编译生成 cpp_demo.exe
make run      # 编译并运行
make clean    # 清理编译产物
```

### 方式三：手动 gcc

```bash
gcc -std=c11 -Wall -Wextra -pedantic -O2 -Iinclude src/*.c -o cpp_demo -lm
./cpp_demo        # Linux/macOS
cpp_demo.exe      # Windows
```

## 使用说明

启动后程序会显示上次的学习进度，然后进入章节菜单：

| 输入 | 行为 |
|------|------|
| `1` ~ `17` | 直接学习对应章节 |
| `0` | 从头开始学习（第 1 章） |
| 直接回车 | 从上次进度继续 |
| `y` / `n` / `q` | 每章学完后：继续下一章 / 保存进度并退出 / 退出 |

- 学习进度保存在当前目录的 `learn_progress.txt`（章节号 + 时间戳），删除该文件即重置进度。
- 每章末尾都有"综合示例：完整小程序"，完整代码就在对应章节源文件底部，可直接复制学习。
- 第 11 章演示命令行参数：运行时可附带任意参数，如 `cpp_demo hello world`。

## 章节与知识点总览

| 章 | 核心语法 |
|----|----------|
| 1 | C语言概述、编译流程、44 个关键字全表、标识符、注释 |
| 2 | 程序结构、main、预处理、自定义函数、return |
| 3 | int/short/long/float/double/long double、sizeof、limits.h/float.h、溢出、进制 |
| 4 | 字符串与 \0、strlen、printf/scanf 全部转换说明、#define、const |
| 5 | 全部运算符、复合赋值、自增自减、类型转换、优先级表 |
| 6 | while/for/do-while、关系运算符、逗号表达式、嵌套循环 |
| 7 | if/else if、逻辑运算与短路、switch、break/continue/goto、?: |
| 8 | getchar/putchar、缓冲区、EOF、输入验证、ctype.h |
| 9 | 函数原型/定义/调用、按值传递、递归 |
| 10 | 一维/二维数组、指针算术、数组传参、复合字面量、VLA |
| 11 | 字符串数组、fgets/puts、string.h 全家族、argc/argv |
| 12 | 存储类别、static/extern、malloc/calloc/realloc/free、类型限定符 |
| 13 | fopen 模式、fprintf/fscanf、fwrite/fread、fseek/ftell、标准流 |
| 14 | struct、嵌套结构、结构数组、union、enum、typedef、函数指针 |
| 15 | 按位运算、掩码、移位、位字段、对齐 |
| 16 | #define/函数式宏、条件编译、_Generic、变参函数、qsort、数学库 |
| 17 | 链表、队列、栈、二叉搜索树、void* 泛型 |

## 运行时生成的文件

| 文件 | 说明 |
|------|------|
| `learn_progress.txt` | 学习进度（章节号 + 时间戳），删除即重置 |
| `demo_data.txt` / `demo_data.bin` | 第 13 章文件 I/O 的演示产物 |
| `demo_contact.bin` | 第 13 章综合示例的二进制档案 |

这些文件都会在程序运行时自动重建，无需手动处理。

## 开源协议

本项目采用 [MIT License](LICENSE)。欢迎 fork、学习与改进。
