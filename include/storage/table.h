#pragma once

#include <string>
#include <unordered_map>

#include "int64_column.h"

class Table {

    public:
	void add_column(const std::string &name,Int64Column col);

	size_t row_count() const;

	const Int64Column& get_column(const std::string &name) const;


    private:
	std::unordered_map<std::string, Int64Column> columns_;
};
