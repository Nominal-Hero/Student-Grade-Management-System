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
void save_to_file(list* sreach);
int show_len(char str[]) {
	int i,len=0;
	for (i=0;str[i]!='\0';i++)
	{
		if ((unsigned char)str[i]>127&&str[i+1]!='\0')
		{
			len+=2;
			i++;
		}
		else
		{
			len++;
		}
	}
	return len;
}
void print_space(int n) {
	int i;
	for (i=0;i<n;i++)
	{
		printf(" ");
	}
}
void print_str_cell(char str[],int width) {
	int len=show_len(str);
	printf("%s",str);
	if (len<width)
	{
		print_space(width-len);
	}
}
void print_float_cell(float num,int width) {
	char str[30];
	sprintf(str,"%.2f",num);
	print_str_cell(str,width);
}
void print_char_cell(char ch,int width) {
	char str[3];
	str[0]=ch;
	str[1]='\0';
	print_str_cell(str,width);
}
void print_title() {
	printf("\n\t班级      姓名    学号      语文    数学    英语    总分    评级\n");
}
void print_student(student data) {
	printf("\t");
	print_str_cell(data.class,10);
	print_str_cell(data.name,8);
	print_str_cell(data.stdID,10);
	print_float_cell(data.chinese,8);
	print_float_cell(data.math,8);
	print_float_cell(data.English,8);
	print_float_cell(data.all,8);
	print_char_cell(data.rating,6);
	printf("\n");
}
void read_by_stdID(list* lists, int i) {
	if (lists == NULL || lists->head == NULL)
	{
		printf("\n\t暂无学生成绩！\n");
		return;
	}
	node* turn, * move; // 定义两个指针，用于遍历链表节点，进行比较和交换操作
	student temp;// 定义临时的学生结构体变量，用于交换节点中的学生数据
	if (i > 0)
	{
		for (turn = lists->head; turn->next != NULL;turn = turn->next)
			// 外层循环，控制排序轮数，每次循环会将当前最大的元素逐渐“冒泡”到链表末尾
		{
			for (move = lists->head;move->next != NULL; move = move->next)
				// 内层循环，用于逐个比较相邻节点的学生数据，进行交换操作
			{
				if (strcmp(move->data.stdID, move->next->data.stdID) > 0)
					// 如果当前节点学生的学号小于下一个节点学生的学号
				{
					temp = move->data;
					move->data = move->next->data;
					move->next->data = temp;
				}//交换相邻节点的学生数据
			}
		}//冒泡正序
	}
	else
	{
		for (turn = lists->head; turn->next != NULL;turn = turn->next)
			// 外层循环，控制排序轮数，每次循环会将当前最大的元素逐渐“冒泡”到链表末尾
		{
			for (move = lists->head;move->next != NULL; move = move->next)
				// 内层循环，用于逐个比较相邻节点的学生数据，进行交换操作
			{
				if (strcmp(move->data.stdID, move->next->data.stdID) < 0)
					// 如果当前节点学生的学号小于下一个节点学生的学号
				{
					temp = move->data;
					move->data = move->next->data;
					move->next->data = temp;
				}//交换相邻节点的学生数据
			}
		}//冒泡逆序
	}
	system("cls");
	print_title();
	for (turn = lists->head;turn != NULL;turn = turn->next) {
		print_student(turn->data);
	}//输出
}
void read_all(list* lists) {
	if (lists == NULL || lists->head == NULL)
	{
		printf("\n\t暂无学生成绩！\n");
		return;
	}
	node* turn, * move; // 定义两个指针，用于遍历链表节点，进行比较和交换操作
	student temp;// 定义临时的学生结构体变量，用于交换节点中的学生数据
	for (turn = lists->head; turn->next != NULL;turn = turn->next)
	{
		for (move = lists->head;move->next != NULL; move = move->next)
		{
			if (move->data.all < move->next->data.all)
			{
				temp = move->data;
				move->data = move->next->data;
				move->next->data = temp;
			}//交换相邻节点的学生数据
		}
	}//冒泡排序分数
	system("cls");
	print_title();
	for (turn = lists->head;turn != NULL;turn = turn->next) {
		print_student(turn->data);
	}//输出
}
void read_average_class(list* classes) {
	if (classes == NULL || classes->chead == NULL)
	{
		printf("\n\t暂无班级成绩！\n");
		return;
	}
	classes_data temp;
	classnode* turn, * move;
	classnode* current;
	system("cls");
	// 外层循环
	for (turn = classes->chead; turn->next != NULL; turn = turn->next) {
		// 内层循环 - 修改初始化部分
		for (move = classes->chead; move->next != NULL; move = move->next) {
			// 修改比较条件，应该比较班级名称
			if (move->data.arrange1.all < move->next->data.arrange1.all) {
				// 交换数据
				temp = move->data;
				move->data = move->next->data;
				move->next->data = temp;
			}
		}
	}//冒泡排序总分排名;
	printf("\t全年级各班总分平均分排名\n");
	int cnt;
	for (cnt = 1, current = classes->chead;current != NULL; current = current->next, cnt++)
	{
		printf("\t第%d：%s\t%.2f\n", cnt, current->data.class_name, current->data.arrange1.all);
	}

	// 冒泡语文平均分排名;
	for (turn = classes->chead; turn->next != NULL; turn = turn->next) {
		// 内层循环 - 修改初始化部分
		for (move = classes->chead; move->next != NULL; move = move->next) {
			// 修改比较条件，应该比较班级名称
			if (move->data.arrange1.chinese < move->next->data.arrange1.chinese) {
				// 交换数据
				temp = move->data;
				move->data = move->next->data;
				move->next->data = temp;
			}
		}
	}//冒泡排序排名;
	printf("\t全年级各班语文平均分排名\n");
	for (cnt = 1, current = classes->chead;current != NULL; current = current->next, cnt++)
	{
		printf("\t第%d：%s\t%.2f\n", cnt, current->data.class_name, current->data.arrange1.chinese);
	}//输出

		// 冒泡排序数学平均分分排名;
	for (turn = classes->chead; turn->next != NULL; turn = turn->next) {
		// 内层循环 - 修改初始化部分
		for (move = classes->chead; move->next != NULL; move = move->next) {
			// 修改比较条件，应该比较班级名称
			if (move->data.arrange1.math < move->next->data.arrange1.math) {
				// 交换数据
				temp = move->data;
				move->data = move->next->data;
				move->next->data = temp;
			}
		}
	}//冒泡排序总分排名;
	printf("\t全年级各班数学平均分排名\n");
	for (cnt = 1, current = classes->chead;current != NULL; current = current->next, cnt++)
	{
		printf("\t第%d：%s\t%.2f\n", cnt, current->data.class_name, current->data.arrange1.math);
	}//输出

			// 冒泡排序英语平均分分排名;
	for (turn = classes->chead; turn->next != NULL; turn = turn->next) {
		// 内层循环 - 修改初始化部分
		for (move = classes->chead; move->next != NULL; move = move->next) {
			// 修改比较条件，应该比较班级名称
			if (move->data.arrange1.english < move->next->data.arrange1.english) {
				// 交换数据
				temp = move->data;
				move->data = move->next->data;
				move->next->data = temp;
			}
		}
	}//冒泡排序总分排名;
	printf("\t全年级各班英语平均分排名\n");
	for (cnt = 1, current = classes->chead;current != NULL; current = current->next, cnt++)
	{
		printf("\t第%d：%s\t%.2f\n", cnt, current->data.class_name, current->data.arrange1.english);
	}//输出

}
void average_all(list* sreach) {
	if (sreach == NULL || sreach->head == NULL)
	{
		printf("\n\t暂无学生成绩！\n");
		return;
	}
	node* current;
	float sum_chinese = 0, sum_math = 0, sum_english = 0, sum_all = 0;
	float cnt = 0;
	for (current = sreach->head;current != NULL;current = current->next) {
		/*	printf("当前记录：%.2f %.2f %.2f %.2f\n",
				current->data.chinese,
				current->data.math,
				current->data.English,
				current->data.all);*/
		sum_chinese += current->data.chinese;
		sum_math += current->data.math;
		sum_english += current->data.English;
		sum_all += current->data.all;
		cnt++;
		//printf("当前累计：%.2f %.2f %.2f %.2f\n",
		//	sum_chinese, sum_math, sum_english, sum_all);
	}
	system("cls");
	printf("\n\n\n");
	printf("\t全年级语文平均分是%.2f\n", sum_chinese / cnt);
	printf("\t全年级数学平均分是%.2f\n", sum_math / cnt);
	printf("\t全年级英语平均分是%.2f\n", sum_english / cnt);
	printf("\t全年级总分平均分是%.2f\n", sum_all / cnt);
}
void read_by_class(list* sreach, list* classes) {
	int found = 0, cnt;
	if (sreach == NULL || sreach->head == NULL || classes == NULL || classes->chead == NULL)
	{
		printf("\n\t暂无班级成绩！\n");
		return;
	}
	system("cls");
	printf("\n\n\n");
	printf("\n\t选择你要查看的班级：\n");
	printf("\t0,返回\n");
	classnode* current;
	for (current = classes->chead, cnt = 1;current != NULL;current = current->next, cnt++) {
		printf("\t%d,%s\n", cnt, current->data.class_name);
	}
	int option = 0;
	char op = _getch();
	if (op==13||op=='0')
	{
		return;
	}
	if (op<'1'||op>'9')
	{
		printf("\n\t输入有误！\n");
		return;
	}
	option = op - '0';
	for (current = classes->chead, cnt = 1;current != NULL;current = current->next, cnt++) {
		if (cnt == option)
		{
			break;
		}
	}
	if (current==NULL)
	{
		printf("\n\t选择有误！\n");
		return;
	}
	node* turn, * move; // 定义两个指针，用于遍历链表节点，进行比较和交换操作
	student temp;// 定义临时的学生结构体变量，用于交换节点中的学生数据
	for (turn = sreach->head; turn->next != NULL;turn = turn->next)
	{
		for (move = sreach->head;move->next != NULL; move = move->next)
		{
			if (move->data.all < move->next->data.all)
			{
				temp = move->data;
				move->data = move->next->data;
				move->next->data = temp;
			}//交换相邻节点的学生数据
		}
	}//冒泡排序分数
	print_title();
	for (turn = sreach->head;turn != NULL;turn = turn->next) {
		if (strcmp(turn->data.class, current->data.class_name) == 0)
		{
			print_student(turn->data);
			found = 1;
		}
	}
	if (found != 1)
	{
		printf("\n\t没有找到该班级成员的信息\n");
	}
}
void delete_by_class(list* sreach,list* classes) {
	int cnt,option=0,found=0;
	char op;
	classnode* current;
	node* move,*prev,*temp;
	if (sreach == NULL || sreach->head == NULL || classes == NULL || classes->chead == NULL)
	{
		printf("\n\t暂无班级成绩！\n");
		return;
	}
	system("cls");
	printf("\n\n\n");
	printf("\t选择你要删除的班级：\n");
	printf("\t0,返回\n");
	for (current = classes->chead, cnt = 1;current != NULL;current = current->next, cnt++) {
		printf("\t%d,%s\n", cnt, current->data.class_name);
	}
	op = _getch();
	if (op==13||op=='0')
	{
		return;
	}
	if (op<'1'||op>'9')
	{
		printf("\n\t输入有误！\n");
		return;
	}
	option = op - '0';
	for (current = classes->chead, cnt = 1;current != NULL;current = current->next, cnt++) {
		if (cnt == option)
		{
			break;
		}
	}
	if (current==NULL)
	{
		printf("\n\t选择有误！\n");
		return;
	}
	printf("\n\t你确定要删除%s的全部学生数据吗？\n\t确定请按1，其它键返回\n",current->data.class_name);
	if (_getch()!='1')
	{
		return;
	}
	move = sreach->head;
	prev = NULL;
	while (move != NULL) {
		if (strcmp(move->data.class, current->data.class_name) == 0)
		{
			temp = move;
			if (prev == NULL) {
				sreach->head = move->next;
				move = sreach->head;
			}
			else {
				prev->next = move->next;
				move = prev->next;
			}
			free(temp);
			found++;
		}
		else {
			prev = move;
			move = move->next;
		}
	}
	save_to_file(sreach);
	printf("\n\t已删除%d条%s的学生数据！\n",found,current->data.class_name);
}
void read_by_own(list* sreach,int result,int type) {
	if (sreach == NULL || sreach->head == NULL) {
		printf("\n\t链表为空！\n");
		return;
	}
	char taget[20];
	node* current;
	int found;
	switch (result)
	{
	case 1:
		found = 0;
		printf("\n\t输入你要查找的学号(输入0返回):");
		memset(taget, 0, sizeof(taget));//初始化id变量
		if (fgets(taget, sizeof(taget), stdin)==NULL) return;//读fgets变量
		taget[strcspn(taget, "\n")] = '\0';
		if (strcmp(taget,"0")==0) return;
		for (current = sreach->head;current != NULL;current = current->next) {
			if (strcmp(taget,current->data.stdID)==0)
			{
				print_title();
				print_student(current->data);
				found = 1;
			}
		}
		if (found==0)
		{
			printf("\n\t未找到该学生信息！\n");
		}
		break;
	case 2:
		found = 0;
		printf("\n\t输入你要查找的姓名(输入0返回):");
		memset(taget, 0, sizeof(taget));//初始化id变量
		if (fgets(taget, sizeof(taget), stdin)==NULL) return;//读fgets变量
		taget[strcspn(taget, "\n")] = '\0';
		if (strcmp(taget,"0")==0) return;
		for (current = sreach->head;current != NULL;current = current->next) {
			if (strcmp(taget, current->data.name) == 0)
			{
				print_title();
				print_student(current->data);
				found = 1;
			}
		}
		if (found==0)
		{
			printf("\n\t未找到该学生信息！\n");
		}
		break;
	case 3:
		printf("\n\t输入你要删除的人的学号(输入0返回)：");
		memset(taget, 0, sizeof(taget));//初始化id变量
		if (fgets(taget, sizeof(taget), stdin)==NULL) return;//读fgets变量
		taget[strcspn(taget, "\n")] = '\0';
		if (strcmp(taget,"0")==0) return;
		current = sreach->head;
		node* prev = NULL;
		// 查找要删除的节点
		while (current != NULL && strcmp(current->data.stdID, taget) != 0) {
			prev = current;
			current = current->next;
		}
		// 如果没找到
		if (current == NULL) {
			printf("\n\t未找到学号为 %s 的学生！\n", taget);
			return;
		}
		print_title();
		print_student(current->data);
		printf("\n\t你确定要删除这项数据吗？\n\t确定请按1，其它键返回\n");
		found = _getch() - '0';
		// 删除头节点
		if (found==1)
		{
			if (prev == NULL) {
				sreach->head = current->next;
			}
			// 删除其他节点
			else {
				prev->next = current->next;
			}
			// 释放节点内存
			free(current);
			printf("\n\t删除成功！\n");
			save_to_file(sreach);
		}
		break;
	default:
		break;
	}
}
