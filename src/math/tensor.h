#ifndef TENSOR_H
#define TENSOR_H

#include <stdio.h>
#include <stddef.h>
#include <stdbool.h>

typedef struct {
    float* data;
    size_t* shape;
    size_t* strides;
    size_t ndim;
    bool owns_data;
    size_t len_data;
    bool initialized;
} tensor;

tensor* create_tensor(size_t ndim, size_t* shape, float* fill_value);
void free_tensor(tensor* t);

#endif