#pragma once
#include "Circuit.h"
#include "NodeFactory.h"
#include <fstream>
#include <sstream>
#include <string>
#include <stdexcept>
#include <algorithm>

// Parses the input-file format described in Bijlage B
class Parser {
public:
    void parse(const std::string& filename, Circuit& circuit) {
        std::ifstream file(filename);
        if (!file.is_open())
            throw std::runtime_error("Cannot open file: " + filename);

        std::string line;

        while (std::getline(file, line)) {
            // Strip comments (everything after '#')
            auto commentPos = line.find('#');
            if (commentPos != std::string::npos)
                line = line.substr(0, commentPos);

            // Remove whitespace
            line.erase(std::remove_if(line.begin(), line.end(), ::isspace), line.end());

            if (line.empty()) continue;

            // Remove trailing semicolon
            if (!line.empty() && line.back() == ';')
                line.pop_back();

            auto colonPos = line.find(':');
            if (colonPos == std::string::npos) continue;

            std::string left  = line.substr(0, colonPos);
            std::string right = line.substr(colonPos + 1);

            if (isNodeDescriptor(right)) {
                // Node section: LEFT:DESCRIPTOR
                auto node = NodeFactory::create(left, right);
                circuit.addNode(node);
            } else {
                // Edge section: SOURCE:TARGET1,TARGET2,...
                std::istringstream ss(right);
                std::string target;
                while (std::getline(ss, target, ',')) {
                    if (!target.empty())
                        circuit.addEdge(left, target);
                }
            }
        }

        circuit.buildConnections();
    }

private:
    bool isNodeDescriptor(const std::string& s) {
        static const std::vector<std::string> descriptors = {
            "INPUT_HIGH","INPUT_LOW","PROBE","AND","OR","NOT","NAND","NOR","XOR"
        };
        for (auto& d : descriptors)
            if (s == d) return true;
        return false;
    }
};
