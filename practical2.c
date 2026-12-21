#include <stdio.h>
int main (void)
{
	char name[30];
	printf("Enter your name:");
	scanf("%29s", name);
	printf("Welcome to ICT 1202, %s!", name);
	return 0;
}