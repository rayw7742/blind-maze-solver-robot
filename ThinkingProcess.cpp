#include <iostream>
#include <string>

using namespace std;

// Global variables for coordinates and direction
int direction = 2; // Start facing North (North = 0, East = 1, 2South = 2, West = 3)
int x = 1, y = 0;  // Initial position
int goalX = 10, goalY = -6; // Target position (example; can be hardcoded or modified)

// Function to update the direction based on turns
void updateDirection(int turn) {
    direction = (direction + turn + 4) % 4; // Ensure direction stays between 0 and 3
}

// Function to update coordinates based on direction
void updateCoordinates(int movement) {
    if (movement == 1) { // Forward
        if (direction == 0) y++;         // North
        else if (direction == 1) x++;    // East
        else if (direction == 2) y--;    // South
        else if (direction == 3) x--;    // West
    }
    else if (movement == -1) { // Backward
        if (direction == 0) y--;         // South
        else if (direction == 1) x--;    // West
        else if (direction == 2) y++;    // North
        else if (direction == 3) x++;    // East
    }
}

// Function to print current status
void printStatus() {
    cout << "Current Position: (" << x << ", " << y << ")" << endl;
    cout << "Current Direction: ";
    switch (direction) {
    case 0: cout << "North"; break;
    case 1: cout << "East"; break;
    case 2: cout << "South"; break;
    case 3: cout << "West"; break;
    }
    cout << endl;
}

// Function to check if the robot has reached the goal
bool goalReached() {
    return (x == goalX && y == goalY);
}

// Function to follow the right-hand wall logic
void followWall(string junctionType) {
    if (junctionType == "FD") {
        // No wall on the right, move forward
        updateCoordinates(1);
        cout << "Moving forward..." << endl;
    }
    else if (junctionType == "MR") {
        // Wall on the right, turn right
        updateDirection(1);
        updateCoordinates(1); // Move forward after turning right
        cout << "Turning right and moving forward..." << endl;
    }
    else if (junctionType == "ML") {
        // No wall on the right, move forward
        updateCoordinates(1); // Move forward
        cout << "Moving forward..." << endl;
    }
    else if (junctionType == "DE") {
        // Dead-end, turn around
        updateDirection(2); // Turn around (180 degrees)
        updateCoordinates(1); // Move forward after turning around
        cout << "Dead-end! Turning around and moving forward..." << endl;
    }
    else if (junctionType == "ST") {
        // No wall on the right, go straight
        updateCoordinates(1); // Move forward
        cout << "Going straight..." << endl;
    }
    else if (junctionType == "LR") {
        // Left or Right junction, robot will prioritize turning right
        updateDirection(1); // Turn right
        updateCoordinates(1); // Move forward
        cout << "Left or Right junction, turning right..." << endl;
    }
    else if (junctionType == "R") {
        // Turn right
        updateDirection(1);
        updateCoordinates(1); // Move forward
        cout << "Turning right and moving forward..." << endl;
    }
    else if (junctionType == "L") {
        // Turn left (doesn't keep right hand on wall)
        updateDirection(-1);
        updateCoordinates(1); // Move forward
        cout << "Turning left and moving forward..." << endl;
    }
}

int main() {
    string startDirection;
    string junctionType;

    // Asking user for the initial direction
    cout << "Enter the starting direction (North, East, South, West): ";
    cin >> startDirection;

    // Set initial direction based on user input
    if (startDirection == "North") direction = 0;
    else if (startDirection == "East") direction = 1;
    else if (startDirection == "South") direction = 2;
    else if (startDirection == "West") direction = 3;
    else {
        cout << "Invalid direction input. Exiting program." << endl;
        return 1;
    }

    // Start simulation loop
    while (!goalReached()) {
        printStatus();

        // Ask for junction type at each step
        cout << "Enter the type of junction (MR, ML, FD, DE, ST, LR, R, L): ";
        cin >> junctionType;

        // Follow the right-hand wall logic
        followWall(junctionType);

        // Check if the goal is reached
        if (goalReached()) {
            cout << "Goal Reached!" << endl;
            break;
        }
    }

    return 0;
}
