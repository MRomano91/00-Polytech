# C++ - Emulator

## Submission Guidelines

This lab must be completed **individually**.
You may search for information online. For this, prefer using [cppreference](https://cppreference.com).
**Any use of artificial intelligence tools or services, even if integrated in your IDE, is strictly prohibited and will result in a grade of 0, with no possibility of appeal.**

Your submission must consist of a single `cpp` file, renamed as `emu_FIRSTNAME_LASTNAME_CLASSGROUP.cpp`, to be sent to your instructor at the following email address:

**Email:** joel.falcou@lisn.fr

**Warning:** Do **not** modify the signature of the functions already provided.

**Submission deadline:** The assignment must be sent by email **BEFORE** the end of the session. Every 5 minutes of delay will cost **-2 points**. Make sure to verify that the email has been sent correctly before leaving.

Your email subject must be `[CLASSGROUP] TP Emu LASTNAME FirstName`.

**Warning:** Do not send executable files by email. The university mail service will block them. The late submission penalty will still apply in this case.

## Subject

In this lab, you will implement a simple stack-based virtual machine that executes instructions from a text file. This type of architecture is similar to how calculators, the Java Virtual Machine, or WebAssembly work.

## Stack Machine Concept

A stack machine operates on a **stack of integers**. Instructions either:
- **Push** a value onto the stack
- **Pop** values from the stack, perform an operation, and push the result back

For example, to compute `(1 + 2) * 3`:

```
1       // stack: [1]
2       // stack: [1, 2]
add     // pops 1 and 2, pushes 3 → stack: [3]
3       // stack: [3, 3]
mul     // pops 3 and 3, pushes 9 → stack: [9]
print   // prints the top value: 9
```

## Input File Format

The program file contains one instruction per line:
- A **number** (integer): pushes that value onto the stack
- A **mnemonic** (string): executes the corresponding operation

Lines may contain trailing whitespace. Empty lines should be ignored.

## Part 1: Data Structures

Define the following structures:

`context`: Holds the execution state, including:
- The stack (`std::stack<int>`)
- A method to execute a single instruction:

```cpp
void execute(const std::string& instr);
```

This method should:
1. Check if the instruction is a number → push it onto the stack
2. Otherwise, treat it as a mnemonic and execute the corresponding operation
3. Print an error message if the instruction is unknown or invalid

## Part 2: Basic Operations

Implement the following mnemonics:

| Mnemonic | Description |
|----------|-------------|
| `add`    | Pops two values, pushes their sum |
| `sub`    | Pops two values, pushes `(second - first)` |
| `mul`    | Pops two values, pushes their product |
| `div`    | Pops two values, pushes `(second / first)` (integer division) |
| `neg`    | Pops one value, pushes its negation |
| `print`  | Pops one value and prints it to standard output |

**Note:** For binary operations, the first popped value is the right operand.

## Part 3: Stack Manipulation

Add the following stack manipulation mnemonics:

| Mnemonic | Description |
|----------|-------------|
| `dup`    | Duplicates the top value (pushes a copy) |
| `pop`    | Discards the top value |
| `swap`   | Swaps the two top values |
| `over`   | Copies the second value to the top (stack `[a, b]` becomes `[a, b, a]`) |

## Part 4: File Execution

Implement a function to load and execute a program from a file:

```cpp
void run(const std::string& filename);
```

This function should:
1. Open the file using `std::ifstream`
2. Read line by line using `std::getline`
3. Execute each instruction
4. Handle errors gracefully (file not found, stack underflow, unknown instruction, division by zero, etc.)

## Examples

1.

```
10
20
add
5
mul
print
```

Output:
```
150
```

2.

```
10
3
sub -7
5 
add -2
dup -2 -2
2
swap -2 2 -2
div 
print
4
mul
neg
print
7
3
sub
pop
8
2
add
print
```

Output:
```
0
-48
10
```

3.

```
0
1
dup
print
swap
over
add
dup
print
swap
over
add
dup
print
swap
over
add
dup
print
swap
over
add
dup
print
swap
over
add
dup
print
swap
over
add
dup
print
swap
over
add
print
pop
```

Output:
```
1
1
2
3
5
8
13
21
```
