#pragma once

#include "operator.h"
#include "../common/predicate.h"
#include <cstdint>
#include <memory>
#include <optional>
#include <string>


class Filter : public Operator {

    public:
	void open() override;
	bool next() override;
	void close() override;
	std::optional<int64_t> getValue(const std::string& column) const override;


	Filter(std::unique_ptr<Operator> child, Predicate predicate);


    private:
	//unique ownership of child operator in 
	// volcano model
	std::unique_ptr<Operator> child_;
	Predicate predicate_;
};
