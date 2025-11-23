#pragma once

#include <queue>
#include "Expression.hpp"

class ExpressionQueue {
public:
    ExpressionQueue() : nextId(1) {
    }

    ~ExpressionQueue() {
        while (!queue.empty()) {
            Expression *expr = queue.front();
            queue.pop();
            delete expr;
        }
    }

    void push(const char *expressionStr) {
        const char *ptr = expressionStr;

        while (std::isspace(*ptr)) ptr++;
        char var = *ptr++;

        while (std::isspace(*ptr)) ptr++;
        if (*ptr != '=') throw std::runtime_error("Missing '=' in expression");
        ptr++;

        while (std::isspace(*ptr)) ptr++;

        queue.push(new Expression(var, ptr, nextId++));
    }

    Expression *dequeue() {
        if (queue.empty()) {
            throw std::runtime_error("Queue is empty");
        }
        Expression *result = queue.front();
        queue.pop();
        return result;
    }

    Expression *front() {
        if (queue.empty()) {
            throw std::runtime_error("Queue is empty");
        }
        return queue.front();
    }

    bool isEmpty() const { return queue.empty(); }
    int size() const { return queue.size(); }

    void postpone(Expression *expr) {
        queue.push(expr);
    }

private:
    std::queue<Expression *> queue;
    int nextId;
};
