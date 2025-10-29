#include <iostream>
#include <stack>
#include <string>
#include <cctype>
#include <unordered_map>

using namespace std;

// 栈结构实现
template <typename T>
class Stack {
private:
    stack<T> stk;
public:
    void push(T elem) {
        stk.push(elem);
    }

    T pop() {
        if (empty()) {
            throw "Stack is empty!";
        }
        T elem = stk.top();
        stk.pop();
        return elem;
    }

    T top() const {
        if (empty()) {
            throw "Stack is empty!";
        }
        return stk.top();
    }

    bool empty() const {
        return stk.empty();
    }

    int size() const {
        return stk.size();
    }
};

// 字符串计算器实现
class Calculator {
private:
    unordered_map<char, int> priority = {
        {'+', 1}, {'-', 1}, {'*', 2}, {'/', 2}
    };

    // 判断是否为运算符
    bool isOperator(char c) {
        return priority.find(c) != priority.end();
    }

    // 计算两个数的运算结果
    double calculate(double a, double b, char op) {
        switch (op) {
            case '+': return a + b;
            case '-': return a - b;
            case '*': return a * b;
            case '/': 
                if (b == 0) {
                    throw "Division by zero!";
                }
                return a / b;
            default: return 0;
        }
    }

public:
    // 中缀表达式转后缀表达式
    string infixToPostfix(const string& infix) {
        Stack<char> opStack;
        string postfix;
        for (char c : infix) {
            if (c == ' ') {
                continue;
            } else if (isdigit(c) || c == '.') {
                postfix += c;
            } else if (c == '(') {
                opStack.push(c);
            } else if (c == ')') {
                while (!opStack.empty() && opStack.top() != '(') {
                    postfix += ' ';
                    postfix += opStack.pop();
                }
                if (!opStack.empty() && opStack.top() == '(') {
                    opStack.pop(); // 弹出左括号
                }
            } else if (isOperator(c)) {
                postfix += ' ';
                while (!opStack.empty() && opStack.top() != '(' && 
                       priority[opStack.top()] >= priority[c]) {
                    postfix += opStack.pop();
                    postfix += ' ';
                }
                opStack.push(c);
            }
        }
        while (!opStack.empty()) {
            postfix += ' ';
            postfix += opStack.pop();
        }
        return postfix;
    }

    // 计算后缀表达式的值
    double calculatePostfix(const string& postfix) {
        Stack<double> numStack;
        string numStr;
        for (char c : postfix) {
            if (c == ' ') {
                if (!numStr.empty()) {
                    numStack.push(stod(numStr));
                    numStr.clear();
                }
            } else if (isdigit(c) || c == '.') {
                numStr += c;
            } else if (isOperator(c)) {
                double b = numStack.pop();
                double a = numStack.pop();
                numStack.push(calculate(a, b, c));
            }
        }
        return numStack.top();
    }

    // 计算中缀表达式的值
    double calculateInfix(const string& infix) {
        string postfix = infixToPostfix(infix);
        return calculatePostfix(postfix);
    }
};

int main() {
    Calculator calc;
    string expr;
    cout << "请输入表达式（例如：3+4*2/(1-5)）：";
    getline(cin, expr);
    try {
        double result = calc.calculateInfix(expr);
        cout << "计算结果：" << result << endl;
    } catch (const char* msg) {
        cout << "错误：" << msg << endl;
    }
    return 0;
}
