#define _CRT_SECURE_NO_WARNINGS 
#include"menu.h"
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<conio.h>
//#include<direct.h>
//#include<io.h>
typedef struct Users
{
	int type;
	char id[50];
	char password[50];
}Users;
int  register_id(Users* new);
int check_r_id(Users* new);
int register_pass(Users* new);
int check_zm_sz(char str[]);
int read_register_id(Users* new);
int check_zm_sz(char str[]) {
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
int read_register_id(Users* new) {
	int i=0;
	char temp;
	printf("\t账号(按ESC返回，只能用大小写字母和数字)：");
	memset(new->id, 0, sizeof(new->id));
	while (1) {
		temp = _getch();
		if (temp == 27)
		{
			printf("\n\t已取消\n");
			return -2;
		}
		if (temp == 13)
		{
			new->id[i] = '\0';
			break;
		}
		else if (temp=='\b')
		{
			if (i>0)
			{
				i--;
				new->id[i]='\0';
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
			new->id[i]=temp;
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
int register_w(int* type) {	
		int pan=1;
		Users new;
		new.type = *type;
		while (pan != 0) {
			pan = register_id(&new);
			if (pan==-2)
			{
				return -1;
			}
			if (pan==-1)
			{
				continue;
			}
			pan = check_r_id(&new);
			if (pan  == 1)
			{
				system("cls");
				printf("\t账号重复！\n");
				continue;
			} 
		}//在注册账号有问题时重新注册
		pan = 1;
		while (pan != 0) {
			pan = register_pass(&new);
			if (pan==-2)
			{
				return -1;
			}
		}
	FILE* fp = fopen("users.txt", "a");
	if (fp==NULL)
	{
		printf("\n\t打开文件失败！");
		printf("\n错误代码：%d\n", errno);
		system("pause");
		return -1;
	}
	pan=fprintf(fp,"%d|%s|%s\n",new.type,new.id,new.password);
	if (pan<0)
	{
		printf("输入失败");
		fclose(fp);
		system("pause");
		return -1;
	}
	fclose(fp);
	printf("\n\t注册成功！");
	system("pause");
	return 0;
}
int  register_id( Users *new) {
	printf("\n\n\n");
	printf("\t请输入你的账号密码\n");
	return read_register_id(new);
}
int check_r_id(Users* new) {
	FILE* fp = fopen("users.txt", "r");
	if (fp==NULL)
	{
		return 0;
	}
	int temp;
	char temp_id[50];
	char temp_pass[50];//临时存储账号
	char line[256];
	while (fgets(line, sizeof(line), fp)) {
		// 去除行末的换行符
		line[strcspn(line, "\n")] = 0;
		sscanf(line, "%d|%[^|]|%[^|]", &temp, temp_id, temp_pass);
		if (strcmp((const char* )temp_id,(const char* )new->id) ==0 )//比较账户
		{
			fclose(fp);
			return 1;
		}
	}//遍历账号库查重
	fclose(fp);
	return 0;
}
int register_pass(Users* new) {
	memset(new->password, 0, sizeof(new->password));
	printf("\n\t密码(4~20位，只能用大小写字母和数字，按ESC取消)：");
	int i=0;
	char temp;
	while (1) {
		temp = _getch();
		if (temp == 27)
		{
			printf("\n\t已取消\n");
			return -2;
		}
		if (temp == 13)
		{
			new->password[i] = '\0';
			break;
		}
		else if (temp=='\b')
		{
			if (i>0)
			{
				i--;
				new->password[i]='\0';
				printf("\b \b");  // 光标左移，打印空格覆盖*，再左移回来
			}
		}//处理删除的情况
		else if ((temp<'A'||temp>'Z')&&(temp<'a'||temp>'z')&&(temp<'0'||temp>'9'))
		{
			printf("\n\t密码只能使用大小写字母和数字，不能使用符号或中文！\n");
			return -1;
		}
		else
		{
			if (i>=20)
			{
				printf("\n\t密码长度不能超过20位！\n");
				return -1;
			}
			new->password[i]=temp;
			printf("*");
			i++;
		}
	}
	if (i>20||i<=3)
	{
		printf("\n\t密码长度请在4~20位之间！\n");
		return -1;
	}
	return 0;
}
