#include "DisplayBoard.h"
#include <iostream>

void DisplayBoard::onAvailabilityChanged(int floorNumber,
                                         const std::map<std::string, int> &freeSpotsByType)
{
    std::cout << "[DisplayBoard] Floor " << floorNumber << " availability -> ";
    for (const auto &[typeName, count] : freeSpotsByType)
    {
        std::cout << typeName << ": " << count << "  ";
    }
    std::cout << std::endl;
}
