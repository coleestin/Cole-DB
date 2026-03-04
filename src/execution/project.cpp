#include "../../include/execution/project.h"
#include "../../include/storage/table.h"
#include "../../include/storage/int64_column.h"
#include <cstdint>
#include <optional>
#include <stdexcept>
#include <string>


Project::Project(std::unique_ptr<Operator> child, std::unordered_set<std::string> columns)
    : child_(std::move(child)), columns_(std::move(columns)) {}


void Project::open() {
    child_->open();
}

bool Project::next() {
    return child_->next();    
}

void Project::close() {
    child_->close();	
}

std::optional<int64_t> Project::getValue(const std::string& column) const {
    if(columns_.count(column)) {
	return child_->getValue(column);
    }
    return std::nullopt;
}
