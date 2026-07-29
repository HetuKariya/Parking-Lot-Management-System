#include "MiniTest.h"
#include "FeeStrategy.h"

TEST(HourlyFee_RoundsUpPartialHour)
{
    HourlyFeeStrategy strategy;
    // 61 minutes should round up to 2 hours, not 1.
    double fee = strategy.calculateFee(VehicleType::CAR, std::chrono::minutes(61));
    ASSERT_NEAR(fee, 60.0, 0.001); // 2 hours * 30/hr
}

TEST(HourlyFee_MinimumOneHourCharge)
{
    HourlyFeeStrategy strategy;
    double fee = strategy.calculateFee(VehicleType::BIKE, std::chrono::minutes(5));
    ASSERT_NEAR(fee, 10.0, 0.001); // minimum 1 hour * 10/hr
}

TEST(HourlyFee_DifferentRatesPerVehicleType)
{
    HourlyFeeStrategy strategy;
    double bikeFee = strategy.calculateFee(VehicleType::BIKE, std::chrono::minutes(60));
    double carFee = strategy.calculateFee(VehicleType::CAR, std::chrono::minutes(60));
    double truckFee = strategy.calculateFee(VehicleType::TRUCK, std::chrono::minutes(60));
    ASSERT_TRUE(bikeFee < carFee);
    ASSERT_TRUE(carFee < truckFee);
}

TEST(FlatFee_IgnoresDurationAndType)
{
    FlatFeeStrategy strategy(100.0);
    double fee1 = strategy.calculateFee(VehicleType::BIKE, std::chrono::minutes(5));
    double fee2 = strategy.calculateFee(VehicleType::TRUCK, std::chrono::minutes(500));
    ASSERT_NEAR(fee1, 100.0, 0.001);
    ASSERT_NEAR(fee2, 100.0, 0.001);
}
