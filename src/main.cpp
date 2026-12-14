#include "Scheduler.h"
#include <iostream>
#include <stdexcept>
#include <string>

int main(int argc, char* argv[]) {
    try {
        std::string input = "input_files/patients1.txt";
        std::string output = "outputfile.txt";
        ProgramMode mode = SILENT;
        for (int i = 1; i < argc; ++i) {
            const std::string arg = argv[i];
            if (arg == "--help" || arg == "-h") {
                std::cout << "Usage: physiotherapy_sim [--input FILE] [--output FILE] "
                             "[--silent | --interactive]\n";
                return 0;
            } else if (arg == "--input" || arg == "--output") {
                if (++i >= argc) throw std::runtime_error("Missing value for " + arg);
                (arg == "--input" ? input : output) = argv[i];
            } else if (arg == "--silent") {
                mode = SILENT;
            } else if (arg == "--interactive") {
                mode = INTERACTIVE;
            } else {
                throw std::runtime_error("Unknown option: " + arg);
            }
        }
        if (input == output) throw std::runtime_error("Input and output paths must differ");
        Scheduler scheduler(input, mode, output);
        scheduler.simulate();
        std::cout << "Report written to " << output << '\n';
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }
    return 0;
}
