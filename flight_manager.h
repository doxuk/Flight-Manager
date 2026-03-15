#ifndef FLIGHT_MANAGER_H_
#define FLIGHT_MANAGER_H_

#include <iostream>
#include <vector>
#include <string>
#include "flight.h"

class FlightManager
{
	private:
		std::vector<Flight> flights_;

	public:
		void AddFlight(const Flight& flight);

		void RemoveFlight(const std::string& flight_number);

		void ListAllFlights() const;

		Flight& GetFlightByNumber(const std::string& flight_number);

		Flight& GetFlightByDestination(const std::string& destination);
};
#endif 