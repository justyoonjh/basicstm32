#include <stdio.h>
#include <stdint.h>

void display_array(uint32_t *pArray1, uint32_t nitem);

int main(){
	int32_t nItem1, nItem2;
	printf("Array Swapping Program\n");
	printf("Enter no elements of Array-1 and Array-2");
	scanf("%d %d",&nItem1,&nItem2);

	if((nItem1 < 0) || (nItem2 < 0)){

		printf("Number of elements cannot be negative\n");
		return 0;

	}
	int32_t array1[nItem1];
	int32_t array2[nItem2];

	for(uint32_t i = 0; i < nItem1 ; i++){
		printf("Enter %d element of array1 : ",i);
		scanf("%d",&array1[i]);
	}

	for(uint32_t i = 0; i < nItem2 ; i++){
			printf("Enter %d element of array2 : ",i);
			scanf("%d",&array2[i]);
		}

	printf("Contents of array before swap \n");

	display_array(array1, nItem1);

	printf("\n");

	display_array(array2, nItem2);

	printf("\n");

	return 0;
}

void display_array(uint32_t *pArray1, uint32_t nitem){
	for(uint32_t i = 0; i < nitem ; i++){
		printf("%d\t",pArray1[i]);
	}
}

