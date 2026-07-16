/*
 * credis —— 一个从零用 C 手写的迷你键值存储(mini Redis)
 *
 * 第 1 章:内存里的 GET/SET(定长数组版)
 * main 现在是一个 REPL(读一行→执行→打印结果→循环)。
 * 它只负责"跟人打交道",解析和存储都交给 command/store 模块——
 * 第 4 章把键盘换成网络连接时,这两个模块原封不动。
 *
 * 编译:  make
 * 运行:  make run,然后输入:
 *        SET name kerro
 *        GET name
 *        DEL name
 *        QUIT (或 Ctrl-D)
 */

#include <stdio.h>
#include <string.h>

#include "command.h"

#define CREDIS_VERSION "0.1.0"

int main(void) {
    printf("credis %s —— 输入 SET/GET/DEL/COUNT,QUIT 退出\n",
           CREDIS_VERSION);

    char line[512];
    char reply[512];

    for (;;) {
        printf("credis> ");
        /* printf 的输出先进缓冲区;提示符后面没有换行,得手动冲出去 */
        fflush(stdout);

        /*
         * fgets 读一行,最多 sizeof line - 1 个字符(自动补 '\0')。
         * 永远不要用 gets——它不检查边界,是缓冲区溢出的教科书案例,
         * C11 已把它从标准库里除名。
         * 返回 NULL 表示读不到了(Ctrl-D / 输入结束),优雅退出。
         */
        if (fgets(line, sizeof line, stdin) == NULL) {
            printf("\nbye\n");
            return 0;
        }

        /* fgets 会把行尾的换行符一起读进来,去掉它。
         * strcspn 返回"第一个落在给定字符集合里的下标"。 */
        line[strcspn(line, "\r\n")] = '\0';

        if (command_execute(line, reply, sizeof reply) == CMD_QUIT) {
            printf("%s\n", reply);
            return 0;
        }
        if (reply[0] != '\0') {
            printf("%s\n", reply);
        }
    }
}
