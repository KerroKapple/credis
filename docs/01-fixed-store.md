# 第 1 章:内存里的 GET/SET(定长数组版)

这一章 credis 第一次"有用"了:跑起来后你可以 `SET name kerro`、`GET name`,像一个极简的 Redis 客户端。全部数据都在内存里,程序退出就没(持久化是第 6 章的事)。

```
credis> SET name kerro
OK
credis> GET name
kerro
credis> DEL name
1
credis> GET name
(nil)
```

代码从一个 `main.c` 长成了三个模块:

```
src/
├── main.c       REPL:读一行 → 执行 → 打印 → 循环
├── command.c/.h 命令层:把 "SET foo bar" 解析成动作
└── store.c/.h   存储层:键值对怎么存、怎么找
```

## 这一章的 C 知识点

### 1. struct:把相关数据打包

```c
typedef struct {
    char key[STORE_KEY_MAX];
    char value[STORE_VALUE_MAX];
    int used;
} Entry;
```

一个键值对有三样信息:键、值、这个槽位是否在用。`struct` 把它们捆成一个类型。`typedef` 让我们写 `Entry` 而不是 `struct Entry`。

存储就是一个定长数组 `static Entry entries[128];`——找键就从头到尾挨个 `strcmp`。这方案又笨又好懂,而且**故意笨**:第 3 章你会实测它在几千个键时有多慢,那时哈希表才有登场的理由。

### 2. C 字符串没有魔法

C 没有字符串类型,只有"以 `'\0'` 结尾的字符数组"。所有相关的坑都源于此:

- `strlen` 不数 `'\0'`,所以容量检查是 `strlen(key) >= STORE_KEY_MAX`(留一个字节给 `'\0'`)
- `strcmp` 相等时返回 **0**——`if (strcmp(a, b))` 的意思是"不相等时",新手最常写反
- 拷贝用 `snprintf(dst, sizeof dst, "%s", src)`:**不要用 `strcpy`**(无边界检查,缓冲区溢出之源),也慎用 `strncpy`(填满时不补 `'\0'`)

同理,读输入**永远用 `fgets`,不要用 `gets`**——后者不检查边界,C11 已经把它从标准库里除名了。

### 3. 头文件 = 模块的接口,static = 封装的强制力

`store.h` 只声明"存储层能做什么"(`store_set/get/del/count`),`store.c` 里的数组声明为 `static`——**只在本文件可见**,别的模块想绕过接口直接摸数组,编译器直接拦住。

这就是 C 的封装:`.h` 是承诺,`.c` 是实现,`static` 是门锁。第 3 章把数组换成哈希表时,`store.h` 几乎不变,`command.c` 一行都不用改。

### 4. strtok:很"C"的字符串切割

```c
char *cmd = strtok(line, " ");   // 第一段
char *key = strtok(NULL, " ");   // 接着切下一段
char *value = strtok(NULL, "");  // 剩余整段(值允许带空格)
```

`strtok` 不分配任何新内存——它直接在原字符串里把分隔符**改写成 `'\0'`**,返回每段的起始指针。所以入参不能是 `const`,而且解析完原字符串就面目全非了。第一次见会觉得野蛮,但这是 C 的典型风格:不隐藏成本,一次内存分配都没有。

### 5. 错误处理 = 返回值 + 调用方检查

```c
#define STORE_OK          0
#define STORE_ERR_FULL   (-1)
#define STORE_ERR_TOOLONG (-2)
```

C 没有异常。`store_set` 用返回值报告结果,`command.c` 用 `switch` 逐一处理并翻译成人话(`(error) store is full`)。**检查每一个可能失败的调用**——这个习惯从第一章养成,后面 malloc、socket、文件 IO 全靠它。

### 6. 两个格式化细节

- `size_t` 要用 `%zu` 打印,用 `%d` 是未定义行为
- `printf("credis> ")` 之后要 `fflush(stdout)`:输出默认攒在缓冲区,不换行就不出来

## 试一试

```bash
make run
# SET greeting hello world   ← 值可以带空格
# GET greeting
# COUNT
# QUIT(或 Ctrl-D)
```

再试试打破它:SET 一个 100 字符的键、连续 SET 129 个不同的键——错误路径也是行为的一部分。

## 下一章

现在键和值的长度写死在编译期(`64/256`),槽位也只有 128 个——浪费(短键也占 64 字节)且僵硬(第 129 个键就存不进)。第 2 章引入 `malloc`/`free`:按实际内容分配内存,同时第一次直面 C 最著名的问题——**这块内存谁负责释放?**
