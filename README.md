Brainfuck Interpreter + RISC-V Compiler

This project provides both an interpreter and a compiler for the Brainfuck programming language. The interpreter directly executes Brainfuck programs and displays the output on the screen, while the compiler translates Brainfuck source code into RISC-V assembly that can be assembled and linked separately. The goal of this project is to explore low-level programming, compiler design, and instruction mapping using one of the smallest programming languages ever created.

The interpreter reads a Brainfuck file, executes each instruction, and prints the result immediately. The compiler reads the same Brainfuck file and generates a RISC-V assembly file with equivalent behavior. This allows the program to either be executed directly using the interpreter or compiled into assembly for further processing.

Features

The project supports both interpretation and compilation of Brainfuck programs. The interpreter executes Brainfuck instructions directly and displays output to the console. The compiler generates RISC-V assembly code in a .s file. The generated assembly can then be assembled and linked using a RISC-V toolchain. The implementation focuses on simplicity, correctness, and mapping Brainfuck operations to low-level instructions.

How It Works

The interpreter parses the Brainfuck source file and executes commands sequentially using a simulated memory tape. The compiler parses the same Brainfuck instructions and translates them into equivalent RISC-V assembly instructions. The generated .s file represents the compiled Brainfuck program, which can later be assembled and executed using a RISC-V environment.

Usage

To run the interpreter, compile the project and provide a Brainfuck file as input. The interpreter will execute the program and display the output directly on the console.

To use the compiler, compile the project and provide a Brainfuck file as input. The compiler will generate a RISC-V assembly file with a .s extension. This file can then be assembled and linked separately using a RISC-V toolchain.

Example

If you have a Brainfuck program:

++++++++++[>+++++++>++++++++++>+++>+<<<<-]>++.>+.+++++++..+++.>++.<<+++++++++++++++.>.+++.------.--------.>+.>.

Running the interpreter will execute the program and display the output on the screen. Running the compiler will generate a RISC-V assembly file that produces the same output when assembled and executed.

Output

The interpreter prints output directly to the console. The compiler generates a .s file containing RISC-V assembly instructions. This file can then be assembled and linked separately.

Purpose

This project was built to explore compiler construction, low-level architecture, and instruction mapping. Brainfuck was chosen because of its minimal instruction set, making it ideal for understanding how high-level behavior maps to assembly instructions.
