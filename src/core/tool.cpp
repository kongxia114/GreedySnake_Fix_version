#define _CRT_SECURE_NO_WARNINGS  1

#include "tools.h"
#include <windows.h>
#include <stdio.h>
#include <string.h>

void SetWindowSize(int cols, int lines)//设置窗口大小
{
	SetConsoleTitleW(L"贪吃蛇 by yexiaowei");//设置窗口标题
	SetConsoleOutputCP(936);//控制台使用简体中文代码页，保证中文正常显示

	/* 不再调用 system("mode con ...")：
	   Windows 11 默认终端是 Windows Terminal，mode 命令可能不可用，
	   改用控制台 API 直接设置窗口和缓冲区大小，失败时不影响游戏运行。 */
	HANDLE handle = GetStdHandle(STD_OUTPUT_HANDLE);
	COORD size = { static_cast<SHORT>(cols * 2), static_cast<SHORT>(lines) };//一个图形■占两个字符，故宽度乘以2
	SMALL_RECT rect = { 0, 0, static_cast<SHORT>(size.X - 1), static_cast<SHORT>(size.Y - 1) };
	SMALL_RECT shrink = { 0, 0, 1, 1 };

	SetConsoleWindowInfo(handle, TRUE, &shrink);//先缩小窗口，避免设置缓冲区时失败
	SetConsoleScreenBufferSize(handle, size);
	SetConsoleWindowInfo(handle, TRUE, &rect);

	/* Windows Terminal 使用伪控制台，上面的 API 可能全部返回成功但实际不生效。
	   此时再发送 xterm 的窗口尺寸序列 CSI 8;行;列 t，让终端自己调整窗口大小。 */
	CONSOLE_SCREEN_BUFFER_INFO info;
	if (GetConsoleScreenBufferInfo(handle, &info) &&
		(info.dwSize.X != size.X || info.dwSize.Y != size.Y))
	{
		DWORD mode = 0;
		if (GetConsoleMode(handle, &mode))
			SetConsoleMode(handle, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);

		char sequence[32];
		sprintf(sequence, "\x1b[8;%d;%dt", lines, cols * 2);
		DWORD written = 0;
		WriteConsoleA(handle, sequence, static_cast<DWORD>(strlen(sequence)), &written, nullptr);
		Sleep(100);//等待终端完成窗口调整
	}
}

void SetCursorPosition(const int x, const int y)//设置光标位置
{
	COORD position;
	position.X = x * 2;
	position.Y = y;
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), position);
}

void SetColor(int colorID)//设置文本颜色
{
	SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), colorID);
}

void SetBackColor()//设置文本背景色
{
	SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE),
		FOREGROUND_BLUE |
		BACKGROUND_BLUE |
		BACKGROUND_GREEN |
		BACKGROUND_RED);
}
 