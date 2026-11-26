# Lab 11 – String Processing and String Instructions

This lab focuses on string manipulation and processing in Assembly Language using MASM and the Irvine32 library. It covers scanning strings, comparing strings, reversing character sequences, and counting character frequencies using string instructions, repetition prefixes, and memory addressing.

## Topics Covered

- String Processing in Assembly Language
- String Scanning Using `SCASB`
- String Comparison Using `CMPSB`
- Repetition Prefixes
- `REPNE` and `REPE` Instructions
- String Length and Null Termination
- Character Searching
- String Comparison and Return Values
- String Reversal
- Stack-Based String Manipulation
- Character Frequency Counting
- ASCII-Based Array Indexing

---

## Tasks

### Task 01 – Searching for a Character in a String

- Implement a procedure named `Scan_String` to find the first occurrence of `#` in a string.
- Return the index of the character or `-1` if it is not found.

### Task 02 – Generalized String Scanning

- Modify `Scan_String` to accept a string address and a character as parameters.
- Search for the specified character and return its index.
- Return `-1` if the character is not found.

### Task 03 – Comparing Two Strings

- Implement a procedure named `IsCompare` to compare two strings.
- Return `0` if both strings are equal, `1` if the first string is greater, and `-1` if the first string is smaller.

### Task 04 – Reversing a String

- Implement a procedure named `Str_Reverse` to reverse a given string.
- Use stack operations to perform the reversal.
- Display the reversed string.

### Task 05 – Counting Character Frequencies

- Implement a procedure named `Get_frequencies` to count the occurrences of each character in a string.
- Store the frequency of each character in a frequency table indexed by its ASCII value.

---

## Learning Outcomes

- Understand string processing in Assembly Language.
- Use `SCASB` to search for characters in strings.
- Apply `CMPSB` to compare two strings.
- Understand the use of repetition prefixes in string operations.
- Implement procedures for searching and comparing strings.
- Perform string reversal using stack operations.
- Understand ASCII values and their use in memory indexing.
- Store and retrieve character frequencies using an array.
- Develop familiarity with Assembly Language string instructions.

> **Note:** Each task is implemented in its respective `.asm` source file. The original task statements are included as comments in the source files for reference.