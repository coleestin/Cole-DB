#pragma once
#include "operator.h"
#include "../storage/table.h"
#include <cstdint>
#include <iterator>
#include <optional>
#include <string>


class TableScan : public Operator {
    public:

	void open() override;

	bool next() override;

	void close() override;

	std::optional<int64_t> getValue(const std::string& column) const override;


	TableScan(Table& table);

    private:
	Table& table_;
	size_t index_;
	bool firstRead_;
};
