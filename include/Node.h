#pragma once
#include <string>
#include <vector>
#include <memory>
#include <algorithm>

// Forward declaration
class Observer;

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

    // Observer pattern: nodes notify observers when value changes
    void attach(std::shared_ptr<Observer> observer) {
        observers.push_back(observer);
    }

    void detach(std::shared_ptr<Observer> observer) {
        auto it = std::find(observers.begin(), observers.end(), observer);
        if (it != observers.end())
            observers.erase(it);
    }

    // Declaration only - implementation in Node.cpp
    void notify(int value);

protected:
    std::vector<std::shared_ptr<Node>> inputs;
    std::vector<std::shared_ptr<Observer>> observers;
};
