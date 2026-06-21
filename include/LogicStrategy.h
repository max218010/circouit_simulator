#pragma once
#include <vector>

// Strategy pattern: each gate type implements its own logic
class LogicStrategy {
public:
    virtual ~LogicStrategy() = default;
    virtual int compute(const std::vector<int>& inputs) const = 0;
};

class AndStrategy : public LogicStrategy {
public:
    int compute(const std::vector<int>& inputs) const override {
        for (int v : inputs) if (v == 0) return 0;
        return 1;
    }
};

class OrStrategy : public LogicStrategy {
public:
    int compute(const std::vector<int>& inputs) const override {
        for (int v : inputs) if (v == 1) return 1;
        return 0;
    }
};

class NotStrategy : public LogicStrategy {
public:
    int compute(const std::vector<int>& inputs) const override {
        return inputs.empty() ? 0 : !inputs[0];
    }
};

class NandStrategy : public LogicStrategy {
public:
    int compute(const std::vector<int>& inputs) const override {
        for (int v : inputs) if (v == 0) return 1;
        return 0;
    }
};

class NorStrategy : public LogicStrategy {
public:
    int compute(const std::vector<int>& inputs) const override {
        for (int v : inputs) if (v == 1) return 0;
        return 1;
    }
};

class XorStrategy : public LogicStrategy {
public:
    int compute(const std::vector<int>& inputs) const override {
        int result = 0;
        for (int v : inputs) result ^= v;
        return result;
    }
};
