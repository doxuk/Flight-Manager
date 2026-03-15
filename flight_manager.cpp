#include "flight_manager.h"

#include <iostream>
#include <vector>
#include <string>
#include "flight.h"


void FlightManager::AddFlight(const Flight& flight)
{
	int size = flights_.size();
	std::string flight_number = flight.GetFlightNo();
	for (int i = 0; i < size; i++)
	{
		if (flights_[i].GetFlightNo() == flight_number)
		{
			std::cout << "A flight with the given flight number already exists, couldnt add this flight." << std::endl;
			return;
		}
	}
	flights_.push_back(flight);
	std::cout << "Flight added succesfully." << std::endl;
}

void FlightManager::RemoveFlight(const std::string& flight_number)
{
	int size = flights_.size();
	for (int i = 0; i < size; i++)
	{
		if (flights_[i].GetFlightNo() == flight_number)
		{
			flights_.erase(flights_.begin() + i);
			std::cout << "Flight removed succesfully." << std::endl;
			return;
		}
	}
	std::cout << "Couldnt find a flight with the specified flight number." << std::endl;
}

void FlightManager::ListAllFlights() const
{
	if (flights_.empty())
	{
		std::cout << "There is no flight." << std::endl;
		return;
	}
	std::cout << "Flights:" << std::endl;
	for (const Flight& flight : flights_)
	{
		std::cout << flight;
	}
}

Flight& FlightManager::GetFlightByDestination(const std::string& destination)
{	
	for (Flight& flight : flights_)
	{
		if (flight.GetDestiantion() == destination)
		{
			return flight;
		}
	}
	throw std::runtime_error("Couldnt find a flight with the specified destination.");
}

Flight& FlightManager::GetFlightByNumber(const std::string& flight_number)
{
	for (Flight& flight : flights_)
	{
		if (flight.GetFlightNo() == flight_number)
		{
			return flight;
		}
	}
	throw std::runtime_error("Couldnt find a flight with the specified flight number.");
}