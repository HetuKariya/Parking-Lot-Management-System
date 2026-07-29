#include "FeeStrategy.h"
#include <algorithm>
#include <cmath>

double HourlyFeeStrategy::getHourlyRate(VehicleType type) const
{
    switch (type)
    {
    case VehicleType::BIKE:
        return 10.0;
    case VehicleType::CAR:
        return 30.0;
    case VehicleType::TRUCK:
        return 50.0;
    }
    return 0.0;
}

double HourlyFeeStrategy::calculateFee(VehicleType type, std::chrono::minutes duration) const
{
    // Round up to the next full hour, minimum charge = 1 hour.
    double hours = std::ceil(duration.count() / 60.0);
    hours = std::max(hours, 1.0);
    return hours * getHourlyRate(type);
}

std::string HourlyFeeStrategy::getStrategyName() const { return "Hourly"; }

FlatFeeStrategy::FlatFeeStrategy(double flatRate) : flatRate_(flatRate) {}

double FlatFeeStrategy::calculateFee(VehicleType /*type*/, std::chrono::minutes /*duration*/) const
{
    return flatRate_;
}

std::string FlatFeeStrategy::getStrategyName() const { return "Flat"; }
