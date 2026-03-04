#pragma once


#include <vector>
#include "../storage/int64_column.h"

std::vector<std::size_t> filter_greater_than(const Int64Column& col, int64_t threshold);






