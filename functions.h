#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include <string>
#include "types.h"

void ExprWrite(EXPRESSION* expr);
void ExprWriteFromFile(EXPRESSION* expr, const string& filename);
void ExprPrint(EXPRESSION expr[]);
void Transform(EXPRESSION expr_mid[] , EXPRESSION* expr_suf);
void NumChange(EXPRESSION* expr);
void OPStaPrint(OPSTACK sta);
int ExprCalculate(EXPRESSION expr_suf[]);
int NumCalculate(int num1 , int num2 , char op);
void NUMStaPrint(NUMSTACK sta);

#endif