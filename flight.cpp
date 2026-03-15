#include "flight.h"

#include <iostream>
#include <iomanip>
#include <regex>
#include <vector>
#include <string>
#include "passenger.h"

Flight::Flight(const std::string& flight_number, const std::string& destination, const int& max_seats)
{
	if (max_seats > 80)
	{
		std::cout << "Given seat count exceeds the maximum seat capacity so seat capacity is set to 80." << std::endl;
		max_seats_ = 80;
	}
	else if (max_seats <= 1)
	{
		std::cout << "Given seat is below the minimum so seat capacity is set to 40." << std::endl;
		max_seats_ = 40;

	}
	else if (max_seats & 1)
	{
		std::cout << "Given seat count is not even so its set to "<< max_seats-1 << std::endl;
		max_seats_ = max_seats - 1;
	}
	else
	{
		max_seats_ = max_seats;
	}
	passengers_.resize(max_seats_);

	flight_no_ = flight_number;

	destination_ = destination;
}

void Flight::ReserveSeat(const Passenger& passenger)
{
	if (max_seats_ == num_passengers_)
	{
		std::cout << "Plane is full cant add new passengers." << std::endl;
	}

	std::cout << "  Legend:" << std::endl << "    X - Occupied Seat" << std::endl << "    O - Vacant Seat" << std::endl<<std::endl;
	std::cout << "Seating plan:" << std::endl << "-------------Front------------" << std::endl;
	
	int seat_letter, seat_number;
	for (int i = 0; i < max_seats_; i++)
	{
		char occupancy;
		seat_letter = i % 4; //Calculations for seat name.
		seat_number = (i / 4) + 1;
		
		const Passenger& passenger = passengers_[i];
		if (passenger.GetName() == "")
		{
			occupancy = 'O';
		}
		else
		{
			occupancy = 'X';
		}

		switch (seat_letter)
		{
			case 0:
				std::cout << "| " << seat_number << 'A' << " " << occupancy << " ";
				break;
			case 1:
				std::cout << "| " << seat_number << 'B' << " " << occupancy << " | ";
				break;
			case 2:
				std::cout << "| " << seat_number << 'C' << " " << occupancy << " ";
				break;
			case 3:
				std::cout << "| " << seat_number << 'D' << " " << occupancy << " |";
				std::cout << std::endl;
				break;
		}
	}
	std::cout << std::endl<<"-------------Back-------------" << std::endl<<std::endl;

	std::string seat_name;
	std::regex pattern ("^(?!(0|00)$)[0-9]{1,2}[A-D]{1}$");
	std::cout << "Enter the seat you want (In the format of 1A,5D,15C,etc.) :" << std::endl;;
	std::cin >> seat_name;
	if(std::regex_match(seat_name,pattern))
	{
		int seat = 0;
		if (seat_name.size() == 2)
		{
			int num1 = seat_name[0] - '0' - 1;
			int num2 = seat_name[1] - 'A';
			seat = seat + (num1 * 4) + num2;
		}
		else
		{
			int num1 = (seat_name[0] - '0') * 10;
			int num2 = seat_name[1] - '0'-1;
			int num3 = seat_name[2] - 'A';
			seat = seat + (num1 + num2)*4  + num3;
		}
		if(seat>max_seats_)
		{
			std::cout << "That seat doenst exist." << std::endl;
		}
		else if(passengers_[seat].GetName() != "")
		{
			std::cout << "Seat you picked is already occupied" << std::endl;
		}
		else
		{
			passengers_[seat] = passenger;
			std::cout << "Reservation made succesfully" << std::endl;
			num_passengers_++;
		}
	}
	else
	{
		std::cout << "That seat doesnt exist." << std::endl;
	}
}

void Flight::CancelReservation(const Passenger& passenger)
{
	if (num_passengers_ == 0)
	{
		std::cout << "There isnt any passengers in the plane." << std::endl;
		return;
	}

	for (int i = 0; i < max_seats_; i++)
	{
		if (passengers_[i] == passenger)
		{
			passengers_[i] = Passenger::Passenger();
			std::cout << "Reservation deleted succesfully." << std::endl;
			num_passengers_--;
			return;
		}
	}
	std::cout<<"Couldnt find a passenger with given details"<<std::endl;
}

int Flight::NumberOfPassengers() const
{
	return num_passengers_;
}

void Flight::PrintPassengers() const
{
	if (num_passengers_ == 0)
	{
		std::cout << "There isnt any passengers in the plane." << std::endl;
		return;
	}

	char seat_letter;
	int seat_number;

	std::cout << "Seat |Passenger Name |Gender" << std::endl;
	std::cout << "-----|---------------|------" << std::endl;

	for (int i = 0; i < max_seats_; i++)
	{	
		const Passenger& passenger = passengers_[i];
		
		std::string name = passenger.GetName(); //If name is not initialized we dont have to print because its an empty seat.
		if (name == "")
		{
			continue;
		}

		seat_letter = i % 4 + 'A'; //Calculations for seat name.
		seat_number = (i / 4) + 1;
		std::cout << seat_number << seat_letter << "   |";

		std::string surname = passenger.GetSurname();
		if (name.length() + surname.length() + 1 <= 15) //+1 is added to account for the space between names.
		{
			std::cout << std::left << std::setw(15) << name + " " + surname << "|";
		}
		else
		{
			name = name + " " + surname;
			name = name.substr(0, 15);
			name[14] = '.';
			std::cout << name << "|";
		}
		
		std::cout << passenger.GetGender() << std::endl;
	}
}

bool Flight::IsFlyingTo(const std::string& destination) const
{
	if (destination_ == destination)
	{
		return true;
	}
	return false;
}

std::string Flight::GetDestiantion() const
{
	return destination_;
}

std::string Flight::GetFlightNo() const
{
	return flight_no_;
}

int Flight::GetMaxSeats() const
{
	return max_seats_;
}

std::ostream& operator<<(std::ostream& os, const Flight& flight)
{
	std::cout << "Flight No: " << flight.GetFlightNo() << std::endl;
	std::cout << "Destination: " << flight.GetDestiantion() << std::endl;
	std::cout << flight.GetMaxSeats() - flight.NumberOfPassengers() << " seats out of " << flight.GetMaxSeats() << " are available." << std::endl;
	std::cout << std::endl;
	return os;
}