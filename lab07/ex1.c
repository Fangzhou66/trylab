#include <time.h>
#include <stdio.h>
#include <x86intrin.h>
#include "ex1.h"

long long int sum(int vals[NUM_ELEMS]) {
    clock_t start = clock();

    long long int sum = 0;
    for(unsigned int w = 0; w < OUTER_ITERATIONS; w++) {
        for(unsigned int i = 0; i < NUM_ELEMS; i++) {
            if(vals[i] >= 128) {
                sum += vals[i];
            }
        }
    }
    clock_t end = clock();
    printf("Time taken: %Lf s\n", (long double)(end - start) / CLOCKS_PER_SEC);
    return sum;
}

long long int sum_unrolled(int vals[NUM_ELEMS]) {
    clock_t start = clock();
    long long int sum = 0;

    for(unsigned int w = 0; w < OUTER_ITERATIONS; w++) {
        for(unsigned int i = 0; i < NUM_ELEMS / 4 * 4; i += 4) {
            if(vals[i] >= 128) sum += vals[i];
            if(vals[i + 1] >= 128) sum += vals[i + 1];
            if(vals[i + 2] >= 128) sum += vals[i + 2];
            if(vals[i + 3] >= 128) sum += vals[i + 3];
        }

        // TAIL CASE, for when NUM_ELEMS isn't a multiple of 4
        // NUM_ELEMS / 4 * 4 is the largest multiple of 4 less than NUM_ELEMS
        // Order is important, since (NUM_ELEMS / 4) effectively rounds down first
        for(unsigned int i = NUM_ELEMS / 4 * 4; i < NUM_ELEMS; i++) {
            if (vals[i] >= 128) {
                sum += vals[i];
            }
        }
    }
    clock_t end = clock();
    printf("Time taken: %Lf s\n", (long double)(end - start) / CLOCKS_PER_SEC);
    return sum;
}

long long int sum_simd(int vals[NUM_ELEMS]) {
    clock_t start = clock();
    __m128i _127 = _mm_set1_epi32(127); // This is a vector with 127s in it... Why might you need this?
    long long int result = 0; // This is where you should put your final result!
    /* DO NOT MODIFY ANYTHING ABOVE THIS LINE (in this function) */

    for(unsigned int w = 0; w < OUTER_ITERATIONS; w++) {
        /* YOUR CODE GOES HERE */
        __m128i sum_vec = _mm_setzero_si128();
        
        // Process 4 elements at a time
        for(unsigned int i = 0; i < NUM_ELEMS / 4 * 4; i += 4) {
            // Load 4 integers
            __m128i vals_vec = _mm_loadu_si128((__m128i *)(vals + i));
            
            // Compare each element with 127 (returns 0xFFFFFFFF if vals[i] > 127, else 0)
            __m128i mask = _mm_cmpgt_epi32(vals_vec, _127);
            
            // Apply mask to keep only values > 127
            __m128i masked_vals = _mm_and_si128(vals_vec, mask);
            
            // Add to sum vector
            sum_vec = _mm_add_epi32(sum_vec, masked_vals);
        }
        
        // Store sum vector to array and accumulate
        int tmp_arr[4];
        _mm_storeu_si128((__m128i *)tmp_arr, sum_vec);
        result += tmp_arr[0] + tmp_arr[1] + tmp_arr[2] + tmp_arr[3];
        
        /* Hint: you'll need a tail case. */
        // Handle remaining elements
        for(unsigned int i = NUM_ELEMS / 4 * 4; i < NUM_ELEMS; i++) {
            if(vals[i] >= 128) {
                result += vals[i];
            }
        }
    }

    /* DO NOT MODIFY ANYTHING BELOW THIS LINE (in this function) */
    clock_t end = clock();
    printf("Time taken: %Lf s\n", (long double)(end - start) / CLOCKS_PER_SEC);
    return result;
}

long long int sum_simd_unrolled(int vals[NUM_ELEMS]) {
    clock_t start = clock();
    __m128i _127 = _mm_set1_epi32(127);
    long long int result = 0;
    /* DO NOT MODIFY ANYTHING ABOVE THIS LINE (in this function) */

    for(unsigned int w = 0; w < OUTER_ITERATIONS; w++) {
        /* YOUR CODE GOES HERE */
        /* Copy your sum_simd() implementation here, and unroll it */
        __m128i sum_vec = _mm_setzero_si128();
        
        // Process 16 elements at a time (4 unrolled iterations × 4 elements each)
        for(unsigned int i = 0; i < NUM_ELEMS / 16 * 16; i += 16) {
            // First 4 elements
            __m128i vals_vec1 = _mm_loadu_si128((__m128i *)(vals + i));
            __m128i mask1 = _mm_cmpgt_epi32(vals_vec1, _127);
            __m128i masked_vals1 = _mm_and_si128(vals_vec1, mask1);
            sum_vec = _mm_add_epi32(sum_vec, masked_vals1);
            
            // Next 4 elements
            __m128i vals_vec2 = _mm_loadu_si128((__m128i *)(vals + i + 4));
            __m128i mask2 = _mm_cmpgt_epi32(vals_vec2, _127);
            __m128i masked_vals2 = _mm_and_si128(vals_vec2, mask2);
            sum_vec = _mm_add_epi32(sum_vec, masked_vals2);
            
            // Next 4 elements
            __m128i vals_vec3 = _mm_loadu_si128((__m128i *)(vals + i + 8));
            __m128i mask3 = _mm_cmpgt_epi32(vals_vec3, _127);
            __m128i masked_vals3 = _mm_and_si128(vals_vec3, mask3);
            sum_vec = _mm_add_epi32(sum_vec, masked_vals3);
            
            // Last 4 elements
            __m128i vals_vec4 = _mm_loadu_si128((__m128i *)(vals + i + 12));
            __m128i mask4 = _mm_cmpgt_epi32(vals_vec4, _127);
            __m128i masked_vals4 = _mm_and_si128(vals_vec4, mask4);
            sum_vec = _mm_add_epi32(sum_vec, masked_vals4);
        }
        
        // Store sum vector to array and accumulate
        int tmp_arr[4];
        _mm_storeu_si128((__m128i *)tmp_arr, sum_vec);
        result += tmp_arr[0] + tmp_arr[1] + tmp_arr[2] + tmp_arr[3];
        
        /* Hint: you'll need 1 or maybe 2 tail cases here. */
        // Handle remaining elements that don't fit in groups of 16
        for(unsigned int i = NUM_ELEMS / 16 * 16; i < NUM_ELEMS; i++) {
            if(vals[i] >= 128) {
                result += vals[i];
            }
        }
    }

    /* DO NOT MODIFY ANYTHING BELOW THIS LINE (in this function) */
    clock_t end = clock();
    printf("Time taken: %Lf s\n", (long double)(end - start) / CLOCKS_PER_SEC);
    return result;
}
