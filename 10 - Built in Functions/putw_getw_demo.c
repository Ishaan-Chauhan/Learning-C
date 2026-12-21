/*
    putw() and getw() - writing and reading integers in a file

    putw(n, fp)  -> writes ONE int to the file (in binary form, 4 bytes on most systems)
    getw(fp)     -> reads ONE int from the file

    Important: both work on whole ints, so the file is NOT readable in Notepad.
    It is a binary-style file. Use "wb" to write and "rb" to read.

    Note: putw/getw are not part of standard C, but gcc and Turbo C++ both support them.
*/
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    FILE *fp;
    int n, i, num;

    /* ---------- STEP 1: write numbers into the file ---------- */
    fp = fopen("numbers.dat", "wb");
    if (fp == NULL)
    {
        printf("Could not open file for writing.\n");
        return 1;
    }

    printf("How many numbers do you want to store? ");
    scanf("%d", &n);

    for (i = 1; i <= n; i++)
    {
        printf("Enter number %d: ", i);
        scanf("%d", &num);
        putw(num, fp);              /* write one int to the file */
    }
    fclose(fp);
    printf("\n%d numbers saved to numbers.dat\n", n);

    /* ---------- STEP 2: read them back ---------- */
    fp = fopen("numbers.dat", "rb");
    if (fp == NULL)
    {
        printf("Could not open file for reading.\n");
        return 1;
    }

    printf("\nNumbers read from the file:\n");

    /*
        Why not "while ((num = getw(fp)) != EOF)" ?
        Because getw() returns -1 at the end of the file, but -1 is also a
        perfectly valid number you might have stored. So we read first and
        then check feof() to see whether that read actually hit the end.
    */
    while (1)
    {
        num = getw(fp);
        if (feof(fp))
            break;
        printf("%d\n", num);
    }
    fclose(fp);

    return 0;
}
