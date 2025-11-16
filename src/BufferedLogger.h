//
// Created by stasv on 16/11/2025.
//

#pragma once

#include <deque>
#include <string>
#include <fstream>

using std::deque, std::string, std::ofstream;

namespace logger {
    class BufferedLogger {
        string file_name_{};
        deque<string> buff_{};
        ofstream out_{};
        int block_size_{};

        /// Function writes buffered log to log file.
        /// If log file is closed throws runtime error
        /// @throws std::runtime_error if file is closed
        void write_to_file();

    public:
        /// BufferedLogger constructor.
        /// @param file_name name of a log file
        /// @param block_size size block from buffer written to log file
        explicit BufferedLogger(const string &file_name, int block_size);

        BufferedLogger(const BufferedLogger &) = delete;

        BufferedLogger operator=(BufferedLogger &Bufferedlogger) = delete;

        BufferedLogger(BufferedLogger &&) noexcept = default;

        BufferedLogger &operator=(BufferedLogger &&) noexcept = default;

        /// Function adds string to buffer.
        /// @param log log string
        void write_log(string &&log);

        /// Function explicitly writes logs from buffer to log file.
        /// @param number size of written block
        /// @throws std::runtime_error if file is closed
        /// @throws std::runtime_error if block is bigger than number of elements in buffer
        void write_block_to_file(int number);

        /// Function clears logger.
        /// @param logger BufferedLogger object
        void flush_log();

        ~BufferedLogger() ;
    };
} // log
