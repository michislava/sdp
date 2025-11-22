// ExpressionTokenizer.hpp
#pragma once

#include "Operator.hpp"
#include "Token.hpp"
#include <cctype>
#include <stdexcept>

class ExpressionTokenizer {
public:
    ExpressionTokenizer(const char* expr)
        : expression(expr), position(0) {}

    Token* getNextToken() {
        skipWhitespace();

        if (expression[position] == '\0') {
            return new EndToken();
        }

        char current = expression[position];

        // Numbers
        if (std::isdigit(current) || current == '.') {
            return readNumber();
        }

        // Variables (single character)
        if (std::isalpha(current)) {
            // Check if it's a function (followed by '(')
            if (isFunctionCall()) {
                position++;
                return new FunctionToken(current);
            }
            position++;
            return new VariableToken(current);
        }

        // Operators - handle unary vs binary
        if (isOperator(current)) {
            return readOperator();
        }

        // Parentheses
        if (current == '(') {
            position++;
            return new LeftParenToken();
        }
        if (current == ')') {
            position++;
            return new RightParenToken();
        }

        // Semicolon
        if (current == ';') {
            position++;
            return new SemicolonToken();
        }

        // Assignment
        if (current == '=') {
            position++;
            return new AssignmentToken();
        }

        throw std::runtime_error(std::string("Invalid character: ") + current);
    }

    void reset() { position = 0; }

private:
    void skipWhitespace() {
        while (expression[position] && std::isspace(expression[position])) {
            position++;
        }
    }

    bool isFunctionCall() const {
        size_t i = position;
        while (std::isalpha(expression[i])) i++;
        while (std::isspace(expression[i])) i++;
        return expression[i] == '(';
    }

    bool isOperator(char c) const {
        return c == '+' || c == '-' || c == '*' || c == '/' || c == '^';
    }

    Token* readOperator() {
        char current = expression[position];

        // Check if it's unary
        bool isUnary = false;
        if (current == '+' || current == '-') {
            // It's unary if:
            // - At start of expression
            // - After an operator
            // - After left parenthesis
            // - After assignment (=)
            // - After semicolon
            if (position == 0) {
                isUnary = true;
            } else {
                char prev = expression[position - 1];
                isUnary = (prev == '(' || prev == '=' || isOperator(prev) || prev == ';');
            }
        }

        position++;

        if (isUnary) {
            // Return unary operator token
            if (current == '+') {
                std::cout << "DEBUG: Detected UNARY plus" << std::endl;
                return new OperatorToken('p'); // unary plus
            }
            if (current == '-') {
                std::cout << "DEBUG: Detected UNARY minus" << std::endl;
                return new OperatorToken('u'); // unary minus
            }
        } else {
            std::cout << "DEBUG: Detected BINARY operator '" << current << "'" << std::endl;
        }

        return new OperatorToken(current);
    }

    Token* readNumber() {
        double result = 0.0;
        double fraction = 1.0;
        bool hasDecimal = false;
        bool hasDigits = false;

        while (expression[position] != '\0') {
            char c = expression[position];

            if (std::isdigit(c)) {
                hasDigits = true;
                if (hasDecimal) {
                    fraction *= 0.1;
                    result += (c - '0') * fraction;
                } else {
                    result = result * 10 + (c - '0');
                }
            } else if (c == '.' && !hasDecimal) {
                hasDecimal = true;
            } else {
                break;
            }
            position++;
        }

        if (!hasDigits) {
            throw std::runtime_error("Invalid number format");
        }

        return new NumberToken(result);
    }

    const char* expression;
    size_t position;
};