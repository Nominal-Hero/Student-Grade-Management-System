#include<stdio.h>
#include<stdlib.h>
#include"menu.h"
#include"teacher.h"
void main() {
	int option = 0,result=1,type=0;
	do
	{
		type = 0;
		menu(&option);
		switch (option)
		{
		case 1:
			log_menu(&type);
			break;
		case 2:
			register_menu();
			break;
		case 0:
			result = 0;
			break;
		default:
			printf("\n\t输入有误，请重新选择！");
			system("pause");
			break;
		}
		switch (type)
		{
		case 1:
			teacher_menu();
			break;
		case 2:
			sreach_menu(type);
			break;
		default:
			break;
		}
	} while (result!=0); 
}
