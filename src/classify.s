.globl classify

.text
# =====================================
# COMMAND LINE ARGUMENTS
# =====================================
# Args:
#   a0 (int)        argc
#   a1 (char**)     argv
#   a1[1] (char*)   pointer to the filepath string of m0
#   a1[2] (char*)   pointer to the filepath string of m1
#   a1[3] (char*)   pointer to the filepath string of input matrix
#   a1[4] (char*)   pointer to the filepath string of output file
#   a2 (int)        silent mode, if this is 1, you should not print
#                   anything. Otherwise, you should print the
#                   classification and a newline.
# Returns:
#   a0 (int)        Classification
# Exceptions:
#   - If there are an incorrect number of command line args,
#     this function terminates the program with exit code 31
#   - If malloc fails, this function terminates the program with exit code 26
#
# Usage:
#   main.s <M0_PATH> <M1_PATH> <INPUT_PATH> <OUTPUT_PATH>
classify:
    # Prologue
    addi sp, sp, -64
    sw ra, 0(sp)
    sw s0, 4(sp)
    sw s1, 8(sp)
    sw s2, 12(sp)
    sw s3, 16(sp)
    sw s4, 20(sp)
    sw s5, 24(sp)
    sw s6, 28(sp)
    sw s7, 32(sp)
    sw s8, 36(sp)
    sw s9, 40(sp)
    sw s10, 44(sp)
    sw s11, 48(sp)
    
    # Check argc
    li t0, 5
    bne a0, t0, error_args
    
    # Save arguments
    mv s0, a1    # argv
    mv s1, a2    # silent mode
    
    # Allocate space for dimension pointers
    li a0, 24    # 6 integers (2 for each matrix)
    jal malloc
    beqz a0, error_malloc
    mv s2, a0    # s2 = pointer to dimension storage
    
    # Setup dimension pointers
    # m0: rows at s2+0, cols at s2+4
    # m1: rows at s2+8, cols at s2+12
    # input: rows at s2+16, cols at s2+20
    
    # Read pretrained m0
    lw a0, 4(s0)     # argv[1] - m0 filepath
    mv a1, s2        # pointer to m0 rows
    addi a2, s2, 4   # pointer to m0 cols
    jal read_matrix
    mv s3, a0        # s3 = m0 matrix pointer
    
    # Read pretrained m1
    lw a0, 8(s0)     # argv[2] - m1 filepath
    addi a1, s2, 8   # pointer to m1 rows
    addi a2, s2, 12  # pointer to m1 cols
    jal read_matrix
    mv s4, a0        # s4 = m1 matrix pointer
    
    # Read input matrix
    lw a0, 12(s0)    # argv[3] - input filepath
    addi a1, s2, 16  # pointer to input rows
    addi a2, s2, 20  # pointer to input cols
    jal read_matrix
    mv s5, a0        # s5 = input matrix pointer
    
    # Load dimensions
    lw s6, 0(s2)     # m0 rows
    lw s7, 4(s2)     # m0 cols
    lw s8, 8(s2)     # m1 rows
    lw s9, 12(s2)    # m1 cols
    lw s10, 16(s2)   # input rows
    lw s11, 20(s2)   # input cols
    
    # Allocate space for h = matmul(m0, input)
    # h dimensions: m0_rows x input_cols
    mul t0, s6, s11  # m0_rows * input_cols
    slli a0, t0, 2   # multiply by 4 for bytes
    jal malloc
    beqz a0, error_malloc
    sw a0, 52(sp)    # save h pointer on stack
    
    # Compute h = matmul(m0, input)
    mv a0, s3        # m0 pointer
    mv a1, s6        # m0 rows
    mv a2, s7        # m0 cols
    mv a3, s5        # input pointer
    mv a4, s10       # input rows
    mv a5, s11       # input cols
    lw a6, 52(sp)    # h pointer
    jal matmul
    
    # Compute h = relu(h)
    lw a0, 52(sp)    # h pointer
    mul a1, s6, s11  # number of elements in h
    jal relu
    
    # Allocate space for o = matmul(m1, h)
    # o dimensions: m1_rows x h_cols (which is input_cols)
    mul t0, s8, s11  # m1_rows * input_cols
    slli a0, t0, 2   # multiply by 4 for bytes
    jal malloc
    beqz a0, error_malloc
    sw a0, 56(sp)    # save o pointer on stack
    
    # Compute o = matmul(m1, h)
    mv a0, s4        # m1 pointer
    mv a1, s8        # m1 rows
    mv a2, s9        # m1 cols
    lw a3, 52(sp)    # h pointer
    mv a4, s6        # h rows (m0_rows)
    mv a5, s11       # h cols (input_cols)
    lw a6, 56(sp)    # o pointer
    jal matmul
    
    # Write output matrix o
    lw a0, 16(s0)    # argv[4] - output filepath
    lw a1, 56(sp)    # o pointer
    mv a2, s8        # o rows (m1_rows)
    mv a3, s11       # o cols (input_cols)
    jal write_matrix
    
    # Save o pointer and dimensions for argmax
    lw s0, 56(sp)    # o pointer
    mul s7, s8, s11  # total elements in o
    
    # Compute argmax(o)
    mv a0, s0        # o pointer
    mv a1, s7        # number of elements
    jal argmax
    mv s8, a0        # save argmax result
    
    # If enabled, print argmax(o) and newline
    bnez s1, skip_print
    mv a0, s8
    jal print_int
    li a0, '\n'
    jal print_char
skip_print:
    
    # Free allocated memory
    mv a0, s2
    jal free         # free dimension storage
    
    mv a0, s3
    jal free         # free m0
    
    mv a0, s4
    jal free         # free m1
    
    mv a0, s5
    jal free         # free input
    
    lw a0, 52(sp)
    jal free         # free h
    
    mv a0, s0
    jal free         # free o
    
    # Return argmax result
    mv a0, s8

    # Epilogue
    lw ra, 0(sp)
    lw s0, 4(sp)
    lw s1, 8(sp)
    lw s2, 12(sp)
    lw s3, 16(sp)
    lw s4, 20(sp)
    lw s5, 24(sp)
    lw s6, 28(sp)
    lw s7, 32(sp)
    lw s8, 36(sp)
    lw s9, 40(sp)
    lw s10, 44(sp)
    lw s11, 48(sp)
    addi sp, sp, 64

    jr ra

error_args:
    li a0, 31
    j exit

error_malloc:
    li a0, 26
    j exit
