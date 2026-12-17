#include <stdio.h>
#include <stdlib.h>
#include "tensor.h"

tensor* create_tensor(size_t ndim, size_t* shape, float* fill_value){
    if (ndim == 0) return NULL;
    if (shape == NULL) return NULL;

    tensor* t = (tensor*) malloc(sizeof(tensor));
    if(!t) return NULL;
    size_t* shape_tensor = (size_t*) malloc(sizeof(size_t) * ndim);
    if(!shape_tensor){
        free(t);
        return NULL;
    };

    int num_pos = 1;
    
    for(int i = 0; i<ndim ; i++){
        num_pos*=shape[i];
        shape_tensor[i] = shape[i];
    }
    
    size_t* strides = (size_t*) malloc(sizeof(size_t) * ndim);
    if(!strides){
        free(t);
        free(shape_tensor);
        return NULL;
    };

    for(int i = ndim-1 ; i>=0 ; i--){
        if (i==ndim-1) strides[i] = 1;
        else strides[i] = strides[i+1] * shape[i+1];
    }
    
    float* data = (float*) malloc(sizeof(float) * num_pos);
    if(!data){
        free(t);
        free(shape_tensor);
        free(strides);
        return NULL;
    }

    t->initialized = false;
    if(fill_value) {
        for(int i = 0; i<num_pos ; i++) data[i] = *fill_value;
        t->initialized = true;
    }

    t->ndim = ndim;
    t->shape = shape_tensor;
    t->owns_data = true;
    t->data = data;
    t->len_data = num_pos;
    t->strides = strides;

    return t;
}

void free_tensor(tensor* t){
    if (t==NULL) return;
    if (t->data != NULL) free(t->data);
    if (t->shape != NULL) free(t->shape);
    if (t->strides != NULL) free(t->strides);
    free(t);
}