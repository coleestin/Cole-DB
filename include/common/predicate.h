#pragma once
#include <cstdint>
#include <string>


enum class PredicateOp {
    GREATER_THAN,
    LESS_THAN,
    EQUALS,
};

struct Predicate {
    std::string column;
    PredicateOp op;
    int64_t value;
};
