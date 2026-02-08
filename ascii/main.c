#include <stdio.h>

int main(void){
	char text1, text2, text3, text4, text5, text6;

	printf("Enter 6 characters of your choice: ");
	scanf("\n%c %c %c %c %c %c",&text1, &text2, &text3, &text4, &text5, &text6);

	printf("\nASCII codes : %u,%u,%u,%u,%u,%u",text1,text2,text3,text4,text5,text6);
}


