#include<stdio.h>
#include"user.h"
#include<time.h>
#include<stdlib.h>
#include<string.h>
#include"common.h"


#define USER_FILE  "./user.data"
#define FIRST_ID  100001

void printf_user_reg(const user* au);
void press_key();
void manager(void);
void user_del();



static int  get_new_id()
{
	user au;
	unsigned int card1;
	FILE* p=fopen(USER_FILE,"rb");

	if(p==NULL)
	{
		return FIRST_ID;
	
	}
	fseek(p,-sizeof(au),SEEK_END);

	if(fread(&au,sizeof(au),1,p)==1)
	{
		card1 = au.id +1;
	}
	else
	{
		card1 =FIRST_ID;
	}
	
	fclose(p);

	return card1;
}




void user_reg()
{
	user au;
	printf("请输入下列信息:\n\n");

	printf("姓名:");
	scanf("%s",au.name);
	printf("性别(0女,1男):");
	scanf("%d",(int*)&au.s);
	printf("手机号:");
	scanf("%s",au.number);
	printf("卡号:");
	scanf("%s",au.card_number);
	printf("卡类型(1-次卡，2-月卡，3-年卡):");
	scanf("%d",(int*)&au.card);

	if(au.card==cika)
	{
		printf("次卡剩余次数：");
		scanf("%d",&au.card_ci);
	}

	au.reg_time=time(NULL);
	if(au.card==yueka)
	{
		au.last_time=au.reg_time+30*24*60*60;
	}
	else
		au.last_time=au.reg_time+365*24*60*60;
	au.id=get_new_id();
	au.delet_state=0;
	
	FILE* p=fopen(USER_FILE,"ab");

	if(p==NULL)
	{
		printf("会员注册失败");
		return;
	}

	fwrite(&au,sizeof(au),1,p);

	fclose(p);
	printf("\n会员注册成功！\n");

}

void user_show()
{
	user au;
	
	system("clear");
	char card_number[50];
	printf("会员请刷卡:\n");
	scanf("%s",card_number);

	FILE* fp=fopen(USER_FILE,"rb");
	if(fp==NULL)    //文件未打开
	{
		printf("\n请联系工作人员！\n");
		return;
	}
	
	while(fread(&au,sizeof(au),1,fp)==1)  //以结构体为单位一个一个去比
	{	
		if(strcmp(au.card_number,card_number)==0)   //如果相等结束
			break;
	}
	
	if(feof(fp))
	{
		printf("该卡未注册！\n");
		return;
	}
	else
	{
		if(au.delet_state==1)
		{
			printf("该会员已注销！\n");
			return;
		}
		else
		{	
			printf("尊敬的会员，您的信息如下！\n");
			printf_user_reg(&au);  //打印已注册的信息

		}		

	}	

	fclose(fp);
	press_key();

}


void user_del()
{
	user au;
	char input[50];
	printf("请输入要删除的会员手机号/id/卡号：");
	scanf("%s",input);
	getchar();

	FILE* fp=fopen(USER_FILE,"r+");

	while(fread(&au,sizeof(au),1,fp)==1)
	{
	if(strcmp(au.number,input)==0  || atol(input)==au.id  ||strcmp(au.card_number,input)==0)
		break;
	}
	
	if(feof(fp))
	{
		printf("该会员未注册！\n");
			return;
	}
	else
	{
		char getinput;
		printf("该会员信息如下：\n");
		printf_user_reg(&au);
		printf("请确认是否删除，输入'y'或者'n'！");
		scanf("%c",&getinput);
		
		getchar();

		if(getinput=='y')
		{
			au.delet_state =1;
			fseek(fp,-sizeof(au),SEEK_CUR);

			fwrite(&au,sizeof(au),1,fp);
			printf("\n会员已注销！\n");
				
		}
		else if(getinput=='n')
		{	
//			manager();
			return;
//			printf("结束");

		}
		else if(getinput!='y'&& getinput!='n')
		{
			printf("\n请输入y或者n!\n");
				user_del();
		
		}		
	}
	fclose(fp);


}

void user_mod1()
{
	system("clear");
	user au;
	char first_input[50];
	int  num;
	char input[50];
	

	printf("请输入卡号或者姓名，手机号其中一种来查找您的会员卡信息！\n");
	scanf("%s",first_input);


	FILE* fp=fopen(USER_FILE,"r+");
	


	
	while(fread(&au,sizeof(au),1,fp))
	{
		
		
		
		if(strcmp(au.name,first_input)==0)
		{
			fseek(fp,-sizeof(au),SEEK_CUR);
			
			break;
		}
		else if(strcmp(au.number,first_input)==0)
		{
			fseek(fp,-sizeof(au),SEEK_CUR);
			break;
		}
		else if(strcmp(au.card_number,first_input)==0)
		{
			fseek(fp,-sizeof(au),SEEK_CUR);
			break;
		}
		
		
	}
		if(au.delet_state==1)
		{
			printf("\n该会员已注销!\n");
			return;		
		}	
		else if(au.delet_state==0)
{
			printf_user_reg(&au);
	printf("\n\n请输入你想要修改的会员信息：\n1.姓名\n2.性别\n3.手机号\n4.卡类型\n5.到期时间\n6.次卡剩余次数\n");
	scanf("%d",&num);
	if(num==1)
	{
		printf("请输入更改之后的姓名:");
		scanf("%s",input);
		strcpy(au.name, input);
		fseek(fp,-sizeof(au),SEEK_CUR);
		fwrite(&au,sizeof(au),1,fp);
		printf("\n恭喜你修改成功！\n");
	}
	else if(num==2)
	{
		printf("请输入更改之后的姓别:");
		int input;
		scanf("%d",&input);
		au.s=input;
		fseek(fp,-sizeof(au),SEEK_CUR);
		fwrite(&au,sizeof(au),1,fp);
		printf("\n恭喜你修改成功！\n");
	}
	else if(num==3)
	{
		printf("请输入更改之后的手机号:");
		scanf("%s",input);
		strcpy(au.number, input);
		fseek(fp,-sizeof(au),SEEK_CUR);
		fwrite(&au,sizeof(au),1,fp);
		printf("\n恭喜你修改成功！\n");
	}
	else if(num==4)
	{
		printf("请输入更改之后的卡类型:");
		int input;
		scanf("%d",&input);
		au.card= input;
		fseek(fp,-sizeof(au),SEEK_CUR);
		fwrite(&au,sizeof(au),1,fp);
		printf("\n恭喜你修改成功！\n");
	}
/*	else if(num==5)
	{
		printf("请输入更改之后的到期时间:");
		scanf("%s",input);
		strcpy(au.last_time, input);
		fseek(fp,-sizeof(au),SEEK_CUR);
		fwrite(&au,sizeof(au),1,fp);
		printf("\n恭喜你修改成功！\n");
	}
*/
	else if(num==6)
	{
		int times;
		printf("请输入更改之后的次卡剩余次数:");
		scanf("%d",&times);
		au.card_ci=times;
		fseek(fp,-sizeof(au),SEEK_CUR);
		fwrite(&au,sizeof(au),1,fp);
		printf("\n恭喜你修改成功！\n");
	}
}



	fclose(fp);
}


void printf_user_reg(const user* au)   //会员信息打印
{
	printf("姓名：%s\n",au->name);
	printf("性别：%s\n",au->s==female?"女":"男");
	printf("手机号：%s\n",au->number);
	printf("卡号：%s\n",au->card_number);
	printf("ID：%d\n",au->id);
	
	printf("会员卡类型：");
	if(au->card==cika)
	{
		printf("次卡剩余次数:%d\n",au->card_ci);
	}
	else if(au->card==yueka)
	{
		printf("月卡\n");
	}
	else if(au->card==yearka)
	{
		printf("年卡\n");
	}

	struct tm* dt;

	dt = localtime(&au->last_time);

	printf("到期时间：%d年%d月%d日 %02d:%02d\n", dt->tm_year + 1900, dt->tm_mon + 1, dt->tm_mday, dt->tm_hour, dt->tm_min);

	dt = localtime(&au->reg_time);

	printf("注册时间：%d年%d月%d日 %02d:%02d\n", dt->tm_year + 1900, dt->tm_mon + 1, dt->tm_mday, dt->tm_hour, dt->tm_min);
	
}


