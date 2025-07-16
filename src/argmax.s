.globl argmax

.text
# =================================================================
# FUNCTION: Given a int array, return the index of the largest
#   element. If there are multiple, return the one
#   with the smallest index.
# Arguments:
#   a0 (int*) is the pointer to the start of the array
#   a1 (int)  is the # of elements in the array
# Returns:
#   a0 (int)  is the first index of the largest element
# Exceptions:
#   - If the length of the array is less than 1,
#     this function terminates the program with error code 36
# =================================================================
argmax:
    # Prologue
    # Check if array length is less than 1
    li t0, 1
    blt a1, t0, error
    
    # Initialize variables
    li t0, 0            # t0 = current index
    li t1, 0            # t1 = max_index (start with index 0)
    lw t2, 0(a0)        # t2 = max_value (start with first element)

loop_start:
    # Check if we've processed all elements
    beq t0, a1, loop_end
    
    # Calculate address of current element
    slli t3, t0, 2      # t3 = t0 * 4 (multiply by 4 for word size)
    add t4, a0, t3      # t4 = base address + offset
    
    # Load current element
    lw t5, 0(t4)
    
    # Compare with current max
    ble t5, t2, loop_continue
    
    # Update max value and index
    mv t2, t5           # t2 = new max value
    mv t1, t0           # t1 = new max index

loop_continue:
    # Increment index
    addi t0, t0, 1
    j loop_start

loop_end:
    # Epilogue
    # Return max index in a0
    mv a0, t1
    jr ra
    
error:
    li a0, 36
    j exit
