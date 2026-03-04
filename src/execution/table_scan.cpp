#include "../../include/execution/table_scan.h"
#include "../../include/storage/table.h"
#include "../../include/storage/int64_column.h"
#include <cstdint>
#include <optional>
#include <stdexcept>
#include <string>


TableScan::TableScan(Table &table) : table_(table), index_(0), firstRead_(true) {}

void TableScan::open() {
    index_ = 0;
    firstRead_ = true;
}

bool TableScan::next() {
    
    if(!firstRead_) {
	index_++;
    } else {
	firstRead_ = false;
    }
    //check if we've consumed all rows
    if(index_ < table_.row_count()) {
	return true;
    }
    return false;
}

void TableScan::close() {}

std::optional<int64_t> TableScan::getValue(const std::string& column) const {
   if(index_ >= table_.row_count()) {
	throw std::runtime_error("Table Scanner index is out of bounds");
   }

   Int64Column  tableCol = table_.get_column(column);

   return tableCol.value_at(index_);
}

