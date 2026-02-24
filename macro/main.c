#include <stdio.h>

#define AREA_CIR
#define AREA_TRI

int main(){

#if !defined(AREA_CIR) && !defined(AREA_TRI)
#error "No macros defined."
#endif
#ifdef AREA_CIR
	float radius = 0;
	printf("This is circle area calculation program\n");
	fflush(stdout);
	printf("Enter the radius : ");
	fflush(stdout);
	scanf("%f", &radius);
	printf("Area of circle = %f\n",(3.1415 * radius * radius));
	fflush(stdout);
#endif

#ifdef AREA_TRI
	float base, height;
	printf("This is Triangle Area calculation program.\n");
	fflush(stdout);
	printf("Enter base and height : ");
	fflush(stdout);
	scanf("%f%f", &base, &height);
	printf("Area of triangle = %f\n", (0.5 * base * height));
#endif
	return 0;

}
