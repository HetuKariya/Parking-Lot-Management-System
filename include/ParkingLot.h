#pragma once
#include <map>
#include <memory>
#include <mutex>
#include <string>
#include <unordered_map>
#include <vector>

#include "DisplayBoard.h"
#include "FeeStrategy.h"
#include "ParkingSpot.h"
#include "ParkingTicket.h"
#include "Vehicle.h"

// Result of a successful park() call -- ticket id + spot info, enough
// for the caller to display a receipt without reaching into internals.
struct ParkResult
{
    int ticketId;
    int spotId;
    int floorNumber;
    std::string spotType;
};

struct UnparkResult
{
    double feeCharged;
    long long durationMinutes;
};

// Singleton: a physical parking lot is a single real-world resource --
// there is exactly one gate, one shared pool of spots, one source of
// truth for availability. Multiple ParkingLot instances in the same
// process would let two callers issue tickets for the same spot.
//
// Trade-off worth stating in an interview: Singleton makes unit testing
// harder (global mutable state) and doesn't scale to *multiple* lots in
// the same process. See README for how this would be refactored into a
// ParkingLotManager owning several ParkingLot instances instead.
class ParkingLot
{
public:
    // Deleted copy/move -> enforce single-instance semantics explicitly,
    // not just by convention.
    ParkingLot(const ParkingLot &) = delete;
    ParkingLot &operator=(const ParkingLot &) = delete;

    static ParkingLot &getInstance();

    // Configuration (call once at startup, before any park() calls).
    void addFloor(int floorNumber,
                  int compactSpots,
                  int largeSpots,
                  int handicappedSpots);

    void setFeeStrategy(std::unique_ptr<FeeStrategy> strategy);
    void addObserver(std::shared_ptr<ParkingObserver> observer);

    // Core operations. Ownership of the vehicle is taken by the lot
    // (RAII) for the duration of its stay and released back to the
    // caller on unpark.
    ParkResult parkVehicle(std::unique_ptr<Vehicle> vehicle);
    UnparkResult unparkVehicle(int ticketId);

    // Introspection
    int getFreeSpotCount(VehicleType type) const;
    void printStatus() const;

private:
    ParkingLot() = default;

    // Finds first available spot across all floors that can fit this
    // vehicle type. Compact/Handicapped preferred over Large so trucks
    // don't get starved of the only spots that fit them.
    ParkingSpot *findAvailableSpot(VehicleType type);

    void notifyObservers(int floorNumber);
    std::map<std::string, int> getFreeCountsByTypeOnFloor(int floorNumber) const;

    std::vector<std::unique_ptr<ParkingSpot>> spots_;
    std::unordered_map<int, std::unique_ptr<Vehicle>> parkedVehiclesByTicket_;
    std::unordered_map<int, ParkingSpot *> spotByTicket_; // non-owning
    std::unordered_map<int, ParkingTicket> ticketsById_;

    std::unique_ptr<FeeStrategy> feeStrategy_ = std::make_unique<HourlyFeeStrategy>();
    std::vector<std::shared_ptr<ParkingObserver>> observers_;

    int nextTicketId_ = 1;
    mutable std::mutex mutex_; // guards all shared state; lot is used from one
                               // logical "gate" but built to be thread-safe.
};
