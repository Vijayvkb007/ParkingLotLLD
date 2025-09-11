#ifndef TICKET_HPP
#define TICKET_HPP
#include <string>
#include "../Vehicle/Vehicle.hpp"
#include "../ParkingSpot/ParkingSpot.hpp"
#include <ctime>
class Ticket
{
private:
    std::string id;
    std::time_t entry; // time(&entry) usage
    std::time_t exit;

public:
    Vehicle *vehicle;
    ParkingSpot *spot;
    Ticket(std::string id,
           Vehicle *vehicle,
           ParkingSpot *spot) : id(id), vehicle(vehicle), spot(spot)
    {
        time(&entry);
    }
    Vehicle *getVehicle()
    {
        return vehicle;
    }

    std::string getId()
    {
        return id;
    }

    int calculateDuration()
    {
        time(&exit);
        return exit - entry;
    }
};

class FareStrategy
{
public:
    virtual ~FareStrategy() = default;
    virtual int calculateFare(Ticket ticket, int inputfare) = 0;
};

class BaseFareStrategy : public FareStrategy
{
private:
    const static int SMALL_V_FARE = 1;
    const static int MEDIUM_V_FARE = 2;
    const static int LARGE_V_FARE = 3;

public:
    int calculateFare(Ticket ticket, int inputfare)
    {
        int rate;
        switch (ticket.vehicle->getSize())
        {
        case VSize::SMALL:
            rate = SMALL_V_FARE;
            break;

        case VSize::MEDIUM:
            rate = MEDIUM_V_FARE;
            break;

        case VSize::LARGE:
            rate = LARGE_V_FARE;
            break;

        default:
            break;
        }

        int fare = rate * ticket.calculateDuration() + inputfare;

        return fare;
    }
};

class PeakHourStrategy : public FareStrategy
{
private:
    int peakrate = 2;

public:
    PeakHourStrategy(int peakrate = 2) : peakrate(peakrate)
    {
    }
    int calculateFare(Ticket ticket, int inputfare)
    {
        return inputfare * peakrate;
    }
};

class FareCalculator
{
private:
    std::vector<FareStrategy *> strategy = {new BaseFareStrategy(), new PeakHourStrategy()};

public:
    FareCalculator(std::vector<FareStrategy *> strategy) : strategy(strategy)
    {
    }
    int calculateFare(Ticket ticket)
    {
        int inputfare = 10;
        int finalfare = 0;
        for (auto strat : strategy)
        {
            finalfare += strat->calculateFare(ticket, inputfare);
        }

        return finalfare;
    }
};

#endif