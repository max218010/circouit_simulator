#pragma once
#include "Node.h"
#include "NodeTypes.h"
#include "LogicStrategy.h"
#include <string>
#include <memory>
#include <stdexcept>

// Factory pattern: creates the right Node subclass from a descriptor string
class NodeFactory {
public:
    static std::shared_ptr<Node> create(const std::string& id, const std::string& descriptor) {
        if (descriptor == "INPUT_HIGH")
            return std::make_shared<InputHighNode>(id);
        if (descriptor == "INPUT_LOW")
            return std::make_shared<InputLowNode>(id);
        if (descriptor == "PROBE")
            return std::make_shared<ProbeNode>(id);
        if (descriptor == "AND")
            return std::make_shared<GateNode>(id, std::make_unique<AndStrategy>());
        if (descriptor == "OR")
            return std::make_shared<GateNode>(id, std::make_unique<OrStrategy>());
        if (descriptor == "NOT")
            return std::make_shared<GateNode>(id, std::make_unique<NotStrategy>());
        if (descriptor == "NAND")
            return std::make_shared<GateNode>(id, std::make_unique<NandStrategy>());
        if (descriptor == "NOR")
            return std::make_shared<GateNode>(id, std::make_unique<NorStrategy>());
        if (descriptor == "XOR")
            return std::make_shared<GateNode>(id, std::make_unique<XorStrategy>());

        throw std::invalid_argument("Unknown node descriptor: " + descriptor);
    }
};
