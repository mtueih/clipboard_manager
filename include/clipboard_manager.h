/*
 * Copyright (C) 2026 mtueih
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */


/*==============================================================================
 * include/clipboard_manager.h - 项目主库头文件
 *============================================================================*/
#ifndef CLIPBOARD_MANAGER_H
#define CLIPBOARD_MANAGER_H


/*------------------------------------------------------------------------------
 * 头文件包含
 *----------------------------------------------------------------------------*/
#include <stddef.h>


/*------------------------------------------------------------------------------
 * 全局状态码
 *----------------------------------------------------------------------------*/

/* 全局状态码枚举类型。 */
typedef enum {
	CB_MGR_SUCCESS = 0,         /* 成功。 */
	CB_MGR_MEMORY_ALLOC_FAILED, /* 内存分配失败。 */
	CB_MGR_INVALID_ARGUMENT,    /* 无效参数。 */
	CB_MGR_ENCODING_ERR,        /* 编码错误。 */
	CB_MGR_CLIPBOARD_ERR,       /* 剪切板错误。 */
	CB_MGR_OTHER_ERR            /* 其他错误。 */
} cb_mgr_status_t;


/*------------------------------------------------------------------------------
 * 接口函数原型（声明）
 *----------------------------------------------------------------------------*/

/**
 * @brief
 * 获取剪切板文本数据（UTF-8）。
 *
 * @attention
 * 函数执行成功时，*out_text 指向堆内存，请注意自行释放。
 *
 * @param out_text
 * 指向一个 char* 变量的指针。
 * 不能为空指针，空指针视为不合法参数。
 * 仅当获取成功时被写入。
 * 被写入后，*out_text 将会指向「存储在堆内存中的，所获取到的 UTF-8 字符串」，
 * 以 '\0' 结尾，所指向堆内存的大小为长度+1。
 * @param out_length
 * 指向一个 size_t 变量的指针。
 * 可为空指针（当不需要知道其长度时），为空指针时不进行写入。
 * 仅当不为空指针且获取成功时被写入。
 * 被写入后，*out_length 为所获取字符串的长度，以字节为单位，不包含 '\0'。
 *
 * @return
 * 全局状态码。
 */
cb_mgr_status_t get_clipboard(char **out_text, size_t *out_length);

/**
 * @brief
 * 写入文本数据（UTF-8）到剪切板。
 *
 * @param text
 * 指向被写入文本数据的指针。
 * 为空指针或指向空字符串时，将清空剪切板。
 *
 * @return
 * 全局状态码。
 */
cb_mgr_status_t set_clipboard(const char *text);

/**
 * @brief
 * 清空剪切板内容。
 *
 * @return
 * 全局状态码。
 */
cb_mgr_status_t clear_clipboard(void);


#endif /* CLIPBOARD_MANAGER_H */
