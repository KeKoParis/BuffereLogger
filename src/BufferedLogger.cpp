//
// Created by stasv on 16/11/2025.
//

#include "BufferedLogger.h"
#include <stdexcept>

namespace logger {
    BufferedLogger::BufferedLogger(const string &file_name, const int block_size) {
        this->file_name_ = file_name;
        this->block_size_ = block_size;

        this->out_.open(this->file_name_, std::ios::in );
    }


    void BufferedLogger::write_to_file() {
        if (!this->out_.is_open())
            throw std::runtime_error("Log file is closed!");

        for (const auto &el: buff_) {
            this->out_ << el << '\n';
        }
        this->out_.flush();
        buff_.clear();
    }


    void BufferedLogger::write_log(std::string &&log) {
        this->buff_.push_back(std::move(log));

        if (this->buff_.size() == static_cast<size_t>(this->block_size_)) {
            this->write_to_file();
        }
    }


    void BufferedLogger::write_block_to_file(const int number) {
        if (static_cast<size_t>(number) > this->buff_.size())
            throw std::runtime_error("block size is bigger than buffer");

        if (!this->out_.is_open())
            throw std::runtime_error("Log file is closed!");

        for (int i = 0; i < number; i++) {
            this->out_ << this->buff_.front() << '\n';
            this->out_.flush();
            this->buff_.pop_front();
        }
    }


    void BufferedLogger::flush_log() {
        this->write_block_to_file(static_cast<int>(this->buff_.size()));

        deque<string> new_ring_buffer;
        std::swap(this->buff_, new_ring_buffer);
    }

    BufferedLogger::~BufferedLogger() {
        this->out_.close();
    }
} // log
