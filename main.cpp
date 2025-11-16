#include <iostream>

#include "src/BufferedLogger.h"


int main() {
    std::string file_name{};
    int buffer_size{};

    std::cout << "Enter log file name" << '\n';
    std::cin >> file_name;
    std::cout << "Enter buffer size" << '\n';
    std::cin >> buffer_size;

    auto logger = logger::BufferedLogger(file_name, buffer_size);

    while (true) {
        int log_number{};
        bool condition{};
        std::cout << "Enter the number of logs to generate:" << '\n';
        std::cin >> log_number;
        for (int i{}; i < log_number; i++)
            logger.write_log("New log");

        std::cout << "Do you wanna write block? (0 - no)" << '\n';
        std::cin >> condition;
        if (condition) {
            int curr_block_size{};
            std::cout << "Enter current block size: " << '\n';
            std::cin >> curr_block_size;
            logger.write_block_to_file(curr_block_size);
            condition = false;
        }

        std::cout << "Do you wanna clear buffer? (0 - no)" << '\n';
        std::cin >> condition;
        if (condition) {
            logger.flush_log();
            condition = false;
        }

        std::cout << "Do you wanna exit? (0 - no)" << '\n';
        std::cin >> condition;
        if (condition)
            break;
    }
}
