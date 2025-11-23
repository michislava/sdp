#pragma once

#include <iostream>
#include <cmath>

class Variables;

class Token {
public:
    virtual ~Token() = default;

    virtual bool isNumber() const { return false; }
    virtual bool isVariable() const { return false; }
    virtual bool isOperator() const { return false; }
    virtual bool isFunction() const { return false; }
    virtual bool isLeftParen() const { return false; }
    virtual bool isRightParen() const { return false; }
    virtual bool isSemicolon() const { return false; }
    virtual bool isAssignment() const { return false; }
    virtual bool isEnd() const { return false; }

    virtual double getValue(const Variables &symbols) const = 0;

    virtual char getSymbol() const = 0;

    virtual void print() const = 0;
};

class NumberToken : public Token {
public:
    NumberToken(double val) : value(val) {
    }

    bool isNumber() const override { return true; }
    double getValue(const Variables &) const override { return value; }
    char getSymbol() const override { return '0'; }
    void print() const override { std::cout << value; }

private:
    double value;
};

class VariableToken : public Token {
public:
    VariableToken(char sym) : symbol(std::toupper(sym)) {
    }

    bool isVariable() const override { return true; }

    double getValue(const Variables &symbols) const override;

    char getSymbol() const override { return symbol; }
    void print() const override { std::cout << symbol; }

private:
    char symbol;
};

class OperatorToken : public Token {
public:
    OperatorToken(char sym) : symbol(sym) {
    }

    bool isOperator() const override { return true; }

    double getValue(const Variables &) const override {
        throw std::logic_error("Cannot get value from operator token");
    }

    char getSymbol() const override { return symbol; }
    void print() const override { std::cout << symbol; }

private:
    char symbol;
};

class FunctionToken : public Token {
public:
    FunctionToken(char sym) : symbol(std::toupper(sym)) {
    }

    bool isFunction() const override { return true; }

    double getValue(const Variables &) const override {
        throw std::logic_error("Cannot get value from function token directly");
    }

    char getSymbol() const override { return symbol; }

    void print() const override {
        switch (symbol) {
            case 'M': std::cout << "MIN";
                break;
            case 'X': std::cout << "MAX";
                break;
            case 'A': std::cout << "AVG";
                break;
            case 'S': std::cout << "SUM";
                break;
            case 'P': std::cout << "PRD";
                break;
            default: std::cout << "FUN" << symbol;
        }
    }

private:
    // M=MIN, X=MAX, A=AVG, S=SUM, P=PRD
    char symbol;
};

class LeftParenToken : public Token {
public:
    bool isLeftParen() const override { return true; }

    double getValue(const Variables &) const override {
        throw std::logic_error("Cannot get value from parenthesis");
    }

    char getSymbol() const override { return '('; }
    void print() const override { std::cout << '('; }
};

class RightParenToken : public Token {
public:
    bool isRightParen() const override { return true; }

    double getValue(const Variables &) const override {
        throw std::logic_error("Cannot get value from parenthesis");
    }

    char getSymbol() const override { return ')'; }
    void print() const override { std::cout << ')'; }
};

class SemicolonToken : public Token {
public:
    bool isSemicolon() const override { return true; }

    double getValue(const Variables &) const override {
        throw std::logic_error("Cannot get value from semicolon");
    }

    char getSymbol() const override { return ';'; }
    void print() const override { std::cout << ';'; }
};

class AssignmentToken : public Token {
public:
    bool isAssignment() const override { return true; }

    double getValue(const Variables &) const override {
        throw std::logic_error("Cannot get value from assignment");
    }

    char getSymbol() const override { return '='; }
    void print() const override { std::cout << '='; }
};

class EndToken : public Token {
public:
    bool isEnd() const override { return true; }
    double getValue(const Variables &) const override { return 0; }
    char getSymbol() const override { return '\0'; }
    void print() const override { std::cout << "END"; }
};
