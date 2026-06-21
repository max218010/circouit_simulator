#pragma once
#include <string>
#include <vector>
#include <memory>

class Node {
public:
    std::string identifier;

    explicit Node(const std::string& id) : identifier(id) {}
    virtual ~Node() = default;

    // Evaluate this node's output (Chain of Responsibility)
    virtual int evaluate() = 0;

    // Add an input node (used when building the graph)
    virtual void addInput(std::shared_ptr<Node> input) {
        inputs.push_back(input);
    }

protected:
    std::vector<std::shared_ptr<Node>> inputs;
};
