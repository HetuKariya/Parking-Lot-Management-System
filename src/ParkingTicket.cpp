#include "ParkingTicket.h"

ParkingTicket::ParkingTicket(int ticketId, std::string licensePlate, int spotId, int floorNumber)
    : ticketId_(ticketId),
      licensePlate_(std::move(licensePlate)),
      spotId_(spotId),
      floorNumber_(floorNumber),
      entryTime_(std::chrono::system_clock::now()) {}

int ParkingTicket::getTicketId() const { return ticketId_; }
const std::string &ParkingTicket::getLicensePlate() const { return licensePlate_; }
int ParkingTicket::getSpotId() const { return spotId_; }
int ParkingTicket::getFloorNumber() const { return floorNumber_; }
std::chrono::system_clock::time_point ParkingTicket::getEntryTime() const { return entryTime_; }

std::chrono::minutes ParkingTicket::getDurationSoFar() const
{
    auto now = std::chrono::system_clock::now();
    return std::chrono::duration_cast<std::chrono::minutes>(now - entryTime_);
}
