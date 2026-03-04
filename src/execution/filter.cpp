#include "../../include/execution/filter.h"
#include "../../include/common/predicate.h"
#include <cstdint>
#include <memory>
#include <optional>
#include <stdexcept>


Filter::Filter(std::unique_ptr<Operator> child, Predicate predicate) 
    : child_(std::move(child)), predicate_(predicate)  {}

void Filter::open() {
    child_->open();
}

void Filter::close() {
    child_->close();
}

bool Filter::next() {
   
   while(child_->next()) {
       std::optional<int64_t> currVal = getValue(predicate_.column);

       if(!currVal.has_value()) {
           throw std::runtime_error("Filter could not read column: " + predicate_.column);
       }

       switch(predicate_.op) {
	    case PredicateOp::GREATER_THAN:
		if(currVal > predicate_.value) {
		    return true;
		}
		break;

	    case PredicateOp::LESS_THAN:
		if(currVal < predicate_.value) {
		    return true;
		}
		break;
	    case PredicateOp::EQUALS:
		if(currVal == predicate_.value) {
		    return true;
		}
		break;
	    default:
		throw std::runtime_error("Unrecognized predicate type");

       }

   }
   return false;
}

std::optional<int64_t> Filter::getValue(const std::string& column) const {
    return child_->getValue(column);
}   

