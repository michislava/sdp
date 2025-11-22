// Expression.hpp
#pragma once
#include <cstring>
#include <iostream>

class Expression {
public:
    Expression(char var, const char* expr, int exprId)
        : variable(var), id(exprId), evaluated(false) {
        if (expr) {
            expression = new char[strlen(expr) + 1];
            strcpy(expression, expr);
        } else {
            expression = new char[1];
            expression[0] = '\0';
        }
    }

    // Add copy constructor and assignment operator (Rule of Three)
    Expression(const Expression& other)
        : variable(other.variable), id(other.id), evaluated(other.evaluated) {
        expression = new char[strlen(other.expression) + 1];
        strcpy(expression, other.expression);
    }

    Expression& operator=(const Expression& other) {
        if (this != &other) {
            delete[] expression;
            variable = other.variable;
            id = other.id;
            evaluated = other.evaluated;
            expression = new char[strlen(other.expression) + 1];
            strcpy(expression, other.expression);
        }
        return *this;
    }

    ~Expression() {
        delete[] expression;
    }

    char getVariable() const { return variable; }
    const char* getExpression() const { return expression; }
    int getId() const { return id; }
    bool isEvaluated() const { return evaluated; }

    void setEvaluated(bool eval) { evaluated = eval; }

    void print() const {
        std::cout << variable << " = " << expression;
    }
private:
    char variable;
    char* expression;
    int id;
    bool evaluated;

};