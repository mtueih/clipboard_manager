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
 * tests/test_clipboard_manager.c - 项目主库单元测试
 *============================================================================*/


/*------------------------------------------------------------------------------
 * 头文件包含
 *----------------------------------------------------------------------------*/
#include "clipboard_manager.h"

#include <dynamic_string.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>


/*------------------------------------------------------------------------------
 * 宏定义
 *----------------------------------------------------------------------------*/

/* 用于存储当前时间字符串的缓冲区大小。 */
#define STR_BUFFER_SIZE 20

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
 * 静态函数声明
 *----------------------------------------------------------------------------*/

/**
 * @brief
 * 打印 cb_mgr_status_t 错误信息到标准错误流。
 *
 * @remark
 * 适用于 status 不为 CB_MGR_SUCCESS 的场景，
 * 根据不同的错误状态码打印不同的错误信息。
 *
 * @param status
 * cb_mgr_status_t 状态。
 */
static void print_cb_mgr_err(cb_mgr_status_t status);


/*------------------------------------------------------------------------------
 * 主函数定义
 *----------------------------------------------------------------------------*/
int main(void) {
	/* 存储当前时间字符串的缓冲区。 */
	char buffer[STR_BUFFER_SIZE];

	/* 获取当前时间字符串。 */
	const time_t now = time(CB_MGR_NULLPTR);
	if (now == (time_t)-1) {
		fprintf(stderr, "time() 获取当前时间失败！\n");

		return EXIT_FAILURE;
	}

	const struct tm *const tm_info = localtime(&now);
	if (tm_info == CB_MGR_NULLPTR) {
		fprintf(stderr, "localtime() 转换本地时间失败！\n");

		return EXIT_FAILURE;
	}

	strftime(buffer, STR_BUFFER_SIZE, "%Y-%m-%d %H:%M:%S", tm_info);

	/* 创建动态字符串。 */
	dstr_adt *const test_str = dstr_create(buffer);
	if (test_str == CB_MGR_NULLPTR) {
		fprintf(stderr, "dstr_create() 创建动态字符串失败！\n");

		return EXIT_FAILURE;
	}

	/* 向 test_str 中追加一些 Unicode 字符，以测试。 */
	if (dstr_cat_cstr(
		test_str,
		"：Hello World,你好世界,こんにちは世界,안녕하세요 세계,Hallo Welt,Bonjour le monde,Hola Mundo,"
		"Ciao Mondo,Olá Mundo,Привет мир,مرحبًا بالعالم,नमस्ते दुनिया,สวัสดีชาวโลก,Xin chào thế giới,Halo Dunia,"
		"Selam Dünya,Witaj świecie,Ahoj světe,Γεια σου κόσμε,Hej världen,Hei maailma,Hej verden,"
		"Hallo wereld,Salut lume,Zdravo svete,Dünyaya salam,வணக்கம் உலகే,హలో వరల్డ్,ನಮಸ್ಕಾರ ಪ್ರಪಂಚ,"
		"স্বাগতম বিশ্ব,Chào thế giới,Kia ora te ao,Sawubona mhlaba,Yasou kosme"
	) != DSTR_SUCCESS) {
		fprintf(stderr, "dstr_cat_cstr() 动态字符串追加内容失败！\n");

		dstr_destroy(test_str);

		return EXIT_FAILURE;
	}

	/* 测试写入剪切板数据。 */
	cb_mgr_status_t status = set_clipboard(dstr_cstr(test_str));
	if (status != CB_MGR_SUCCESS) {
		fprintf(stderr, "set_clipboard() 写入剪切板数据失败：");
		print_cb_mgr_err(status);

		dstr_destroy(test_str);

		return EXIT_FAILURE;
	}

	/* 读取剪切板数据。 */
	char *text;
	status = get_clipboard(&text, CB_MGR_NULLPTR);
	if (status != CB_MGR_SUCCESS) {
		fprintf(stderr, "get_clipboard() 读取剪切板数据失败：");
		print_cb_mgr_err(status);

		dstr_destroy(test_str);

		return EXIT_FAILURE;
	}

	/* 对比读取到的字符串与写入的是否一致。 */
	if (dstr_compare_cstr(test_str, text) != 0) {
		fprintf(stderr, "剪切板写入内容与后续读取内容不一致！\n");

		dstr_destroy(test_str);
		free(text);

		return EXIT_FAILURE;
	}

	printf("剪切板内容：「\n%s\n」\n", text);

	dstr_destroy(test_str);
	free(text);

	/* 清空剪切板。 */
	status = clear_clipboard();
	if (status != CB_MGR_SUCCESS) {
		fprintf(stderr, "clear_clipboard() 清空剪切板数据失败：");
		print_cb_mgr_err(status);

		return EXIT_FAILURE;
	}

	/* 此时读取剪切板，应该返回状态 CB_MGR_CLIPBOARD_ERR。 */
	status = get_clipboard(&text, CB_MGR_NULLPTR);
	if (status != CB_MGR_CLIPBOARD_ERR) {
		fprintf(stderr, "清空剪切板数据可能失败，清空后再次读取时不是期望的状态。");

		/* 此时剪切板有可能读取到数据，导致 text 指向新分配的堆内存，此时就要释放。 */
		if (status == CB_MGR_SUCCESS) {
			free(text);
		}

		return EXIT_FAILURE;
	}

	return EXIT_SUCCESS;
}


/*------------------------------------------------------------------------------
 * 静态函数定义
 *----------------------------------------------------------------------------*/

/* 打印 cb_mgr_status_t 错误信息到标准错误流。 */
static void print_cb_mgr_err(const cb_mgr_status_t status) {
	switch (status) {
		case CB_MGR_MEMORY_ALLOC_FAILED:
			fprintf(stderr, "内存分配失败！\n");
			break;
		case CB_MGR_INVALID_ARGUMENT:
			fprintf(stderr, "无效参数！\n");
			break;
		case CB_MGR_ENCODING_ERR:
			fprintf(stderr, "编码错误！\n");
			break;
		case CB_MGR_CLIPBOARD_ERR:
			fprintf(stderr, "剪切板错误！\n");
			break;
		case CB_MGR_OTHER_ERR:
			fprintf(stderr, "其他错误！\n");
			break;
		default:
			fprintf(stderr, "状态码：%d！\n", status);
			break;
	}
}
