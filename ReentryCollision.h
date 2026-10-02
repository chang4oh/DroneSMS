#pragma once // Prevents double-inclusion errors
#include "DroneSMS.h"
#include <cmath>    // sqrt
#include <queue>    // queue

// structure for position, size, etc
struct vector3 {
    double x;
    double y;
    double z;
};

// boundary for drones
struct boundary {
    vector3 centerPos;      // middle of boundary
    vector3 boundarySize;   // x - width, y - length, z - height
} mapBound, displayBound;   // there are two boundaries: mapBound (the whole map)
// displayBound (for collision detection)

class ReentryCollision {
private:
    const double collisionDistance = 0.3;   // 0.3 meter or about 12 inch to detect collision from center to center
    std::queue<int> myQueue2;
    vector3 preQueue2pos = {1, 1, 1.5};
    vector3 queueRow7pos = {1, .5, 1.5};   // accesses each queue position from class DroneSMS
public:
    void collisionDetection(vector3 obj1, vector3 obj2);
    void preQueue2(vector3 obj);
    void sendQueue2(int availableQ7);
};
