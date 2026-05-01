#pragma once

#include <string>

class Symbols {
public:
    Symbols(std::string identifier, int value);

    const std::string& identifier() const;
    int value() const;

    void performOperation(const std::string& operation, int operand);
    std::string toString() const;

private:
    std::string identifier_;
    int value_;
};

