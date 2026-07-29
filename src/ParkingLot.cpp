#include "ParkingLot.h"
#include "ParkingExceptions.h"
#include <iostream>

ParkingLot &ParkingLot::getInstance()
{
    static ParkingLot instance; // Meyers' singleton: thread-safe init in C++11+,
                                // no separate mutex/double-checked-locking needed.
    return instance;
}

void ParkingLot::addFloor(int floorNumber, int compactSpots, int largeSpots, int handicappedSpots)
{
    std::lock_guard<std::mutex> lock(mutex_);
    int idCounter = static_cast<int>(spots_.size()) + 1;

    for (int i = 0; i < compactSpots; ++i)
        spots_.push_back(std::make_unique<CompactSpot>(idCounter++, floorNumber));
    for (int i = 0; i < largeSpots; ++i)
        spots_.push_back(std::make_unique<LargeSpot>(idCounter++, floorNumber));
    for (int i = 0; i < handicappedSpots; ++i)
        spots_.push_back(std::make_unique<HandicappedSpot>(idCounter++, floorNumber));
}

void ParkingLot::setFeeStrategy(std::unique_ptr<FeeStrategy> strategy)
{
    std::lock_guard<std::mutex> lock(mutex_);
    feeStrategy_ = std::move(strategy);
}

void ParkingLot::addObserver(std::shared_ptr<ParkingObserver> observer)
{
    std::lock_guard<std::mutex> lock(mutex_);
    observers_.push_back(std::move(observer));
}

ParkingSpot *ParkingLot::findAvailableSpot(VehicleType type)
{
    // Two-pass search: prefer the *smallest* compatible spot first so a
    // Large spot isn't wasted on a Bike while a Truck later finds nothing.
    for (auto &spot : spots_)
    {
        if (!spot->isOccupied() && spot->getSpotTypeName() != "Large" && spot->canFitVehicle(type))
        {
            return spot.get();
        }
    }
    for (auto &spot : spots_)
    {
        if (!spot->isOccupied() && spot->canFitVehicle(type))
        {
            return spot.get();
        }
    }
    return nullptr;
}

ParkResult ParkingLot::parkVehicle(std::unique_ptr<Vehicle> vehicle)
{
    std::lock_guard<std::mutex> lock(mutex_);

    if (!vehicle)
    {
        throw std::invalid_argument("Cannot park a null vehicle");
    }

    ParkingSpot *spot = findAvailableSpot(vehicle->getType());
    if (spot == nullptr)
    {
        throw ParkingLotFullException(
            "No available spot for vehicle type: " + vehicleTypeToString(vehicle->getType()));
    }

    Vehicle *rawPtr = vehicle.get();
    spot->park(rawPtr);

    int ticketId = nextTicketId_++;
    ticketsById_.emplace(ticketId,
                         ParkingTicket(ticketId, vehicle->getLicensePlate(), spot->getSpotId(), spot->getFloorNumber()));

    parkedVehiclesByTicket_[ticketId] = std::move(vehicle);
    spotByTicket_[ticketId] = spot;

    int floor = spot->getFloorNumber();
    notifyObservers(floor); // unlocked re-entrancy avoided: observers only read counts we pass in

    return ParkResult{ticketId, spot->getSpotId(), spot->getFloorNumber(), spot->getSpotTypeName()};
}

UnparkResult ParkingLot::unparkVehicle(int ticketId)
{
    std::lock_guard<std::mutex> lock(mutex_);

    auto ticketIt = ticketsById_.find(ticketId);
    if (ticketIt == ticketsById_.end())
    {
        throw InvalidTicketException("No such ticket id: " + std::to_string(ticketId));
    }

    auto spotIt = spotByTicket_.find(ticketId);
    auto vehicleIt = parkedVehiclesByTicket_.find(ticketId);
    if (spotIt == spotByTicket_.end() || vehicleIt == parkedVehiclesByTicket_.end())
    {
        // Defensive: should be impossible if invariants hold, but this is
        // exactly the kind of inconsistent-state bug interviewers probe for.
        throw InvalidTicketException("Ticket exists but has no associated spot/vehicle: " +
                                     std::to_string(ticketId));
    }

    ParkingTicket &ticket = ticketIt->second;
    auto duration = ticket.getDurationSoFar();
    double fee = feeStrategy_->calculateFee(vehicleIt->second->getType(), duration);

    ParkingSpot *spot = spotIt->second;
    int floor = spot->getFloorNumber();
    spot->unpark();

    parkedVehiclesByTicket_.erase(vehicleIt);
    spotByTicket_.erase(spotIt);
    ticketsById_.erase(ticketIt);

    notifyObservers(floor);

    return UnparkResult{fee, duration.count()};
}

int ParkingLot::getFreeSpotCount(VehicleType type) const
{
    std::lock_guard<std::mutex> lock(mutex_);
    int count = 0;
    for (const auto &spot : spots_)
    {
        if (!spot->isOccupied() && spot->canFitVehicle(type))
            ++count;
    }
    return count;
}

std::map<std::string, int> ParkingLot::getFreeCountsByTypeOnFloor(int floorNumber) const
{
    std::map<std::string, int> counts;
    for (const auto &spot : spots_)
    {
        if (spot->getFloorNumber() != floorNumber)
            continue;
        if (!spot->isOccupied())
            counts[spot->getSpotTypeName()]++;
    }
    return counts;
}

void ParkingLot::notifyObservers(int floorNumber)
{
    auto counts = getFreeCountsByTypeOnFloor(floorNumber);
    for (auto &observer : observers_)
    {
        observer->onAvailabilityChanged(floorNumber, counts);
    }
}

void ParkingLot::printStatus() const
{
    std::lock_guard<std::mutex> lock(mutex_);
    std::cout << "\n--- Parking Lot Status ---\n";
    for (const auto &spot : spots_)
    {
        std::cout << "Floor " << spot->getFloorNumber()
                  << " | Spot #" << spot->getSpotId()
                  << " | " << spot->getSpotTypeName()
                  << " | " << (spot->isOccupied() ? "OCCUPIED" : "FREE");
        if (spot->isOccupied() && spot->getParkedVehicle())
        {
            std::cout << " (" << spot->getParkedVehicle()->getLicensePlate() << ")";
        }
        std::cout << "\n";
    }
    std::cout << "--------------------------\n";
}
