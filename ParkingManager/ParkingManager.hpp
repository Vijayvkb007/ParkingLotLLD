#ifndef PARKINGMANAGER_HPP
#define PARKINGMANAGER_HPP
#include "../Vehicle/Vehicle.hpp"
#include "../ParkingSpot/ParkingSpot.hpp"
#include <iostream>
#include <string>
#include <vector>
#include <map>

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
    //     for (auto &spot : availableSpots[VSize::SMALL])
    //         delete spot;

    //     for (auto &spot : availableSpots[VSize::MEDIUM])
    //         delete spot;

    //     for (auto &spot : availableSpots[VSize::LARGE])
    //         delete spot;

    //     for (auto const &pair : vehicleToSpotList)
    //     {
    //         delete pair.second;
    //         vehicleToSpotList.erase(pair.first);
    //         delete pair.first;
    //     }
    // }
};

#endif