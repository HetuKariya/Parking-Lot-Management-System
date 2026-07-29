#include "MiniTest.h"
#include "ParkingLot.h"
#include "ParkingExceptions.h"

// NOTE: ParkingLot is a Singleton, so these tests share global state and
// must be additive/order-independent in what they assert. This is the
// exact pain point worth raising in an interview when discussing the
// Singleton trade-off (see README).

TEST(ParkingLot_ParkAndUnparkHappyPath)
{
    ParkingLot &lot = ParkingLot::getInstance();
    lot.addFloor(100, /*compact*/ 1, /*large*/ 0, /*handicapped*/ 0);

    ParkResult result = lot.parkVehicle(std::make_unique<Car>("TEST-0001"));
    ASSERT_EQ(result.floorNumber, 100);

    UnparkResult unparkResult = lot.unparkVehicle(result.ticketId);
    ASSERT_TRUE(unparkResult.feeCharged >= 0.0);
}

TEST(ParkingLot_ThrowsWhenFull)
{
    ParkingLot &lot = ParkingLot::getInstance();
    lot.addFloor(101, /*compact*/ 1, /*large*/ 0, /*handicapped*/ 0);

    // Fill every compact-eligible spot across the whole lot, then expect
    // an exception rather than a crash or silent nullptr dereference.
    bool threw = false;
    try
    {
        for (int i = 0; i < 500; ++i)
        {
            lot.parkVehicle(std::make_unique<Car>("FLOOD-" + std::to_string(i)));
        }
    }
    catch (const ParkingLotFullException &)
    {
        threw = true;
    }
    ASSERT_TRUE(threw);
}

TEST(ParkingLot_UnparkingInvalidTicketThrows)
{
    ParkingLot &lot = ParkingLot::getInstance();
    ASSERT_THROWS(lot.unparkVehicle(-99999), InvalidTicketException);
}

TEST(ParkingLot_UnparkingSameTicketTwiceThrows)
{
    ParkingLot &lot = ParkingLot::getInstance();
    lot.addFloor(102, /*compact*/ 1, /*large*/ 0, /*handicapped*/ 0);
    ParkResult result = lot.parkVehicle(std::make_unique<Bike>("TEST-0002"));

    lot.unparkVehicle(result.ticketId);                                        // first time succeeds
    ASSERT_THROWS(lot.unparkVehicle(result.ticketId), InvalidTicketException); // second time fails
}
