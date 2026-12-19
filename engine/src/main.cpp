#include <iostream>
#include "datacore/engine.hpp"
#include "datacore/data_table.hpp"
#include <stdexcept>
int main()
{
	datacore::DataEngine engine;
	datacore::DataTable table;

	datacore::TripRecord trip1{ 101, 5.7, 18.50 };
	datacore::TripRecord trip2{ 102, 12.3, 35.00 };
	datacore::TripRecord trip3{ 103, 12.3, 12.00 };
	
	table.add_record(trip1);
	table.add_record(trip2);
	table.add_record(trip3);

	
	datacore::DataTable expensive_trips = table.filter([](const datacore::TripRecord& trip){
			
		
			return trip.fare > 20;
		}
	);
	datacore::DataTable sorted_trips = table.sort([](const datacore::TripRecord& a, const datacore::TripRecord& b) {
			return a.fare < b.fare;

		}
	);

	std::cout << "\n Expensive trips:\n";
	for (const auto& trip : expensive_trips) {
		std::cout << "Trip ID: " << trip.trip_record << ", Fare: " << trip.fare << '\n';
	}

	std::cout << "\nSorted trips by fare: \n";
	for (const auto& trip : sorted_trips) {
		std::cout << "Trip ID: " << trip.trip_record << ", Fare: " << trip.fare << '\n';
	}

	std::cout << "\nTotal fare: " << table.sum_fare() << '\n';
	std::cout << "Average fare: " << table.average_fare() << '\n';
	std::cout << "Minimum fare: " << table.min_fare() << '\n';
	std::cout << "Maximum fare: " << table.max_fare() << '\n';



	// grupowanie testy 
	auto grouped_trips = table.group_by([](const datacore::TripRecord& record) {
		
			return record.distance;

		}
	);

	std::cout << "\nTotal fare by distance: \n";

	for (const auto& group : grouped_trips) {

		std::cout << "Distance: " << group.first << ", Total fare: " << group.second << '\n';
	}





	for (const auto& trip : table) {

		std::cout << "Trip ID: " << trip.trip_record << '\n';

	}

	std::cout << "number of records: " << table.size() << '\n';
	
	const auto& trip = table.at(1);
	
	std::cout << "Trip ID: " << trip.trip_record << "\n";
	std::cout << "Distance: " << trip.distance << '\n';
	std::cout << "Fare: " << trip.fare << '\n';
	datacore::DataTable empty_table;

	std::cout << "Empty table size: " << empty_table.size() << '\n';

	std::cout << "Is empty_table empty? " << std::boolalpha << empty_table.empty() << "\n";
	std::cout << "Is table empty? " << table.empty() << '\n';


	try {
		const auto& trip = empty_table.at(0);
	}
	catch (const std::out_of_range& error) {
		std::cout << "Empty table error: " << error.what() << '\n';
	}
	try {
		const auto& trip = table.at(5);
	}
	catch (const std::out_of_range& error) {
		std::cout << "Error: " << error.what() << "\n";
	}
	
	table.clear();
	std::cout << "Table size after clear: " << table.size() << '\n';
	std::cout << "Is table empty after clear? " << table.empty() << '\n';
	
	engine.initialize();

	if (engine.is_initialized()) {
		std::cout << "DataCore Engine initialized successfully!\n";

	}
	else {
		std::cout << "DaraCore Engine initialization failed!\n";
	}
	return 0;
}