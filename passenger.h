#ifndef PASSENGER_H_
#define PASSENGER_H_

#include <string>

class Passenger
{
	private:
		std::string name_;

		std::string surname_;

		char gender_;

	public:
		Passenger();

		Passenger(const std::string& name, const std::string& surname, const char& gender);

		std::string GetName() const;

		std::string GetSurname() const;

		char GetGender() const;

		void SetName(const std::string& name);

		void SetSurname(const std::string& surname);

		void SetGender(const char& gender);

		bool operator==(const Passenger& passenger) const;
};
#endif 