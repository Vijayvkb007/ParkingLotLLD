#include <iostream>
#include "Vehicle/Vehicle.hpp"
#include "ParkingSpot/ParkingSpot.hpp"
#include "ParkingManager/ParkingManager.hpp"
#include "Ticket/Ticket.hpp"
#include <windows.h>

using namespace std;

class ParkingLot
{
private:
    ParkingManager pManager;
    FareCalculator fareCalc;

public:
    ParkingLot(ParkingManager pManager, FareCalculator fareCalc) : pManager(pManager), fareCalc(fareCalc)
    {
    }
    Ticket *enterVehicle(Vehicle *vehicle)
    {
        auto spot = pManager.parkVehicle(vehicle);
        if (spot != nullptr)
        {
            auto ticket = new Ticket("Someid", vehicle, spot);
            return ticket;
        }
        return nullptr;
    }
    void leaveVehicle(Ticket *ticket)
    {
        // int fare = fareCalc.calculateFare(*ticket);
        std::cout << "Pair $100" << std::endl;
        pManager.unparkVehicle((*ticket).vehicle);
        return;
    }
};

int main()
{
    ParkingManager pManager;
    std::vector<FareStrategy *> strategy = {new BaseFareStrategy(), new PeakHourStrategy()};
    FareCalculator fareCalc(strategy);

    ParkingLot PLOT(pManager, fareCalc);
    Vehicle *car = new Car("KA-16-EA0007");
    Ticket *ticket = PLOT.enterVehicle(car);
    std::cout << ticket->getId() << std::endl;
    Sleep(2500);
    std::cout << ticket->calculateDuration() << std::endl;
    PLOT.leaveVehicle(ticket);
    std::cout << car->getLicensePlate() << std::endl;

    for (auto &strat : strategy)
        delete strat;
    delete ticket;
    delete car;
    return 0;
}