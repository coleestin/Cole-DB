#include "../../include/storage/int64_column.h"

#include <cstdint>
#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <vector>
#include <iostream>


Int64Column::Int64Column(const std::string& file_path) {
    load_from_file(file_path);
}

Int64Column::Int64Column(std::vector<int64_t> data): data_(std::move(data))
{
    row_count_ = data_.size();
}

std::size_t Int64Column::size() const {
    if (row_count_ != data_.size()) 
	throw std::logic_error("Invariant broken: size mismatch");

    return row_count_;
};

int64_t Int64Column::value_at(std::size_t index) const {
    if (index >= row_count_) throw 
	std::out_of_range("Index out of bounds");
    return data_.at(index);
}

void Int64Column::load_from_file(const std::string& file_path) {
    std::ifstream inputFile(file_path, std::ios::in | std::ios::binary);
    
    std::uintmax_t size = std::filesystem::file_size(file_path);

    if(!inputFile.is_open()) {
	std::cerr << "Could not open file: " << file_path << std::endl;
	throw std::runtime_error("Failed to open file");
    }
    // get number of rows from header
    inputFile.read(reinterpret_cast<char*>(&row_count_), sizeof(row_count_));

    if (inputFile.fail()) {
	std::cerr << "failed to read header" << std::endl;
	throw std::runtime_error("Could not read contents of file");
    }

    size_t expectFileSize = sizeof(uint64_t) + row_count_ * sizeof(int64_t);


    if(size != expectFileSize) {
	throw std::runtime_error("expected file size does not match header count"); 
    }

    data_.resize(row_count_);

    inputFile.read(reinterpret_cast<char*>(data_.data()), sizeof(std::int64_t) * row_count_);


    if(inputFile.fail()) {
	throw std::runtime_error("Could not read contents of file");
    }

    inputFile.close();
}


/*******************NON CLASS FUNCTIONS ***********************************/

Int64Column make_sequential_column(std::size_t n, int64_t start) {
    std::vector<int64_t> values;
    
    for(int64_t i = start; i < n + start; i++) {
	values.push_back(i);
    }

    return Int64Column(std::move(values));
}

Int64Column make_constant_column(std::size_t n, int64_t value) {
    std::vector<int64_t> values;

    for(int64_t i = 0; i < n; i++) {
	values.push_back(value);
    }
    
    return Int64Column(std::move(values));
}


