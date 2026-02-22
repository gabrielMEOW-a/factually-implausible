#include "main.h"
#include <iostream>

// controller
pros::Controller controller(pros::E_CONTROLLER_MASTER);

// motor groups
pros::MotorGroup leftMotors({-11, -12, -13}, pros::MotorGearset::blue); // left motor group
pros::MotorGroup rightMotors({20, 18, 19}, pros::MotorGearset::blue); // right motor group

pros::Motor intakeF(17, pros::v5::MotorGear::blue);
pros::Motor intakeU(16, pros::v5::MotorGear::blue);

// pistons
pros::adi::DigitalOut ramp('A');
pros::adi::DigitalOut hood('B');
pros::adi::DigitalOut unloader('C');
pros::adi::DigitalOut wing('D');

// inertial
pros::Imu imu(1);

// tracking wheels
pros::Rotation horizontalEnc(-14);
lemlib::TrackingWheel horizontal(&horizontalEnc, lemlib::Omniwheel::NEW_275, -7.01);

lemlib::Drivetrain dt(&leftMotors,
											&rightMotors,
											11.3125,
											lemlib::Omniwheel::NEW_325,
											450,
											2
);

// lateral motion controller
lemlib::ControllerSettings linearController(9.20, // proportional gain (kP)
                                            0, // integral gain (kI)
                                            14.50, // derivative gain (kD)
                                            3, // anti windup
                                            1, // small error range, in inches
                                            90, // small error range timeout, in milliseconds
                                            3, // large error range, in inches
                                            250, // large error range timeout, in milliseconds
                                            20 // maximum acceleration (slew)
);

// angular motion controller
lemlib::ControllerSettings angularController(5.5, // proportional gain (kP)
                                             0, // integral gain (kI)
                                             39, // derivative gain (kD)
                                             3, // anti windup
                                             3, // small error range, in degrees
                                             90, // small error range timeout, in milliseconds
                                             7, // large error range, in degrees
                                             500, // large error range timeout, in milliseconds
                                             0 // maximum acceleration (slew)
);

// sensors for odometry
lemlib::OdomSensors sensors(nullptr, // vertical tracking wheel &vertical
                            nullptr, // vertical tracking wheel 2, set to nullptr as we don't have a second one
                            &horizontal, // horizontal tracking wheel
                            nullptr, // horizontal tracking wheel 2, set to nullptr as we don't have a second one
                            &imu // inertial sensor
);

// input curve for throttle input during driver control
lemlib::ExpoDriveCurve throttleCurve(3, // joystick deadband out of 127
                                     10, // minimum output where drivetrain will move out of 127
                                     1.019 // expo curve gain
);

// input curve for steer input during driver control
lemlib::ExpoDriveCurve steerCurve(3, // joystick deadband out of 127
                                  10, // minimum output where drivetrain will move out of 127
                                  1.019 // expo curve gain
);

// create the chassis
lemlib::Chassis chassis(dt, linearController, angularController, sensors, &throttleCurve, &steerCurve);

ASSET(right341_txt);

bool winger;
bool unload;

/**
 * Runs initialization code. This occurs as soon as the program is started.
 *
 * All other competition modes are blocked by initialize; it is recommended
 * to keep execution time for this mode under a few seconds.
 */
void initialize() {
	std::cout << "im alive";
	// pros::lcd::initialize();
	astralib::screen_print("im alive", 0);
	// chassis.calibrate();

	// astralib::as::auton_selector.autons_add({
	// 	{"Right Side 3+4", right34}
	// });

	astralib::as::initialize();
}

/**
 * Runs while the robot is in the disabled state of Field Management System or
 * the VEX Competition Switch, following either autonomous or opcontrol. When
 * the robot is enabled, this task will exit.
 */
void disabled() {}

/**
 * Runs after initialize(), and before autonomous when connected to the Field
 * Management System or the VEX Competition Switch. This is intended for
 * competition-specific initialization routines, such as an autonomous selector
 * on the LCD.
 *
 * This task will exit when the robot is enabled and autonomous or opcontrol
 * starts.
 */
void competition_initialize() {}

/**
 * Runs the user autonomous code. This function will be started in its own task
 * with the default priority and stack size whenever the robot is enabled via
 * the Field Management System or the VEX Competition Switch in the autonomous
 * mode. Alternatively, this function may be called in initialize or opcontrol
 * for non-competition testing purposes.
 *
 * If the robot is disabled or communications is lost, the autonomous task
 * will be stopped. Re-enabling the robot will restart the task, not re-start it
 * from where it left off.
 */

// autos
void right34() {
	chassis.follow(right341_txt, 15, 1000);
}

void autonomous() {
	chassis.setBrakeMode(MOTOR_BRAKE_HOLD);
	chassis.setPose(-49.5,15,90);

	astralib::as::auton_selector.selected_auton_call();
}

void screen_print_pos(int line) {
	std::string chassisX, chassisY, chassisHead;

	chassisX = "X: " + astralib::util::to_string_with_precision(chassis.getPose().x, 5);
	chassisY = " Y: " + astralib::util::to_string_with_precision(chassis.getPose().y, 5);
	chassisHead = " Heading: " + astralib::util::to_string_with_precision(chassis.getPose().theta, 5);

	astralib::screen_print(chassisX + chassisY + chassisHead, line); // print text
}

void hard_screen_task() {
	while (true) {
		if (!pros::competition::is_connected()) {
			if (astralib::as::page_blank_is_on(0)) {
				screen_print_pos(1);
			}
		} else {
			if (astralib::as::page_blank_amount() > 0) {
				astralib::as::page_blank_remove_all();
			}
		}

			pros::delay(50);
	}
}
pros::Task hardScreenTask(hard_screen_task);

void setIntakeF(int input) {
	intakeF.move(input);
}

void setIntakeU(int input) {
	intakeU.move(input);
}

void scoreTop() {
	ramp.set_value(true);
	hood.set_value(true);
}

void scoreMid() {
	ramp.set_value(false);
	hood.set_value(false);
}

/**
 * Runs the operator control code. This function will be started in its own task
 * with the default priority and stack size whenever the robot is enabled via
 * the Field Management System or the VEX Competition Switch in the operator
 * control mode.
 *
 * If no competition control is connected, this function will run immediately
 * following initialize().
 *
 * If the robot is disabled or communications is lost, the
 * operator control task will be stopped. Re-enabling the robot will restart the
 * task, not resume it from where it left off.
 */
void opcontrol() {
	while (true) {
		// get joystick positions
		int leftY = controller.get_analog(pros::E_CONTROLLER_ANALOG_LEFT_Y);
		int rightX = controller.get_analog(pros::E_CONTROLLER_ANALOG_RIGHT_X);
		// move the chassis with arcade drive
		chassis.arcade(leftY, rightX);

		// intake control
		if (controller.get_digital(DIGITAL_L1)) {
			setIntakeF(127);
			setIntakeU(127);
		} else if (controller.get_digital(DIGITAL_L2)) {
			setIntakeF(-127);
			setIntakeU(-127);
		} else {
			setIntakeF(0);
			setIntakeU(0);
		}

		// score control
		if (controller.get_digital(DIGITAL_R1)) {
			scoreTop();
		} else if (controller.get_digital(DIGITAL_R2)) {
			scoreMid();
		} else {
			ramp.set_value(true);
			hood.set_value(false);
		}

		if (controller.get_digital_new_press(DIGITAL_DOWN)) {
			unloader.set_value(!unload);
			unload = !unload;
		}

		if (controller.get_digital_new_press(DIGITAL_B)) {
			wing.set_value(!winger);
			winger = !winger;
		}
		
		// delay to save resources
		pros::delay(10);
	}
}