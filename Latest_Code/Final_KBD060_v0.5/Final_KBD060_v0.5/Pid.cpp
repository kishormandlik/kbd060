#include "Ext_var.h"

void PID_RUN();
Ticker PID_EXE(PID_RUN, 1200, 0); //PID_LOOP

void PID_Calling();
Ticker PID_Calculation(PID_Calling, 800, 0);
//------------------------------------------------------PID------------------------------------------------------------------------------
double PID_SETPOINT, PID_INPUT, PID_OUTPUT;
//int Kp=500, Ki=0, Kd=0;



double Kp=25, Ki =0.030, Kd = 250;    // 
//double Kp=25, Ki =  0.025, Kd = 250;    // has to run again
//double Kp=20, Ki =  0.020, Kd = 250;  // overshoot 1 and undershoot 2 degree time for 40 to 450 is 50 min
//double Kp=25, Ki =  0.030, Kd = 150;  // overshoot seen 3 degree
//double Kp=30, Ki =  0.035, Kd = 135;  //  7 degree overshoot 
//double Kp=40, Ki =  0.040, Kd = 130;  //  7 degree overshoot 
//double Kp=45, Ki =  0.040, Kd = 100;
//double Kp=45, Ki =  0.045, Kd = 100;  // 6 degree overshoot  ---final
//double Kp=150, Ki = 5, Kd = 500;
//double consKp = 130, consKi = 5, consKd = 550; 
//double consKp = 150, consKi = 5.5, consKd = 550;     // 7 degree overshoot , undershoot -4 degree
//double consKp = 150, consKi = 5, consKd = 500;        //perfect   ->30 ambient - 25 sp=450 overshoot and undershoot- 5degree and accuracy 1 degree in LAB
//double consKp = 130, consKi = 5, consKd = 250;     // 8dgree overshoot, +/-6 accuracy  ->30
//double consKp = 135, consKi = 8.0, consKd = 200;      // 10 degree overshoot, +/-4  degree accuracy->30
//double consKp = 140, consKi = 10.0, consKd = 200;      // acceptable for new heater, 7degree overshoot and +/- 5 degree accuracy->15
//double consKp = 150, consKi = 15.9, consKd = 200;     // for internal probe values p 200
//double consKp = 100, consKi = 0.08, consKd = 120;     // for internal probe values p 200
//double consKp1 = 35, consKi1 = 0.04, consKd1 = 80;
//double consKp1 = 25, consKi1 = 0.045, consKd1 = 100;
//------------------------------------------------------PID------------------------------------------------------------------------------
int STOP_PROCESS=0, WINDOW_SIZE = 1000;
unsigned long WINDOW_START_TIME;
PID myPID(&PID_INPUT, &PID_OUTPUT, &PID_SETPOINT, Kp, Ki, Kd, DIRECT);
//-----------------------------------------------------------------------------
Lclass::Lclass()
{}

void Lclass:: Setup()
{  
  WINDOW_START_TIME = millis();
  myPID.SetOutputLimits(0, WINDOW_SIZE);
//   myPID.SetSampleTime(30);
  myPID.SetMode(AUTOMATIC);
}

void Lclass::  PID_RUN2()
{
//   myPID.Compute();  
}

void PID_RUN()
{
   myPID.Compute();  
}

void PID_Calling()
{
  if (!LONG_PRESS ) PID_INPUT = TEMP_DEG;
  else              PID_INPUT = TEMP_DEG_RAW;

  if (millis() - WINDOW_START_TIME > WINDOW_SIZE)    WINDOW_START_TIME += WINDOW_SIZE;       
 
  if (PID_OUTPUT < millis() - WINDOW_START_TIME)     digitalWrite(HEATER, LOW);
  else  
  {
    if(PID_INPUT >= (float(PID_SETPOINT) + 1))      digitalWrite(HEATER, LOW);
    else                                            digitalWrite(HEATER, HIGH);
  }
//  digitalWrite(HEATER, HIGH);
}

void Lclass :: PID_Start()
{
  WINDOW_START_TIME = millis();
  PID_EXE.start();
  PID_Calculation.start();  
}

void Lclass :: PID_Stop()
{
  PID_EXE.stop();
  PID_Calculation.stop();
}

void Lclass :: PID_Tick_Update()
{
  PID_EXE.update();
  PID_Calculation.update();
}

Lclass Pid = Lclass();
