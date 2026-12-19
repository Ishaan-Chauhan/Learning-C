/*
 * ============================================================================
 *  FILE        : 02_structures_revision.c
 *  TOPIC       : Structures in C (revision)
 *  COMPILE     : gcc 02_structures_revision.c -o structures
 *  RUN         : ./structures   (Windows: structures.exe)
 * ============================================================================
 *
 *  WHAT IS A STRUCTURE?
 *  A user-defined data type that groups variables of DIFFERENT types under
 *  one name. An array holds many values of the SAME type; a struct holds
 *  related values of ANY type (e.g. a student: name, roll no, marks).
 *
 *  SYNTAX
 *      struct Tag {
 *          type member1;
 *          type member2;
 *      };
 *      struct Tag variable;
 *
 *  ACCESS OPERATORS
 *      variable.member        -> when you have the struct itself
 *      pointer->member        -> when you have a pointer to the struct
 *                                (same as (*pointer).member)
 *
 *  TOPICS COVERED IN THIS FILE
 *    1. Defining a struct and creating variables
 *    2. Initialisation (in order and designated)
 *    3. typedef to avoid writing "struct" every time
 *    4. Taking input into a struct
 *    5. Array of structures
 *    6. Nested structures
 *    7. Passing a struct to a function (by value and by pointer)
 *    8. Returning a struct from a function
 *    9. Pointer to a struct and the -> operator
 *   10. Struct size and padding, plus union and enum as quick extras
 * ============================================================================
 */

#include <stdio.h>
#include <string.h>

/* ------------------------- 1 and 3. DEFINITIONS --------------------------- */

/* Nested struct: a Date will live INSIDE a Student (topic 6) */
typedef struct {
    int day;
    int month;
    int year;
} Date;

/* typedef lets us write "Student" instead of "struct Student" */
typedef struct {
    int    roll;
    char   name[30];     /* strings inside structs are char arrays */
    float  marks;
    Date   dob;          /* nested structure */
} Student;

/* enum: named integer constants, handy for categories */
typedef enum { FAIL, PASS, DISTINCTION } Grade;

/* union: all members SHARE the same memory (only one valid at a time) */
typedef union {
    int   i;
    float f;
} Number;

/* ------------------------- FUNCTION PROTOTYPES ---------------------------- */
void    print_student(Student s);              /* by value   : gets a copy   */
void    give_bonus(Student *s, float bonus);   /* by pointer : edits original */
Student make_student(int roll, const char *name, float marks,
                     int d, int m, int y);     /* returns a struct */
Grade   get_grade(const Student *s);
void    print_all(Student arr[], int n);
int     find_topper(Student arr[], int n);

/* =============================== MAIN ==================================== */
int main(void)
{
    /* ---- 2. Initialisation ---- */
    printf("1/2. DEFINE AND INITIALISE\n");
    Student s1 = {101, "Aarav", 78.5f, {14, 8, 2007}};   /* in member order */

    Student s2 = {                                       /* designated: any order */
        .name  = "Diya",
        .roll  = 102,
        .marks = 91.0f,
        .dob   = {.day = 3, .month = 1, .year = 2007}
    };

    printf("   s1.name = %s, s1.marks = %.1f\n", s1.name, s1.marks);
    printf("   s2.name = %s, s2.marks = %.1f\n\n", s2.name, s2.marks);

    /* ---- Modifying members. Strings need strcpy, NOT = ---- */
    s1.marks = 80.0f;
    strcpy(s1.name, "Aarav Sharma");     /* s1.name = "..." would be an ERROR */

    /* ---- 4. Taking input (shown as a comment so the demo runs unattended) ----
     *   Student s;
     *   scanf("%d", &s.roll);
     *   scanf(" %29[^\n]", s.name);     // read a line, max 29 chars
     *   scanf("%f", &s.marks);
     * (arrays like s.name need no & because the name is already an address)
     */

    /* ---- 6. Nested access ---- */
    printf("6. NESTED STRUCT\n");
    printf("   %s was born on %02d/%02d/%d\n\n",
           s1.name, s1.dob.day, s1.dob.month, s1.dob.year);

    /* ---- 7. Pass to function ---- */
    printf("7. PASS TO FUNCTION\n");
    print_student(s1);

    printf("   Calling give_bonus(&s1, 5) ...\n");
    give_bonus(&s1, 5.0f);
    printf("   s1.marks is now %.1f (original changed through pointer)\n\n",
           s1.marks);

    /* ---- 8. Returning a struct ---- */
    printf("8. RETURN A STRUCT\n");
    Student s3 = make_student(103, "Kabir", 55.0f, 21, 11, 2006);
    print_student(s3);
    printf("\n");

    /* ---- 5. Array of structures ---- */
    printf("5. ARRAY OF STRUCTURES\n");
    Student batch[3] = { s1, s2, s3 };    /* struct assignment copies all members */
    int n = sizeof(batch) / sizeof(batch[0]);
    print_all(batch, n);

    int t = find_topper(batch, n);
    printf("   Topper: %s with %.1f\n\n", batch[t].name, batch[t].marks);

    /* ---- 9. Pointer to struct ---- */
    printf("9. POINTER TO STRUCT\n");
    Student *p = &batch[1];
    printf("   p->name = %s\n", p->name);          /* same as (*p).name */
    printf("   p->dob.year = %d\n", p->dob.year);
    p->marks += 2;                                  /* edits batch[1] */
    printf("   batch[1].marks after p->marks += 2 : %.1f\n\n", batch[1].marks);

    /* ---- enum usage ---- */
    printf("   Grades: ");
    for (int i = 0; i < n; i++) {
        Grade g = get_grade(&batch[i]);
        printf("%s=%s  ", batch[i].name,
               g == DISTINCTION ? "Distinction" : g == PASS ? "Pass" : "Fail");
    }
    printf("\n\n");

    /* ---- 10. Size, padding, union ---- */
    printf("10. SIZE, PADDING AND UNION\n");
    printf("   sizeof(Date)    = %zu bytes\n", sizeof(Date));
    printf("   sizeof(Student) = %zu bytes (may be more than the sum of members:\n"
           "                     the compiler adds PADDING for alignment)\n",
           sizeof(Student));

    Number num;
    num.i = 65;
    printf("   union: num.i = %d\n", num.i);
    num.f = 3.14f;      /* overwrites the same memory */
    printf("   union: num.f = %.2f (num.i is now garbage: %d)\n",
           num.f, num.i);
    printf("   sizeof(Number)  = %zu (size of the largest member)\n", sizeof(Number));

    return 0;
}

/* ========================== FUNCTION DEFINITIONS ========================= */

/* Passing by value copies the WHOLE struct. Fine for small ones, wasteful
 * for big ones. */
void print_student(Student s)
{
    printf("   [Roll %d] %-14s Marks: %5.1f  DOB: %02d/%02d/%d\n",
           s.roll, s.name, s.marks, s.dob.day, s.dob.month, s.dob.year);
}

/* Pass a pointer so the function can modify the original and avoid a copy. */
void give_bonus(Student *s, float bonus)
{
    s->marks += bonus;
    if (s->marks > 100.0f)
        s->marks = 100.0f;
}

/* A function can build a struct and return it (copied back to the caller). */
Student make_student(int roll, const char *name, float marks,
                     int d, int m, int y)
{
    Student s;
    s.roll = roll;
    strncpy(s.name, name, sizeof(s.name) - 1);
    s.name[sizeof(s.name) - 1] = '\0';          /* make sure it is terminated */
    s.marks = marks;
    s.dob.day = d;
    s.dob.month = m;
    s.dob.year = y;
    return s;
}

/* "const" promises not to modify the struct: good habit for read-only access */
Grade get_grade(const Student *s)
{
    if (s->marks >= 85) return DISTINCTION;
    if (s->marks >= 40) return PASS;
    return FAIL;
}

void print_all(Student arr[], int n)
{
    for (int i = 0; i < n; i++)
        print_student(arr[i]);
}

/* Returns the INDEX of the student with the highest marks */
int find_topper(Student arr[], int n)
{
    int best = 0;
    for (int i = 1; i < n; i++)
        if (arr[i].marks > arr[best].marks)
            best = i;
    return best;
}

/*
 *  QUICK REVISION NOTES
 *  - struct groups different types; array groups the same type.
 *  - Use '.' with a variable, '->' with a pointer.
 *  - Strings in structs: use strcpy/strncpy, never '='.
 *  - Struct assignment (a = b) copies every member, including arrays inside.
 *  - Passing by pointer is faster and lets you modify the original.
 *  - Padding means sizeof(struct) >= sum of member sizes.
 *  - union shares memory; enum gives names to integer constants.
 *
 *  PRACTICE
 *  1. Add a Book struct (title, author, price) and sort an array by price.
 *  2. Write a function that returns the average marks of Student arr[].
 *  3. Make a Point struct and a function computing distance between two points.
 */
