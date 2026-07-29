#include <iostream>
#include <thread>
#include <chrono>

#include "ParkingLot.h"
#include "ParkingExceptions.h"
#include "DisplayBoard.h"
#include "FeeStrategy.h"

int main()
{
    ParkingLot &lot = ParkingLot::getInstance();

    // Two floors, mixed spot composition.
    lot.addFloor(/*floor*/ 1, /*compact*/ 2, /*large*/ 1, /*handicapped*/ 1);
    lot.addFloor(/*floor*/ 2, /*compact*/ 2, /*large*/ 1, /*handicapped*/ 0);

    lot.setFeeStrategy(std::make_unique<HourlyFeeStrategy>());
    lot.addObserver(std::make_shared<DisplayBoard>());

    std::cout << "=== Parking a Bike, a Car, and a Truck ===\n";
    ParkResult r1 = lot.parkVehicle(std::make_unique<Bike>("GJ01-AB-1111"));
    std::cout << "Bike parked -> ticket " << r1.ticketId
              << ", spot " << r1.spotId << " (" << r1.spotType << ") on floor " << r1.floorNumber << "\n";

    ParkResult r2 = lot.parkVehicle(std::make_unique<Car>("GJ01-CD-2222"));
    std::cout << "Car parked  -> ticket " << r2.ticketId
              << ", spot " << r2.spotId << " (" << r2.spotType << ") on floor " << r2.floorNumber << "\n";

    ParkResult r3 = lot.parkVehicle(std::make_unique<Truck>("GJ01-EF-3333"));
    std::cout << "Truck parked-> ticket " << r3.ticketId
              << ", spot " << r3.spotId << " (" << r3.spotType << ") on floor " << r3.floorNumber << "\n";

    lot.printStatus();

    std::cout << "\n=== Filling remaining compact/handicapped spots to trigger overflow ===\n";
    try
    {
        for (int i = 0; i < 10; ++i)
        {
            lot.parkVehicle(std::make_unique<Car>("FILLER-" + std::to_string(i)));
        }
    }
    catch (const ParkingLotFullException &ex)
    {
        std::cout << "Caught expected exception: " << ex.what() << "\n";
    }

    std::cout << "\n=== Unparking the Car (ticket " << r2.ticketId << ") ===\n";
    UnparkResult ur = lot.unparkVehicle(r2.ticketId);
    std::cout << "Fee charged: Rs. " << ur.feeCharged
              << " for " << ur.durationMinutes << " minute(s)\n";

    std::cout << "\n=== Attempting to unpark an invalid/already-unparked ticket ===\n";
    try
    {
        lot.unparkVehicle(r2.ticketId); // already unparked above
    }
    catch (const InvalidTicketException &ex)
    {
        std::cout << "Caught expected exception: " << ex.what() << "\n";
    }

    lot.printStatus();

    std::cout << "\nFree compact-eligible spots remaining: "
              << lot.getFreeSpotCount(VehicleType::CAR) << "\n";

    return 0;
}
