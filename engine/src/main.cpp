#include <iostream>
#include "datacore/engine.hpp"

int main()
{
	datacore::DataEngine engine;
	
	engine.initialize();

	if (engine.is_initialized()) {
		std::cout << "DataCore Engine initialized successfully!\n";

	}
	else {
		std::cout << "DaraCore Engine initialization failed!\n";
	}
	return 0;
}