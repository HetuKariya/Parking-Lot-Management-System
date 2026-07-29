#pragma once
#include <stdexcept>
#include <string>

class ParkingLotFullException : public std::runtime_error
{
public:
    explicit ParkingLotFullException(const std::string &msg) : std::runtime_error(msg) {}
};

class InvalidTicketException : public std::runtime_error
{
public:
    explicit InvalidTicketException(const std::string &msg) : std::runtime_error(msg) {}
};

class VehicleAlreadyParkedException : public std::runtime_error
{
public:
    explicit VehicleAlreadyParkedException(const std::string &msg) : std::runtime_error(msg) {}
};
