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
 * 指向一个 char* 变量的指针，仅当获取成功时被写入。
 * 被写入后，*out_text 将会指向“存储获取到的文本数据的堆内存”。
 *
 * @return
 * 全局状态码。
 */
cb_mgr_status_t get_clipboard(char **out_text);

/**
 * @brief
 * 写入文本数据（UTF-8）到剪切板。
 *
 * @param text
 * 指向被写入文本数据的指针。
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
