#pragma once

#include "operator.h"
#include "../common/predicate.h"
#include <cstdint>
#include <memory>
#include <optional>
#include <string>
#include <unordered_map>
#include <unordered_set>


class Project : public Operator {

    public:
	void open() override;
	bool next() override;
	void close() override;
	std::optional<int64_t> getValue(const std::string& column) const override;


	Project(std::unique_ptr<Operator> child, std::unordered_set<std::string> columns);


    private:
	std::unique_ptr<Operator> child_;
	std::unordered_set<std::string> columns_;
};

