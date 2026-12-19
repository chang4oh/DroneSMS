#pragma once // Prevents double-inclusion errors
#include "ReentryCollision.h"
#include <vector>

// Function declarations
class DroneSMS {
private:
    ReentryCollision reentryCollision;
    void validateQueueState() const;

public:
    std::vector<int> myQueue;
    std::vector<int> qDeficit;
    int deficitThreshold;  // total per row is 5 then deficit is 0
                            // deficit threshold to help prioritize when
                            // e.g. 5 - 3 = 2 drones in queue
                            // since 3 is the deficit threshold, so it should be prioritized to fill
    int droneCount;
    DroneSMS(int droneCount, int deficitThreshold);

    // ReentryCollision stores a reference to its owning DroneSMS instance.
    DroneSMS(const DroneSMS&) = delete;
    DroneSMS& operator=(const DroneSMS&) = delete;
    DroneSMS(DroneSMS&&) = delete;
    DroneSMS& operator=(DroneSMS&&) = delete;
    void exitQueue(std::vector<int> exitQ);
    void enterQueue(std::vector<int> enterQ);
    void updateQueue(std::vector<int> newQueue);
    void moveTo(vector3 newPos);
};
