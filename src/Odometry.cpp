#include "header.h"

class Odometry {
  private:
    double deltaTheta;
    double deltaR;
    double deltaL;
    double deltaHorizontal;
    double deltaDistance;
        
    
    double deltaX;
    double deltaY;
    int radius = 5; // 5 is a placeholder, this is the difference between the two vertical odom pods.
    rotation Rotation1 = rotation(PORT1);           // ports are interchangeable
    rotation Rotation2 = rotation(PORT2);
  
  public:
    double stateArray[3] = {0, 0, 0};    // responsible for global x, y, and theta
    double oldLeftPosition = 0;
    double oldRightPosition = 0;
    double newLeftPosition;
    double newRightPosition;
    double changeEncoder(double newLeftPosition, double oldLeftPosition);
    double changeEncoder(double newRightPosition, double oldRightPosition);
    double changeEncoder(double newHorizontalPosition, double oldHorizontalPosition);
    double angleChange(double deltaL, double deltaR, double radius);
    double distanceChange(double deltaL, double deltaR, double radius);
    double xAndYChanger(double deltaDistance, double angularPosition);
    
};

/*
This function finds the change in the left, right, and horizonal encoders
*/

double changeEncoder(double position2, double position1) {
  double deltaEncoder;
  deltaEncoder = position2 - position1;
  return deltaEncoder;
}


/*
This function uses radius and the changes in left and right encoders to find the change in angular position
*/

double angleChange(double deltaLeft, double deltaRight, double radius, double stateArray[]) {
  double deltaTheta;
  deltaTheta = (deltaRight - deltaLeft)/radius;
  stateArray[2] += deltaTheta;
  return stateArray[3];
}

/*
This function uses radius to find the total distance the left and right odometry wheels went  
*/

double distanceChange(double deltaLeft, double deltaRight, double radius) {
  double deltaDistance;
  deltaLeft *= radius;
  deltaRight *= radius;
  deltaDistance = (deltaLeft + deltaRight)/2;
  return deltaDistance;
}

/*
These two functions use the angular position and distance travelled to find the change in x and y
*/
double xAndYChanger(double deltaDistance, double stateArray[], double deltaHorizontal) {
  double deltaX;
  double deltaY;
  deltaX = deltaDistance*cos(stateArray[2]);
  stateArray[0] = update(stateArray[0], deltaX);

  stateArray[0] += deltaHorizontal*cos(stateArray[2]);

  deltaY = deltaDistance*sin(stateArray[2]);
  stateArray[1] = update(stateArray[1], deltaY);
  stateArray[1] += deltaHorizontal*sin(stateArray[2]);
  return stateArray[3];
}

/*
This function keeps track of the relevant global values (x, y, and theta)
*/

double update(double global, double delta) {
  global += delta;
  return global;
}
