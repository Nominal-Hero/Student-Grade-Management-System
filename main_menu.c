#define _CRT_SECURE_NO_WARNINGS 
#include"menu.h"
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<conio.h>
//#include<stdbool.h>
typedef struct Users
{
	int type;
	char id[50];
	char password[50];
}Users;
int register_w(int* type);
int check_log(Users* log,int* type);
int register_pass(Users* new);
int check_zm_sz_log(char str[]);
int read_log_id(Users* log);
int check_zm_sz_log(char str[]) {
	if (strlen(str)==0)
	{
		return 0;
	}
	for (int i=0;str[i]!='\0';i++)
	{
		if ((str[i]<'A'||str[i]>'Z')&&(str[i]<'a'||str[i]>'z')&&(str[i]<'0'||str[i]>'9'))
		{
			return 0;
		}
	}
	return 1;
}
int read_log_id(Users* log) {
	int i=0;
	char temp;
	printf("\t账号(按ESC返回，只能用大小写字母和数字)：");
	memset(log->id, 0, sizeof(log->id));
	while (1) {
		temp = _getch();
		if (temp == 27)
		{
			printf("\n\t已取消\n");
			return -2;
		}
		if (temp == 13)
		{
			log->id[i] = '\0';
			break;
		}
		else if (temp=='\b')
		{
			if (i>0)
			{
				i--;
				log->id[i]='\0';
				printf("\b \b");
			}
		}
		else if ((temp<'A'||temp>'Z')&&(temp<'a'||temp>'z')&&(temp<'0'||temp>'9'))
		{
			printf("\n\t账号只能使用大小写字母和数字，不能使用符号或中文！\n");
			return -1;
		}
		else
		{
			if (i>=20)
			{
				printf("\n\t账号太长！\n");
				return -1;
			}
			log->id[i]=temp;
			printf("%c",temp);
			i++;
		}
	}
	if (i==0)
	{
		printf("\n\t账号不能为空！\n");
		return -1;
	}
	return 0;
}
void menu(int* option) {
	system("cls");
	printf("\n\n\n");
	printf("\t===主菜单===\n");
	printf("\t 1、登录\t\n");
	printf("\t 2、注册\t\n");
	printf("\t 0、退出\t\n");
	printf("\t请输入你选择选项的数字：\n");
	*option = _getch()-'0';
}
void log_menu(int *type) {
	system("cls");
	Users log;
	int result=-1,pass_result;
	do
	{
		system("cls");
		printf("\n\n\n");
		log.type = 0;
		memset(log.password, 0, sizeof(log.password));
		//初始化id和密码
		result=read_log_id(&log);
		if (result==-2)
		{
			break;
		}
		if (result==-1)
		{
			system("pause");
			continue;
		}
		pass_result=register_pass(&log);
		if (pass_result==-2)
		{
			break;
		}
		if (pass_result==-1)
		{
			system("pause");
			continue;
		}
		result=check_log(&log,type);
		if (result==-1)
		{
			printf("\n\t按任意键继续或按ESC返回主菜单\n");
			if (_getch()==27)
			{
				break;
			}
		}
	} while (result!=0);
}
void register_menu() {
	system("cls");
	int type;
	printf("\n\n\n");
	printf("\t===请选择你的类别===\n");
	printf("\t\t1,教师\n");
	printf("\t\t2.学生\n");
	printf("\t\t0.返回\n");
	type = _getch() - '0';
	if (type==0)
	{
		return;
	}
	if (type!=1&& type!=2)
	{
		printf("\n\t输入有误！");
		system("pause");
		return;
	}
	system("cls");
	register_w(&type);
}
int check_log(Users* log,int *type) {
	Users temp;
	FILE* fp = fopen("users.txt", "r");
	if (fp==NULL)
	{
		printf("\n\t打开文件失败！");
		printf("\n错误代码：%d\n", errno);
		return -1;
	}
	char line[256];
	while (fgets(line, sizeof(line), fp)) {
		// 去除行末的换行符
		line[strcspn(line, "\n")] = 0;
		sscanf(line, "%d|%[^|]|%[^|]",&temp.type,temp.id,temp.password);
		if (strcmp((const char*)temp.id,(const char*)log->id)==0)
		{
			if (strcmp((const char*)temp.password, (const char*)log->password) == 0) {
				printf("\n\t登录成功！");
				*type = temp.type;
				fclose(fp);
				return 0;
			}
			else
			{
				printf("\n\t密码错误！");
				fclose(fp);
				return -1;
			}
		}
	}
	printf("\n\t未找到该账号\n");
	fclose(fp);
	return -1;
}