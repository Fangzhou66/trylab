.globl write_matrix

.text
# ==============================================================================
# FUNCTION: Writes a matrix of integers into a binary file
# FILE FORMAT:
#   The first 8 bytes of the file will be two 4 byte ints representing the
#   numbers of rows and columns respectively. Every 4 bytes thereafter is an
#   element of the matrix in row-major order.
# Arguments:
#   a0 (char*) is the pointer to string representing the filename
#   a1 (int*)  is the pointer to the start of the matrix in memory
#   a2 (int)   is the number of rows in the matrix
#   a3 (int)   is the number of columns in the matrix
# Returns:
#   None
# Exceptions:
#   - If you receive an fopen error or eof,
#     this function terminates the program with error code 27
#   - If you receive an fclose error or eof,
#     this function terminates the program with error code 28
#   - If you receive an fwrite error or eof,
#     this function terminates the program with error code 30
# ==============================================================================
write_matrix:

    # Prologue
    addi sp, sp, -32
    sw ra, 0(sp)
    sw s0, 4(sp)
    sw s1, 8(sp)
    sw s2, 12(sp)
    sw s3, 16(sp)
    sw s4, 20(sp)
    sw s5, 24(sp)
    
    # Save arguments
    mv s0, a0    # filename
    mv s1, a1    # matrix pointer
    mv s2, a2    # rows
    mv s3, a3    # cols
    
    # Open file with write permissions (mode 1)
    mv a0, s0
    li a1, 1
    jal fopen
    mv s4, a0    # save file descriptor
    
    # Check for fopen error
    li t0, -1
    beq s4, t0, fopen_error
    
    # Store rows and cols on stack to write them
    addi sp, sp, -8
    sw s2, 0(sp)    # store rows
    sw s3, 4(sp)    # store cols
    
    # Write rows and cols (8 bytes total)
    mv a0, s4       # file descriptor
    mv a1, sp       # buffer (pointer to rows/cols on stack)
    li a2, 2        # number of items (rows and cols)
    li a3, 4        # size of each item (4 bytes)
    jal fwrite
    
    # Restore stack
    addi sp, sp, 8
    
    # Check if we wrote 2 items
    li t0, 2
    bne a0, t0, fwrite_error
    
    # Calculate total elements (rows * cols)
    mul s5, s2, s3  # total elements
    
    # Write matrix data
    mv a0, s4       # file descriptor
    mv a1, s1       # buffer (matrix pointer)
    mv a2, s5       # number of items (total elements)
    li a3, 4        # size of each item (4 bytes)
    jal fwrite
    
    # Check if we wrote all elements
    bne a0, s5, fwrite_error
    
    # Close file
    mv a0, s4
    jal fclose
    
    # Check for fclose error
    li t0, -1
    beq a0, t0, fclose_error

    # Epilogue
    lw ra, 0(sp)
    lw s0, 4(sp)
    lw s1, 8(sp)
    lw s2, 12(sp)
    lw s3, 16(sp)
    lw s4, 20(sp)
    lw s5, 24(sp)
    addi sp, sp, 32

    jr ra

fopen_error:
    li a0, 27
    j exit

fclose_error:
    li a0, 28
    j exit

fwrite_error:
    li a0, 30
    j exit
