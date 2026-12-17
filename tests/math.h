#ifndef MATH_H
#define MATH_H

#include "../src/math/tensor.h"
#include <assert.h>
#include <stdbool.h>

bool are_strides_equal(size_t* s1, size_t len_s1, size_t* s2, size_t len_s2);

bool is_correctly_filled(float* data, size_t len_data, float* fill_value);

void test_tensors();

#endif