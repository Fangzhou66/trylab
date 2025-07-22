.globl matmul

.text
# =======================================================
# FUNCTION: Matrix Multiplication of 2 integer matrices
#   d = matmul(m0, m1)
# Arguments:
#   a0 (int*)  is the pointer to the start of m0
#   a1 (int)   is the # of rows (height) of m0
#   a2 (int)   is the # of columns (width) of m0
#   a3 (int*)  is the pointer to the start of m1
#   a4 (int)   is the # of rows (height) of m1
#   a5 (int)   is the # of columns (width) of m1
#   a6 (int*)  is the pointer to the the start of d
# Returns:
#   None (void), sets d = matmul(m0, m1)
# Exceptions:
#   Make sure to check in top to bottom order!
#   - If the dimensions of m0 do not make sense,
#     this function terminates the program with exit code 38
#   - If the dimensions of m1 do not make sense,
#     this function terminates the program with exit code 38
#   - If the dimensions of m0 and m1 don't match,
#     this function terminates the program with exit code 38
# =======================================================
matmul:

    # Error checks
    li t0, 1
    blt a1, t0, error_dim      # Check if m0 rows < 1
    blt a2, t0, error_dim      # Check if m0 cols < 1
    blt a4, t0, error_dim      # Check if m1 rows < 1
    blt a5, t0, error_dim      # Check if m1 cols < 1
    bne a2, a4, error_dim      # Check if m0 cols != m1 rows

    # Prologue
    addi sp, sp, -40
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
    
    # Save arguments
    mv s0, a0   # m0 pointer
    mv s1, a1   # m0 rows
    mv s2, a2   # m0 cols
    mv s3, a3   # m1 pointer
    mv s4, a4   # m1 rows
    mv s5, a5   # m1 cols
    mv s6, a6   # output matrix pointer
    
    # Initialize outer loop counter (i = 0)
    li s7, 0    # i = 0

outer_loop_start:
    # Check if i >= m0_rows
    bge s7, s1, outer_loop_end
    
    # Initialize inner loop counter (j = 0)
    li s8, 0    # j = 0

inner_loop_start:
    # Check if j >= m1_cols
    bge s8, s5, inner_loop_end
    
    # Calculate position for result[i][j]
    # result_offset = i * m1_cols + j
    mul t0, s7, s5      # t0 = i * m1_cols
    add t0, t0, s8      # t0 = i * m1_cols + j
    slli t0, t0, 2      # t0 = byte offset (multiply by 4)
    add t0, s6, t0      # t0 = address of result[i][j]
    
    # Push result address to stack
    addi sp, sp, -4
    sw t0, 0(sp)
    
    # Prepare to call dot product
    # a0 = pointer to start of m0 row i
    mul t1, s7, s2      # t1 = i * m0_cols
    slli t1, t1, 2      # t1 = byte offset
    add a0, s0, t1      # a0 = m0 + i * m0_cols * 4
    
    # a1 = pointer to start of m1 column j  
    slli t2, s8, 2      # t2 = j * 4
    add a1, s3, t2      # a1 = m1 + j * 4
    
    # a2 = number of elements (m0_cols = m1_rows)
    mv a2, s2
    
    # a3 = stride of m0 row (1)
    li a3, 1
    
    # a4 = stride of m1 column (m1_cols)
    mv a4, s5
    
    # Call dot product
    jal dot
    
    # Pop result address from stack and store result
    lw t0, 0(sp)
    addi sp, sp, 4
    sw a0, 0(t0)
    
    # Increment j
    addi s8, s8, 1
    j inner_loop_start

inner_loop_end:
    # Increment i
    addi s7, s7, 1
    j outer_loop_start

outer_loop_end:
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
    addi sp, sp, 40

    jr ra

error_dim:
    li a0, 38
    j exit
