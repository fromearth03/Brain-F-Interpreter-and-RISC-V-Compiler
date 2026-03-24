#include <iostream>
#include "Interpreter.hpp"
#include "Compiler.hpp"
#include "Error_Handler.hpp"
using namespace std;

int main() {
    string filename;
    int choice;

    cout << "=== Brainfuck Toolchain ===\n";
    cout << "Enter input filename (e.g., input.txt): ";
    cin >> filename;

    cout << "1. Interpreter (Run Code Directly)\n";
    cout << "2. Compiler (Generate RISC-V Assembly)\n";
    cout << "Select Mode: ";
    cin >> choice;

    if (choice == 1) {
        Interpreter interp;
        interp.load_and_run(filename);
    }
    else if (choice == 2) {
        string outfile = "program.s";
        Compiler comp(outfile);
        comp.parse(filename);
        comp.generate_assembly();

        cout << "\n[NEXT STEPS] To run your assembly on Linux:\n";
        cout << "1. riscv64-linux-gnu-as -o program.o " << outfile << "\n";
        cout << "2. riscv64-linux-gnu-ld -o program program.o\n";
        cout << "3. qemu-riscv64 program\n";
    }
    else {
        ErrorHandler::warning("Invalid choice. Exiting.");
    }
    return 0;
}