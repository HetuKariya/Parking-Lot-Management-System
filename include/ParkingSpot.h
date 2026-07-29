#pragma once
#include <memory>
#include "Vehicle.h"

// Abstract base -> every concrete spot type must declare which vehicle
// types it can legally hold. This is a polymorphic replacement for a
// switch/if-else chain scattered across ParkingLot: adding a new spot
// type means adding one class, not touching allocation logic elsewhere
// (Open/Closed Principle).
class ParkingSpot
{
public:
    ParkingSpot(int spotId, int floorNumber);
    virtual ~ParkingSpot() = default;

    // Encapsulation: occupied_ is never exposed directly. Callers can only
    // observe state and mutate it through park()/unpark(), which enforce
    // invariants (can't double-park, can't unpark an empty spot).
    bool isOccupied() const;
    int getSpotId() const;
    int getFloorNumber() const;

    // Pure virtual: each spot type decides its own compatibility rule.
    virtual bool canFitVehicle(VehicleType type) const = 0;
    virtual std::string getSpotTypeName() const = 0;

    // Returns false if the spot was already occupied (caller must check).
    bool park(Vehicle *vehicle);

    // Returns false if the spot was already empty.
    bool unpark();

    Vehicle *getParkedVehicle() const;

private:
    int spotId_;
    int floorNumber_;
    bool occupied_ = false;
    Vehicle *parkedVehicle_ = nullptr; // non-owning; ParkingLot owns vehicles
};

class CompactSpot : public ParkingSpot
{
public:
    CompactSpot(int spotId, int floorNumber);
    bool canFitVehicle(VehicleType type) const override;
    std::string getSpotTypeName() const override;
};

class LargeSpot : public ParkingSpot
{
public:
    LargeSpot(int spotId, int floorNumber);
    bool canFitVehicle(VehicleType type) const override;
    std::string getSpotTypeName() const override;
};

// Handicapped spots are functionally similar to Compact spots in fit rules
// here, but modeled as a distinct type since real lots apply separate
// allocation priority/permit rules to them -- that's exactly the kind of
// business rule an interviewer will ask you to extend.
class HandicappedSpot : public ParkingSpot
{
public:
    HandicappedSpot(int spotId, int floorNumber);
    bool canFitVehicle(VehicleType type) const override;
    std::string getSpotTypeName() const override;
};
