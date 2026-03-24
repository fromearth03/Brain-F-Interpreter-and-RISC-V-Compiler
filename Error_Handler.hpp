#pragma once
#include <iostream>
#include <cstdlib>
using namespace std;
class ErrorHandler {
public:
    static void fatal(string message) {
        cerr << "\n[FATAL ERROR]: " << message << endl;
        exit(1);
    }

    static void warning(string message) {
        cerr << "[WARNING]: " << message << endl;
    }
};