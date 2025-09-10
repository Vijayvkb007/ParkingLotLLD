#include <iostream>
#include <unordered_map>
#include <string>
#include <vector>
#include <map>
#include <ctime>
#include <windows.h>

// enum
enum class VSize
{
    SMALL,
    MEDIUM,
    LARGE
};

// Interface
class Vehicle
{
public:
    virtual ~Vehicle() = default;
    virtual std::string getLicensePlate() = 0;
    virtual VSize getSize() = 0;
};

// implement 3 classes
class Car : public Vehicle
{
private:
    std::string lplate;

public:
    Car(std::string lplate) : lplate(lplate)
    {
    }

    std::string getLicensePlate() override
    {
        return lplate;
    }

    VSize getSize() override
    {
        return VSize::MEDIUM;
    }
};

class Bike : public Vehicle
{
private:
    std::string lplate;

public:
    Bike(std::string lplate) : lplate(lplate)
    {
    }

    std::string getLicensePlate() override
    {
        return lplate;
    }

    VSize getSize() override
    {
        return VSize::SMALL;
    }
};

class Truck : public Vehicle
{
private:
    std::string lplate;

public:
    Truck(std::string lplate) : lplate(lplate)
    {
    }

    std::string getLicensePlate() override
    {
        return lplate;
    }

    VSize getSize() override
    {
        return VSize::LARGE;
    }
};

// Parking Spot
class ParkingSpot
{
public:
    virtual ~ParkingSpot() = default;
    virtual bool isAvailable() = 0;
    virtual void occupy(Vehicle *vehicle) = 0;
    virtual void vacate() = 0;
    virtual int getSpotNo() = 0;
    virtual VSize getSize() = 0;
};

class Compact : public ParkingSpot
{
private:
    int spotNo;
    bool isavail = true;
    Vehicle *vehicle = nullptr;

public:
    Compact(int spotno) : spotNo(spotno)
    {
    }

    bool isAvailable()
    {
        return isavail;
    }

    void occupy(Vehicle *vehicle)
    {
        isavail = false;
        this->vehicle = vehicle;
    }

    void vacate()
    {
        isavail = true;
        this->vehicle = nullptr;
    }

    int getSpotNo()
    {
        return spotNo;
    }

    VSize getSize()
    {
        return VSize::SMALL;
    }
};

class Oversize : public ParkingSpot
{
private:
    int spotNo;
    bool isavail = true;
    Vehicle *vehicle = nullptr;

public:
    Oversize(int spotno) : spotNo(spotno)
    {
    }

    bool isAvailable()
    {
        return isavail;
    }

    void occupy(Vehicle *vehicle)
    {
        isavail = false;
        this->vehicle = vehicle;
    }

    void vacate()
    {
        isavail = true;
        this->vehicle = nullptr;
    }

    int getSpotNo()
    {
        return spotNo;
    }

    VSize getSize()
    {
        return VSize::LARGE;
    }
};

class Regular : public ParkingSpot
{
private:
    int spotNo;
    bool isavail = true;
    Vehicle *vehicle = nullptr;

public:
    Regular(int spotno) : spotNo(spotno)
    {
    }

    bool isAvailable()
    {
        return isavail;
    }

    void occupy(Vehicle *vehicle)
    {
        isavail = false;
        this->vehicle = vehicle;
    }

    void vacate()
    {
        isavail = true;
        this->vehicle = nullptr;
    }

    int getSpotNo()
    {
        return spotNo;
    }

    VSize getSize()
    {
        return VSize::MEDIUM;
    }
};

// Parking Manager
class ParkingManager
{
private:
    std::map<VSize, std::vector<ParkingSpot *>> availableSpots;
    std::map<Vehicle *, ParkingSpot *> vehicleToSpotList;

public:
    ParkingManager()
    {
        // Initialize 3 spots for each size
        for (int i = 0; i < 3; ++i)
        {
            availableSpots[VSize::SMALL].push_back(new Compact(i));
            availableSpots[VSize::MEDIUM].push_back(new Regular(i + 3));
            availableSpots[VSize::LARGE].push_back(new Oversize(i + 6));
        }
    }
    ParkingSpot *findSpot()
    {
    }
    ParkingSpot *parkVehicle(Vehicle *vehicle)
    {
        if (availableSpots[vehicle->getSize()].size() == 0)
            return nullptr;
        auto spot = availableSpots[vehicle->getSize()].back();
        availableSpots[vehicle->getSize()].pop_back();
        spot->occupy(vehicle);
        vehicleToSpotList[vehicle] = spot;
        std::cout << "giving a spot" << std::endl;
        return spot;
    }
    void unparkVehicle(Vehicle *vehicle)
    {
        auto spot = vehicleToSpotList[vehicle];
        spot->vacate();
        availableSpots[vehicle->getSize()].push_back(spot);
    }
    // ~ParkingManager()
    // {
    //     for (auto &avail : availableSpots)
    //     {
    //         for (auto &spot : avail.second)
    //         {
    //             delete spot;
    //         }
    //     }

    //     for (auto const &pair : vehicleToSpotList)
    //     {
    //         delete pair.second;
    //         vehicleToSpotList.erase(pair.first);
    //     }
    // }
};

// Ticket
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

// FareStrategy && FareCalculator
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

// ParkingLot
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
    Vehicle *car = new Car("12345");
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