#include "ReentryCollision.h"
#include "DroneSMS.h"

boundary mapBound{}, displayBound{};

// checks for collision of two objects
void ReentryCollision::collisionDetection(vector3 obj1, vector3 obj2){
    double distance = std::sqrt(std::pow(obj2.x-obj1.x, 2) +
                                std::pow(obj2.y-obj1.y, 2) +
                                std::pow(obj2.z-obj1.z, 2));
    if(distance <= collisionDistance) { // within collision distance
        preQueue2(obj2);
        // do nothing on obj1
    }
}

// waits for opportunity to be back on queue
void ReentryCollision::preQueue2(vector3 obj){
    (void)obj;
    droneSMS.moveTo({preQueue2pos.x, preQueue2pos.y + myQueue2.size() + 0.3, preQueue2pos.z});    // second preQueue line
    myQueue2.push(1);
}

// sends second queue to 7th row queue
void ReentryCollision::sendQueue2(int availableQ7){
    if (myQueue2.empty()) return;
    droneSMS.moveTo({queueRow7pos.x, queueRow7pos.y + availableQ7 * 0.3, queueRow7pos.z}); // go to 7th row queue (lowest row)
}