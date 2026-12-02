#include<stdio.h>
//structure pointer function and array

struct Data
{
    int arr[5];
    int size;
};

void show(struct Data *p){
    int i;
    for(i=0;i<p->size;i++){
        printf("%d ",p->arr[i]);
    }
    printf("\n");
}

void doubleAll(struct Data *p){
    int i;
    for(i=0;i<p->size;i++){
        p->arr[i] = p->arr[i] * 2;
    }
}
int sum(struct Data *p){
    int i,total=0;
    for(i=0;i<p->size;i++){
        total+=p->arr[i];
    }
    return total;
}

void main()
{
    struct Data d = {{1,2,3,4,5},5};
    int x;
    show(&d);
    x = sum(&d);
    printf("\n sum before double = %d \n",x);
    doubleAll(&d);
    show(&d);
    x = sum(&d);
    printf("\n sum after double = %d",x);
    

    
}