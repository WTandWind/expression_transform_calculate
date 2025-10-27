#include <iostream>
#include <cstdlib>
#include <string>
#include <cstring>
#include <unordered_map>
#include <fstream>

#define MAX 100

using namespace std;

std::unordered_map<std::string , int> lever{
    {"(" , 0},{"+" , 1},{"-" , 1},{"*" , 2},{"/" , 2}
};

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

void ExprWrite(EXPRESSION* expr);
void ExprWriteFromFile(EXPRESSION* expr, const string& filename);
void ExprPrint(EXPRESSION expr[]);
void Transform(EXPRESSION expr_mid[] , EXPRESSION* expr_suf);
void NumChange(EXPRESSION* expr);
void OPStaPrint(OPSTACK sta);
int ExprCalculate(EXPRESSION expr_suf[]);
int NumCalculate(int num1 , int num2 , char op);
void NUMStaPrint(NUMSTACK sta);

int main(){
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

// 1.输入表达式
void ExprWrite(EXPRESSION* expr){
    cout<<"请输入中缀表达式：";
    for(int i = 1;i < MAX ; i++){
        cin>>expr[i].data.op;
        expr[i].type = OP;
        if(expr[i].data.op=='#'){
            break;
        }
    }
}

void ExprWriteFromFile(EXPRESSION* expr, const string& filename){
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "无法打开文件: " << filename << endl;
        cout << "请改为从键盘输入：" << endl;
        ExprWrite(expr);
        return;
    }
    
    cout << "从文件 " << filename << " 读取表达式..." << endl;
    
    char ch;
    int i = 1;
    while (file >> ch && i < MAX) {
        expr[i].data.op = ch;
        expr[i].type = OP;
        if (expr[i].data.op == '#') {
            break;
        }
        i++;
    }
    
    // 如果文件没有以#结束，自动添加
    if (i < MAX && expr[i].data.op != '#') {
        expr[i].data.op = '#';
        expr[i].type = OP;
    }
    
    file.close();
    cout << "文件读取完成" << endl;
}

// 2.输出表达式
void ExprPrint(EXPRESSION expr[]){
    for(int i = 1;i < MAX ; i++){
        if(expr[i].data.op=='#'){
            break;
        }
        if(expr[i].type == OP){
            cout<<expr[i].data.op<<" ";
        }else{
            cout<<expr[i].data.num<<" ";
        }
    }
    cout<<endl;
}

// 3.数字处理
void NumChange(EXPRESSION* expr){
    for(int i = 1 ; i < MAX ; i++){
        if(expr[i].data.op=='#'){
            break;
        }
        if(expr[i].data.op>='0'&&expr[i].data.op<='9'){
            if(expr[i-1].type == NUM){
                expr[i-1].data.num = expr[i-1].data.num*10 + expr[i].data.op - '0';
                for(int j = i ; j < MAX ; j++){
                    expr[j] = expr[j+1];
                }
                i--;
            }else{
                expr[i].data.num = expr[i].data.op - '0';
                expr[i].type = NUM;
            }
        }
    }
}

// 4.将中缀表达式转换为后缀表达式
void Transform(EXPRESSION expr_mid[] , EXPRESSION* expr_suf){
    OPSTACK sta ;
    sta.top = MAX ;
    int i  = 1 , j = 1 ;
    while (expr_mid[i].data.op != '#' )
    {
        if( expr_mid[i].type == NUM ){
            expr_suf[j].data.num = expr_mid[i].data.num ;
            expr_suf[j].type = NUM ;
            j++ ;
        }else{
            if(expr_mid[i].data.op == '('){
                sta.top-- ;
                sta.data[sta.top] = '(';
            }else if(expr_mid[i].data.op == ')'){
                while (sta.data[sta.top] != '(')
                {
                    expr_suf[j].data.op = sta.data[sta.top] ;
                    expr_suf[j].type = OP ;
                    j++ , sta.top++ ;
                }
                sta.top++ ;
            }else{
                if(sta.top == MAX){
                    sta.top-- ;
                    sta.data[sta.top] = expr_mid[i].data.op ;
                }else{
                    while (sta.top != MAX)
                    {
                        if( lever[std::string(1,expr_mid[i].data.op)] > lever[std::string(1,sta.data[sta.top])]){
                            break;
                        }else{
                            expr_suf[j].data.op = sta.data[sta.top] ;
                            expr_suf[j].type = OP ;
                            sta.top++ ;
                            j++ ;
                        }
                    }
                    sta.top-- ;
                    sta.data[sta.top] = expr_mid[i].data.op ;
                }
            }
        }
        i++ ;
        expr_suf[j].data.op = '#' ;
        expr_suf[j].type = OP ;
        cout<<"    后缀表达式状态："<<"" ;
        ExprPrint(expr_suf);
        OPStaPrint(sta);
    }
    while (sta.top != MAX)
    {
        expr_suf[j].data.op = sta.data[sta.top] ;
        expr_suf[j].type = OP ;
        sta.top++ ;
        j++ ;
    }
    expr_suf[j].data.op = '#' ;
    expr_suf[j].type = OP ;
    cout<<"    后缀表达式状态："<<"" ;
    ExprPrint(expr_suf);
    OPStaPrint(sta);
}

//5.输出符号栈中状态
void OPStaPrint(OPSTACK sta){
    cout<<"    符号栈中状态："<<"" ;
    if(sta.top == MAX){
        cout<<"NULL" ;
    }else{
        for(int i = MAX-1 ; i >= sta.top ; i--){
            cout<<sta.data[i]<<" " ;
        }
    }
    cout<<endl ;
}

//6.计算表达式
int ExprCalculate(EXPRESSION expr_suf[]){
    int result ;
    NUMSTACK sta ;
    int i = 1 , j = i - 1 ;
    sta.top = MAX ;
    int num1 , num2 ;
    while (expr_suf[i].data.op != '#')
    {
        if(expr_suf[i].type == NUM){
            sta.top-- ;
            sta.data[sta.top] = expr_suf[i].data.num;
            i++ ;
        }else{
            num2 = sta.data[sta.top] ;
            sta.top++ ;
            num1 = sta.data[sta.top] ;
            expr_suf[i-2].data.num = NumCalculate(num1 , num2 , expr_suf[i].data.op) ;
            sta.data[sta.top] = expr_suf[i-2].data.num;
            do{
                expr_suf[j] = expr_suf[j+2] ;
                j++ ;
            }while (expr_suf[j].data.op != '#');
            i-- ;
        }
        j = i - 1 ;
        cout<<"    此时表达式为："<<"" ;
        ExprPrint(expr_suf);
        NUMStaPrint(sta);
    }
    result = expr_suf[1].data.num ;
    return result;
}

//7.分步计算
int NumCalculate(int num1 , int num2 , char op){
    switch (op)
    {
    case '+':
        return num1 + num2 ;
    case '-':
        return num1 - num2 ;
    case '*':
        return num1 * num2 ;
    case '/':
        return num1 / num2 ;
    default:
        return 0 ;
    }
}

//8.输出符号栈中状态
void NUMStaPrint(NUMSTACK sta){
    cout<<"    数字栈中状态："<<"" ;
    if(sta.top == MAX){
        cout<<"NULL" ;
    }else{
        for(int i = MAX-1 ; i >= sta.top ; i--){
            cout<<sta.data[i]<<" " ;
        }
    }
    cout<<endl ;
}
