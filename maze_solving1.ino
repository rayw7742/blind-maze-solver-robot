// Global variables for coordinates and direction
int direction = 0; // Start facing North (0 = North, 1 = East, 2 = South, 3 = West)
int x = 0, y = 0;  // Initial position
int goalX = -6, goalY = 10; // Target position (example; adjust as needed during testing)

void setup()
{
  // Motor Pins
  pinMode(13, OUTPUT); // Motor A+
  pinMode(12, OUTPUT); // Motor A-
  pinMode(11, OUTPUT); // Enable 1&2
  pinMode(10, OUTPUT); // Enable 3&4
  pinMode(9, OUTPUT);  // Motor B-
  pinMode(8, OUTPUT);  // Motor B+

  // Sensor Pins
  pinMode(6, INPUT);   // L1
  pinMode(5, INPUT);   // LM (Left Middle)
  pinMode(4, INPUT);   // M (Middle)
  pinMode(3, INPUT);   // RM (Right Middle)
  pinMode(2, INPUT);   // R1

  Serial.begin(9600); // Initialize Serial Monitor
}

void loop()
{
  if (goalReached()) {
    stop();
    Serial.println("Goal Reached!");
    while (true); // Stop the robot permanently
  }

  // Read sensor values
  int L1 = digitalRead(6);
  int LM = digitalRead(5);
  int M  = digitalRead(4);
  int RM = digitalRead(3);
  int R1 = digitalRead(2);

  // Decision-making logic based on sensor priorities
  if (R1 == 1) { // Priority 1: Right turn
    updateDirection(1);
    right();
  } 
  else if (M == 1) { // Priority 2: Forward
    updateCoordinates(1);
    forward();
  } 
  else if (L1 == 1) { // Priority 3: Left turn
    updateDirection(-1);
    left();
  } 
  else if (LM == 1 && RM == 1) { // Priority 4: Backward
    updateCoordinates(-1);
    backward();
  } 
  else { // Default: Stop
    stop();
  }
}

// Function Definitions

void forward()
{
  // Adjust motor speeds (PWM values) for forward motion
  digitalWrite(13, HIGH);
  digitalWrite(12, LOW);
  digitalWrite(9, LOW);
  digitalWrite(8, HIGH);
  analogWrite(11, 80); // Adjust this value for optimal forward speed
  analogWrite(10, 80); // Adjust this value for optimal forward speed
}

void backward()
{
  // Adjust motor speeds (PWM values) for backward motion
  digitalWrite(13, LOW);
  digitalWrite(12, HIGH);
  digitalWrite(9, LOW);
  digitalWrite(8, HIGH);
  analogWrite(11, 60); // Adjust this value for optimal backward speed
  analogWrite(10, 60); // Adjust this value for optimal backward speed
}

void left()
{
  // Adjust motor speeds (PWM values) for left turn
  digitalWrite(13, HIGH);
  digitalWrite(12, LOW);
  digitalWrite(9, HIGH);
  digitalWrite(8, LOW);
  analogWrite(11, 70); // Adjust this value for optimal turning
  analogWrite(10, 50); // Adjust this value for optimal turning
}

void right()
{
  // Adjust motor speeds (PWM values) for right turn
  digitalWrite(13, HIGH);
  digitalWrite(12, LOW);
  digitalWrite(9, LOW);
  digitalWrite(8, HIGH);
  analogWrite(11, 50); // Adjust this value for optimal turning
  analogWrite(10, 70); // Adjust this value for optimal turning
}

void stop()
{
  // Ensure the motors stop completely
  digitalWrite(13, LOW);
  digitalWrite(12, LOW);
  digitalWrite(9, LOW);
  digitalWrite(8, LOW);
  analogWrite(11, 0);
  analogWrite(10, 0);
}

// Updates direction based on turns
void updateDirection(int turn)
{
  direction = (direction + turn + 4) % 4; // Ensure direction stays between 0 and 3
}

// Updates coordinates based on direction
void updateCoordinates(int movement)
{
  if (movement == 1) { // Forward
    if (direction == 0) y++;         // North
    else if (direction == 1) x++;    // East
    else if (direction == 2) y--;    // South
    else if (direction == 3) x--;    // West
  } else if (movement == -1) { // Backward
    if (direction == 0) y--;         // South
    else if (direction == 1) x--;    // West
    else if (direction == 2) y++;    // North
    else if (direction == 3) x++;    // East
  }

  // Debugging: Verify coordinates during testing
  Serial.print("Current Position: (");
  Serial.print(x);
  Serial.print(", ");
  Serial.print(y);
  Serial.println(")");
}

// Checks if the robot has reached the goal
bool goalReached()
{
  // Adjust goal coordinates as needed during testing
  return (x == goalX && y == goalY);
}

/*This is a C++ code that simulates the process of the maze Solver
Give the cardinal direction the robot is starting and it will be positioned right
It will ask you to give a junction.
MR (Middle Right): The robot turns right and moves forward.
ML (Middle Left): The robot moves forward because there is no need to turn left if the right is open.
FD (Forward): The robot moves forward if there is no wall on the right.
DE (Dead-End): The robot turns around (180 degrees) and moves forward.
ST (Straight): The robot moves straight if there is no wall on the right.
LR (Left-Right): The robot will prioritize turning right.
R (Right): The robot turns right and moves forward.
L (Left): The robot turns left and moves forward.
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

Here's the full result from the code for the maze on my page
Enter the starting direction (North, East, South, West): South
Current Position: (1, 0)
Current Direction: South
Enter the type of junction (MR, ML, FD, DE, ST, LR, R, L): ST
Going straight...
Current Position: (1, -1)
Current Direction: South
Enter the type of junction (MR, ML, FD, DE, ST, LR, R, L): ML
Moving forward...
Current Position: (1, -2)
Current Direction: South
Enter the type of junction (MR, ML, FD, DE, ST, LR, R, L): ST
Going straight...
Current Position: (1, -3)
Current Direction: South
Enter the type of junction (MR, ML, FD, DE, ST, LR, R, L): L
Turning left and moving forward...
Current Position: (2, -3)
Current Direction: East
Enter the type of junction (MR, ML, FD, DE, ST, LR, R, L): R
Turning right and moving forward...
Current Position: (2, -4)
Current Direction: South
Enter the type of junction (MR, ML, FD, DE, ST, LR, R, L): LR
Left or Right junction, turning right...
Current Position: (1, -4)
Current Direction: West
Enter the type of junction (MR, ML, FD, DE, ST, LR, R, L): L
Turning left and moving forward...
Current Position: (1, -5)
Current Direction: South
Enter the type of junction (MR, ML, FD, DE, ST, LR, R, L): L
Turning left and moving forward...
Current Position: (2, -5)
Current Direction: East
Enter the type of junction (MR, ML, FD, DE, ST, LR, R, L): ST
Going straight...
Current Position: (3, -5)
Current Direction: East
Enter the type of junction (MR, ML, FD, DE, ST, LR, R, L): ST
Going straight...
Current Position: (4, -5)
Current Direction: East
Enter the type of junction (MR, ML, FD, DE, ST, LR, R, L): L
Turning left and moving forward...
Current Position: (4, -4)
Current Direction: North
Enter the type of junction (MR, ML, FD, DE, ST, LR, R, L): R
Turning right and moving forward...
Current Position: (5, -4)
Current Direction: East
Enter the type of junction (MR, ML, FD, DE, ST, LR, R, L): LR
Left or Right junction, turning right...
Current Position: (5, -5)
Current Direction: South
Enter the type of junction (MR, ML, FD, DE, ST, LR, R, L): L
Turning left and moving forward...
Current Position: (6, -5)
Current Direction: East
Enter the type of junction (MR, ML, FD, DE, ST, LR, R, L): DE
Dead-end! Turning around and moving forward...
Current Position: (5, -5)
Current Direction: West
Enter the type of junction (MR, ML, FD, DE, ST, LR, R, L): R
Turning right and moving forward...
Current Position: (5, -4)
Current Direction: North
Enter the type of junction (MR, ML, FD, DE, ST, LR, R, L): ML
Moving forward...
Current Position: (5, -3)
Current Direction: North
Enter the type of junction (MR, ML, FD, DE, ST, LR, R, L): MR
Turning right and moving forward...
Current Position: (6, -3)
Current Direction: East
Enter the type of junction (MR, ML, FD, DE, ST, LR, R, L): R
Turning right and moving forward...
Current Position: (6, -4)
Current Direction: South
Enter the type of junction (MR, ML, FD, DE, ST, LR, R, L): L
Turning left and moving forward...
Current Position: (7, -4)
Current Direction: East
Enter the type of junction (MR, ML, FD, DE, ST, LR, R, L): DE
Dead-end! Turning around and moving forward...
Current Position: (6, -4)
Current Direction: West
Enter the type of junction (MR, ML, FD, DE, ST, LR, R, L): R
Turning right and moving forward...
Current Position: (6, -3)
Current Direction: North
Enter the type of junction (MR, ML, FD, DE, ST, LR, R, L): L
Turning left and moving forward...
Current Position: (5, -3)
Current Direction: West
Enter the type of junction (MR, ML, FD, DE, ST, LR, R, L): LR
Left or Right junction, turning right...
Current Position: (5, -2)
Current Direction: North
Enter the type of junction (MR, ML, FD, DE, ST, LR, R, L): L
Turning left and moving forward...
Current Position: (4, -2)
Current Direction: West
Enter the type of junction (MR, ML, FD, DE, ST, LR, R, L): R
Turning right and moving forward...
Current Position: (4, -1)
Current Direction: North
Enter the type of junction (MR, ML, FD, DE, ST, LR, R, L): R
Turning right and moving forward...
Current Position: (5, -1)
Current Direction: East
Enter the type of junction (MR, ML, FD, DE, ST, LR, R, L): ST
Going straight...
Current Position: (6, -1)
Current Direction: East
Enter the type of junction (MR, ML, FD, DE, ST, LR, R, L): R
Turning right and moving forward...
Current Position: (6, -2)
Current Direction: South
Enter the type of junction (MR, ML, FD, DE, ST, LR, R, L): L
Turning left and moving forward...
Current Position: (7, -2)
Current Direction: East
Enter the type of junction (MR, ML, FD, DE, ST, LR, R, L): LR
Left or Right junction, turning right...
Current Position: (7, -3)
Current Direction: South
Enter the type of junction (MR, ML, FD, DE, ST, LR, R, L): L
Turning left and moving forward...
Current Position: (8, -3)
Current Direction: East
Enter the type of junction (MR, ML, FD, DE, ST, LR, R, L): L
Turning left and moving forward...
Current Position: (8, -2)
Current Direction: North
Enter the type of junction (MR, ML, FD, DE, ST, LR, R, L): DE
Dead-end! Turning around and moving forward...
Current Position: (8, -3)
Current Direction: South
Enter the type of junction (MR, ML, FD, DE, ST, LR, R, L): R
Turning right and moving forward...
Current Position: (7, -3)
Current Direction: West
Enter the type of junction (MR, ML, FD, DE, ST, LR, R, L): R
Turning right and moving forward...
Current Position: (7, -2)
Current Direction: North
Enter the type of junction (MR, ML, FD, DE, ST, LR, R, L): ML
Moving forward...
Current Position: (7, -1)
Current Direction: North
Enter the type of junction (MR, ML, FD, DE, ST, LR, R, L): R
Turning right and moving forward...
Current Position: (8, -1)
Current Direction: East
Enter the type of junction (MR, ML, FD, DE, ST, LR, R, L): ST
Going straight...
Current Position: (9, -1)
Current Direction: East
Enter the type of junction (MR, ML, FD, DE, ST, LR, R, L): ST
Going straight...
Current Position: (10, -1)
Current Direction: East
Enter the type of junction (MR, ML, FD, DE, ST, LR, R, L): R
Turning right and moving forward...
Current Position: (10, -2)
Current Direction: South
Enter the type of junction (MR, ML, FD, DE, ST, LR, R, L): R
Turning right and moving forward...
Current Position: (9, -2)
Current Direction: West
Enter the type of junction (MR, ML, FD, DE, ST, LR, R, L): L
Turning left and moving forward...
Current Position: (9, -3)
Current Direction: South
Enter the type of junction (MR, ML, FD, DE, ST, LR, R, L): ST
Going straight...
Current Position: (9, -4)
Current Direction: South
Enter the type of junction (MR, ML, FD, DE, ST, LR, R, L): LR
Left or Right junction, turning right...
Current Position: (8, -4)
Current Direction: West
Enter the type of junction (MR, ML, FD, DE, ST, LR, R, L): L
Turning left and moving forward...
Current Position: (8, -5)
Current Direction: South
Enter the type of junction (MR, ML, FD, DE, ST, LR, R, L): LR
Left or Right junction, turning right...
Current Position: (7, -5)
Current Direction: West
Enter the type of junction (MR, ML, FD, DE, ST, LR, R, L): DE
Dead-end! Turning around and moving forward...
Current Position: (8, -5)
Current Direction: East
Enter the type of junction (MR, ML, FD, DE, ST, LR, R, L): ML
Moving forward...
Current Position: (9, -5)
Current Direction: East
Enter the type of junction (MR, ML, FD, DE, ST, LR, R, L): ST
Going straight...
Current Position: (10, -5)
Current Direction: East
Enter the type of junction (MR, ML, FD, DE, ST, LR, R, L): R
Turning right and moving forward...
Goal Reached!
*/