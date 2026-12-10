#pragma once
#ifdef SREACH_H
#define SREACH_H
#define _CRT_SECURE_NO_WARNINGS 
#include<stdio.h>
#include<stdlib.h>
#include<conio.h>
#include<string.h>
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
void add(list* lists);//读取文件内容
void free_list(list* lists); // 释放链表内存的函数，用于释放链表中所有节点所占用的内存空间
int  check_repeat(list* classes, node* q);
void add_class(list* classes, list* sreach);
void average_all(list* sreach);
void read_by_stdID(list* lists, int i);
void read_all(list* lists);
void read_by_class(list* sreach, list* classes);
void read_average_class(list* classes);
void free_list(list* lists);
void add(list* lists);
void read_by_own(list* sreach, int result, int type);
void write(list* lists);
#endif //