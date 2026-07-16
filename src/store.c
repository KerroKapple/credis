/*
 * store.c —— 存储层实现(第 1 章:定长数组 + 线性查找)
 *
 * 故意用最朴素的方案:一个结构体数组,查找就从头到尾挨个比。
 * 第 3 章你会亲眼看到它在几千个键时有多慢,那时"哈希表"才会
 * 作为解药登场——先感受问题,再学方案。
 */
#include "store.h"

#include <stdio.h>
#include <string.h>

/*
 * struct 把"一个键值对"的所有信息打包在一起。
 * key/value 是定长字符数组:C 字符串没有魔法,就是一段以 '\0'
 * 结尾的字节。数组开多大,字符串(含 '\0')就最多放多大。
 */
typedef struct {
    char key[STORE_KEY_MAX];
    char value[STORE_VALUE_MAX];
    int used; /* 这个槽位是否在用(1 用/0 空)——删除就是把它清零 */
} Entry;

/*
 * static 全局数组 = 整个存储。
 * static 让它只在本文件可见:外部只能通过 store.h 的函数进来,
 * 谁也不能绕过接口直接改数组——这就是封装的"强制力"。
 * C 的全局数组自动零初始化,所以所有 used 起始都是 0。
 */
static Entry entries[STORE_MAX_KEYS];

/* 内部辅助:找到 key 所在槽位,返回下标;找不到返回 -1。 */
static int find_slot(const char *key) {
    for (int i = 0; i < STORE_MAX_KEYS; i++) {
        /* strcmp 返回 0 表示两个字符串相等——C 新手最常踩的反直觉点 */
        if (entries[i].used && strcmp(entries[i].key, key) == 0) {
            return i;
        }
    }
    return -1;
}

int store_set(const char *key, const char *value) {
    /* 边界检查永远放在动手之前。strlen 不数结尾的 '\0',
     * 所以长度必须 < 数组容量,给 '\0' 留一个字节。 */
    if (strlen(key) >= STORE_KEY_MAX || strlen(value) >= STORE_VALUE_MAX) {
        return STORE_ERR_TOOLONG;
    }

    /* 键已存在 → 覆盖;否则找一个空槽。 */
    int slot = find_slot(key);
    if (slot < 0) {
        for (int i = 0; i < STORE_MAX_KEYS; i++) {
            if (!entries[i].used) {
                slot = i;
                break;
            }
        }
    }
    if (slot < 0) return STORE_ERR_FULL;

    /*
     * 用 snprintf 做"带上限的字符串拷贝"。不要用 strcpy(无边界,
     * 缓冲区溢出之源),也慎用 strncpy(填满时不保证补 '\0')。
     * snprintf 保证结果永远以 '\0' 结尾。
     */
    snprintf(entries[slot].key, sizeof entries[slot].key, "%s", key);
    snprintf(entries[slot].value, sizeof entries[slot].value, "%s", value);
    entries[slot].used = 1;
    return STORE_OK;
}

const char *store_get(const char *key) {
    int slot = find_slot(key);
    /* 返回指针而不是拷贝:调用方拿到的是数组里那块内存的地址。 */
    return slot >= 0 ? entries[slot].value : NULL;
}

int store_del(const char *key) {
    int slot = find_slot(key);
    if (slot < 0) return 0;
    entries[slot].used = 0; /* 不必抹掉内容,标记为空即可 */
    return 1;
}

size_t store_count(void) {
    size_t n = 0;
    for (int i = 0; i < STORE_MAX_KEYS; i++) {
        if (entries[i].used) n++;
    }
    return n;
}
