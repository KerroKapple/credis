/*
 * store.h —— 存储层对外接口(第 1 章:定长数组版)
 *
 * 这是你在本项目里遇到的第一个"头文件"。它的职责只有一个:
 * 告诉别的模块"存储层能做什么",而不暴露"怎么做"。
 * 别的模块 #include 这个文件,就能调用存储层,完全不需要
 * 知道内部是数组还是哈希表——第 3 章我们换成哈希表时,
 * 这个文件几乎不用改,调用方一行代码都不用动。这就是 C 的封装。
 */
#ifndef CREDIS_STORE_H
#define CREDIS_STORE_H

#include <stddef.h>

/* 第 1 章故意用"写死的上限"。第 2 章引入 malloc 后逐一拆掉。 */
#define STORE_MAX_KEYS  128 /* 最多存多少个键值对 */
#define STORE_KEY_MAX   64  /* 键的最大长度(含结尾 '\0') */
#define STORE_VALUE_MAX 256 /* 值的最大长度(含结尾 '\0') */

/* store_set 的返回值:C 没有异常,错误全靠返回值表达。 */
#define STORE_OK        0
#define STORE_ERR_FULL  (-1) /* 128 个槽位用完了 */
#define STORE_ERR_TOOLONG (-2) /* 键或值超长 */

/* 存入(键已存在则覆盖)。返回 STORE_OK / STORE_ERR_*。 */
int store_set(const char *key, const char *value);

/* 取出。找到返回值的指针,找不到返回 NULL。
 * 注意:返回的是存储层内部内存的指针,调用方只读、不要保存太久。 */
const char *store_get(const char *key);

/* 删除。删掉了返回 1,本来就不存在返回 0。 */
int store_del(const char *key);

/* 当前存了多少个键值对。 */
size_t store_count(void);

#endif
