#pragma once
#include <chrono>
#include <string>

class ParkingTicket
{
public:
    ParkingTicket(int ticketId, std::string licensePlate, int spotId, int floorNumber);

    int getTicketId() const;
    const std::string &getLicensePlate() const;
    int getSpotId() const;
    int getFloorNumber() const;
    std::chrono::system_clock::time_point getEntryTime() const;

    // Returns elapsed duration since entry, called at exit time.
    std::chrono::minutes getDurationSoFar() const;

private:
    int ticketId_;
    std::string licensePlate_;
    int spotId_;
    int floorNumber_;
    std::chrono::system_clock::time_point entryTime_;
};
