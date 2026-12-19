#pragma once // Prevents double-inclusion errors
#include <cmath>    // sqrt
#include <queue>    // queue

class DroneSMS;  // Forward declaration avoids including DroneSMS.h here.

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
};

// Declare shared boundaries here; define them once in ReentryCollision.cpp.
extern boundary mapBound, displayBound;

class ReentryCollision {
private:
    DroneSMS& droneSMS;
    const double collisionDistance = 0.3;   // 0.3 meter or about 12 inch to detect collision from center to center
    std::queue<int> myQueue2;
    vector3 preQueue2pos = {1, 1, 1.5};
    vector3 queueRow7pos = {1, .5, 1.5};   // accesses each queue position from class DroneSMS
public:
    explicit ReentryCollision(DroneSMS& droneSMS) : droneSMS(droneSMS) {}
    void collisionDetection(vector3 obj1, vector3 obj2);
    void preQueue2(vector3 obj);
    void sendQueue2(int availableQ7);
};
