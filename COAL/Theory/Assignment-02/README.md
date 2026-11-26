# Assignment 02 – Assembly Language Programming

This assignment focuses on implementing different programming concepts in x86 Assembly Language using MASM and 
the Irvine32 library. It covers arithmetic operations using shift instructions, bit rotation, bitwise masking, 
conditional statements, loops, and extracting specific bit fields from a register.

## Topics Covered

- Arithmetic Operations Using Shift and Addition Instructions
- Bitwise Rotation Using `ROL` and `ROR`
- Byte-Level and Word-Level Bit Manipulation
- Bitwise AND and Shift Operations
- Conditional Statements and Comparison Instructions
- Signed Integer Comparisons
- Implementing High-Level Language Conditions in Assembly
- Loop Implementation Using Conditional Jumps
- Bit Masking and Field Extraction
- Input Validation and Grade Calculation

---

## Programming Questions

### Question 01 – Multiplication Using Shift and Addition
- Multiply 3 by 26 using shift and addition instructions.
- Calculate the product without using the multiplication instruction.
- Display the final result using Irvine32 procedures.

### Question 02 – Byte-Level Rotation of a DWORD
- Perform left and right rotations on the DWORD value `2345ABCDh`.
- Rotate the value by one byte (8 bits) four times.
- Use `ROL` and `ROR` to preserve all bits during rotation.

### Question 03 – Word-Level Rotation of a DWORD
- Perform left and right rotations on the DWORD value `2345ABCDh`.
- Rotate the value by one word (16 bits) two times.
- Display the value before and after each rotation operation.

### Question 04 – Extracting Seconds and Minutes
- Extract the seconds field from a 16-bit timestamp using bitwise AND.
- Extract the minutes field using right shift and bit masking.
- Store the extracted values in separate byte variables and display them.

### Question 09 – Student Grading System
- Take marks as input and validate that they are within the range of 0–100.
- Assign grades A, B, C, or F according to the given marks.
- Use comparison instructions and conditional jumps to determine the grade.

### Question 11 – Implementing Conditional Statements
- Convert the given high-level language pseudocode into Assembly Language.
- Implement `if`, `else if`, and `else` conditions using comparison instructions and conditional jumps.
- Perform arithmetic operations according to the conditions and store the result.

### Question 12 – Implementing a While Loop
- Convert the given while loop and nested if-else structure into Assembly Language.
- Use conditional jumps to control loop execution and evaluate conditions.
- Update the variables through arithmetic operations and display the final result.

---

## Learning Outcomes

- Understand how shift and addition instructions can be used for arithmetic operations.
- Perform byte-level and word-level rotations without losing bits.
- Apply bitwise AND and shift operations to extract specific fields from a register.
- Implement conditional statements using comparison and jump instructions.
- Translate high-level language conditions and loops into Assembly Language.
- Perform input validation and implement decision-making logic.
- Understand how registers and memory variables are used to store and manipulate data.

> **Note:** The programming questions are implemented in their respective `.asm` source files. The remaining theory-based questions were completed on paper and are not included in this folder. The original programming question statements are included as comments in the source files for reference.
