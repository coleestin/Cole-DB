#include "../../include/storage/table.h"
#include <stdexcept>

void Table::add_column(const std::string &name, Int64Column col) {
    if(!columns_.empty() && col.size() != row_count()) {
	throw std::runtime_error("Column must have the same number of rows as the current table ("
		+ std::to_string(row_count()) + ")\n");
    }

    if(columns_.find(name) != columns_.end()) {
	throw std::runtime_error("Column with name " + 
		name + " already exists.\n");
    }

    columns_.emplace(name, std::move(col));
}




size_t Table::row_count() const {
    if(columns_.empty()) {
	return 0;
    }
    
    auto col = columns_.begin();
    if(col != columns_.end()) {
	return col->second.size();    

    }
    throw std::runtime_error("Column Error: Cant get columns # of rows.");
}


const Int64Column& Table::get_column(const std::string &name) const {
   return columns_.at(name);
}
