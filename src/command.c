/*
 * command.c —— 命令层实现(第 1 章)
 *
 * 支持:
 *   SET <key> <value>   存(值可以带空格,取第二个空格之后的全部)
 *   GET <key>           取
 *   DEL <key>           删
 *   COUNT               当前键值对数量
 *   QUIT                退出
 */
#include "command.h"

#include <stdio.h>
#include <string.h>
#include <strings.h> /* strcasecmp:不分大小写比较(POSIX) */

#include "store.h"

int command_execute(char *line, char *out, size_t out_size) {
    /*
     * strtok 按分隔符把字符串切成一段段。它的工作方式很"C":
     * 直接在原字符串里把分隔符改写成 '\0',返回每段的起始指针——
     * 所以入参不能是 const,而且这行输入在解析后就"面目全非"了。
     * 第一次调用传字符串,后续传 NULL 表示"接着上次的位置切"。
     */
    char *cmd = strtok(line, " ");
    if (cmd == NULL) { /* 空行:回复置空,REPL 看到空串就不打印 */
        if (out_size > 0) out[0] = '\0';
        return CMD_OK;
    }

    if (strcasecmp(cmd, "QUIT") == 0) {
        snprintf(out, out_size, "bye");
        return CMD_QUIT;
    }

    if (strcasecmp(cmd, "COUNT") == 0) {
        /* %zu 是 size_t 的格式符——用 %d 打印 size_t 是未定义行为 */
        snprintf(out, out_size, "%zu", store_count());
        return CMD_OK;
    }

    if (strcasecmp(cmd, "GET") == 0) {
        char *key = strtok(NULL, " ");
        if (key == NULL) {
            snprintf(out, out_size, "(error) GET needs a key");
            return CMD_OK;
        }
        const char *value = store_get(key);
        /* Redis 风格:不存在返回 (nil) */
        snprintf(out, out_size, "%s", value != NULL ? value : "(nil)");
        return CMD_OK;
    }

    if (strcasecmp(cmd, "DEL") == 0) {
        char *key = strtok(NULL, " ");
        if (key == NULL) {
            snprintf(out, out_size, "(error) DEL needs a key");
            return CMD_OK;
        }
        snprintf(out, out_size, "%d", store_del(key));
        return CMD_OK;
    }

    if (strcasecmp(cmd, "SET") == 0) {
        char *key = strtok(NULL, " ");
        /* 传 "" 作分隔符 → 拿到剩余整段:值允许带空格 */
        char *value = strtok(NULL, "");
        if (key == NULL || value == NULL) {
            snprintf(out, out_size, "(error) SET needs a key and a value");
            return CMD_OK;
        }
        switch (store_set(key, value)) {
            case STORE_OK:
                snprintf(out, out_size, "OK");
                break;
            case STORE_ERR_FULL:
                snprintf(out, out_size, "(error) store is full (%d keys max)",
                         STORE_MAX_KEYS);
                break;
            case STORE_ERR_TOOLONG:
                snprintf(out, out_size,
                         "(error) key or value too long (max %d/%d)",
                         STORE_KEY_MAX - 1, STORE_VALUE_MAX - 1);
                break;
        }
        return CMD_OK;
    }

    snprintf(out, out_size, "(error) unknown command '%s'", cmd);
    return CMD_OK;
}
