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
            : success(s), value(v), postponed(post) {
        }
    };

    EvaluationResult evaluateExpression(Expression *expr) {
        try {
            if (hasUndefinedVariables(expr->getExpression())) {
                std::cout << "Undefined Variables" << std::endl;
                return EvaluationResult(false, 0.0, true);
            }

            double result = evaluate(expr->getExpression());

            variables.setValue(expr->getVariable(), result);
            expr->setEvaluated(true);

            return EvaluationResult(true, result);
        } catch (const std::exception &e) {
            return EvaluationResult(false, 0.0);
        }
    }

    bool hasUndefinedVariables(const char *expression) const {
        ExpressionTokenizer tokenizer(expression);
        Token *token = tokenizer.getNextToken();

        while (!token->isEnd()) {
            if (token->isVariable()) {
                VariableToken *varToken = static_cast<VariableToken *>(token);
                if (!variables.isDefined(varToken->getSymbol())) {
                    delete token;
                    return true;
                }
            }
            Token *next = tokenizer.getNextToken();
            delete token;
            token = next;
        }
        delete token;
        return false;
    }

private:
    double evaluate(const char *expression) {
        std::queue<Token *> rpn = shuntingYard(expression);
        double result = evaluateRPN(rpn);

        while (!rpn.empty()) {
            delete rpn.front();
        }

        return result;
    }

    std::queue<Token *> shuntingYard(const char *expression) {
        ExpressionTokenizer tokenizer(expression);
        std::queue<Token *> outputQueue;
        std::stack<Token *> operatorStack;

        Token *token = tokenizer.getNextToken();

        while (!token->isEnd()) {
            if (token->isNumber() || token->isVariable()) {
                outputQueue.push(token);
            } else if (token->isOperator()) {
                OperatorToken *opToken = static_cast<OperatorToken *>(token);
                const Operator *op = OperatorSelector::getSelector()->selectOperator(opToken->getSymbol());

                if (!op) {
                    delete token;
                    throw std::runtime_error("Unknown operator");
                }

                while (!operatorStack.empty() && operatorStack.top()->isOperator()) {
                    OperatorToken *topOp = static_cast<OperatorToken *>(operatorStack.top());
                    const Operator *topOpObj = OperatorSelector::getSelector()->selectOperator(topOp->getSymbol());

                    if (topOpObj && topOpObj->priority >= op->priority) {
                        outputQueue.push(operatorStack.top());
                        operatorStack.pop();
                    } else {
                        break;
                    }
                }

                operatorStack.push(token);
            } else if (token->isLeftParen()) {
                operatorStack.push(token);
            } else if (token->isRightParen()) {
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

                delete operatorStack.top();
                operatorStack.pop();

                delete token;

            } else {
                delete token;
            }

            token = tokenizer.getNextToken();
        }

        while (!operatorStack.empty()) {
            if (operatorStack.top()->isLeftParen()) {
                throw std::runtime_error("Mismatched parentheses");
            }
            outputQueue.push(operatorStack.top());
            operatorStack.pop();
        }

        return outputQueue;
    }

    double evaluateRPN(std::queue<Token *> &rpnQueue) {
        std::stack<double> valueStack;

        int step = 0;
        while (!rpnQueue.empty()) {
            step++;
            Token *token = rpnQueue.front();
            rpnQueue.pop();

            if (token->isNumber()) {
                double value = token->getValue(variables);
                valueStack.push(value);
                delete token;
            } else if (token->isVariable()) {
                try {
                    double value = token->getValue(variables);
                    valueStack.push(value);
                } catch (const std::exception &e) {
                    delete token;
                    throw;
                }
                delete token;
            } else if (token->isOperator()) {
                OperatorToken *opToken = static_cast<OperatorToken *>(token);
                const Operator *op = OperatorSelector::getSelector()->selectOperator(opToken->getSymbol());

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
                    valueStack.push(result);
                } else {
                    if (valueStack.size() < 2) {
                        delete token;
                        throw std::runtime_error("Not enough operands for binary operator");
                    }
                    double right = valueStack.top();
                    valueStack.pop();
                    double left = valueStack.top();
                    valueStack.pop();
                    double result = op->apply(left, right);
                    valueStack.push(result);
                }
                delete token;
            } else {
                delete token;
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

        return result;
    }

    Variables variables;
};
