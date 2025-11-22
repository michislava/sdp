#pragma once

#include <stack>
#include <stdexcept>
#include "Token.hpp"
class Variables {
public:
    bool isDefined(char variable) const {
        variable = std::toupper(variable);
        std::stack<Symbol> temp = symbols;
        while (!temp.empty()) {
            if (temp.top().variable == variable && temp.top().defined) {
                return true;
            }
            temp.pop();
        }
        return false;
    }

    double getValue(char variable) const {
        variable = std::toupper(variable);
        auto temp = symbols;
        while (!temp.empty()) {
            if (temp.top().variable == variable && temp.top().defined) {
                return temp.top().value;
            }
            temp.pop();
        }
        throw std::runtime_error("Undefined variable");
    }

    void setValue(char variable, double value) {
        variable = std::toupper(variable);
        remove(variable);
        symbols.push(Symbol(variable, value, true));
    }

    void remove(char variable) {
        variable = std::toupper(variable);
        std::stack<Symbol> temp;
        while (!symbols.empty()) {
            Symbol s = symbols.top();
            symbols.pop();
            if (s.variable != variable) {
                temp.push(s);
            }
        }
        while (!temp.empty()) {
            symbols.push(temp.top());
            temp.pop();
        }
    }
private:
    struct Symbol {
        char variable;
        double value;
        bool defined;

        Symbol(char v, double val = 0.0, bool d = false)
            : variable(v), value(val), defined(d) {}
    };

    std::stack<Symbol> symbols;
};

double VariableToken::getValue(const Variables& symbols) const {
    return symbols.getValue(symbol);
}