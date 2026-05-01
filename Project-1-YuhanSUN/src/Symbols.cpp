#include "Symbols.h"

#include <sstream>
#include <stdexcept>

Symbols::Symbols(std::string identifier, int value) : identifier_(std::move(identifier)), value_(value) {}

const std::string& Symbols::identifier() const { return identifier_; }
int Symbols::value() const { return value_; }

void Symbols::performOperation(const std::string& operation, int operand) {
    if (operation == "=") {
        value_ = operand;
    } else if (operation == "+=") {
        value_ += operand;
    } else if (operation == "-=") {
        value_ -= operand;
    } else if (operation == "*=") {
        value_ *= operand;
    } else if (operation == "/=") {
        if (operand == 0) {
            throw std::runtime_error("Division by zero for identifier: " + identifier_);
        }
        value_ /= operand;
    } else {
        throw std::runtime_error("Unknown operation: " + operation);
    }
}

std::string Symbols::toString() const {
    std::ostringstream ss;
    ss << identifier_ << " = " << value_;
    return ss.str();
}

