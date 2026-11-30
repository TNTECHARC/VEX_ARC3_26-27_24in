/*----------------------------------------------------------------------------*/
/*                                                                            */
/*    Module:       main.cpp                                                  */
/*    Author:       Coby Smith                                                */
/*    Created:      10/26/2026, 7:19:04 PM                                    */
/*    Description:  V5 project                                                */
/*                                                                            */
/*----------------------------------------------------------------------------*/
#include "vex.h"

using namespace vex;

// A global instance of vex::brain used for printing to the V5 brain screen
brain       Brain;
competition Competition;
controller Controller;

// define your global instances of motors and other devices here

float deadband(float deadband, float value)
{
    if(value <= -deadband || value >= deadband)
        return value;
    else
        return 0;
}

void driveControls()
{
    float throttle = deadband(5, Controller.Axis3.value());
    float turn = deadband(5, Controller.Axis1.value());
    float strafe = deadband(5, Controller.Axis4.value());

    LF.spin(forward, throttle+turn+strafe, volt);
    RF.spin(forward, throttle-turn-strafe, volt);
    LB.spin(forward, throttle+turn-strafe, volt);
    RB.spin(forward, throttle-turn+strafe, volt);
}

void liftControls(controller::button upButton, controller::button downButton)
{
    if(upButton.pressing())
        lift.spin(forward, 12, volt);
    else if(downButton.pressing())
        lift.spin(reverse, 12, volt);
    else
        lift.spin(reverse, 0, volt);
}

void intakeControls(controller::button button)
{
    if(button.pressing())
        intake.spin(forward, 12, volt);
    else
        intake.spin(forward, 0, volt);
}

void sort(controller::button button)
{

}

void autonomous()
{

}

void userControls()
{
    while(true)
    {

        liftControls(Controller.ButtonL1, Controller.ButtonL2);
        intakeControls(Controller.ButtonR1);
        sort(Controller.ButtonR2);
        driveControls();
        wait(10, msec);
    }
}

int main() {

    Competition.autonomous(autonomous);
    Competition.drivercontrol(userControls);

    while(1) {
        
        // Allow other tasks to run
        this_thread::sleep_for(10);
    }
}
