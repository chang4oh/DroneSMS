#include "DroneSMS.h"
#include <iostream>
#include <stdexcept>

DroneSMS::DroneSMS(int droneCount, int deficitThreshold)
    : reentryCollision(*this), myQueue(7, 0), qDeficit(7, 0),
      deficitThreshold(deficitThreshold), droneCount(droneCount) {
    // Queue counts start at zero until the actual formation is assigned.
}

void DroneSMS::validateQueueState() const {
    if (myQueue.size() < 7 || qDeficit.size() < 7) {
        throw std::logic_error("Queue state must have seven rows");
    }
}

void DroneSMS::exitQueue(std::vector<int> exitQ) {
    // exitQ contain a vector of drones entering the display
    // leaving the queue
    std::cout<<"exitQueue called\n";
    validateQueueState();
    if (exitQ.size() < 6) {
        throw std::invalid_argument("Exit queue must contain six row counts");
    }
    // Validate all departures before making any changes.
    for (int i = 0; i < 6; ++i) {
        if (exitQ[i] < 0 || exitQ[i] > myQueue[i]) {
            throw std::invalid_argument("Exit count exceeds available drones");
        }
    }
    for (int i = 0; i < 6; ++i) {
        myQueue[i] -= exitQ[i];
    }
}

void DroneSMS::enterQueue(std::vector<int> enterQ) {
    // enterQ contain a vector of drones exiting the display
    // and back into queue
    std::cout<<"smartQueue called\n";

    validateQueueState();
    if (enterQ.size() < 7) {
        throw std::invalid_argument("Entry queue must contain seven row counts");
    }

    if (enterQ[6] == 0) {
        reentryCollision.sendQueue2(myQueue[6]);
    }
    int upperRow, lowerRow;
    bool upperGain, lowerGain;

    for(int i = 0; i < 6; i++){
        if (enterQ[i] == 0) continue;   // no drone, continue

        upperRow = i+1;
        lowerRow = i-1;

        upperGain = i < 5 && enterQ[upperRow];  // check bounds before access
        lowerGain = i > 0 && enterQ[lowerRow];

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
    validateQueueState();
    if (newQueue.size() < 6) {
        throw std::invalid_argument("Queue update must contain six row counts");
    }
    for(int i = 0; i < 6; i++){
        if(newQueue[i]) myQueue[i] += newQueue[i];
    }
}

void DroneSMS::moveTo(vector3 newPos) {
    // Placeholder: actual flight commands are not implemented yet.
    (void)newPos;
    std::cout<<"moveTo called\n";
}
