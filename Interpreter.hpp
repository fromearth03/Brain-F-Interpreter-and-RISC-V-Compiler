#include <vector>
#include <map>
#include "shared_operation.hpp"
#include "Error_Handler.hpp"
#include <iostream>
#include <fstream>
#include <stack>
using namespace std;
class Interpreter {
private:
    std::vector<int> tape;
    std::vector<Operation> instructions;
    int ptr = 0;
    std::pmr::map<int, int> loop_map;

public:
    Interpreter() { tape.resize(30000, 0); }

    void load_and_run(string file_name) {
        // 1. Parsing (Reuse logic simplified)
        ifstream file(file_name);
        if (!file.is_open()) ErrorHandler::fatal("Could not open input file.");

        char c, temp = 0;
        int count = 0;
        bool is_start = true;

        while (file.get(c)) {
            if (string("+-<>.,[]").find(c) == string::npos) continue;
            bool is_bracket = (c == '[' || c == ']');

            if (temp != c || is_bracket) {
                if (!is_start) instructions.push_back({temp, count});
                temp = c; count = 1; is_start = false;
            } else count++;
        }
        if (!is_start) instructions.push_back({temp, count});
        file.close();

        // 2. Loop Pre-Computation (Fixes Nested Loops)
        stack<int> stack;
        for (int i = 0; i < instructions.size(); i++) {
            if (instructions[i].op == '[') {
                stack.push(i);
            } else if (instructions[i].op == ']') {
                if (stack.empty()) ErrorHandler::fatal("Unmatched ']' during interpretation.");
                int start = stack.top();
                stack.pop();
                loop_map[start] = i;
                loop_map[i] = start;
            }
        }
        if (!stack.empty()) ErrorHandler::fatal("Unmatched '[' during interpretation.");

        // 3. Execution
        cout << "[INTERPRETER] Output:\n";
        for (int pc = 0; pc < instructions.size(); pc++) {
            Operation& op = instructions[pc];
            switch (op.op) {
                case '+': tape[ptr] = (tape[ptr] + op.count) % 256; break;
                case '-': tape[ptr] = (tape[ptr] - op.count); if(tape[ptr]<0) tape[ptr]+=256; break;
                case '>': ptr += op.count; if (ptr >= 30000) ptr = 0; break;
                case '<': ptr -= op.count; if (ptr < 0) ptr = 0; break;
                case '.': for(int k=0; k<op.count; k++) cout << (char)tape[ptr]; break;
                case ',': cin >> tape[ptr]; break;
                case '[': if (tape[ptr] == 0) pc = loop_map[pc]; break;
                case ']': if (tape[ptr] != 0) pc = loop_map[pc]; break;
            }
        }
        cout << "\n\n[INTERPRETER] Execution Finished." << endl;
    }
};
