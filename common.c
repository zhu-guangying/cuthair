#include"common.h"
#include<stdio.h>
#include<stdlib.h>

void press_key()
{
	printf("\n请按任意键返回...\n");
	//关闭终端行缓冲回显功能
	system("stty -icanon -echo");
	getchar();

	//恢复终端行缓冲和回显功能
	system("stty icanon echo");



}
