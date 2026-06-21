#include <iostream>
#include "Circuit.h"
#include "Parser.h"

int main(int argc, char* argv[]) {
    std::cout << "Logica simulator versie 0.14 build 1.\n";

    // Use argument if given, otherwise fall back to full_adder.txt next to the exe
    std::string inputFile = (argc >= 2) ? argv[1] : "full_adder.txt";

    Circuit circuit;
    Parser parser;

    try {
        parser.parse(inputFile, circuit);
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        std::cerr << "Usage: circuit_simulator.exe <input_file.txt>\n";
        std::cerr << "Press Enter to exit...\n";
        std::cin.get();
        return 1;
    }

    std::cout << "\nOutput for all probe nodes:\n";
    circuit.simulate();
    std::cout << "\n...bye\n";

    // Keep window open when run by double-clicking
    std::cout << "\nPress Enter to exit...\n";
    std::cin.get();

    return 0;
}
