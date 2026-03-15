#include <iostream>
#include <string>
#include <regex>
#include "flight_manager.h"

void SecondLevelMenu(Flight& flight)
{
    int input;
    do
    {
        std::cout << "1. Reserve a Seat" << std::endl;
        std::cout << "2. Cancel a Reservation" << std::endl;
        std::cout << "3. View passenger list" << std::endl;
        std::cout << "4. Back to Flight Management Menu" << std::endl;
        std::cout << "Enter your selection:";

        std::cin >> input;

        switch (input) {
            case 1:
            {
                std::string name, surname;
                char gender;
                std::cout << "Please enter your name:";
                std::cin >> name;

                std::cout << "Please enter your surname:";
                std::cin >> surname;

                do
                {
                    std::cout << "Please enter your gender (M/F):";
                    std::cin >> gender;
                } while (gender != 'M' && gender != 'F');
                Passenger passenger(name, surname, gender);

                flight.ReserveSeat(passenger);
                break;
            }
            case 2:
            {
                std::string name, surname;
                char gender;
                std::cout << "Please enter your name:";
                std::cin >> name;

                std::cout << "Please enter your surname:";
                std::cin >> surname;

                do
                {
                    std::cout << "Please enter your gender (M/F):";
                    std::cin >> gender;
                } while (gender != 'M' && gender != 'F');
                Passenger passenger(name, surname, gender);

                flight.CancelReservation(passenger);
                break;
            }
            case 3:
            {
                flight.PrintPassengers();
                break;
            }
            case 4:
            {
                break;
            }

            default:
            {
                std::cout << "Please select one of the given options." << std::endl;
                break;
            }
        }
    } while (input != 4);
}

void TopLevelMenu(FlightManager& manager)
{
    std::string input;
    std::string destination;
    std::string flight_number;
    std::regex pattern("^(TK|PG)\\d{1,4}$");
    int seat_number;
    int switchInput = 0;
    do
    {
        std::cout << "1. Add a Flight" << std::endl;
        std::cout << "2. Remove a Flight" << std::endl;
        std::cout << "3. List All Flights" << std::endl;
        std::cout << "4. Select a Flight and Manage passengers" << std::endl;
        std::cout << "5. Exit" << std::endl;
        std::cout << "Enter your selection:";

        std::cin >> input;
        try
        {
            switchInput = stoi(input);
        }
        catch (std::exception& e)
        {
            std::cout << "Invalid input. Please enter a number." << std::endl;
            continue;
        }

        switch (switchInput) {
        case 1:
        {
            std::cout << "Please enter your destination:";
            std::cin >> destination;

            do
            {
                std::cout << "Please enter your flight number:";
                std::cin >> flight_number;
            } while (!std::regex_match(flight_number, pattern));


            std::cout << "Please enter seat  number:";
            std::cin >> seat_number;


            const Flight& ref = Flight::Flight(flight_number, destination, seat_number);
            manager.AddFlight(ref);
            break;
        }
        case 2:
        {
            std::cout << "Please enter your flight number:";
            std::cin >> flight_number;
            manager.RemoveFlight(flight_number);
            break;
        }
        case 3:
        {
            manager.ListAllFlights();
            break;
        }
        case 4:
        {
            try
            {
                std::cout << "Please enter your flight number:";
                std::cin >> flight_number;
                SecondLevelMenu(manager.GetFlightByNumber(flight_number));
            }
            catch (std::runtime_error& e)
            {
                std::cout << e.what() << std::endl;
            }
            break;
        }
        case 5:
        {
            break;
        }

        default:
        {
            std::cout << "Please select one of the given options." << std::endl;
            break;
        }
     }
    } while (switchInput != 5);
}


int main()
{
    FlightManager Manager;
    TopLevelMenu(Manager);
    return 0;
}

