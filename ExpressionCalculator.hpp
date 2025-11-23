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
    int countArguments(const char *start, const char *end) {
        int count = 1; // At least one argument
        int parenLevel = 0;

        for (const char *ptr = start; ptr < end; ptr++) {
            if (*ptr == '(') parenLevel++;
            else if (*ptr == ')') parenLevel--;
            else if (*ptr == ';' && parenLevel == 0) {
                count++;
            }
        }
        return count;
    }

    void parseAndEvaluateArguments(const char *start, const char *end,
                                   std::stack<double> &argValues, int expectedCount) {
        const char *current = start;
        int foundCount = 0;

        while (current < end && foundCount < expectedCount) {
            const char *argEnd = findArgumentEnd(current, end);

            if (argEnd > current) {
                int argLen = argEnd - current;
                char *argStr = new char[argLen + 1];

                for (int i = 0; i < argLen; i++) {
                    argStr[i] = current[i];
                }
                argStr[argLen] = '\0';

                double argValue = evaluate(argStr);
                argValues.push(argValue);
                foundCount++;

                delete[] argStr;
            }

            current = argEnd;
            if (*current == ';') current++;

            while (current < end && std::isspace(*current)) current++;
        }

        if (foundCount != expectedCount) {
            throw std::runtime_error("Argument count mismatch");
        }
    }

    const char *findArgumentEnd(const char *start, const char *end) {
        int parenLevel = 0;
        const char *ptr = start;

        while (ptr < end) {
            if (*ptr == '(') {
                parenLevel++;
            } else if (*ptr == ')') {
                if (parenLevel == 0) break;
                parenLevel--;
            } else if (*ptr == ';' && parenLevel == 0) {
                break;
            }
            ptr++;
        }

        return ptr;
    }

    bool isFunctionCall(const char *expr, const char *&endPos) {
        // Check if starts with function name followed by '('
        const char *ptr = expr;

        // Skip whitespace
        while (std::isspace(*ptr)) ptr++;

        // Check for function names (case insensitive)
        if ((std::toupper(ptr[0]) == 'M' && std::toupper(ptr[1]) == 'I' && std::toupper(ptr[2]) == 'N' && ptr[3] == '(')
            ||
            (std::toupper(ptr[0]) == 'M' && std::toupper(ptr[1]) == 'A' && std::toupper(ptr[2]) == 'X' && ptr[3] == '(')
            ||
            (std::toupper(ptr[0]) == 'A' && std::toupper(ptr[1]) == 'V' && std::toupper(ptr[2]) == 'G' && ptr[3] == '(')
            ||
            (std::toupper(ptr[0]) == 'S' && std::toupper(ptr[1]) == 'U' && std::toupper(ptr[2]) == 'M' && ptr[3] == '(')
            ||
            (std::toupper(ptr[0]) == 'P' && std::toupper(ptr[1]) == 'R' && std::toupper(ptr[2]) == 'D' && ptr[3] ==
             '(')) {
            // Find the matching closing parenthesis
            int parenCount = 1;
            const char *search = ptr + 4; // Skip "MIN("
            while (*search && parenCount > 0) {
                if (*search == '(') parenCount++;
                else if (*search == ')') parenCount--;
                search++;
            }

            if (parenCount == 0) {
                endPos = search; // Points after the closing ')'
                return true;
            }
        }
        return false;
    }

    double evaluate(const char *expression) {
        const char *current = expression;

        // Keep processing until we've handled all function calls
        while (true) {
            const char *funcEnd = nullptr;
            if (isFunctionCall(current, funcEnd)) {
                // This is a function call - evaluate it
                return evaluateFunctionCall(current, funcEnd);
            } else {
                // No more function calls - use normal evaluation
                std::queue<Token *> rpn = shuntingYard(current);
                double result = evaluateRPN(rpn);

                // Cleanup
                while (!rpn.empty()) {
                    delete rpn.front();
                    rpn.pop();
                }
                return result;
            }
        }
    }

    double evaluateFunctionCall(const char *funcStart, const char *funcEnd) {
        // Extract function name
        char funcType = std::toupper(funcStart[0]);

        // Find opening parenthesis
        const char *openParen = funcStart;
        while (*openParen != '(') openParen++;

        // Parse arguments between parentheses
        const char *argStart = openParen + 1; // After '('
        const char *argEnd = funcEnd - 1; // Before ')'

        // Count arguments first
        int argCount = countArguments(argStart, argEnd);

        // Evaluate arguments and store results in a stack
        std::stack<double> argValues;
        parseAndEvaluateArguments(argStart, argEnd, argValues, argCount);

        // Apply the function
        return applyFunction(funcType, argValues, argCount);
    }

    double applyFunction(char funcType, std::stack<double> &args, int count) {
        if (count == 0) {
            throw std::invalid_argument("Function requires at least one argument");
        }

        switch (funcType) {
            case 'M': return applyMIN(args, count);
            case 'X': return applyMAX(args, count);
            case 'A': return applyAVG(args, count);
            case 'S': return applySUM(args, count);
            case 'P': return applyPRD(args, count);
            default: throw std::runtime_error("Unknown function type");
        }
    }

    double applyMIN(std::stack<double> &args, int count) {
        double result = args.top();
        args.pop();
        count--;

        while (count > 0) {
            double val = args.top();
            args.pop();
            if (val < result) result = val;
            count--;
        }
        return result;
    }

    double applyMAX(std::stack<double> &args, int count) {
        double result = args.top();
        args.pop();
        count--;

        while (count > 0) {
            double val = args.top();
            args.pop();
            if (val > result) result = val;
            count--;
        }
        return result;
    }

    double applyAVG(std::stack<double> &args, int count) {
        return applySUM(args, count) / count;
    }

    double applySUM(std::stack<double> &args, int count) {
        double result = 0;
        while (count > 0) {
            result += args.top();
            args.pop();
            count--;
        }
        return result;
    }

    double applyPRD(std::stack<double> &args, int count) {
        double result = 1;
        while (count > 0) {
            result *= args.top();
            args.pop();
            count--;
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

                if (op->isUnary) {
                    operatorStack.push(token);
                } else {
                    while (!operatorStack.empty() && operatorStack.top()->isOperator()) {
                        OperatorToken *topOp = static_cast<OperatorToken *>(operatorStack.top());
                        const Operator *topOpObj = OperatorSelector::getSelector()->selectOperator(topOp->getSymbol());

                        if (topOpObj && !topOpObj->isUnary && topOpObj->priority >= op->priority) {
                            outputQueue.push(operatorStack.top());
                            operatorStack.pop();
                        } else {
                            break;
                        }
                    }
                    operatorStack.push(token);
                }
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
