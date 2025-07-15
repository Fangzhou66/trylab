.globl dot

.text
# =======================================================
# FUNCTION: Dot product of 2 int arrays
# Arguments:
#   a0 (int*) is the pointer to the start of arr0
#   a1 (int*) is the pointer to the start of arr1
#   a2 (int)  is the number of elements to use
#   a3 (int)  is the stride of arr0
#   a4 (int)  is the stride of arr1
# Returns:
#   a0 (int)  is the dot product of arr0 and arr1
# Exceptions:
#   - If the number of elements to use is less than 1,
#     this function terminates the program with error code 36
#   - If the stride of either array is less than 1,
#     this function terminates the program with error code 37
# =======================================================
dot:

    # Prologue
    # Check if number of elements is less than 1
    li t0, 1
    blt a2, t0, error_elements
    
    # Check if stride of arr0 is less than 1
    blt a3, t0, error_stride
    
    # Check if stride of arr1 is less than 1
    blt a4, t0, error_stride
    
    # Initialize variables
    li t0, 0            # t0 = loop counter
    li t1, 0            # t1 = accumulator (dot product result)
    li t2, 0            # t2 = arr0 offset (in elements)
    li t3, 0            # t3 = arr1 offset (in elements)

loop_start:
    # Check if we've processed all elements
    beq t0, a2, loop_end
    
    # Calculate address for arr0[offset]
    slli t4, t2, 2      # t4 = t2 * 4 (convert element offset to byte offset)
    add t4, a0, t4      # t4 = arr0 base + byte offset
    lw t5, 0(t4)        # t5 = arr0[offset]
    
    # Calculate address for arr1[offset]
    slli t4, t3, 2      # t4 = t3 * 4 (convert element offset to byte offset)
    add t4, a1, t4      # t4 = arr1 base + byte offset
    lw t6, 0(t4)        # t6 = arr1[offset]
    
    # Multiply and accumulate
    mul t4, t5, t6      # t4 = arr0[offset] * arr1[offset]
    add t1, t1, t4      # t1 += t4
    
    # Update offsets by stride
    add t2, t2, a3      # arr0 offset += stride0
    add t3, t3, a4      # arr1 offset += stride1
    
    # Increment counter
    addi t0, t0, 1
    j loop_start

loop_end:
    # Return dot product in a0
    mv a0, t1

    # Epilogue

    jr ra
    
error_elements:
    li a0, 36
    j exit
    
error_stride:
    li a0, 37
    j exit
