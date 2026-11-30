#include <stdio.h>
#include <stdlib.h>




int main(){
    

    int a = 10;
    int b = 20;

    int * p1 = &a;
    int * p2 = &b;

    /*GIven two integers variables swap their value using pointers*/

    a = a + *p2;
    b = a - b;
    a = a - b;

    printf("%d, %d \n", a, b);

    /*swap the pointer itself*/

    p1 = &b;
    p2 = &a;

    return 0;
}