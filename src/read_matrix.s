.globl read_matrix

.text
# ==============================================================================
# FUNCTION: Allocates memory and reads in a binary file as a matrix of integers
#
# FILE FORMAT:
#   The first 8 bytes are two 4 byte ints representing the # of rows and columns
#   in the matrix. Every 4 bytes afterwards is an element of the matrix in
#   row-major order.
# Arguments:
#   a0 (char*) is the pointer to string representing the filename
#   a1 (int*)  is a pointer to an integer, we will set it to the number of rows
#   a2 (int*)  is a pointer to an integer, we will set it to the number of columns
# Returns:
#   a0 (int*)  is the pointer to the matrix in memory
# Exceptions:
#   - If malloc returns an error,
#     this function terminates the program with error code 26
#   - If you receive an fopen error or eof,
#     this function terminates the program with error code 27
#   - If you receive an fclose error or eof,
#     this function terminates the program with error code 28
#   - If you receive an fread error or eof,
#     this function terminates the program with error code 29
# ==============================================================================
read_matrix:

    # Prologue
    addi sp, sp, -32
    sw ra, 0(sp)
    sw s0, 4(sp)
    sw s1, 8(sp)
    sw s2, 12(sp)
    sw s3, 16(sp)
    sw s4, 20(sp)
    sw s5, 24(sp)
    sw s6, 28(sp)
    
    # Save arguments
    mv s0, a0    # filename
    mv s1, a1    # pointer to rows
    mv s2, a2    # pointer to cols
    
    # Open file with read permissions (mode 0)
    mv a0, s0
    li a1, 0
    jal fopen
    mv s3, a0    # save file descriptor
    
    # Check for fopen error
    li t0, -1
    beq s3, t0, fopen_error
    
    # Read number of rows (first 4 bytes)
    mv a0, s3    # file descriptor
    mv a1, s1    # buffer (pointer to rows)
    li a2, 4     # read 4 bytes
    jal fread
    
    # Check if we read 4 bytes
    li t0, 4
    bne a0, t0, fread_error
    
    # Read number of columns (next 4 bytes)
    mv a0, s3    # file descriptor
    mv a1, s2    # buffer (pointer to cols)
    li a2, 4     # read 4 bytes
    jal fread
    
    # Check if we read 4 bytes
    li t0, 4
    bne a0, t0, fread_error
    
    # Calculate total bytes needed (rows * cols * 4)
    lw t0, 0(s1)    # load rows
    lw t1, 0(s2)    # load cols
    mul s4, t0, t1  # total elements
    slli s5, s4, 2  # total bytes (multiply by 4)
    
    # Allocate memory for matrix
    mv a0, s5
    jal malloc
    mv s6, a0       # save matrix pointer
    
    # Check for malloc error
    beqz s6, malloc_error
    
    # Read matrix data
    mv a0, s3       # file descriptor
    mv a1, s6       # buffer (matrix pointer)
    mv a2, s5       # number of bytes to read
    jal fread
    
    # Check if we read all bytes
    bne a0, s5, fread_error
    
    # Close file
    mv a0, s3
    jal fclose
    
    # Check for fclose error
    li t0, -1
    beq a0, t0, fclose_error
    
    # Return matrix pointer
    mv a0, s6

    # Epilogue
    lw ra, 0(sp)
    lw s0, 4(sp)
    lw s1, 8(sp)
    lw s2, 12(sp)
    lw s3, 16(sp)
    lw s4, 20(sp)
    lw s5, 24(sp)
    lw s6, 28(sp)
    addi sp, sp, 32

    jr ra

malloc_error:
    li a0, 26
    j exit

fopen_error:
    li a0, 27
    j exit

fclose_error:
    li a0, 28
    j exit

fread_error:
    li a0, 29
    j exit
