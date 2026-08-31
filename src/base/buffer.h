// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Bartosz Bakowski (vireodb)
//
// ============================================================================
//  File:        src/base/buffer.h
//  Module:      base
//  Since:       stage 1
// ----------------------------------------------------------------------------
//  Purpose
//      This module provides a buffer implementation for reading and writing data for the TCP protocol.
//
//  Overview
//    ...     
//
//  Design decisions
//    - ...
//    - ...
//
//  Invariants
//    - <Warunek, który musi być prawdziwy przez cały czas życia obiektu.>
//
//  Complexity
//    <operacja>: O(...)   <operacja>: O(...)
//
//  Not thread-safe unless stated otherwise.
//
//  Known limitations
//    - <Świadome uproszczenie i etap, w którym zostanie usunięte.>
//
//  References
//    - <Link do dokumentacji protokołu, artykułu, źródeł Redisa.>
// ============================================================================


#pragma once
#include <cstddef>
#include <cstring>
#include <string_view>
#include <vector>


namespace vireo {

    class Buffer
    {
    public: 
        explicit Buffer(size_t initial = 4096) : data_(initial) {}
            
        //Provides an index to the readable part of the buffer.
        size_t readable() const { return write_pos_ - read_pos_; }
        //Provides an index to the writable part of the buffer.
        size_t writable() const { return data_.size() - write_pos_; }

        //Gives a pointer to the first unprocessed byte.
        const char* peek() const {return data_.data() + read_pos_; } 
        std::string_view view() const { return {peek(), readable()}; }

        //This method marks the n-bytes as retrieved.
        void consume(size_t n) {
            read_pos_ += n;
            //If the condition is true, this means that the parser has read all the data, 
            //and the cursor can be cleared.
            if (read_pos_ == write_pos_) { read_pos_ = 0, write_pos_ = 0; }
        }

        void append(std::string_view s) {
            ensure_writable(s.size());
            std::memcpy(data_.data() + write_pos_, s.data(), s.size());
            write_pos_ += s.size();            
        }
        

        char* write_begin() {return data_.data() + write_pos_; }
        void commit(size_t n) {write_pos_ += n; }

        void ensure_writable(size_t n) {
            if (writable() >= n) return;
            if (read_pos_ > 0) {
                size_t r = readable();
                std::memmove(data_.data(),data_.data() + read_pos_, r);
                read_pos_ = 0;
                write_pos_ = r;
            }
        }

        //For learning purpose
        size_t debug_capacity() const { return data_.size(); }
    private:
    std::vector<char> data_;
    size_t read_pos_ = 0;
    size_t write_pos_ = 0;   
};
}


