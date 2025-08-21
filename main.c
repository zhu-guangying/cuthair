#include<stdio.h>
#include<stdlib.h>
#include"user.h"


int main()
{
	printf("\n欢迎来到理发店，请选择系统:\n");


	printf("\n1.用户系统\n");
	printf("\n2.管理员系统\n");
	
	
	
	while(1)
	{
	
		int n;
		scanf("%d",&n);

		system("clear");
		if(n==1)
		{
			printf("\n尊敬的用户，您好！\n");
				user_show();
			
		}
		if(n==2)
		{
			int select;
			printf("\n尊敬的管理员，您好！\n");
			printf("\n1.注册新会员\n2.删除会员\n3.修改会员信息\n4.查看会员信息\n");			      
			printf("\n\n5.按任意键返回上一菜单\n\n");			
			scanf("%d",&select);
			
			if(select==1)
			{
				user_reg();
			}
			else if(select ==2)
			{	
				user_del();
			}
			else if(select ==3) 
			{
				user_mod1();
			}	
			else if(select ==4)
			{
				user_show();
			}
			else
			{
				ret_1();
			
				manager();

			}
			
		}
		if(n!=2 && n!=1)
		{
			printf("其它功能开发中......\n");
		}
		break;
	}
	

	return 0;
}
