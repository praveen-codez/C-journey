#include <stdio.h>
#include <string.h>

typedef struct{
    int id;
    double score;
} Student;

void swap(void * a, void * b, size_t size){
    if(a == b || size == 0) return;

    unsigned temp[size];
    memcpy(temp, a, size);
    memcpy(a, b, size);
    memcpy(b, temp, size);

    return;

}

void generic_sort(void * base, size_t n, size_t size, int (*comp)(const void * a, const void * b)){
    for(size_t i = 0; i < n-1; i++){
        for(size_t j = 0; j < n-i-1; j++){
            void *curr = (char *)base + j*size;
            void *next = (char *)base + j*size;

            if(comp(curr, next) == 1){
                swap(curr, next, size);
            }
        }
    }
}

int compare_ints(const void *a, const void *b) {
    int val1 = *(const int *)a;
    int val2 = *(const int *)b;
    return (val1 > val2) - (val1 < val2);
}


int compare_float(const void *a, const void *b){
    float val1 = *(const float *)a;
    float val2 = *(const float *)b;

    return  (val1 > val2) - (val1 < val2);
}

int compare_chars(const void *a, const void *b){
    float val1 = *(const char *)a;
    float val2 = *(const char *)b;

    return (val1 > val2) - (val1 < val2);
}

int compare_students(const void *a, const void *b){
    const Student * val1 = (const Student *)a;
    const Student * val2 = (const Student *)b;

    return (val1->score > val2->score) - (val1->score < val2->score);
}

int main(){
    char letters[] = {'d', 'a', 'c', 'b'};
    Student class[] = {{1, 85.0}, {2, 92.5}, {3, 70.0}};

    // The exact same sort() function handles both without any changes:
    generic_sort(letters, 4, sizeof(char), compare_chars);
    generic_sort(class, 3, sizeof(Student), compare_students);

    return 0;
}