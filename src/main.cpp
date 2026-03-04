#include <iostream>
#include <memory>
#include <ostream>
#include <unordered_set>
#include "../include/storage/int64_column.h"
#include "../include/storage/table.h"
#include "../include/execution/table_scan.h"
#include "../include/execution/filter.h"
#include "../include/common/predicate.h"
#include "../include/execution/project.h"

int main() {

    try {
    
	//Int64Column col("db.txt");
	
	
	Int64Column col_1(std::move(make_sequential_column(100,1)));

	std::cout << "number of rows in col: " << col_1.size() << std::endl;

	Table table;

	table.add_column("Age", std::move(col_1));

	auto scan = std::make_unique<TableScan>(table);
	
	Predicate predicate = {  "Age", PredicateOp::EQUALS, 89 };

	auto filter = std::make_unique<Filter>(std::move(scan), predicate);

	auto project = std::make_unique<Project>(std::move(filter), 
		std::unordered_set<std::string>{"Age"});

	project->open();

	while(project->next()) {
	    auto val = project->getValue("Name");
	    if(val.has_value()) {
		std::cout << "ROW: " << val.value() << std::endl;
	    }

	}
	project->close();
    }
    catch (const std::exception& e) {
	std::cerr << "ERROR: " << e.what() << std::endl; 
	return 1;
    }

    return 0;
}
