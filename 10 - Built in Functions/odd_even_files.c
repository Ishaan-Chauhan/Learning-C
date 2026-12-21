/*
    Practice: split numbers into odd and even files using putw() and getw()

    1. Write N numbers into "all.dat"
    2. Read them back and copy
         - odd numbers  into "odd.dat"
         - even numbers into "even.dat"
    3. Display the contents of both files
*/
#include <stdio.h>
#include <stdlib.h>

void display(const char *filename);

int main(void)
{
    FILE *all, *odd, *even;
    int n, i, num;

    /* ---------- write all numbers ---------- */
    all = fopen("all.dat", "wb");
    if (all == NULL)
    {
        printf("Could not create all.dat\n");
        return 1;
    }

    printf("How many numbers? ");
    scanf("%d", &n);
    for (i = 1; i <= n; i++)
    {
        printf("Enter number %d: ", i);
        scanf("%d", &num);
        putw(num, all);
    }
    fclose(all);

    /* ---------- split into odd and even ---------- */
    all  = fopen("all.dat",  "rb");
    odd  = fopen("odd.dat",  "wb");
    even = fopen("even.dat", "wb");
    if (all == NULL || odd == NULL || even == NULL)
    {
        printf("Could not open one of the files.\n");
        return 1;
    }

    while (1)
    {
        num = getw(all);
        if (feof(all))
            break;

        if (num % 2 == 0)
            putw(num, even);
        else
            putw(num, odd);
    }
    fclose(all);
    fclose(odd);
    fclose(even);

    /* ---------- show the results ---------- */
    display("odd.dat");
    display("even.dat");

    return 0;
}

void display(const char *filename)
{
    FILE *fp = fopen(filename, "rb");
    int num;

    if (fp == NULL)
    {
        printf("Could not open %s\n", filename);
        return;
    }

    printf("\nContents of %s:\n", filename);
    while (1)
    {
        num = getw(fp);
        if (feof(fp))
            break;
        printf("%d ", num);
    }
    printf("\n");
    fclose(fp);
}
