#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>


int my_atoi(char * a){
    if(a == NULL){return 0;}

    while(isspace((unsigned char)*a)){
        a++;
    }

    int sign = 1;
    if(*a == '-' || *a == '+'){
        if(*a == '-'){
            sign = -1;
        }
        a++;
    }

    long long result = 0;

    while(isdigit((unsigned char)*a)){
        int digit = *a - '0';

        if(sign == 1){
            if(result > (INT_MAX - digit) / 10){
                return INT_MAX;
            }
        }
        else {
            if (result > (-(long long)INT_MIN - digit) / 10){
                return INT_MIN;
            }
        }

        result = result*10 + digit;
        a++;

    }

    return (int)(sign * result);

}

int main(){
    char str[100];

    if(fgets(str, sizeof(str), stdin) != NULL) {
        str[strcspn(str, "\n")] = '\0';
    }

    printf("ascii to integer of provided string: %d\n", my_atoi(str));

    return 0;
}