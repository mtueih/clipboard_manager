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
 * src/clipboard_manager_win32.c - 项目主库实现文件（针对 Windows 平台）
 *============================================================================*/


/*------------------------------------------------------------------------------
 * 头文件包含
 *----------------------------------------------------------------------------*/
#include "clipboard_manager.h"

#include <stdlib.h>
#include <windows.h>

/*------------------------------------------------------------------------------
 * 宏定义
 *----------------------------------------------------------------------------*/

/**
 * C23 标准引入了 nullptr 关键字，因此条件定义一个宏，
 * 在 C23 及以上标准时将宏定义为 nullptr，否则定义为 NULL。
 */
#if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 202311L
#  define CB_MGR_NULLPTR nullptr
#else
#  define CB_MGR_NULLPTR NULL
#endif


/*------------------------------------------------------------------------------
 * 接口函数定义
 *----------------------------------------------------------------------------*/

/* 获取剪切板文本数据（UTF-8）。 */
cb_mgr_status_t get_clipboard(char **const out_text, size_t *const out_length) {
	if (out_text == CB_MGR_NULLPTR) { return CB_MGR_INVALID_ARGUMENT; }

	/* 打开剪切板，不绑定窗口。 */
	if (!OpenClipboard(CB_MGR_NULLPTR)) { return CB_MGR_CLIPBOARD_ERR; }

	/* 获取剪切板数据的句柄。 */
	HANDLE data_handle = GetClipboardData(CF_UNICODETEXT);
	if (data_handle == CB_MGR_NULLPTR) {
		CloseClipboard();
		return CB_MGR_CLIPBOARD_ERR;
	}

	/* 锁定数据句柄内存并获取指针。 */
	const WCHAR *const p_data = GlobalLock(data_handle);
	if (p_data == CB_MGR_NULLPTR) {
		CloseClipboard();
		return CB_MGR_OTHER_ERR;
	}

	/* 数据指针指向 UTF-16LE 字符串，将其转换为 UTF-8。 */
	const int len = WideCharToMultiByte(
		CP_UTF8, 0,
		p_data, -1,
		CB_MGR_NULLPTR, 0,
		CB_MGR_NULLPTR,CB_MGR_NULLPTR
	);

	if (len == 0) {
		GlobalUnlock(data_handle);
		CloseClipboard();
		return CB_MGR_ENCODING_ERR;
	}

	/* 分配堆内存以存储转换后的 UTF-8 字符串。 */
	char *const text = malloc(len);
	if (text == CB_MGR_NULLPTR) {
		GlobalUnlock(data_handle);
		CloseClipboard();
		return CB_MGR_MEMORY_ALLOC_FAILED;
	}

	const int written = WideCharToMultiByte(
		CP_UTF8, 0,
		p_data, -1,
		text, len,
		CB_MGR_NULLPTR, CB_MGR_NULLPTR
	);

	if (written != len) {
		GlobalUnlock(data_handle);
		CloseClipboard();
		free(text);
		return CB_MGR_ENCODING_ERR;
	}

	/* 解锁数据句柄内存。 */
	GlobalUnlock(data_handle);
	/* 关闭剪切板。 */
	CloseClipboard();

	*out_text = text;
	if (out_length != CB_MGR_NULLPTR) {
		*out_length = len - 1;
	}
	return CB_MGR_SUCCESS;
}

/* 写入文本数据（UTF-8）到剪切板。 */
cb_mgr_status_t set_clipboard(const char *const text) {
	if (text == CB_MGR_NULLPTR || text[0] == '\0') {
		return clear_clipboard();
	}

	/* 将输入（假设为 UTF-8）转换为 UTF-16LE。 */
	/* 计算所需的长度（包含 '\0'，以 WCHAR 大小为单位）。 */
	const int len = MultiByteToWideChar(
		CP_UTF8, 0,
		text, -1,
		CB_MGR_NULLPTR, 0
	);

	if (len == 0) { return CB_MGR_ENCODING_ERR; }

	/* 分配全局内存（可移动，针对剪切板数据）。 */
	HGLOBAL data_handle = GlobalAlloc(GMEM_MOVEABLE, len * sizeof(WCHAR));
	if (data_handle == CB_MGR_NULLPTR) { return CB_MGR_MEMORY_ALLOC_FAILED; }

	/* 锁定分配的全局内存。 */
	WCHAR *const p_data = GlobalLock(data_handle);
	if (p_data == CB_MGR_NULLPTR) {
		GlobalFree(data_handle);
		return CB_MGR_OTHER_ERR;
	}

	/* 执行 UTF-8 到 UTF-16LE 转换。 */
	const int written = MultiByteToWideChar(
		CP_UTF8, 0,
		text, -1,
		p_data, len
	);

	if (written != len) {
		GlobalUnlock(data_handle);
		GlobalFree(data_handle);
		return CB_MGR_ENCODING_ERR;
	}

	/* 解锁全局内存。 */
	GlobalUnlock(data_handle);

	/* 打开剪切板，不绑定窗口。 */
	if (!OpenClipboard(CB_MGR_NULLPTR)) {
		GlobalFree(data_handle);
		return CB_MGR_CLIPBOARD_ERR;
	}

	/* 清空剪切板。 */
	if (!EmptyClipboard()) {
		CloseClipboard();
		GlobalFree(data_handle);
		return CB_MGR_CLIPBOARD_ERR;
	}
	/* 设置剪贴板数据。 */
	if (SetClipboardData(CF_UNICODETEXT, data_handle) == CB_MGR_NULLPTR) {
		CloseClipboard();
		GlobalFree(data_handle);
		return CB_MGR_CLIPBOARD_ERR;
	}

	/* 关闭剪切板。 */
	CloseClipboard();

	return CB_MGR_SUCCESS;
}

/* 清空剪切板内容。 */
cb_mgr_status_t clear_clipboard(void) {
	/* 打开剪切板，不绑定窗口。 */
	if (!OpenClipboard(CB_MGR_NULLPTR)) { return CB_MGR_CLIPBOARD_ERR; }

	/* 清空剪切板。 */
	if (!EmptyClipboard()) {
		CloseClipboard();
		return CB_MGR_CLIPBOARD_ERR;
	}

	/* 关闭剪切板。 */
	CloseClipboard();

	return CB_MGR_SUCCESS;
}
