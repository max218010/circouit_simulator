#pragma once
#include "Node.h"
#include "LogicStrategy.h"
#include <memory>
#include <iostream>

// INPUT_HIGH: always outputs 1
class InputHighNode : public Node {
public:
    explicit InputHighNode(const std::string& id) : Node(id) {}
    int evaluate() override { return 1; }
};

// INPUT_LOW: always outputs 0
class InputLowNode : public Node {
public:
    explicit InputLowNode(const std::string& id) : Node(id) {}
    int evaluate() override { return 0; }
};

// GateNode: uses a Strategy to compute its output (Composite + Strategy)
class GateNode : public Node {
public:
    GateNode(const std::string& id, std::unique_ptr<LogicStrategy> strategy)
        : Node(id), strategy(std::move(strategy)) {}

    int evaluate() override {
        std::vector<int> inputValues;
        for (auto& input : inputs)
            inputValues.push_back(input->evaluate());
        return strategy->compute(inputValues);
    }

private:
    std::unique_ptr<LogicStrategy> strategy;
};

// ProbeNode: passes through its input and prints the result
class ProbeNode : public Node {
public:
    explicit ProbeNode(const std::string& id) : Node(id) {}

    int evaluate() override {
        int result = inputs.empty() ? 0 : inputs[0]->evaluate();
        std::cout << "Probe '" << identifier << "' = " << result << "\n";
        return result;
    }
};
