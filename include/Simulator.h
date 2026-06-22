#pragma once
#include "Circuit.h"
#include "Parser.h"
#include <string>

// Facade pattern: simple interface hiding Parser + Circuit complexity
class Simulator {
public:
    Simulator() : circuit(std::make_unique<Circuit>()), parser(std::make_unique<Parser>()) {}

    void load(const std::string& filename) {
        parser->parse(filename, *circuit);
    }

    void run() {
        circuit->simulate();
    }

    std::shared_ptr<Node> getNode(const std::string& id) {
        return circuit->getNode(id);
    }

private:
    std::unique_ptr<Circuit> circuit;
    std::unique_ptr<Parser> parser;
};
