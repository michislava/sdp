// Operator.hpp
#pragma once

#include <iostream>
#include <cmath>
#include <stdexcept>

struct Operator {
    char symbol;
    int priority;
    bool isUnary;

    Operator(char s, int pr, bool unary = false)
        : symbol(s), priority(pr), isUnary(unary) {}

    virtual double apply(double left, double right) const = 0;
    virtual double applyUnary(double operand) const {
        throw std::logic_error("Unary operation not supported");
    }
    virtual ~Operator() {}
};

// Binary operators
struct AddOperator : Operator {
    AddOperator() : Operator('+', 1) {}
    double apply(double l, double r) const override { return l + r; }
};

struct SubtractOperator : Operator {
    SubtractOperator() : Operator('-', 1) {}
    double apply(double l, double r) const override { return l - r; }
};

struct MultiplyOperator : Operator {
    MultiplyOperator() : Operator('*', 2) {}
    double apply(double l, double r) const override { return l * r; }
};

struct DivideOperator : Operator {
    DivideOperator() : Operator('/', 2) {}
    double apply(double l, double r) const override {
        if (r == 0) throw std::invalid_argument("Division by zero");
        return l / r;
    }
};

struct PowerOperator : Operator {
    PowerOperator() : Operator('^', 3) {}
    double apply(double l, double r) const override {
        return std::pow(l, r);
    }
};

// Unary operators - DIFFERENT SYMBOLS
struct UnaryPlusOperator : Operator {
    UnaryPlusOperator() : Operator('p', 4, true) {} // 'p' for unary plus
    double apply(double l, double r) const override {
        throw std::logic_error("Binary operation not supported");
    }
    double applyUnary(double operand) const override {
        return operand;
    }
};

struct UnaryMinusOperator : Operator {
    UnaryMinusOperator() : Operator('u', 4, true) {} // 'u' for unary minus
    double apply(double l, double r) const override {
        throw std::logic_error("Binary operation not supported");
    }
    double applyUnary(double operand) const override {
        return -operand;
    }
};

// Operator Selector without vector
class OperatorSelector {
private:
    OperatorSelector() {
        // Register all operators
        operators[0] = new AddOperator();
        operators[1] = new SubtractOperator();
        operators[2] = new MultiplyOperator();
        operators[3] = new DivideOperator();
        operators[4] = new PowerOperator();
        operators[5] = new UnaryPlusOperator();
        operators[6] = new UnaryMinusOperator();
        count = 7;
    }

    OperatorSelector(const OperatorSelector&) = delete;
    OperatorSelector& operator=(const OperatorSelector&) = delete;

    static const int MAX_OPERATORS = 20;
    Operator* operators[MAX_OPERATORS];
    int count;

public:
    static OperatorSelector* getSelector() {
        static OperatorSelector theSelector;
        return &theSelector;
    }

    const Operator* selectOperator(char symbol) const {
        for (int i = 0; i < count; i++) {
            if (operators[i]->symbol == symbol) {
                return operators[i];
            }
        }
        return nullptr;
    }

    ~OperatorSelector() {
        for (int i = 0; i < count; i++) {
            delete operators[i];
        }
    }
};