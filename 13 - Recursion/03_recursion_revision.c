/*
 * ============================================================================
 *  FILE        : 03_recursion_revision.c
 *  TOPIC       : Recursion in C (revision)
 *  COMPILE     : gcc 03_recursion_revision.c -o recursion
 *  RUN         : ./recursion   (Windows: recursion.exe)
 * ============================================================================
 *
 *  WHAT IS RECURSION?
 *  A function that calls ITSELF to solve a smaller version of the same problem.
 *
 *  EVERY RECURSIVE FUNCTION NEEDS
 *    1. BASE CASE      : the simplest input, answered directly. It STOPS the
 *                        recursion. Without it you get infinite calls and a
 *                        stack overflow (segmentation fault).
 *    2. RECURSIVE CASE : reduce the problem and call yourself, moving closer
 *                        to the base case on every call.
 *
 *  HOW IT WORKS (call stack)
 *  Each call gets its own stack frame (own copy of parameters/locals). Calls
 *  pile up going down, then return values flow back up as frames pop.
 *
 *      factorial(3)
 *        -> 3 * factorial(2)
 *                 -> 2 * factorial(1)
 *                          -> returns 1        (base case)
 *                 <- 2 * 1 = 2
 *        <- 3 * 2 = 6
 *
 *  TOPICS COVERED IN THIS FILE
 *    1. Factorial
 *    2. Fibonacci (plain, then memoised)
 *    3. Sum of digits / count of digits
 *    4. Power (x^n), plus the fast O(log n) version
 *    5. GCD (Euclid's algorithm)
 *    6. Print 1..n and n..1 (shows WHEN the work happens)
 *    7. Reverse a string and palindrome check
 *    8. Recursive binary search
 *    9. Tower of Hanoi
 *   10. Tail recursion idea
 *   11. Recursion vs iteration summary at the bottom
 * ============================================================================
 */

#include <stdio.h>
#include <string.h>

/* ------------------------- FUNCTION PROTOTYPES ---------------------------- */
long long factorial(int n);
int       fib(int n);
long long fib_memo(int n, long long memo[]);
int       sum_digits(int n);
int       count_digits(int n);
double    power(double x, int n);
double    fast_power(double x, int n);
int       gcd(int a, int b);
void      print_up(int n);
void      print_down(int n);
void      reverse_string(char s[], int left, int right);
int       is_palindrome(const char s[], int left, int right);
int       binary_search(int arr[], int low, int high, int key);
void      hanoi(int n, char from, char to, char via);
long long factorial_tail(int n, long long acc);

static int hanoi_moves = 0;   /* counts moves in Tower of Hanoi */

/* =============================== MAIN ==================================== */
int main(void)
{
    printf("1. FACTORIAL\n");
    printf("   5!  = %lld\n", factorial(5));
    printf("   10! = %lld\n\n", factorial(10));

    printf("2. FIBONACCI\n   ");
    for (int i = 0; i < 10; i++)
        printf("%d ", fib(i));
    printf("\n");
    long long memo[91] = {0};      /* 0 means "not calculated yet" */
    printf("   fib(50) with memoisation = %lld\n", fib_memo(50, memo));
    printf("   (plain fib(50) would take forever: ~2^50 calls)\n\n");

    printf("3. DIGITS\n");
    printf("   sum_digits(4592)   = %d\n", sum_digits(4592));
    printf("   count_digits(4592) = %d\n\n", count_digits(4592));

    printf("4. POWER\n");
    printf("   power(2, 10)      = %.0f\n", power(2, 10));
    printf("   fast_power(3, 13) = %.0f\n\n", fast_power(3, 13));

    printf("5. GCD\n");
    printf("   gcd(48, 18) = %d\n\n", gcd(48, 18));

    printf("6. PRINT UP AND DOWN\n   print_up(5)  : ");
    print_up(5);
    printf("\n   print_down(5): ");
    print_down(5);
    printf("\n\n");

    printf("7. STRINGS\n");
    char word[] = "recursion";
    reverse_string(word, 0, (int)strlen(word) - 1);
    printf("   reversed: %s\n", word);
    printf("   \"level\" palindrome? %s\n",
           is_palindrome("level", 0, 4) ? "yes" : "no");
    printf("   \"hello\" palindrome? %s\n\n",
           is_palindrome("hello", 0, 4) ? "yes" : "no");

    printf("8. BINARY SEARCH (array must be sorted)\n");
    int sorted[] = {2, 5, 8, 12, 16, 23, 38, 56, 72, 91};
    int n = sizeof(sorted) / sizeof(sorted[0]);
    int idx = binary_search(sorted, 0, n - 1, 23);
    printf("   23 found at index %d\n", idx);
    printf("   50 found at index %d (-1 means not found)\n\n",
           binary_search(sorted, 0, n - 1, 50));

    printf("9. TOWER OF HANOI (3 disks)\n");
    hanoi(3, 'A', 'C', 'B');
    printf("   Total moves = %d (always 2^n - 1)\n\n", hanoi_moves);

    printf("10. TAIL RECURSION\n");
    printf("   factorial_tail(6, 1) = %lld\n", factorial_tail(6, 1));

    return 0;
}

/* ========================== FUNCTION DEFINITIONS ========================= */

/* n! = n * (n-1)!        base case: 0! = 1 and 1! = 1 */
long long factorial(int n)
{
    if (n <= 1)                    /* BASE CASE */
        return 1;
    return n * factorial(n - 1);   /* RECURSIVE CASE */
}

/* fib(n) = fib(n-1) + fib(n-2)     base: fib(0) = 0, fib(1) = 1
 * Two calls per call, so it recomputes the same values again and again
 * (exponential time, O(2^n)). */
int fib(int n)
{
    if (n <= 1)
        return n;
    return fib(n - 1) + fib(n - 2);
}

/* MEMOISATION: store answers already computed so each n is solved ONCE.
 * Time drops from O(2^n) to O(n). Max n = 90 fits in long long. */
long long fib_memo(int n, long long memo[])
{
    if (n <= 1)
        return n;
    if (memo[n] != 0)                       /* already known */
        return memo[n];
    memo[n] = fib_memo(n - 1, memo) + fib_memo(n - 2, memo);
    return memo[n];
}

/* 4592 -> 4592 % 10 = 2 (last digit) + sum_digits(4592 / 10 = 459) */
int sum_digits(int n)
{
    if (n == 0)
        return 0;
    return (n % 10) + sum_digits(n / 10);
}

int count_digits(int n)
{
    if (n < 10)
        return 1;
    return 1 + count_digits(n / 10);
}

/* x^n = x * x^(n-1)        base: x^0 = 1   (n >= 0 only) */
double power(double x, int n)
{
    if (n == 0)
        return 1;
    return x * power(x, n - 1);
}

/* Halve the exponent each time: O(log n) instead of O(n).
 * x^n = (x^(n/2))^2        and times x if n is odd */
double fast_power(double x, int n)
{
    if (n == 0)
        return 1;
    double half = fast_power(x, n / 2);
    if (n % 2 == 0)
        return half * half;
    return half * half * x;
}

/* Euclid: gcd(a, b) = gcd(b, a % b)        base: b == 0 -> a */
int gcd(int a, int b)
{
    if (b == 0)
        return a;
    return gcd(b, a % b);
}

/* WORK AFTER THE CALL  -> output is in reverse order of the calls.
 * WORK BEFORE THE CALL -> output is in order of the calls.            */
void print_up(int n)        /* prints 1 2 3 ... n */
{
    if (n == 0)
        return;
    print_up(n - 1);        /* go deeper first */
    printf("%d ", n);       /* print while unwinding */
}

void print_down(int n)      /* prints n ... 3 2 1 */
{
    if (n == 0)
        return;
    printf("%d ", n);       /* print while going down */
    print_down(n - 1);
}

/* Swap outer characters, then solve the smaller inner string */
void reverse_string(char s[], int left, int right)
{
    if (left >= right)
        return;
    char tmp = s[left];
    s[left]  = s[right];
    s[right] = tmp;
    reverse_string(s, left + 1, right - 1);
}

/* Palindrome: outer chars must match AND the inside must be a palindrome */
int is_palindrome(const char s[], int left, int right)
{
    if (left >= right)
        return 1;
    if (s[left] != s[right])
        return 0;
    return is_palindrome(s, left + 1, right - 1);
}

/* Look at the middle, then search only the half that can contain the key.
 * Time: O(log n). */
int binary_search(int arr[], int low, int high, int key)
{
    if (low > high)
        return -1;                          /* BASE CASE: not found */
    int mid = low + (high - low) / 2;       /* safe against overflow */
    if (arr[mid] == key)
        return mid;                         /* BASE CASE: found */
    if (key < arr[mid])
        return binary_search(arr, low, mid - 1, key);
    return binary_search(arr, mid + 1, high, key);
}

/* To move n disks from A to C using B:
 *   1. move n-1 disks   A -> B   (using C)
 *   2. move the biggest A -> C
 *   3. move n-1 disks   B -> C   (using A)
 * Total moves: 2^n - 1 */
void hanoi(int n, char from, char to, char via)
{
    if (n == 0)
        return;
    hanoi(n - 1, from, via, to);
    hanoi_moves++;
    printf("   Move disk %d: %c -> %c\n", n, from, to);
    hanoi(n - 1, via, to, from);
}

/* TAIL RECURSION: the recursive call is the LAST thing done; no work remains
 * afterwards. The running result travels in the 'acc' parameter. Some
 * compilers (gcc -O2) turn this into a loop, saving stack space. */
long long factorial_tail(int n, long long acc)
{
    if (n <= 1)
        return acc;
    return factorial_tail(n - 1, n * acc);
}

/*
 *  QUICK REVISION NOTES
 *  - Always write the base case FIRST and make sure each call moves toward it.
 *  - Each call uses stack memory: very deep recursion (~100,000 levels)
 *    crashes with a stack overflow.
 *  - Recursion vs loops: recursion is cleaner for trees, divide-and-conquer
 *    and backtracking; loops are faster and lighter for simple repetition.
 *  - Overlapping subproblems (like fib) -> add memoisation (dynamic
 *    programming idea).
 *
 *  PRACTICE
 *  1. Write sum of first n natural numbers recursively.
 *  2. Convert a decimal to binary recursively.
 *  3. Count occurrences of a character in a string recursively.
 *  4. Print all subsets of {1,2,3} (a first taste of backtracking).
 *  5. Trace factorial(4) on paper, drawing each stack frame.
 */
