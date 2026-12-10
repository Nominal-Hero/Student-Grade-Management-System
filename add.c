#define _CRT_SECURE_NO_WARNINGS 
#include<stdio.h>
#include<stdlib.h>
#include<conio.h>
#include<string.h>
#include<windows.h>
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
	char class[20];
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
int check_score_line(student* temp,char line[]) {
	char other[20];
	int result;
	other[0]='\0';
	if (strlen(line)==0)
	{
		return 0;
	}
	result = sscanf(line, "%19[^|]|%19[^|]|%19[^|]|%f|%f|%f|%f|%c%19s",
		temp->class,temp->name,temp->stdID,
		&temp->chinese,&temp->math,&temp->English,&temp->all,&temp->rating,other);
	if (result != 8)
	{
		return -1;
	}
	if (strlen(temp->class)==0||strlen(temp->name)==0||strlen(temp->stdID)==0)
	{
		return -1;
	}
	for (int i=0;temp->stdID[i]!='\0';i++)
	{
		if (temp->stdID[i]<'0'||temp->stdID[i]>'9')
		{
			return -1;
		}
	}
	if (temp->chinese<0||temp->chinese>100||temp->math<0||temp->math>100||temp->English<0||temp->English>100)
	{
		return -1;
	}
	if (temp->all<0||temp->all>300)
	{
		return -1;
	}
	if (temp->rating!='A'&&temp->rating!='B'&&temp->rating!='C'&&temp->rating!='D'&&temp->rating!='E'&&temp->rating!='F')
	{
		return -1;
	}
	return 1;
}
// 释放链表内存的函数，用于释放链表中所有节点所占用的内存空间

void free_list(list* lists) {
	node* current = lists->head;// 获取链表的头节点指针，从链表头开始释放节点
	node* next;
	while (current != NULL) {  // 循环遍历链表，直到当前节点为NULL，即遍历完整个链表
		next = current->next;
		free(current);
		current = next;
	}
	lists->head = NULL; // 将链表的头指针置为NULL，表示链表已为空
}
void add(list* lists) {
	lists->head = NULL;
	node* current;// 初始化链表，将头指针置为NULL，表示空链表
	FILE* fp = fopen("score.txt", "r"); // 尝试打开名为"score.txt"的文件，以只读方式打开，用于读取学生成绩信息
	if (fp == NULL)
	{
		printf("\n\t打开文件失败！");
		printf("\n错误代码：%d\n", errno);
		// 输出错误代码，errno为系统定义的全局变量，用于记录错误码
		system("pause");
		return;
	}
	student temp;
	int result = 0;
	int cnt = 0,bad = 0;
	char line[256];
	// 使用fgets读取整行，再统一检查格式
	while (fgets(line, sizeof(line), fp)) {
		// 去除行末的换行符
		line[strcspn(line, "\r\n")] = 0;
		result = check_score_line(&temp,line);
		if (result==0)
		{
			continue;
		}
		if (result==-1) {
			bad++;
			continue;
		}
		current = (node*)malloc(sizeof(node));
		if (current == NULL) {
			printf("内存分配失败！\n");
			break;
		}
		strcpy(current->data.class, temp.class);
		strcpy(current->data.name, temp.name);
		strcpy(current->data.stdID, temp.stdID);
		current->data.chinese = temp.chinese;
		current->data.math = temp.math;
		current->data.English = temp.English;
		current->data.all = temp.all;
		current->data.rating = temp.rating;
		current->next = NULL;//将临时变量temp的数据赋值给当前节点的data结构
		// 将当前节点的next指针置为NULL，因为它目前是最后一个节点
		node* last = lists->head;
		if (last)  // 如果链表不为空，遍历链表找到最后一个节点
		{
			while (last->next) {
				last = last->next;
			}// 将新节点插入到链表末尾，即让最后一个节点的next指针指向新节点
			last->next = current;
		}
		else
		{  // 如果链表为空，将新节点设为链表的头节点
			lists->head = current;
		}
		cnt++;
		//printf("成功添加第%d条记录\n", cnt);
	}
	printf("\n文件读取完成，共读取%d条记录\n", cnt);
	Sleep(1000);
	fclose(fp); // 关闭之前打开的用于读取的文件
}
int  check_repeat(list* classes, node* q) {
	classnode* current;
	if (classes == NULL || q == NULL) {
		return 0;
	}
	for (current = classes->chead;current != NULL;current = current->next) {
		if (strcmp(current->data.class_name, q->data.class) == 0)
		{
			current->data.class_sum_all += q->data.all;
			current->data.class_sum_chinese += q->data.chinese;
			current->data.class_sum_english += q->data.English;
			current->data.class_sum_math += q->data.math;
			current->data.member++;
			return -1;
		}
	}
	return 0;
}
void add_class(list* classes, list* sreach) {
	if (classes == NULL || sreach == NULL || sreach->head == NULL) {
		return;
	}
	// 初始化头节点
	classes->chead = NULL;
	classnode* current = NULL;
	classnode* last = NULL;
	node* q;

	for (q = sreach->head; q != NULL; q = q->next) {
		if (check_repeat(classes, q) == 0) {  // 检查是否重复
			// 创建新节点
			current = (classnode*)malloc(sizeof(classnode));
			if (current == NULL) {
				printf("内存分配失败！\n");
				return;
			}

			// 初始化新节点数据
			strcpy(current->data.class_name, q->data.class);
			current->data.member = 1;  // 初始化成员数为1
			current->data.class_sum_all = q->data.all;
			current->data.class_sum_chinese = q->data.chinese;
			current->data.class_sum_english = q->data.English;
			current->data.class_sum_math = q->data.math;
			current->next = NULL;

			// 链表为空时的处理
			if (classes->chead == NULL) {
				classes->chead = current;
				last = current;
			}
			// 链表不为空时的处理
			else {
				last->next = current;
				last = current;
			}
		}
		else {
			continue;
		}
	}
	if (classes->chead==NULL)
	{
		return;
	}
	classes_data temp;
	classnode* turn, * move;
	// 外层循环
	for (turn = classes->chead; turn->next != NULL; turn = turn->next) {
		// 内层循环 - 修改初始化部分
		for (move = classes->chead; move->next != NULL; move = move->next) {
			// 修改比较条件，应该比较班级名称
			if (strcmp(move->data.class_name, move->next->data.class_name) > 0) {
				// 交换数据
				temp = move->data;
				move->data = move->next->data;
				move->next->data = temp;
			}
		}
	}
	for (current = classes->chead;current != NULL;current = current->next) {
		current->data.arrange1.all = (float)current->data.class_sum_all / current->data.member;
		current->data.arrange1.chinese = (float)current->data.class_sum_chinese / current->data.member;
		current->data.arrange1.math = (float)current->data.class_sum_math / current->data.member;
		current->data.arrange1.english = (float)current->data.class_sum_english / current->data.member;
	}
}
void save_to_file(list* sreach) {
	if (sreach == NULL) {
		return;
	}

	// 打开文件，使用写入模式("w")
	FILE* fp = fopen("score.txt", "w");
	if (fp == NULL) {
		printf("\n\t文件打开失败！\n");
		return;
	}
	if (sreach->head == NULL) {
		fclose(fp);
		printf("\n\t数据已清空！\n");
		return;
	}

	node* current = sreach->head;

	// 遍历链表，将每个节点的数据写入文件
	while (current != NULL) {
		// 按照指定格式写入文件：班级|姓名|学号|语文|数学|英语|总分|等级
		fprintf(fp, "%s|%s|%s|%.1f|%.1f|%.1f|%.1f|%c\n",
			current->data.class,
			current->data.name,
			current->data.stdID,
			current->data.chinese,
			current->data.math,
			current->data.English,
			current->data.all,
			current->data.rating);

		current = current->next;
	}

	// 关闭文件
	fclose(fp);
	printf("\n\t数据已成功保存到文件！\n");
}