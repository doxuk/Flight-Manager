#ifndef FLIGHT_H_
#define FLIGHT_H_

#include <vector>
#include <string>
#include "passenger.h"

class Flight
{
	private:
		std::vector<Passenger> passengers_;

		std::string flight_no_;

		std::string destination_;

		int max_seats_;

		int num_passengers_ = 0;

	public:
		Flight(const std::string& flight_number, const std::string& destination,const int& max_seats = 40);

		void ReserveSeat(const Passenger& passenger);

		void CancelReservation(const Passenger& passenger);

		int NumberOfPassengers() const;

		void PrintPassengers() const;

		bool IsFlyingTo(const std::string& destination) const;

		std::string GetDestiantion() const;

		std::string GetFlightNo() const;

		int GetMaxSeats() const;

		friend std::ostream& operator<<(std::ostream& os, const Flight& flight);
};
#endif