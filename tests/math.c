#include "../src/math/tensor.h"
#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <math.h>

bool are_strides_equal(size_t* s1, size_t len_s1, size_t* s2, size_t len_s2){
    if(len_s1 != len_s2) return false;
    for (int i=0; i<len_s1 ; i++){
        if (s1[i]!=s2[i]) return false;
    }
    return true;
}

bool is_correctly_filled(float* data, size_t len_data, float* fill_value){
    for (int i=0; i<len_data ; i++){
        if (data[i] != *fill_value) return false;
    }
    return true;
}

void test_tensors(){
    float fill1 = 0;
    float fill2 = 1.2;
    float fill3 = -1.2;

    size_t shape_t1[1] = {3};
    size_t shape_t2[2] = {3,3};
    size_t shape_t3[3] = {1,4,7};
    size_t shape_t4[3] = {3,3,3};

    // Testeo que no haya error al crear
    tensor* t1 = create_tensor(1, shape_t1, &fill1);
    assert(t1!=NULL);
    tensor* t2 = create_tensor(2, shape_t2, &fill2);
    assert(t2!=NULL);
    tensor* t3 = create_tensor(3, shape_t3, &fill3);
    assert(t3!=NULL);
    tensor* t4 = create_tensor(3, shape_t4, NULL);
    assert(t4!=NULL);

    int num_elems_t1 = 3;
    int num_elems_t2 = 3*3;
    int num_elems_t3 = 1*4*7;
    int num_elems_t4 = 3*3*3;
    size_t strides_t1[1] = {1};
    size_t strides_t2[2] = {3, 1};
    size_t strides_t3[3] = {28, 7, 1};
    size_t strides_t4[3] = {9, 3, 1};

    assert(t1->len_data == num_elems_t1); // Testeo numero de elementos
    assert(t2->len_data == num_elems_t2);
    assert(t3->len_data == num_elems_t3);
    assert(t4->len_data == num_elems_t4);

    assert(are_strides_equal(t1->strides, t1->ndim, strides_t1, 1)); // Testeo strides
    assert(are_strides_equal(t2->strides, t2->ndim, strides_t2, 2));
    assert(are_strides_equal(t3->strides, t3->ndim, strides_t3, 3));
    assert(are_strides_equal(t4->strides, t4->ndim, strides_t4, 3));

    assert(t1->initialized == true && is_correctly_filled(t1->data, t1->len_data, &fill1)); // Testeo fill value
    assert(t2->initialized == true && is_correctly_filled(t2->data, t2->len_data, &fill2));
    assert(t3->initialized == true && is_correctly_filled(t3->data, t3->len_data, &fill3));
    assert(t4->initialized == false);

    assert(t1->owns_data == true); // Testeo owns_data
    assert(t2->owns_data == true);
    assert(t3->owns_data == true);
    assert(t4->owns_data == true);

    free_tensor(t1); // Pruebo liberar
    free_tensor(t2);
    free_tensor(t3);

    tensor* t5 = create_tensor(0, shape_t1, &fill1); // NDIM==0
    assert(t5==NULL);
    
    tensor* t6 = create_tensor(1, NULL, &fill1); // NDIM!=0 y shape==NULL
    assert(t6==NULL);

    free(t4->data); // fuerzo a que no haya data y testeo liberación
    t4->data = NULL;
    free_tensor(t4);
}
