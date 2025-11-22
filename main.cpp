#include <iostream>
#include <vector>
#include "ExpressionProcessor.hpp"

void runTest(const std::string& testName, const std::string& controlSequence, const std::vector<const char*>& expressions) {
    std::cout << "=== " << testName << " ===" << std::endl;

    try {
        ExpressionProcessor processor(controlSequence);

        // Simulate user input
        for (const char* expr : expressions) {
            processor.addExpression(expr);
        }

        processor.run();
    } catch (const std::exception& e) {
        std::cout << "Test failed with error: " << e.what() << std::endl;
    }
    std::cout << "=== End " << testName << " ===\n" << std::endl;
}

void testBasicOperations() {
    std::vector<const char*> expressions = {
        "x = 2 + 3",
        "y = 5 * 4",
        "z = x + y"
    };
    runTest("Basic Operations", "RCCRCC", expressions);
}

void testVariableDependency() {
    std::vector<const char*> expressions = {
        "x = 2 * y",  // Should be postponed - y undefined
        "y = 5",       // Define y
        "z = x + 1"    // Should work after x is calculated
    };
    runTest("Variable Dependency", "RRCCRC", expressions);
}

void testFunctionCalls() {
    std::vector<const char*> expressions = {
        "x = SUM(1; 2; 3)",
        "y = AVG(4; 6; 8)",
        "z = MIN(x; y; 5)"
    };
    runTest("Function Calls", "RRRCCC", expressions);
}

void testComplexExpression() {
    std::vector<const char*> expressions = {
        "a = 2 + 3 * 4",           // 14
        "b = (2 + 3) * 4",         // 20
        "c = a + b * 2",           // 54
        "d = MIN(a; b; c) + MAX(a; b; c)"  // 14 + 54 = 68
    };
    runTest("Complex Expressions", "RRRRCCCC", expressions);
}

void testPostponement() {
    std::vector<const char*> expressions = {
        "x = 2 * y",      // Postponed - y undefined
        "y = 3 * z",      // Postponed - z undefined
        "z = 5",          // Define z
        "w = x + y + z"   // Should calculate after all others
    };
    runTest("Postponement Chain", "RRRRCCCC", expressions);
}

void testErrorHandling() {
    std::vector<const char*> expressions = {
        "x = 2 +",        // Invalid expression
        "y = 5 / 0",      // Division by zero
        "z = 3 * 4"       // Valid
    };
    runTest("Error Handling", "RRRCCC", expressions);
}

void testOriginalExample() {
    std::vector<const char*> expressions = {
        "x = 2 * SUM(x; 4.5+2*y; 1.5)",
        "y = 5+6 * -2",
        "z = SUM(MIN(1; 2; 3); SUM(1))",
        "x = 5*6",
        "y = 2 * x"
    };
    runTest("Original Assignment Example", "RRRCCRCCRCC", expressions);
}

void testUnaryOperators() {
    std::vector<const char*> expressions = {
        "x = +5",         // Unary plus
        "y = -3",         // Unary minus
        "z = x + -y",     // Mixed unary and binary
        "w = -(-x)"       // Nested unary
    };
    runTest("Unary Operators", "RRRRCCCC", expressions);
}

void testPowerOperator() {
    std::vector<const char*> expressions = {
        "x = 2 ^ 3",      // 8
        "y = 4 ^ 0.5",    // 2
        "z = x ^ y"       // 8^2 = 64
    };
    runTest("Power Operator", "RRRCCC", expressions);
}

void testAllFunctions() {
    std::vector<const char*> expressions = {
        "a = MIN(5; 3; 8; 2)",     // 2
        "b = MAX(5; 3; 8; 2)",     // 8
        "c = AVG(2; 4; 6)",        // 4
        "d = SUM(1; 2; 3; 4)",     // 10
        "e = PRD(2; 3; 4)"         // 24
    };
    runTest("All Functions", "RRRRRCCCCC", expressions);
}

void testNestedFunctions() {
    std::vector<const char*> expressions = {
        "x = SUM(MIN(1; 2); MAX(3; 4))",  // SUM(1, 4) = 5
        "y = AVG(SUM(1;2); PRD(2;3))"     // AVG(3, 6) = 4.5
    };
    runTest("Nested Functions", "RRCC", expressions);
}

int main() {
    std::string controlSequence;
    std::cout<<"Enter Control Sequence: ";
    std::getline(std::cin, controlSequence);
    try {
        ExpressionProcessor processor(controlSequence);
        processor.run();
    } catch (const std::exception& e) {
        std::cout << "Fatal error: " << e.what() << std::endl;
        return 1;
    }
}

