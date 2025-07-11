.globl f # this allows other files to find the function f

# f takes in two arguments:
# a0 is the value we want to evaluate f at
# a1 is the address of the "output" array (read the lab spec for more information).
# The return value should be stored in a0
f:
    # Your code here
    # a0 contains the input value (-3 to 3)
    # a1 contains the address of the output array
    
    # Calculate the index: index = input + 3
    addi t0, a0, 3      # t0 = input + 3
    
    # Calculate the offset: offset = index * 4 (since each word is 4 bytes)
    slli t1, t0, 2      # t1 = t0 * 4 (shift left by 2)
    
    # Calculate the address of the element: address = base_address + offset
    add t2, a1, t1      # t2 = a1 + t1
    
    # Load the value at that address
    lw a0, 0(t2)        # a0 = value at address t2
    
    # This is how you return from a function. You'll learn more about this later.
    # This should be the last line in your program.
    jr ra
