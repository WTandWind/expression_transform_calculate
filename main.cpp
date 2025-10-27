#include <iostream>
#include <string>
#include <windows.h>
#include "functions.h"
#include "types.h"

using namespace std;

int main(){

    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    int result ;
    EXPRESSION expr_mid[MAX] , expr_suf[MAX];
    expr_mid[0].data.op = '#';
    expr_suf[0].data.op = '#';
    expr_mid[0].type = OP;
    expr_suf[0].type = OP;
        int choice;
    cout << "请选择输入方式：" << endl;
    cout << "1. 从键盘输入" << endl;
    cout << "2. 从文件读取" << endl;
    cout << "请输入选择（1或2）：";
    cin >> choice;
    
    if (choice == 1) {
        // 从键盘输入
        ExprWrite(expr_mid);
    } else if (choice == 2) {
        // 从文件读取
        string filename;
        cout << "请输入文件名：";
        cin >> filename;
        ExprWriteFromFile(expr_mid, filename);
    } else {
        cout << "无效选择，默认从键盘输入" << endl;
        ExprWrite(expr_mid);
    }

    NumChange(expr_mid);
    
    cout<<"输入的中缀表达式为："<<"" ;
    ExprPrint(expr_mid);
    
    cout<<"将中缀表达式化成后缀表达式"<<endl ;
    Transform( expr_mid , expr_suf );
    
    cout<<"最终得到的后缀表达式为："<<"" ;
    ExprPrint(expr_suf);

    cout <<"计算表达式的值"<<endl ;
    result = ExprCalculate(expr_suf);

    cout<<"计算结果为："<<"";
    ExprPrint(expr_suf);
}
