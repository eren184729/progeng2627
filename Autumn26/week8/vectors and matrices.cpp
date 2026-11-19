#include <iostream>
#include <fstream>
#include <string>

int main(int argc, char* argv[]) {

    if (argc != 2) {
        std::cout << "Usage: " << argv[0] << " <filename>" << std::endl;
        return 1;
    }

    std::ifstream file(argv[1]);

    if (!file) {
        std::cout << "Could not open file." << std::endl;
        return 1;
    }

    std::string line;

    while (file >> line) {
        std::cout << line << std::endl;
    }

    return 0;
}