/* This palindrome check program avoids all space and non alpha-numeric characters*/

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>

bool is_palindrome(const char *s){
    int left = 0;
    int right = (int)strlen(s) - 1;

    while(left < right){
        while(left < right && !isalnum(s[left])){
            left++ ;
        }
        while(left < right && !isalnum(s[right])){
            right--;
        }

        if(tolower(s[left]) != tolower(s[right])){
            return false;
        }

        left++; right--;
    }
    return true;
}
int main(){
    char str[1024];

    printf("Enter a string: ");
    if (fgets(str, sizeof(str), stdin) == NULL) {
        return 1;
    }

    str[strcspn(str, "\n")] = '\0';

    if(is_palindrome(str)){
        printf("is pallindrome \n");
    }else{
        printf("is not pallindrom \n");
    }

    return 0;
}