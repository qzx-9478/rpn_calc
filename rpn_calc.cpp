#include <iostream>
#include <stack>
#include <string>
#include <sstream>
#include <cmath>

class RPNCalculator {
public:
    void push(double value) { stack.push(value); }
    double pop() {
        if (stack.empty()) {
            throw std::runtime_error("栈为空，无法弹出元素");
        }
        double value = stack.top();
        stack.pop();
        return value;
    }
    void calculate(const std::string& operation) {
        if (stack.size() < 2 && operation != "sqrt") {
            throw std::runtime_error("栈中元素不足，无法进行计算");
        }
        if (operation == "sqrt") {
            double operand = pop();
            push(sqrt(operand));
            return;
        }
        double operand2 = pop();
        double operand1 = pop();
        if (operation == "+") {
            push(operand1 + operand2);
        } else if (operation == "-") {
            push(operand1 - operand2);
        } else if (operation == "*") {
            push(operand1 * operand2);
        } else if (operation == "/") {
            if (operand2 == 0) {
                throw std::runtime_error("除零错误");
            }
            push(operand1 / operand2);
        } else if (operation == "pow") {
            push(pow(operand1, operand2));
        }
    }
    void clear() { stack = std::stack<double>(); }
    void displayStack() {
        std::stack<double> temp = stack;
        while (!temp.empty()) {
            std::cout << temp.top() << " ";
            temp.pop();
        }
        std::cout << std::endl;
    }
    bool isEmpty() const { return stack.empty(); }
    double top() const { return stack.top(); }
private:
    std::stack<double> stack;
};

int main() {
    RPNCalculator calc;
    std::string input;
    std::cout << "C++ RPN 计算器\n输入表达式 (例, '5 5 +'), 或 'q' 退出, 'clear' 清空栈, 'display' 显示栈.\n> ";
    while (std::getline(std::cin, input)) {
        if (input == "q") {
            break;
        } else if (input == "clear") {
            calc.clear();
        } else if (input == "display") {
            calc.displayStack();
        } else {
            std::istringstream iss(input);
            std::string token;
            while (iss >> token) {
                try {
                    double num = std::stod(token);
                    calc.push(num);
                } catch (const std::invalid_argument&) {
                    calc.calculate(token);
                }
            }
            if (!calc.isEmpty()) {
                std::cout << "结果: " << calc.top() << std::endl;
            }
        }
        std::cout << "> ";
    }
    return 0;
}
