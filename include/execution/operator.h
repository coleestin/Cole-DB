#pragma once
#include <cstddef>
#include <cstdint>
#include <optional>
#include <string>
class Operator {

    public:
	virtual void open() = 0;
	virtual bool next() = 0; // returns false when exhausted
	virtual void close() = 0;
	virtual std::optional<int64_t> getValue(const std::string& column) const = 0;


	virtual ~Operator() = default;

};
