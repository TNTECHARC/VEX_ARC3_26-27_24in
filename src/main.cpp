/*----------------------------------------------------------------------------*/
/*                                                                            */
/*    Module:       main.cpp                                                  */
/*    Author:       Coby Smith                                                */
/*    Created:      10/26/2026, 7:19:04 PM                                    */
/*    Description:  V5 project                                                */
/*                                                                            */
/*----------------------------------------------------------------------------*/
#include "header.h"



// A global instance of vex::brain used for printing to the V5 brain screen
vex::brain       Brain;
competition Competition;

// define your global instances of motors and other devices here
void usercontrol(){
    Odometry odometry;
    double deltaL;
    double deltaR;
    double deltaHorizontal;
    double deltaTheta;
    double deltaDistance;
    double stateArray[3] = {0, 0, 0};
    while (true) {
        rotation Rotation1 = rotation(PORT1);           // ports are interchangeable
        rotation Rotation2 = rotation(PORT2);
        rotation Rotation3 = rotation(PORT3);
        odometry.newLeftPosition = Rotation1.position(deg);
        odometry.newRightPosition = Rotation2.position(deg);
        odometry.newHorizontalPosition = Rotation3.position(deg);
        deltaL = odometry.changeEncoder(odometry.newLeftPosition, odometry.oldLeftPosition);
        deltaR = odometry.changeEncoder(odometry.newRightPosition, odometry.oldRightPosition);
        deltaHorizontal = odometry.changeEncoder(odometry.newHorizontalPosition, odometry.oldHorizontalPosition);
        stateArray[3] = odometry.angleChange(deltaL, deltaR, odometry.distance); 
        deltaDistance = odometry.distanceChange(deltaL, deltaR, odometry.radius);
        stateArray[3] = odometry.xAndYChanger(deltaDistance, stateArray[2]);
        
        Brain.Screen.print(stateArray[0]);
        Brain.Screen.print(", ");
        Brain.Screen.print(stateArray[1]);
        Brain.Screen.print(", ");
        Brain.Screen.print(stateArray[2]);
        
        odometry.oldLeftPosition = odometry.newLeftPosition;
        odometry.oldRightPosition = odometry.newRightPosition;
        odometry.oldHorizontalPosition = odometry.newHorizontalPosition;
        
    }

}

int main() {

    Brain.Screen.printAt( 10, 50, "Hello V5" );
    Competition.drivercontrol(usercontrol);
    
    while(1) {
        usercontrol();
        // Allow other tasks to run
        wait(10, msec);
    }
}
