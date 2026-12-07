#include <iostream>
#include <string>
#include "TrafficSimulator.h"
#include "Vehicle.h"

int main(int argc, char* argv[]) {
    bool bridgeMode = false;
    for (int i = 1; i < argc; ++i) {
        std::string arg(argv[i]);
        if (arg == "--bridge") {
            bridgeMode = true;
        }
    }

    endsem::TrafficSimulator simulator;

    if (bridgeMode) {
        // Keep stdout purely JSON lines; direct lifecycle diagnostics to stderr.
        endsem::Vehicle::setLifecycleLogStream(&std::cerr);
        std::string line;
        while (std::getline(std::cin, line)) {
            if (line.empty()) {
                continue;
            }
            std::string response = simulator.handleBridgeCommand(line);
            std::cout << response << "\n" << std::flush;
        }
        return 0;
    }

    simulator.runInteractiveCli(std::cin, std::cout, std::cerr);
    return 0;
}
