.globl factorial

.data
n: .word 7

.text
# Don't worry about understanding the code in main
# You'll learn more about function calls in lecture soon
main:
    la t0, n
    lw a0, 0(t0)
    jal ra, factorial

    addi a1, a0, 0
    addi a0, x0, 1
    ecall # Print Result

    addi a1, x0, '\n'
    addi a0, x0, 11
    ecall # Print newline

    addi a0, x0, 10
    ecall # Exit

# factorial takes one argument:
# a0 contains the number which we want to compute the factorial of
# The return value should be stored in a0
factorial:
    # YOUR CODE HERE
    # a0 contains n, we need to compute n!
    # Initialize result to 1
    addi t0, x0, 1      # t0 = 1 (result)
    
    # Initialize counter to n
    addi t1, a0, 0      # t1 = n (counter)
    
factorial_loop:
    # Check if counter is 0 or less
    beq t1, x0, factorial_done    # if t1 == 0, we're done
    
    # Multiply result by counter
    mul t0, t0, t1      # t0 = t0 * t1
    
    # Decrement counter
    addi t1, t1, -1     # t1 = t1 - 1
    
    # Loop back
    j factorial_loop
    
factorial_done:
    # Move result to a0 for return
    addi a0, t0, 0      # a0 = t0
    
    # This is how you return from a function. You'll learn more about this later.
    # This should be the last line in your program.
    jr ra
