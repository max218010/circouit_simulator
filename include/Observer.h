#pragma once
#include <string>
#include <memory>

// Forward declaration
class Node;

// Observer pattern: probes observe nodes for value changes
class Observer {
public:
    virtual ~Observer() = default;
    virtual void update(const std::string& nodeId, int value) = 0;
};
