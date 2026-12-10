#include<stdio.h>
#include<stdlib.h>
#include<conio.h>
#include<string.h>
#include"sreach.h"
typedef struct arrange
{
	float all;
	float chinese;
	float math;
	float english;
}arrange;
typedef struct classes_data
{
	char class_name[20];
	float class_sum_chinese;
	float class_sum_math;
	float class_sum_english;
	float class_sum_all;
	int member;
	arrange arrange1;
}classes_data;
typedef struct classnode
{
	classes_data data;
	struct classnode* next;// 指向下一个链表节点的指针
}classnode;
typedef struct student {
	char class_[20];
	char name[20];
	char stdID[20];
	float chinese;
	float math;
	float English;
	float all;
	char rating;
}student;
typedef struct node
{
	student data;
	struct node* next;// 指向下一个链表节点的指针
}node;
typedef struct list
{
	node* head;
	classnode* chead;
}list;
void add(list* lists);
void add_class(list* classes, list* sreach);
void average_all(list* sreach);
void read_by_stdID(list* lists, int i);
void read_all(list* lists);
void read_by_class(list* sreach, list* classes);
void read_average_class(list* classes);
void delete_by_class(list* sreach, list* classes);
void read_by_own(list* sreach, int result, int type);
void free_list(list* lists);
void free_class(list* classes);
void free_class(list* classes) {
	classnode* current = classes->chead;
	classnode* next;
	while (current!= NULL) {
		next = current->next;
		free(current);
		current = next;
	}
	classes->chead = NULL;
}
void sreach_teacher_menu(int *option) {
	system("cls");
	printf("\n\n\n");
	printf("\t===请选择你要进行的操作===\n");
	printf("\t1,查询全年级平均分\n");
	printf("\t2,学号正序查看全体成绩\n");
	printf("\t3,学号逆序查看全体成绩\n");
	printf("\t4,班级分数查看\n");
	printf("\t5,从高到低显示所有总分\n");
	printf("\t6,平均分班级排名\n");
	printf("\t7,查询或删除学生个人成绩\n");
	printf("\t8,删除班级\n");
	printf("\t9,返回教师菜单\n");
	*option = _getch() - '0';
}
void sreach_own_menu(int* result, int type) {
	system("cls");
	printf("\n\n\n");
	printf("\t===请选择你要进行的操作===\n");
	printf("\t1,通过学号查询成绩\n");
	printf("\t2,通过名字查询成绩\n");
	if (type==1)
	{
		printf("\t3,删除学生成绩\n");
		printf("\t4,返回上一级\n");
	}
	else
	{
		printf("\t3,退出登录\n");
	}
	*result = _getch() - '0';
}
void sreach_menu(int type) {
	list sreach;
	sreach.head = NULL;
	int option;
	add(&sreach);
	list classes;
	classes.chead = NULL;
	add_class(&classes,&sreach);
	int exit=0,result=0;
	do
	{
		if (type == 1)
		{
			sreach_teacher_menu(&option);
			switch (option)
			{
			case 1:
				average_all(&sreach);break;
			case 2:
				read_by_stdID(&sreach, 1);break;
			case 3:
				read_by_stdID(&sreach, -1);break;
			case 4:
				read_by_class(&sreach, &classes);break;
			case 5:
				read_all(&sreach);break;
			case 6:
				read_average_class(&classes);break;
			case 7:
				sreach_own_menu(&result,1);
				if (result==4)
				{
					continue;
				}
				if (result!=1&&result!=2&&result!=3)
				{
					printf("\n\t输入有误，请重新选择！\n");
				}
				else
				{
					read_by_own(&sreach, result, 1);
				}
				break;
			case 8:
				delete_by_class(&sreach, &classes);
				free_class(&classes);
				add_class(&classes,&sreach);
				break;
			case 9:
				exit = 1;
				break;
			default:
				printf("\n\t输入有误，请重新选择！\n");
				break;
			}
		}
		else
		{
			sreach_own_menu(&result, type);
			if (result==3)
			{
				break;
			}
			if (result!=1&&result!=2)
			{
				printf("\n\t输入有误，请重新选择！\n");
			}
			else
			{
				read_by_own(&sreach, result, type);
			}
		}
		if (exit==0)
		{
			system("pause");
		}
	} while (exit==0);
		free_list(&sreach);
		classnode* current = classes.chead;// 获取链表的头节点指针，从链表头开始释放节点
		classnode* next;
		while (current!= NULL) {  // 循环遍历链表，直到当前节点为NULL，即遍历完整个链表
			next = current->next;
			free(current);
			current = next;
		}
		classes.chead = NULL; // 将链表的头指针置为NULL，表示链表已为空
}
