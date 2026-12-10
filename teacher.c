#define _CRT_SECURE_NO_WARNINGS 
#include"teacher.h"
#include<stdio.h>
#include<stdlib.h>
#include<conio.h>
#include<string.h>
typedef struct student{
	char class[20];
	char name[20];
	char stdID[20];
	float chinese;
	float math;
	float English;
	float all;
	char rating;
}student;
void sort();
void sreach_menu(int type);
void enter(student* temp);
int rate(student* temp);
void clear_input();
int scan_score(char name[],float* score);
void clear_input() {
	int c;
	while ((c=getchar())!='\n'&&c!=EOF);
}
int scan_score(char name[],float* score) {
	char str[30],other;
	printf("\t%s(输入-1取消):", name);
	if (fgets(str, sizeof(str), stdin)==NULL)
	{
		return -1;
	}
	str[strcspn(str,"\n")]='\0';
	if (strlen(str)==0)
	{
		printf("\n\t成绩不能为空，本次录入取消！\n");
		return -1;
	}
	if (strcmp(str,"-1")==0)
	{
		return -2;
	}
	if (sscanf(str,"%f%c",score,&other)!=1)
	{
		printf("\n\t成绩输入错误！\n");
		return -1;
	}
	if (*score<0||*score>100)
	{
		printf("\n\t成绩范围应为0到100！\n");
		return -1;
	}
	return 0;
}
void teacher_menu() {
	int exit = 0;
	do
	{
		system("cls");
		int option;
		printf("\n\n\n");
		printf("\t===请选择你要进行的操作===");
		printf("\n\t1,输入学生成绩");
		printf("\n\t2,查询学生成绩");
		printf("\n\t3,退出登录");
		option = _getch() - '0';
		student one;
		switch (option)
		{
		case 1:
			enter(&one);
			break;
		case 2:
			sreach_menu(1);
			break;
		case 3:
			exit = 1;
			break;
		default:
			printf("\n\t输入有误，请重新选择！");
			system("pause");
			break;
		}
	} while (exit==0);
}
void enter(student* temp) {
	int r,ok;
	char ch[20];
	while (1) {
		system("cls");//清屏
		printf("\n\n\n");
		printf("\t按回车输入学生信息，输入0返回:");
		if (fgets(ch,sizeof(ch),stdin)==NULL)
		{
			break;
		}
		ch[strcspn(ch,"\n")]='\0';
		if (strcmp(ch,"0")==0)
		{
			break;
		}
		//输入学生信息
		printf("\n\t班级(如电科1班，输入0取消):");
		memset(temp->class, 0, sizeof(temp->class));
		if (fgets(temp->class, sizeof(temp->class), stdin)==NULL) break;
		temp->class[strcspn(temp->class, "\n")] = '\0';
		if (strcmp(temp->class,"0")==0) break;
		if (strlen(temp->class)==0)
		{
			printf("\n\t班级不能为空，本次录入取消！\n");
			system("pause");
			continue;
		}
		printf("\t姓名(输入0取消):");
		memset(temp->name, 0, sizeof(temp->name));
		if (fgets(temp->name, sizeof(temp->name), stdin)==NULL) break;
		temp->name[strcspn(temp->name, "\n")] = '\0';
		if (strcmp(temp->name,"0")==0) break;
		if (strlen(temp->name)==0)
		{
			printf("\n\t姓名不能为空，本次录入取消！\n");
			system("pause");
			continue;
		}
		printf("\t学号(输入0取消):");
		memset(temp->stdID, 0, sizeof(temp->stdID));
		if (fgets(temp->stdID, sizeof(temp->stdID), stdin)==NULL) break;
		temp->stdID[strcspn(temp->stdID, "\n")] = '\0';
		if (strcmp(temp->stdID,"0")==0) break;
		if (strlen(temp->stdID)==0)
		{
			printf("\n\t学号不能为空，本次录入取消！\n");
			system("pause");
			continue;
		}
		ok=1;
		for (int  i = 0; temp->stdID[i]!='\0'; i++)
		{
			if (temp->stdID[i] < '0' || temp->stdID[i]>'9') {
				ok=0;
				break;
			}
		}
		if (ok==0)
		{
			printf("\n\t学生学号只能输入数字\n");
			system("pause");
			continue;
		}
		//输入成绩
		printf("\t输入成绩\n");
		r=scan_score("语文", &temp->chinese);
		if (r==-2) break;
		if (r==-1) { system("pause"); continue; }
		r=scan_score("数学", &temp->math);
		if (r==-2) break;
		if (r==-1) { system("pause"); continue; }
		r=scan_score("英语", &temp->English);
		if (r==-2) break;
		if (r==-1) { system("pause"); continue; }
		if (rate(temp) == -1) {
			printf("\n\t按任意键继续输入或按n退出");
			if (_getch()=='n')
			{
				break;
			}
			continue;
		}//评级并判断输入成绩是否合规格
		FILE* fp = fopen("score.txt", "a+");
		if (fp == NULL)
		{
			printf("\n\t打开文件失败！");
			printf("\n错误代码：%d\n", errno);
			system("pause");
			break;
		}
		fseek(fp,0,SEEK_END);
		if (ftell(fp)>0)
		{
			fseek(fp,-1,SEEK_END);
			if (fgetc(fp)!='\n')
			{
				fprintf(fp,"\n");
			}
			fseek(fp,0,SEEK_END);
		}
		if (fprintf(fp, "%s|%s|%s|%.1f|%.1f|%.1f|%.1f|%c\n",
			temp->class, temp->name, temp->stdID,
			temp->chinese, temp->math, temp->English, temp->all, temp->rating) < 0) {
			printf("\n\t输入失败！");
			fclose(fp);
			system("pause");
			break;
		}
		fclose(fp);
		system("cls");
		printf("\n\n\n\t");
		printf("输入成功！是否继续输入？(按任意键继续输入或按n退出输入）");
		if (_getch() == 'n')
		{
			break;
		}
	}
}
	
int  rate(student* temp) {
	temp->all = temp->chinese + temp->English + temp->math;
	float a[3],min,max;
	a[0] = temp->chinese;
	min = a[0];
	max = a[0];
	a[1] = temp->math;
	a[2] = temp->English;
	for (int i = 0; i < 3; i++)
	{
		if (a[i]<min)
		{
			min=a[i];
		}
		if (a[i]>max)
		{
			max = a[i];
		}
	}//找到最小值和最大值
	if (min>=89.5&&min<=100)
	{
		temp->rating = 'A';
	}
	else if (min >= 79.5&&min<=89.5) {
		temp->rating = 'B';
	}
	else if(min>=69.5&&min<=79.5)
	{
		temp->rating = 'C';
	}
	else if (min>=59.5&&min<=69.5)
	{
		temp->rating = 'E';
	}
	else if (min<=59.5&&min>=0)
	{
		temp->rating = 'F';
	}
	else {
		printf("\n\t输入成绩有误！");
		return -1;
	}
	if (max>100)
	{
		printf("\n\t输入成绩有误！");

		return -1;
	}
	return 0;
}