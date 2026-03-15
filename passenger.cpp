#include "passenger.h"

#include <string>

Passenger::Passenger()
{
	Passenger::name_ = "";
	Passenger::surname_ = "";
	Passenger::gender_ = ' ';
}

Passenger::Passenger(const std::string& name, const std::string& surname, const char& gender)
{
	Passenger::name_ = name;
	Passenger::surname_ = surname;
	Passenger::gender_ = gender;
}

std::string Passenger::GetName() const
{
	return name_;
}

std::string Passenger::GetSurname() const
{
	return surname_;
}

char Passenger::GetGender() const
{
	return gender_;
}

void Passenger::SetName(const std::string& name)
{
	name_ = name;
}

void Passenger::SetSurname(const std::string& surname)
{
	surname_ = surname;
}

void Passenger::SetGender(const char& gender)
{
	gender_ = gender;
}

bool Passenger::operator==(const Passenger& passenger) const
{
	if ((passenger.name_ == name_) && (passenger.surname_ == surname_) && (passenger.gender_ == gender_))
	{
		return true;
	}
	return false;
}