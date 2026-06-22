#pragma once
#include "Node.h"
#include "NodeTypes.h"
#include <unordered_map>
#include <vector>
#include <string>
#include <memory>

// Holds the adjacency list (graph) and drives the simulation
class Circuit {
public:
    // Add a node to the circuit
    void addNode(std::shared_ptr<Node> node) {
        nodes[node->identifier] = node;
    }

    // Connect source -> target (edge)
    void addEdge(const std::string& sourceId, const std::string& targetId) {
        adjacency[sourceId].push_back(targetId);
    }

    // Wire up all edges after parsing is complete
    void buildConnections() {
        for (auto& [sourceId, targets] : adjacency) {
            for (auto& targetId : targets) {
                if (nodes.count(sourceId) && nodes.count(targetId)) {
                    auto source = nodes[sourceId];
                    auto target = nodes[targetId];
                    
                    target->addInput(source);
                    
                    // Observer pattern: if target is a ProbeNode, it observes source
                    ProbeNode* probe = dynamic_cast<ProbeNode*>(target.get());
                    if (probe) {
                        auto probePtr = std::dynamic_pointer_cast<Observer>(
                            std::dynamic_pointer_cast<ProbeNode>(
                                nodes[targetId]
                            )
                        );
                        if (probePtr)
                            source->attach(probePtr);
                    }
                }
            }
        }
    }

    // Run simulation: evaluate all probe nodes (Chain of Responsibility)
    void simulate() {
        for (auto& [id, node] : nodes) {
            // Dynamic cast to check if it's a probe
            if (dynamic_cast<ProbeNode*>(node.get()))
                node->evaluate();
        }
    }

    std::shared_ptr<Node> getNode(const std::string& id) {
        return nodes.count(id) ? nodes[id] : nullptr;
    }

private:
    std::unordered_map<std::string, std::shared_ptr<Node>> nodes;
    std::unordered_map<std::string, std::vector<std::string>> adjacency;
};
