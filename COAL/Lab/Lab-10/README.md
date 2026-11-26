# Lab 10 – Advanced Procedures 

This lab focuses on procedures, stack-based parameter passing, and local variables in Assembly Language using MASM and the Irvine32 library. It covers passing parameters through the stack, accessing array elements using indirect addressing, working with local variables, implementing conditional logic, and performing array sorting using procedures.

## Topics Covered

- Procedures and Procedure Calls
- Stack-Based Parameter Passing
- Accessing Parameters Through the Stack
- Local Variables Using `ENTER` and `LEAVE`
- Passing Arrays by Reference
- Indirect Addressing
- Minimum and Maximum Array Elements
- Prime Number Checking
- Nested Procedure Calls
- Bubble Sort Using Assembly Language
- Stack-Based Array Manipulation

---

## Tasks

### Task 01 – Multiplication Using Stack Parameters

- Implement a procedure named `ThreeProd` that accepts three integer parameters through the stack.
- Calculate their product and return the result.
- Display the product in the main procedure.

### Task 02 – Finding Minimum and Maximum in an Array

- Implement a procedure named `MinMaxArray` that receives an array of 20 integers through the stack.
- Find the minimum and maximum elements of the array.
- Display both values.

### Task 03 – Calculating Square Using Local Variables

- Implement a procedure named `LocalSquare` that takes an integer as a parameter.
- Allocate a local variable using `ENTER` and release it using `LEAVE`.
- Calculate and display the square of the input number.

### Task 04 – Checking Prime Numbers

- Take four integers as input from the user.
- Implement a procedure named `CheckPrime` to check whether each number is prime.
- If all four numbers are prime, call `LargestPrime` to find and display the largest number.

### Task 05 – Bubble Sort Using Stack Parameters

- Implement a procedure named `BubbleSort` that receives an array and its size through the stack.
- Sort the array in ascending order using indirect addressing.
- Display the sorted array.

---

## Learning Outcomes

- Understand how procedures are implemented and called in Assembly Language.
- Pass parameters to procedures using the stack.
- Access stack parameters using the base pointer.
- Allocate and release local variables using `ENTER` and `LEAVE`.
- Pass arrays to procedures using their memory addresses.
- Apply indirect addressing to access and manipulate array elements.
- Implement conditional logic through procedure calls.
- Develop procedures for finding minimum and maximum values.
- Implement sorting algorithms using Assembly Language.

> **Note:** Each task is implemented in its respective `.asm` source file. The original task statements are included as comments in the source files for reference.