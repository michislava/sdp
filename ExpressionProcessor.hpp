#pragma once

#include <iostream>
#include "ExpressionQueue.hpp"
#include "Expression.hpp"
#include "ExpressionCalculator.hpp"

class ExpressionProcessor {
public:
    ExpressionProcessor(const std::string& controlSeq)
        : controlSequence(controlSeq), expressionCounter(0) {}

    void run() {
        processControlSequence();
        handleRemainingExpressions();
    }

    void addExpression(const std::string& expression) {
        try {
            queue.push(expression.c_str());
            std::cout << expression << std::endl;
            expressionCounter++;
            std::cout << "Expression (" << expressionCounter << ") was read." << std::endl;
        } catch (const std::exception& e) {
            std::cout << "Error reading expression: " << e.what() << std::endl;
        }
    }

    void processCalcCommand() {
        try {
            if (queue.isEmpty()) {
                std::cout << "Error: No expressions to calculate" << std::endl;
                return;
            }

            Expression* expr = queue.front();
            ExpressionCalculator::EvaluationResult result = calculator.evaluateExpression(expr);

            if (result.postponed) {
                std::cout << "Expression (" << expr->getId() << ") was postponed." << std::endl;
                queue.postpone(expr);
                queue.dequeue();
            } else if (result.success) {
                std::cout << "Expression (" << expr->getId() << ") was calculated. The value of "
                          << expr->getVariable() << " is now " << result.value << std::endl;
                delete expr; // Clean up memory
                queue.dequeue();
            } else {
                std::cout << "Error calculating expression (" << expr->getId() << ")" << std::endl;
                delete expr; // Clean up memory
                queue.dequeue();
            }

        } catch (const std::exception& e) {
            std::cout << "Error processing calculation: " << e.what() << std::endl;
        }
    }

private:
    void processControlSequence() {
        for (char command : controlSequence) {
            try {
                switch (std::toupper(command)) {
                    case 'R':
                        processReadCommand();
                        break;
                    case 'C':
                        processCalcCommand();
                        break;
                    default:
                        std::cout << "Invalid command in control sequence: " << command << std::endl;
                }
            } catch (const std::exception& e) {
                std::cout << "Error processing command '" << command << "': " << e.what() << std::endl;
            }
        }
    }

    void processReadCommand() {
        std::cout << "Enter expression: ";
        std::string expression;
        std::getline(std::cin, expression);
        addExpression(expression);
    }

    void handleRemainingExpressions() {
        if (queue.isEmpty()) return;

        std::cout << "\nThere are " << queue.size() << " remaining expressions." << std::endl;
        std::cout << "Calculate remaining expressions? (y/n): ";

        std::string response;
        std::getline(std::cin, response);

        if (response == "y" || response == "Y") {
            while (!queue.isEmpty()) {
                processCalcCommand();
            }
        } else {
            std::cout << "Discarding remaining expressions." << std::endl;
            // Clean up memory
            while (!queue.isEmpty()) {
                delete queue.dequeue();
            }
        }
    }

    ExpressionQueue queue;
    ExpressionCalculator calculator;
    std::string controlSequence;
    int expressionCounter;
};