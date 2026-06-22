#include <iostream>
#include "Simulator.h"

int main(int argc, char* argv[]) {
    std::cout << "Logica simulator versie 0.14 build 1.\n";

    // Use argument if given, otherwise fall back to circuit.txt
    std::string inputFile = (argc >= 2) ? argv[1] : "circuit1.txt";

    // Facade pattern: simple interface hides complexity
    Simulator simulator;

    try {
        simulator.load(inputFile);
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        std::cerr << "Usage: circuit_simulator.exe <input_file.txt>\n";
        std::cerr << "Press Enter to exit...\n";
        std::cin.get();
        return 1;
    }

    std::cout << "\nOutput for all probe nodes:\n";
    simulator.run();
    std::cout << "\n...bye\n";

    // Keep window open when run by double-clicking
    std::cout << "\nPress Enter to exit...\n";
    std::cin.get();

    return 0;
}
