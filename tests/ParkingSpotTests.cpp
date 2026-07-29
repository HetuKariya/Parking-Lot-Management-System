#include "MiniTest.h"
#include "ParkingSpot.h"
#include "Vehicle.h"

TEST(CompactSpot_FitsBikeAndCarNotTruck)
{
    CompactSpot spot(1, 1);
    ASSERT_TRUE(spot.canFitVehicle(VehicleType::BIKE));
    ASSERT_TRUE(spot.canFitVehicle(VehicleType::CAR));
    ASSERT_TRUE(!spot.canFitVehicle(VehicleType::TRUCK));
}

TEST(LargeSpot_FitsEverything)
{
    LargeSpot spot(2, 1);
    ASSERT_TRUE(spot.canFitVehicle(VehicleType::BIKE));
    ASSERT_TRUE(spot.canFitVehicle(VehicleType::CAR));
    ASSERT_TRUE(spot.canFitVehicle(VehicleType::TRUCK));
}

TEST(ParkingSpot_CannotDoubleParkOrDoubleUnpark)
{
    CompactSpot spot(3, 1);
    Car car("XX-1234");

    ASSERT_TRUE(spot.park(&car));
    ASSERT_TRUE(!spot.park(&car)); // already occupied -> should fail, not crash
    ASSERT_TRUE(spot.isOccupied());

    ASSERT_TRUE(spot.unpark());
    ASSERT_TRUE(!spot.unpark()); // already empty -> should fail, not crash
    ASSERT_TRUE(!spot.isOccupied());
}

TEST(ParkingSpot_TracksOccupancyState)
{
    HandicappedSpot spot(4, 2);
    ASSERT_TRUE(!spot.isOccupied());
    Bike bike("YY-9999");
    spot.park(&bike);
    ASSERT_TRUE(spot.isOccupied());
    ASSERT_EQ(spot.getParkedVehicle()->getLicensePlate(), std::string("YY-9999"));
}
