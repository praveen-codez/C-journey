#include <stdio.h>
#include <string.h>
#include <stdlib.h>


char * my_itoa(long long int i){
    // -123
    int is_neg = i < 0; // 1
    unsigned long long int mag = is_neg ? (0 - (unsigned long long int)i) : ((unsigned long long int)i);
    // 123

    unsigned long long int temp = mag; // 123
    int len = is_neg ? 1 : 0; // 1

    do{
        len++;
        temp = temp / 10;

    }while (temp > 0);

    // 4

    char * a = malloc(len + 1);
    if (a == NULL){ return NULL;}
    
    a[len] == '\0';
    // * * * * \0

    for(int i = len-1; i >= 0; i--){
        if (mag == 0){break;}

        a[i] = (char)((mag % 10) + '0');
        mag = mag / 10;
    }

    if (is_neg){a[0] = '-';}

    return a;


}

int main(){
    long long int number;
    scanf("%lld", number);

    char *str = my_itoa(number);

    printf("%s", str);

    return 0;
}