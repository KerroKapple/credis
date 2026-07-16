/*
 * command.h —— 命令层对外接口(第 1 章)
 *
 * 职责:把一行文本("SET foo bar")解析成动作,调用存储层,
 * 把结果写成一行回复。它不关心文本从哪来(现在是键盘,
 * 第 4 章换成网络连接,这个模块一行都不用改)。
 */
#ifndef CREDIS_COMMAND_H
#define CREDIS_COMMAND_H

#include <stddef.h>

/* command_execute 的返回值。 */
#define CMD_OK   0 /* 正常执行(回复已写入 out) */
#define CMD_QUIT 1 /* 用户要求退出 */

/*
 * 执行一行命令。
 * line:输入的一行(会被就地修改——见实现里 strtok 的说明)。
 * out/out_size:回复写到这里(总是以 '\0' 结尾)。
 */
int command_execute(char *line, char *out, size_t out_size);

#endif
