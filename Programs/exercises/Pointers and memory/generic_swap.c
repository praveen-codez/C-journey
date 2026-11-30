#include <stdio.h>
#include <string.h>

typedef struct {
    int id;
    double score;
} Student;

void swap(void *a, void *b, size_t size) {
    if (a == b || size == 0) return;

    unsigned char temp[size];
    
    memcpy(temp, a, size);
    memcpy(a, b, size);
    memcpy(b, temp, size);
}

int main(void) {
    // 1. Swapping ints
    int x = 10, y = 20;
    swap(&x, &y, sizeof(int));
    printf("ints: x = %d, y = %d\n", x, y);

    // 2. Swapping structs
    Student s1 = {101, 88.5};
    Student s2 = {202, 95.0};
    swap(&s1, &s2, sizeof(Student));
    printf("s1: {id=%d, score=%.1f}, s2: {id=%d, score=%.1f}\n",
           s1.id, s1.score, s2.id, s2.score);

    // 3. Swapping pointers (replaces C1's int** swap!)
    const char *str1 = "Hello";
    const char *str2 = "World";
    swap(&str1, &str2, sizeof(const char *));
    printf("strings: str1 = %s, str2 = %s\n", str1, str2);

    return 0;
}