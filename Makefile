# ============================================================
# credis 的 Makefile
#
# Makefile 是 C 世界的"构建脚本"。你敲 `make`,它就按下面的
# 规则把源码编译成可执行文件。它比手敲一长串 gcc 命令省事,
# 也是所有 C 项目的标配。
# ============================================================

# --- 变量定义 ---
# 注意:Make 的变量赋值会把行内注释 `#` 前的尾随空格吃进变量值,
# 所以注释一律写在独立行,不写在赋值行末尾。

# 用哪个编译器
CC      = gcc

# -Wall -Wextra : 打开所有警告(强烈建议,能帮你早点抓 bug)
# -g            : 生成调试信息(让 gdb 能用)
# -std=c11      : 使用 C11 标准
CFLAGS  = -Wall -Wextra -g -std=c11

# 最终生成的可执行文件名
TARGET  = credis

SRCDIR  = src

# 自动收集 src 下所有 .c 文件
SOURCES = $(wildcard $(SRCDIR)/*.c)

# --- 规则 ---

# 默认目标:直接敲 `make` 时执行的。构建可执行文件。
all: $(TARGET)

$(TARGET): $(SOURCES)
	$(CC) $(CFLAGS) $(SOURCES) -o $(TARGET)

# `make run`:编译并运行
run: $(TARGET)
	./$(TARGET)

# `make clean`:删掉编译产物,回到干净状态
clean:
	rm -f $(TARGET)

# 声明这些是"伪目标"(不对应真实文件),避免和同名文件冲突
.PHONY: all run clean
