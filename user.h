#ifndef USER_H
#define USER_H



#include<time.h>
typedef enum
{
	male   =1,   //男性
	female =0,   //女性
	unknow =2    //未知
}sex;


typedef enum
{
	cika =1,
	yueka,	
	yearka
}card_type;



//用户信息
typedef struct
{ 
	char name[20];         //姓名
	sex  s;		       //性别
	char  number[12];      //手机号
	char  card_number[11]; //卡号
	unsigned int    id;    //id
	card_type  card;       //卡类型
	int  card_ci;          //次卡剩余次数
	time_t   reg_time;     //注册时间
	time_t   last_time;    //到期时间
	int delet_state;       //删除状态   0为删除，1表示已删除
}user;

void manager(void);

void user_reg();
void user_show();
void user_del();
void user_mod1();
void ret_1(void);





#endif

