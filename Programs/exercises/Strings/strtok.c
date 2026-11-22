#include <stdio.h>
#include <string.h>


char * my_strtok(char * str, const char * delim){
    static char * next_token = NULL;

    if (delim == NULL || delim[0] == '\0') {
        return NULL;
    }
    char delim_ch = delim[0];

    if(str != NULL){
        next_token = str;
    }

    if(next_token == NULL || *next_token == '\0'){
        next_token = NULL;
        return NULL;
    }

    while(*next_token != '\0' && *next_token == delim_ch){
        next_token++;
    }

    if (*next_token == '\0') {
        next_token = NULL;
        return NULL;
    }

    char * curr_token = next_token;
    
    while(*next_token != '\0' && *next_token != delim_ch){
        next_token++;
    }

    if(*next_token != '\0'){
        *next_token = '\0';
        next_token++;
    }
    
    return curr_token;
}

int main(){
    char str[256];
    printf("Enter a string: ");
    if(fgets(str, sizeof(str), stdin) == NULL){
        return 1;
    }
    
    char * token = my_strtok(str, ",");

    while (token != NULL) {
        printf("%s\n", token);
        token = my_strtok(NULL, ",");
    }
    
    return 0;

    
}