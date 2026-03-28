#include <iostream>
#include <sstream>
#include <fstream>
#include <vector>
#include "Stitcher.h"

void processStream(std::istream& is, Stitcher& stitcher) {
    std::string line;
    while (std::getline(is, line)) {
        if (line.empty() || line[0] == '#') continue;
        std::istringstream iss(line);
        std::string type;
        if (iss >> type) {
            if (type == "FF") {
                std::string id;
                int x, y;
                if (iss >> id >> x >> y) {
                    stitcher.addFlipFlop(FlipFlop(id, x, y));
                }
            } else if (type == "CONSTRAINT") {
                std::string before, after;
                if (iss >> before >> after) {
                    stitcher.addConstraint(before, after);
                }
            }
        }
    }
}

int main(int argc, char* argv[]) {
    try {
        Stitcher stitcher;

        if (argc > 1) {
            std::ifstream file(argv[1]);
            if (!file) {
                std::cerr << "Could not open file: " << argv[1] << "\n";
                return 1;
            }
            processStream(file, stitcher);
        } else {
            // Provide a quick default inline example if nothing is piped in
            // For real stdin this works, but we can default easily
            std::cout << "Reading from standard input (Ctrl+D/Ctrl+Z to end). Format:\n";
            std::cout << "FF <id> <x> <y>\n";
            std::cout << "CONSTRAINT <before> <after>\n";
            processStream(std::cin, stitcher);
        }

        std::cout << "Starting stitch process...\n";
        std::vector<FlipFlop> chain = stitcher.stitch();
        
        int initial_len = stitcher.calculateWirelength(chain);
        std::cout << "Initial Manhattan Wirelength (Nearest Neighbor): " << initial_len << "\n";

        std::cout << "Running relocation local search optimization...\n";
        stitcher.optimizeChain(chain);

        int optimized_len = stitcher.calculateWirelength(chain);
        std::cout << "Optimized Manhattan Wirelength: " << optimized_len << "\n";
        
        std::cout << "\nFinal Scan Chain Order:\n";
        for (const auto& ff : chain) {
            std::cout << ff.id << " (" << ff.x << ", " << ff.y << ")\n";
        }

    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }

    return 0;
}
