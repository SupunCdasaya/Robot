#include <Arduino.h>
#include "Get_readings.h"
#include "Motor_control.h"
#include "PID_controller.h"

int thresholds[10];
int readings[10];
int digital[10];

void setup() {
  Serial.begin(9600);
  IR_pin_configuration();
  motor_pin_configuration();
  Serial.println("IR sensors calibration started.");
  calibrate_IR_sensors(thresholds, 500); // Calibrate IR sensors with 500 samples, store thresholds
  Serial.println("IR sensors calibration completed.");
  
}

void loop() {
  read_IR_sensors(readings);
  digitalize_with_calibrated_threshold(readings, thresholds, digital);
  //print_IR_readings(readings);
  int error = calculate_error(digital);
  error = error * 2;
  Serial.print("Error: ");
  Serial.println(error);
  forward(100, 100, error); // Move forward at full speed
  delay(100);
}
