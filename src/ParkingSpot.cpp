#include "ParkingSpot.h"

ParkingSpot::ParkingSpot(int spotId, int floorNumber)
    : spotId_(spotId), floorNumber_(floorNumber) {}

bool ParkingSpot::isOccupied() const { return occupied_; }
int ParkingSpot::getSpotId() const { return spotId_; }
int ParkingSpot::getFloorNumber() const { return floorNumber_; }
Vehicle *ParkingSpot::getParkedVehicle() const { return parkedVehicle_; }

bool ParkingSpot::park(Vehicle *vehicle)
{
    if (occupied_)
        return false;
    parkedVehicle_ = vehicle;
    occupied_ = true;
    return true;
}

bool ParkingSpot::unpark()
{
    if (!occupied_)
        return false;
    parkedVehicle_ = nullptr;
    occupied_ = false;
    return true;
}

// --- CompactSpot ---
CompactSpot::CompactSpot(int spotId, int floorNumber) : ParkingSpot(spotId, floorNumber) {}
bool CompactSpot::canFitVehicle(VehicleType type) const
{
    return type == VehicleType::BIKE || type == VehicleType::CAR;
}
std::string CompactSpot::getSpotTypeName() const { return "Compact"; }

// --- LargeSpot ---
LargeSpot::LargeSpot(int spotId, int floorNumber) : ParkingSpot(spotId, floorNumber) {}
bool LargeSpot::canFitVehicle(VehicleType /*type*/) const
{
    // Large spots are permissive: a truck needs one, but a car or bike
    // can also use it if nothing smaller is free.
    return true;
}
std::string LargeSpot::getSpotTypeName() const { return "Large"; }

// --- HandicappedSpot ---
HandicappedSpot::HandicappedSpot(int spotId, int floorNumber) : ParkingSpot(spotId, floorNumber) {}
bool HandicappedSpot::canFitVehicle(VehicleType type) const
{
    return type == VehicleType::BIKE || type == VehicleType::CAR;
}
std::string HandicappedSpot::getSpotTypeName() const { return "Handicapped"; }
