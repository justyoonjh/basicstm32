#include <stdio.h>
#include <stdint.h>

int main() {
	printf("Area calculation program\n"
			"Circle           --> c\n"
			"Triangle         --> t\n"
			"Rectangle        --> r\n"
			"Square           --> s\n"
			"Trapezoid        --> z\n"
			"Enter the code here:");
	char type;
	scanf("%c", &type);

switch(type)
		{
	{case 'c':
		float radius;
		printf("Circle Area Calculation\n");
		printf("Enter the radius value : ");
		scanf("%f", &radius);
		printf("Area = %f\n", (radius*radius)*3.14);
		break
		;}
	{case 't':
		float base;
		float height;
		printf("Triangle Area Calculation\n");
		printf("Enter the base(b) value : ");
		scanf("%f", &base);
		printf("Enter the height(h) value : ");
		scanf("%f", &height);
		printf("Area = %f\n", (base*height)/2);
		break
		;}
	{case 'r':
		float width;
		float length;
		printf("Rectangle Area Calculation\n");
		printf("Enter the width(w) value : ");
		scanf("%f", &width);
		printf("Enter the length(l) value : ");
		scanf("%f", &length);
		printf("Area = %f\n", width*length);
		break
		;}
	{case 's':
		float length;
		printf("Square Area Calculation\n");
		printf("Enter the length value : ");
		scanf("%f", &length);
		printf("Area = %f\n", length*length);
		break
		;}
	{case 'z':
		float up;
		float down;
		float height;
		printf("trapezoid Area Calculation\n");
		printf("Enter the up(u) value : ");
		scanf("%f", &up);
		printf("Enter the down(d) value : ");
		scanf("%f", &down);
		printf("Enter the height(h) value : ");
		scanf("%f", &height);
		printf("Area = %f\n", ((up+down)*height)/2);
		break
		;}
	default:
		printf("This type is not exist.");
		}
}
