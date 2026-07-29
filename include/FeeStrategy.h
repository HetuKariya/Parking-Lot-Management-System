#pragma once
#include <chrono>
#include "Vehicle.h"

// Strategy pattern: fee calculation is decoupled from ParkingTicket/
// ParkingLot entirely. This is the classic interview follow-up --
// "how would you support a promo/weekend rate without touching existing
// code?" Answer: add a new FeeStrategy subclass, inject it, done.
class FeeStrategy
{
public:
    virtual ~FeeStrategy() = default;
    virtual double calculateFee(VehicleType type, std::chrono::minutes duration) const = 0;
    virtual std::string getStrategyName() const = 0;
};

// Charges per-hour (rounded up), rate varies by vehicle type.
class HourlyFeeStrategy : public FeeStrategy
{
public:
    double calculateFee(VehicleType type, std::chrono::minutes duration) const override;
    std::string getStrategyName() const override;

private:
    double getHourlyRate(VehicleType type) const;
};

// Flat fee regardless of duration -- e.g. event parking, stadium lots.
class FlatFeeStrategy : public FeeStrategy
{
public:
    explicit FlatFeeStrategy(double flatRate);
    double calculateFee(VehicleType type, std::chrono::minutes duration) const override;
    std::string getStrategyName() const override;

private:
    double flatRate_;
};
