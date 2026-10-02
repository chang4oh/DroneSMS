#include "DroneSMS.h"
#include "ReentryCollision.h"

DroneSMS::DroneSMS(int droneCount, int deficitThreshold) {
    this->droneCount = droneCount;
    this->deficitThreshold = deficitThreshold;
};

void DroneSMS::exitQueue(std::vector<int> exitQ) {
    // exitQ contain a vector of drones entering the display
    // leaving the queue
    std::cout<<"exitQueue called\n";
    for(int i = 0; i < 6; i++){
        myQueue[i] -= 1;
    }
}

void DroneSMS::enterQueue(std::vector<int> enterQ) {
    // enterQ contain a vector of drones exiting the display
    // and back into queue
    std::cout<<"smartQueue called\n";

    if (enterQ[6] == 0) {
        sendQueue2(myQueue[6]);
    }
    int upperRow, lowerRow;
    bool upperGain, lowerGain;

    for(int i = 0; i < 6; i++){
        if (enterQ[i] == 0) continue;   // no drone, continue

        upperRow = i+1;
        lowerRow = i-1;

        upperGain = enterQ[upperRow];  // upper neighbor
        lowerGain = enterQ[lowerRow];  // lower neighbor

        // if both nearby row has deficit and no gain
        if (i >= 1 && !lowerGain
            && i < 5 && !upperGain) {
            // if upperRow has higher deficit
            if(qDeficit[upperRow] > qDeficit[lowerRow]){
                enterQ[upperRow] = 1;
            }
            // else if lowerRow has higher deficit
            else if(qDeficit[upperRow] < qDeficit[lowerRow]){
                enterQ[lowerRow] = 1;
            }
            // else both have same deficit then prioritize close to median row
            else {
                if(upperRow - 3 < lowerRow - 3){
                    enterQ[lowerRow] = 1;
                }
                else enterQ[upperRow] = 1;
            }
            enterQ[i] = 0;  // current row guaranteed to be moved
        }

        // 1. if one nearby row is deficit and no gain go there
        // check for boundary AND no gain
        else if (i < 5 && !upperGain && qDeficit[upperRow] >= deficitThreshold) {     // no upper gain and deficit
            enterQ[i+1] = 1;
            enterQ[i] = 0;
        }
        else if (i >= 1 && !lowerGain && qDeficit[lowerRow] >= deficitThreshold) {    // no lower gain and deficit
            enterQ[i-1] = 1;
            enterQ[i] = 0;
        }
        // else do nothing, nothing to code
    }

    updateQueue(enterQ);
}

void DroneSMS::updateQueue(std::vector<int> newQueue){
    // updates the actual queue
    // uses int instead of bool to handle negative value such as losing queue exiting
    std::cout<<"updateQueue called\n";
    for(int i = 0; i < 6; i++){
        if(newQueue[i]) myQueue[i] += newQueue[i];
    }
}

void DroneSMS::moveTo(vector3 newQueue) {
    std::cout<<"moveTo called\n";

}