#pragma once
#include "Node.h"
#include "Observer.h"
#include "LogicStrategy.h"
#include <memory>
#include <iostream>

// INPUT_HIGH: always outputs 1
class InputHighNode : public Node {
public:
    explicit InputHighNode(const std::string& id) : Node(id) {}
    int evaluate() override { 
        int result = 1;
        notify(result);  // Notify observers (Observer pattern)
        return result;
    }
};

// INPUT_LOW: always outputs 0
class InputLowNode : public Node {
public:
    explicit InputLowNode(const std::string& id) : Node(id) {}
    int evaluate() override { 
        int result = 0;
        notify(result);  // Notify observers (Observer pattern)
        return result;
    }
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
        
        int result = strategy->compute(inputValues);
        notify(result);  // Notify observers (Observer pattern)
        return result;
    }

private:
    std::unique_ptr<LogicStrategy> strategy;
};

// ProbeNode: an observer that prints the value (Observer pattern)
class ProbeNode : public Node, public Observer {
public:
    explicit ProbeNode(const std::string& id) : Node(id) {}

    int evaluate() override {
        int result = inputs.empty() ? 0 : inputs[0]->evaluate();
        // When evaluated, the input will notify us via the Observer pattern
        return result;
    }

    // Observer callback: called when an observed node's value changes
    void update(const std::string& nodeId, int value) override {
        // Only print if we're directly monitoring this node
        if (!inputs.empty() && inputs[0]->identifier == nodeId) {
            std::cout << "Probe '" << identifier << "' = " << value << "\n";
        }
    }
};
