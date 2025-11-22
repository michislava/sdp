#pragma once

#include "Variables.hpp"
#include "Expression.hpp"
#include "ExpressionTokenizer.hpp"
#include "Token.hpp"

#include <queue>
#include <stack>


class ExpressionCalculator {
public:
    struct EvaluationResult {
        bool success;
        double value;
        bool postponed;

        EvaluationResult(bool s, double v = 0.0, bool post = false)
            : success(s), value(v), postponed(post) {}
    };

    EvaluationResult evaluateExpression(Expression* expr) {
        try {
            // Check for undefined variables
            if (hasUndefinedVariables(expr->getExpression())) {
                std::cout << "Undefined Variables" << std::endl;
                return EvaluationResult(false, 0.0, true);
            }

            // Evaluate the expression
            double result = evaluate(expr->getExpression());

            variables.setValue(expr->getVariable(), result);
            expr->setEvaluated(true);

            return EvaluationResult(true, result);

        } catch (const std::exception& e) {
            return EvaluationResult(false, 0.0);
        }
    }

    bool hasUndefinedVariables(const char* expression) const {
        ExpressionTokenizer tokenizer(expression);
        Token* token = tokenizer.getNextToken();

        while (!token->isEnd()) {
            if (token->isVariable()) {
                VariableToken* varToken = static_cast<VariableToken*>(token);
                if (!variables.isDefined(varToken->getSymbol())) {
                    delete token;
                    return true;
                }
            }
            Token* next = tokenizer.getNextToken();
            delete token;
            token = next;
        }
        delete token;
        return false;
    }

private:
    double evaluate(const char* expression) {
        std::queue<Token*> rpn = shuntingYard(expression);
        double result = evaluateRPN(rpn);

        // Cleanup tokens
        while (!rpn.empty()) {
            delete rpn.front();
        }

        return result;
    }

    std::queue<Token*> shuntingYard(const char* expression) {
        std::cout << "DEBUG shuntingYard: '" << expression << "'" << std::endl;
    ExpressionTokenizer tokenizer(expression);
    std::queue<Token*> outputQueue;
    std::stack<Token*> operatorStack;

    Token* token = tokenizer.getNextToken();
    bool expectUnary = true;

    while (!token->isEnd()) {
        std::cout << "DEBUG ShuntingYard processing: ";
        token->print();
        std::cout << " (expectUnary=" << expectUnary << ")" << std::endl;

        if (token->isNumber() || token->isVariable()) {
            outputQueue.push(token);
            expectUnary = false;
        }
        else if (token->isOperator()) {
            OperatorToken* opToken = static_cast<OperatorToken*>(token);
            const Operator* op = OperatorSelector::getSelector()->selectOperator(opToken->getSymbol());

            if (!op) {
                delete token;
                throw std::runtime_error("Unknown operator");
            }

            // Handle operator precedence
            while (!operatorStack.empty() &&
                   operatorStack.top()->isOperator()) {
                OperatorToken* topOp = static_cast<OperatorToken*>(operatorStack.top());
                const Operator* topOpObj = OperatorSelector::getSelector()->selectOperator(topOp->getSymbol());

                if (topOpObj && topOpObj->priority >= op->priority) {
                    outputQueue.push(operatorStack.top());
                    operatorStack.pop();
                } else {
                    break;
                }
            }

            operatorStack.push(token);
            expectUnary = true;
        }
        else if (token->isLeftParen()) {
            operatorStack.push(token);
            expectUnary = true;
        }
        else if (token->isRightParen()) {
            // FIXED: Move operators from stack to output until left paren
            bool foundLeftParen = false;
            while (!operatorStack.empty()) {
                if (operatorStack.top()->isLeftParen()) {
                    foundLeftParen = true;
                    break;
                }
                outputQueue.push(operatorStack.top());
                operatorStack.pop();
            }

            if (!foundLeftParen) {
                delete token;
                throw std::runtime_error("Mismatched parentheses");
            }

            // Remove the left paren from stack (but don't push to output)
            delete operatorStack.top();
            operatorStack.pop();

            // Delete the right paren token (we're done with it)
            delete token;

            expectUnary = false;
        }
        else {
            // For other token types, just skip
            delete token;
        }

        token = tokenizer.getNextToken();
    }

    // Pop all remaining operators from stack to output
    while (!operatorStack.empty()) {
        if (operatorStack.top()->isLeftParen()) {
            throw std::runtime_error("Mismatched parentheses");
        }
        outputQueue.push(operatorStack.top());
        operatorStack.pop();
    }

    std::cout << "DEBUG: Shunting Yard completed. RPN queue size: " << outputQueue.size() << std::endl;

    // Debug: Print the RPN queue
    std::cout << "DEBUG RPN output: ";
    std::queue<Token*> debugQueue = outputQueue;
    while (!debugQueue.empty()) {
        debugQueue.front()->print();
        std::cout << " ";
        debugQueue.pop();
    }
    std::cout << std::endl;

    return outputQueue;
}

    double evaluateRPN(std::queue<Token*>& rpnQueue) {
    std::stack<double> valueStack;
    std::cout << "DEBUG evaluateRPN: starting with " << rpnQueue.size() << " tokens" << std::endl;

    int step = 0;
    while (!rpnQueue.empty()) {
        step++;
        Token* token = rpnQueue.front();
        rpnQueue.pop();

        std::cout << "DEBUG RPN step " << step << ": processing ";
        token->print();
        std::cout << std::endl;

        if (token->isNumber()) {
            double value = token->getValue(variables);
            std::cout << "DEBUG: Pushing number " << value << " to stack" << std::endl;
            valueStack.push(value);
            delete token;
        }
        else if (token->isVariable()) {
            try {
                double value = token->getValue(variables);
                std::cout << "DEBUG: Pushing variable value " << value << " to stack" << std::endl;
                valueStack.push(value);
            } catch (const std::exception& e) {
                delete token;
                throw; // Re-throw the undefined variable error
            }
            delete token;
        }
        else if (token->isOperator()) {
            OperatorToken* opToken = static_cast<OperatorToken*>(token);
            const Operator* op = OperatorSelector::getSelector()->selectOperator(opToken->getSymbol());

            if (!op) {
                delete token;
                throw std::runtime_error("Unknown operator in RPN");
            }

            if (op->isUnary) {
                if (valueStack.empty()) {
                    delete token;
                    throw std::runtime_error("Not enough operands for unary operator");
                }
                double operand = valueStack.top();
                valueStack.pop();
                double result = op->applyUnary(operand);
                std::cout << "DEBUG: Unary operation " << opToken->getSymbol()
                          << " on " << operand << " = " << result << std::endl;
                valueStack.push(result);
            } else {
                if (valueStack.size() < 2) {
                    std::cout << "DEBUG ERROR: Stack has " << valueStack.size()
                              << " elements, need 2 for binary operator" << std::endl;
                    delete token;
                    throw std::runtime_error("Not enough operands for binary operator");
                }
                double right = valueStack.top();
                valueStack.pop();
                double left = valueStack.top();
                valueStack.pop();
                double result = op->apply(left, right);
                std::cout << "DEBUG: Binary operation " << left << " "
                          << opToken->getSymbol() << " " << right << " = " << result << std::endl;
                valueStack.push(result);
            }
            delete token;
        }
        else {
            // Skip other token types
            std::cout << "DEBUG: Skipping token type" << std::endl;
            delete token;
        }

        std::cout << "DEBUG: Stack size is now " << valueStack.size() << std::endl;
        if (!valueStack.empty()) {
            std::cout << "DEBUG: Stack top = " << valueStack.top() << std::endl;
        }
    }

    if (valueStack.empty()) {
        throw std::runtime_error("No result - empty stack");
    }

    if (valueStack.size() != 1) {
        std::cout << "DEBUG ERROR: Stack has " << valueStack.size() << " elements, expected 1" << std::endl;
        throw std::runtime_error("Too many values left on stack");
    }

    double result = valueStack.top();
    valueStack.pop();

    std::cout << "DEBUG: Final result = " << result << std::endl;
    return result;
}
    Variables variables;

};

