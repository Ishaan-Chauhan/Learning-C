/*
 * ============================================================================
 *  FILE        : 01_functions_revision.c
 *  TOPIC       : Functions in C (revision)
 *  COMPILE     : gcc 01_functions_revision.c -o functions
 *  RUN         : ./functions   (Windows: functions.exe)
 * ============================================================================
 *
 *  WHAT IS A FUNCTION?
 *  A named block of code that does one job. You write it once, call it many
 *  times. Functions make code shorter, readable, testable and reusable.
 *
 *  THREE PARTS OF A FUNCTION
 *    1. Declaration (prototype) : tells the compiler the name, parameters and
 *                                 return type BEFORE the function is used.
 *                                 e.g.  int add(int a, int b);
 *    2. Definition              : the actual body of the function.
 *    3. Call                    : using the function.  e.g.  add(2, 3);
 *
 *  GENERAL SYNTAX
 *      return_type function_name(type param1, type param2, ...)
 *      {
 *          // body
 *          return value;      // not needed if return_type is void
 *      }
 *
 *  TOPICS COVERED IN THIS FILE
 *    1. Function with arguments and a return value
 *    2. void function (no return value)
 *    3. Function with no parameters
 *    4. Call by value  (a copy is passed, original is NOT changed)
 *    5. Call by reference using pointers (original IS changed)
 *    6. Returning more than one value (via pointers)
 *    7. Passing arrays to functions (arrays decay to pointers)
 *    8. Variable scope: local, global, static
 *    9. Function pointers (passing a function to another function)
 * ============================================================================
 */

#include <stdio.h>

/* ------------------------- GLOBAL VARIABLE -------------------------------- */
/* Visible to every function in this file. Use sparingly. */
int global_counter = 0;

/* ------------------------- FUNCTION PROTOTYPES ---------------------------- */
/* Prototypes let us call functions before their definitions appear below main */
int    add(int a, int b);
void   greet(char name[]);
void   print_line(void);
void   swap_by_value(int a, int b);
void   swap_by_reference(int *a, int *b);
void   min_max(int arr[], int n, int *min, int *max);
int    sum_array(int arr[], int n);
void   double_array(int arr[], int n);
void   counter_demo(void);
int    apply(int (*operation)(int, int), int x, int y);
int    multiply(int a, int b);

/* =============================== MAIN ==================================== */
int main(void)
{
    /* ---- 1. Function with arguments and a return value ---- */
    printf("1. ARGUMENTS + RETURN VALUE\n");
    int result = add(10, 20);       /* 10 and 20 are ARGUMENTS (actual values) */
    printf("   add(10, 20) = %d\n", result);
    print_line();

    /* ---- 2. void function ---- */
    printf("2. VOID FUNCTION\n   ");
    greet("Ishaan");
    print_line();

    /* ---- 4. Call by value ---- */
    printf("4. CALL BY VALUE (original unchanged)\n");
    int x = 5, y = 9;
    printf("   Before: x = %d, y = %d\n", x, y);
    swap_by_value(x, y);            /* function gets COPIES of x and y */
    printf("   After swap_by_value    : x = %d, y = %d  (no change!)\n", x, y);
    print_line();

    /* ---- 5. Call by reference ---- */
    printf("5. CALL BY REFERENCE (pointers)\n");
    swap_by_reference(&x, &y);      /* pass ADDRESSES so function edits originals */
    printf("   After swap_by_reference: x = %d, y = %d  (swapped!)\n", x, y);
    print_line();

    /* ---- 6. Returning multiple values ---- */
    printf("6. RETURN MULTIPLE VALUES\n");
    int marks[] = {42, 17, 88, 63, 5, 71};
    int n = sizeof(marks) / sizeof(marks[0]);   /* number of elements */
    int smallest, largest;
    min_max(marks, n, &smallest, &largest);
    printf("   min = %d, max = %d\n", smallest, largest);
    print_line();

    /* ---- 7. Arrays and functions ---- */
    printf("7. ARRAYS AND FUNCTIONS\n");
    printf("   Sum before doubling = %d\n", sum_array(marks, n));
    double_array(marks, n);         /* arrays are passed by address, so this edits marks[] */
    printf("   Sum after doubling  = %d\n", sum_array(marks, n));
    print_line();

    /* ---- 8. Scope and static ---- */
    printf("8. SCOPE: LOCAL / GLOBAL / STATIC\n");
    counter_demo();
    counter_demo();
    counter_demo();
    printf("   global_counter in main = %d\n", global_counter);
    print_line();

    /* ---- 9. Function pointers ---- */
    printf("9. FUNCTION POINTERS\n");
    printf("   apply(add, 6, 7)      = %d\n", apply(add, 6, 7));
    printf("   apply(multiply, 6, 7) = %d\n", apply(multiply, 6, 7));
    print_line();

    return 0;   /* 0 tells the operating system "program ended successfully" */
}

/* ========================== FUNCTION DEFINITIONS ========================= */

/* Parameters (a, b) are the names inside the function.
 * Arguments are the actual values passed when calling. */
int add(int a, int b)
{
    return a + b;
}

int multiply(int a, int b)
{
    return a * b;
}

/* void = returns nothing. Strings are char arrays (passed as pointer). */
void greet(char name[])
{
    printf("Hello, %s! Welcome to functions.\n", name);
}

/* void parameter list = takes nothing. */
void print_line(void)
{
    printf("   ------------------------------------\n");
}

/* a and b here are COPIES. Swapping them has no effect outside. */
void swap_by_value(int a, int b)
{
    int temp = a;
    a = b;
    b = temp;
    printf("   (inside swap_by_value: a = %d, b = %d)\n", a, b);
}

/* *a means "the value stored at address a". Edits go to the original. */
void swap_by_reference(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

/* A function can return only ONE value directly. To give back more, write
 * results through pointers (output parameters). */
void min_max(int arr[], int n, int *min, int *max)
{
    *min = *max = arr[0];
    for (int i = 1; i < n; i++) {
        if (arr[i] < *min) *min = arr[i];
        if (arr[i] > *max) *max = arr[i];
    }
}

/* When passing an array, C passes the address of the first element, so the
 * size is NOT known inside the function. Always pass n separately. */
int sum_array(int arr[], int n)
{
    int sum = 0;
    for (int i = 0; i < n; i++)
        sum += arr[i];
    return sum;
}

/* Because the array is passed by address, changes persist in the caller. */
void double_array(int arr[], int n)
{
    for (int i = 0; i < n; i++)
        arr[i] *= 2;
}

/*
 *  local  : created on each call, destroyed when function ends.
 *  static : created once, KEEPS its value between calls.
 *  global : lives for the whole program.
 */
void counter_demo(void)
{
    int local_count = 0;            /* resets to 0 on every call */
    static int static_count = 0;    /* initialised only once     */

    local_count++;
    static_count++;
    global_counter++;

    printf("   local = %d | static = %d | global = %d\n",
           local_count, static_count, global_counter);
}

/* 'operation' is a pointer to any function taking (int,int) and returning int.
 * Lets you pass behaviour as an argument (basis of callbacks, qsort, etc.). */
int apply(int (*operation)(int, int), int x, int y)
{
    return operation(x, y);
}

/*
 *  QUICK REVISION NOTES
 *  - Declare before use (prototype), define once.
 *  - C is always pass-by-value. "By reference" means passing a pointer by value.
 *  - Arrays decay to pointers, so pass the length too.
 *  - Use static to remember state; avoid globals when possible.
 *  - Never return the address of a local variable (it dies with the function).
 *
 *  PRACTICE
 *  1. Write is_prime(int n) returning 1 or 0.
 *  2. Write a function that reverses an array in place.
 *  3. Write a calculator that picks add/sub/mul using function pointers.
 */
