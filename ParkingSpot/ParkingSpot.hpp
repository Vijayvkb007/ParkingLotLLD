#ifndef PARKINGSPOT_HPP
#define PARKINGSPOT_HPP
#include "../Vehicle/Vehicle.hpp"
#include <string>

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

#endif