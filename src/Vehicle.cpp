#include "Vehicle.h"

std::string vehicleTypeToString(VehicleType type)
{
    switch (type)
    {
    case VehicleType::BIKE:
        return "Bike";
    case VehicleType::CAR:
        return "Car";
    case VehicleType::TRUCK:
        return "Truck";
    }
    return "Unknown";
}

Vehicle::Vehicle(std::string licensePlate) : licensePlate_(std::move(licensePlate)) {}

const std::string &Vehicle::getLicensePlate() const { return licensePlate_; }

Bike::Bike(std::string licensePlate) : Vehicle(std::move(licensePlate)) {}
VehicleType Bike::getType() const { return VehicleType::BIKE; }

Car::Car(std::string licensePlate) : Vehicle(std::move(licensePlate)) {}
VehicleType Car::getType() const { return VehicleType::CAR; }

Truck::Truck(std::string licensePlate) : Vehicle(std::move(licensePlate)) {}
VehicleType Truck::getType() const { return VehicleType::TRUCK; }
