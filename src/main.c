/*
 * credis —— 一个从零用 C 手写的迷你键值存储(mini Redis)
 *
 * 第 0 章:骨架
 * 目标:先让项目"能编译、能运行、能打印版本号"。
 *       这一步不实现任何功能,只是把地基打好——就像盖楼前先测好水平线。
 *
 * 编译:  make
 * 运行:  ./credis
 */

#include <stdio.h>

#define CREDIS_VERSION "0.0.1"

int main(void) {
    printf("credis %s —— 一个从零手写的迷你键值存储\n", CREDIS_VERSION);
    printf("骨架已就绪。功能将在后续章节逐步长出来。\n");
    return 0;
}
