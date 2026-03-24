#define COMPILER_HPP
#include <iosfwd>
#include <iostream>
#include <ostream>
#include <stack>
#include <string>
#include <vector>
#include "shared_operation.hpp"
#include "Error_Handler.hpp"
#include <fstream>
using namespace std;

// --- COMPILER (To RISC-V Assembly) ---

class Compiler {
private:
    vector<Operation> instructions;
    string output_file;

public:
    Compiler(string out_name) : output_file(out_name) {}

    void parse(string file_name) {
        ifstream file(file_name);
        if (!file.is_open()) ErrorHandler::fatal("Could not open input file: " + file_name);

        char c, temp = 0;
        int count = 0;
        bool is_start = true;
        int bracket_balance = 0;

        while (file.get(c)) {
            // 1. Strict Character Validation
            string valid_chars = "+-<>.,[]";
            string whitespace = " \n\t\r";

            if (valid_chars.find(c) == string::npos) {
                if (whitespace.find(c) != string::npos) continue; // Skip whitespace
                string msg = "Unknown character detected: '";
                msg += c;
                msg += "'";
                ErrorHandler::fatal(msg);
            }

            // 2. Immediate Syntax Check
            if (c == '[') bracket_balance++;
            if (c == ']') bracket_balance--;
            if (bracket_balance < 0) ErrorHandler::fatal("Syntax Error: Found ']' without a matching '['.");

            // 3. RLE Parsing Logic
            bool is_bracket = (c == '[' || c == ']');
            if (temp != c || is_bracket) {
                if (!is_start) instructions.push_back({temp, count});
                temp = c; count = 1; is_start = false;
            } else {
                count++;
            }
        }

        if (!is_start) instructions.push_back({temp, count});
        file.close();

        // 4. Final Balance Check
        if (bracket_balance != 0) ErrorHandler::fatal("Syntax Error: Loop '[' was never closed.");
    }

    void generate_assembly() {
        ofstream out(output_file);
        if (!out.is_open()) ErrorHandler::fatal("Could not create output file: " + output_file);

        int label_counter = 0;
        stack<int> loop_stack;

        // --- ASSEMBLY HEADER ---
        out << ".global _start\n";
        out << ".section .text\n";
        out << "_start:\n";
        out << "    la s1, tape_memory\n\n"; // s1 is our Tape Pointer

        // --- INSTRUCTION GENERATION ---
        for (const auto& node : instructions) {
            switch (node.op) {
                case '+':
                    out << "    lb t0, 0(s1)\n    addi t0, t0, " << node.count << "\n    sb t0, 0(s1)\n";
                    break;
                case '-':
                    out << "    lb t0, 0(s1)\n    addi t0, t0, -" << node.count << "\n    sb t0, 0(s1)\n";
                    break;
                case '>':
                    out << "    addi s1, s1, " << node.count << "\n";
                    break;
                case '<':
                    out << "    addi s1, s1, -" << node.count << "\n";
                    break;
                case '.':
                    // Unroll loop for IO
                    for(int i=0; i<node.count; i++)
                        out << "    li a0, 1\n    mv a1, s1\n    li a2, 1\n    li a7, 64\n    ecall\n";
                    break;
                case ',':
                    for(int i=0; i<node.count; i++)
                        out << "    li a0, 0\n    mv a1, s1\n    li a2, 1\n    li a7, 63\n    ecall\n";
                    break;
                case '[': {
                    int id = label_counter++;
                    loop_stack.push(id);
                    out << "loop_start_" << id << ":\n";
                    out << "    lb t0, 0(s1)\n";
                    out << "    beqz t0, loop_end_" << id << "\n";
                    break;
                }
                case ']': {
                    int id = loop_stack.top();
                    loop_stack.pop();
                    out << "    j loop_start_" << id << "\n";
                    out << "loop_end_" << id << ":\n";
                    break;
                }
            }
        }

        // --- ASSEMBLY FOOTER ---
        out << "\n    # Exit Cleanly\n";
        out << "    li a0, 0\n";
        out << "    li a7, 93\n";
        out << "    ecall\n";

        // --- MEMORY SECTION ---
        out << "\n.section .bss\n";
        out << ".lcomm tape_memory, 30000\n";

        out.close();
        cout << "[COMPILER] Success! Assembly written to " << output_file << endl;
    }
};
