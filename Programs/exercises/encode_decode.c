#include <stdio.h>
#include <string.h>
#include <stdlib.h>


char * encode(char * str){

    if(str == NULL || *str == '\0' || *str == '\n'){
        return NULL;
    }

    size_t len = strlen(str);

    char *result = malloc(len * 2 + 1);

    if(result == NULL){return NULL;}

    char * res_tmp = result;
    char * tmp = str;

    char curr_char = *tmp++;
    int curr_count = 1;

    while(*tmp != '\0' && *tmp != '\n'){
        if(*tmp == curr_char){
            curr_count++;
            tmp++;
        }
        else{
            *res_tmp = curr_char;
            res_tmp++;
            *res_tmp = (curr_count < 10) ? (char)(curr_count + '0') : '?';
            res_tmp++;
        }
    }

    *res_tmp++ = curr_char;
    *res_tmp++ = (curr_count < 10) ? (char)(curr_count + '0') : '?';
    *res_tmp = '\0';

    return result;

}

int main(){
    char buff[256];
    if(fgets(buff, sizeof(buff), stdin) == NULL){
        return 1;
    }

    char *encoded = encode(buff);
    if(encoded == NULL){
        printf("Check if the input is valid or program failure");
        return 1;
    }

    printf("%s\n", encoded);
    free(encoded);

    return 0;
}