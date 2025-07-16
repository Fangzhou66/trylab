.globl relu

.text
# ==============================================================================
# FUNCTION: Performs an inplace element-wise ReLU on an array of ints
# Arguments:
#   a0 (int*) is the pointer to the array
#   a1 (int)  is the # of elements in the array
# Returns:
#   None
# Exceptions:
#   - If the length of the array is less than 1,
#     this function terminates the program with error code 36
# ==============================================================================
relu:
    # Prologue
    # Check if array length is less than 1
    li t0, 1
    blt a1, t0, error
    
    # Initialize loop counter
    li t1, 0

loop_start:
    # Check if we've processed all elements
    beq t1, a1, loop_end
    
    # Calculate address of current element
    slli t2, t1, 2      # t2 = t1 * 4 (multiply by 4 for word size)
    add t3, a0, t2      # t3 = base address + offset
    
    # Load current element
    lw t4, 0(t3)
    
    # Check if element is negative
    bge t4, zero, loop_continue
    
    # Set negative element to 0
    sw zero, 0(t3)

loop_continue:
    # Increment counter
    addi t1, t1, 1
    j loop_start

loop_end:
    # Epilogue
    jr ra
    
error:
    li a0, 36
    j exit
