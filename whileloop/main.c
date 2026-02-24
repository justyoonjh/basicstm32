#include <stdio.h>
#include <stdint.h>

int main(void)
{
 int i, j;
 printf("Even number array : ");
 scanf("%d %d",&i,&j);
 	 while ( i <= j ){
 		 if (i % 2){
 			 i += 1;
 		 }
 		 else {
 			 printf("%03d\n",i);
 			i += 1;
 		 }
 	 }
}
