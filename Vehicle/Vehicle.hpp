#ifndef VEHICLE_HPP
#define VEHICLE_HPP
#include <string>

enum class VSize
{
    SMALL,
    MEDIUM,
    LARGE
};

class Vehicle
{
public:
    virtual ~Vehicle() = default;
    virtual std::string getLicensePlate() = 0;
    virtual VSize getSize() = 0;
};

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

#endif