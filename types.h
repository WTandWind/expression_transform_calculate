#ifndef TYPES_H
#define TYPES_H

#include <unordered_map>
#include <string>

#define MAX 100

using namespace std;

enum ExprType {
    NUM,
    OP
};

struct EXPRESSION {
    ExprType type; // 类型标记
    union {
        int num;
        char op;
    } data;
};

struct OPSTACK {
    char data[MAX];
    int top;
};

struct NUMSTACK {
    int data[MAX];
    int top;
};

extern unordered_map<string, int> lever;

#endif // TYPES_HPP