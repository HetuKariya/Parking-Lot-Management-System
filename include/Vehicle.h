#pragma once
#include <string>

// ---------------------------------------------------------------------------
// VehicleType is used instead of RTTI/dynamic_cast for fast spot-matching
// lookups (map key), while the class hierarchy below still gives us real
// polymorphism for anything type-specific (e.g. future per-vehicle rules).
// ---------------------------------------------------------------------------
enum class VehicleType
{
    BIKE,
    CAR,
    TRUCK
};

std::string vehicleTypeToString(VehicleType type);

// Abstract base class -> pure virtual interface forces every derived
// vehicle to identify itself and prevents accidental instantiation of
// a "generic" vehicle, which has no real-world meaning here.
class Vehicle
{
public:
    Vehicle(std::string licensePlate);

    // Virtual destructor is mandatory: ParkingLot stores Vehicle* /
    // unique_ptr<Vehicle> polymorphically. Without this, deleting through
    // a base pointer is undefined behavior and derived destructors won't run.
    virtual ~Vehicle() = default;

    virtual VehicleType getType() const = 0;

    const std::string &getLicensePlate() const;

private:
    std::string licensePlate_;
};

class Bike : public Vehicle
{
public:
    explicit Bike(std::string licensePlate);
    VehicleType getType() const override;
};

class Car : public Vehicle
{
public:
    explicit Car(std::string licensePlate);
    VehicleType getType() const override;
};

class Truck : public Vehicle
{
public:
    explicit Truck(std::string licensePlate);
    VehicleType getType() const override;
};
