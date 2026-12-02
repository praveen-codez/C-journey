#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

typedef struct{
    void * data;
    size_t length;
    size_t capacity;
    size_t size;
} generic_vector;

void vector_init(generic_vector * v, size_t size_elem){
    if(v == NULL || size_elem == 0) return;

    v->data = NULL;
    v->size = size_elem;
    v->length = 0;
    v->capacity = 0;
}

void vector_free(generic_vector * v){
    if(v == NULL) return;
    
    free(v->data);
    v->data = NULL;
    v->length = 0;
    v->capacity = 0;

}

bool vector_push(generic_vector * v, void * elem){
    if(v == NULL || elem == NULL) return false;

    if(v->capacity == v->length){
        size_t new_cap = (v->capacity == 0) ? 4 : v->capacity * 2;
        void * new_data = realloc(v->data, new_cap * v->size);

        if(new_data == NULL) return false;

        v->capacity = new_cap;
        v->data = new_data;
    }

    void * dest = (char *)v->data + (v->length * v->size);

    memcpy(dest, elem, v->size);

    v->length++;

    return true;

}

bool vector_pop(generic_vector * v, void * out){
    if(v == NULL || v->length == 0) return false;

    v->length--;

    if(out != NULL){
        void * src = (char *)v->data + (v->length * v->size);
        memcpy(out, src, v->size);
    }
    return true;
}

bool vector_get(const generic_vector *v, size_t index, void *out) {
    if (v == NULL || out == NULL || index >= v->length) {
        return false;
    }

    const void *src = (const char *)v->data + (index * v->size);
    memcpy(out, src, v->size);
    return true;
}

typedef struct {
    int id;
    double score;
} Record;

int main(){
    // 1. Test with ints (verifies C4 + growth past initial capacity of 4)
    generic_vector nums;
    vector_init(&nums, sizeof(int));

    for (int i = 1; i <= 6; i++) {
        int val = i * 10;
        vector_push(&nums, &val); // Triggers realloc when pushing the 5th element
    }

    printf("Ints (len=%zu, cap=%zu): ", nums.length, nums.capacity);
    for (size_t i = 0; i < nums.length; i++) {
        int item;
        if (vector_get(&nums, i, &item)) {
            printf("%d ", item);
        }
    }
    printf("\n");

    int popped;
    if (vector_pop(&nums, &popped)) {
        printf("Popped: %d (new len=%zu)\n", popped, nums.length);
    }

    // Out-of-bounds check
    int dummy;
    if (!vector_get(&nums, 99, &dummy)) {
        printf("Bounds check passed: index 99 rejected\n");
    }

    vector_free(&nums);

    // 2. Test with a custom struct (verifies C5 generic void* + elem_size)
    generic_vector records;
    vector_init(&records, sizeof(Record));

    Record r1 = {101, 95.5};
    Record r2 = {102, 88.0};
    vector_push(&records, &r1);
    vector_push(&records, &r2);

    Record out;
    if (vector_get(&records, 1, &out)) {
        printf("Record[1] -> id: %d, score: %.1f\n", out.id, out.score);
    }

    // Pop remaining elements (passing NULL to discard values)
    vector_pop(&records, NULL);
    vector_pop(&records, NULL);

    // Empty pop check
    if (!vector_pop(&records, &out)) {
        printf("Empty check passed: pop on empty vector rejected\n");
    }

    vector_free(&records);
    return 0;

}