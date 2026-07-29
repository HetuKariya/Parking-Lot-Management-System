#pragma once
#include <vector>
#include <map>
#include "Vehicle.h"

// Observer interface. ParkingLot (the subject) doesn't know or care who's
// listening -- it just broadcasts availability changes. Decouples the
// core allocation logic from any UI/display concern entirely.
class ParkingObserver
{
public:
    virtual ~ParkingObserver() = default;
    virtual void onAvailabilityChanged(int floorNumber,
                                       const std::map<std::string, int> &freeSpotsByType) = 0;
};

// Concrete observer: a simple console "board" that prints updated counts.
// In a real system this could push to a websocket / physical LED sign
// without ParkingLot ever changing.
class DisplayBoard : public ParkingObserver
{
public:
    void onAvailabilityChanged(int floorNumber,
                               const std::map<std::string, int> &freeSpotsByType) override;
};
