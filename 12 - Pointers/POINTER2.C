/*
	Author:-Daxil Chakrani
	DOC:- 01-12-2026
	Objective:-   to scan the 5 number by using the pointer and print
			the sum of that
	Email:-chakranidaxil@gmail.com

*/
#include<stdio.h>
#include<conio.h>

void main()
{
	int a, b, c, d, e, ans;
	int *p, *q, *r, *s, *t, *rlt;
	clrscr();

	p = &a;
	q = &b;
	r = &c;
	s = &c;
	t = &e;

	printf("\nEnter number 1: ");
	scanf("%d", p);
	printf("\nEnter number 2: ");
	scanf("%d", q);
	printf("\nEnter number 3: ");
	scanf("%d", r);
	printf("\nEnter number 4: ");
	scanf("%d", s);
	printf("\nEnter number 5: ");
	scanf("%d", t);


	printf("\n----------------------");
	printf("\nValue\tAddress");
	printf("\n%d\t%u", *p, p);
	printf("\n%d\t%u", *q, q);
	printf("\n%d\t%u", *r, r);
	printf("\n%d\t%u", *s, s);
	printf("\n%d\t%u", *t, t);

	*rlt = *p + *q + *r + *s + *t;

	printf("\nSum: %d\tAddress: %u", *rlt, rlt);
	getch();
}//main
