#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

class Int64Column {
public:
    // Construct from file path
    explicit Int64Column(const std::string& file_path);
    explicit Int64Column(std::vector<int64_t> data);
    // Number of rows
    std::size_t size() const;

    // Access value at index
    int64_t value_at(std::size_t index) const;

private:
    std::vector<int64_t> data_;
    std::size_t row_count_;

    // Helper to load from disk
    void load_from_file(const std::string& file_path);
};


Int64Column make_sequential_column(std::size_t n, int64_t start = 0);

Int64Column make_constant_column(std::size_t n, int64_t value = 0);
