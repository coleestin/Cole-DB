#include "../../include/execution/Scan.h"
#include <vector>


std::vector<std::size_t> 
filter_greater_than(const Int64Column &col, int64_t threshold) {
    std::vector<std::size_t> filtered;

    for(size_t i = 0; i < col.size(); i++) {
	if(col.value_at(i) > threshold)
	    filtered.push_back(i);
    }

    return filtered;
}
