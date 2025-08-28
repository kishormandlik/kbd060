#ifndef Butn_h
#define Butn_h

#define safteyRelay       33 

#define HEATER_STATUS_LED 27
#define CURRENT_PARA_LED  28
#define SET_PARA_LED      29
#define ALARM_LED         26

#define BUZZER            21 //16

#define MODE_KEY          35   
#define UP_KEY            37  
#define DOWN_KEY          36 
#define RST_KEY           34  

#define HEATER            24
#define PUMP              25

#define TIMER_LED1        12
#define TIMER_LED2        13

//#define SO_PIN            15
//#define CS_PIN            17
//#define SCK_PIN           16 //21
//24-HEATER //25 -PUMP//
//#define SAFETY_RTD        22  

class Bclass
{
   public :
   Bclass();
   void SETUP();
   void TIME_CAL();
   void DISP_UPDATE();   
   void ALL_LED_OFF();
   void EEPROM_CLEAR();
   void SET_CHANGE_UP();
   void BUZZ_TICK_STOP();
   void BUZZ_TICK_START();
   void SET_CHANGE_DOWN();
   void BUZZ_INTERVAL(int i);
   void BUZZ_INTERVAL1(int i);
   void BUZZ_INTERVAL2(int i);
   void SET_LONG_PRESS_FUNCTION();
   void SET_SHORT_PRESS_FUNCTION();
   void TICKER_UPDATE();
   void LED_On_Call(int Interval_On, int Interval_Off);
   void LED_Off_Call();
   void ScrubberOn();
   void ScrubberOff();
   int Minimum_Time_Prediction_Call();
   void Minute_Per_Degree_Rice_Cal();
   void Process_Set_Values_Store_On_Eeprom();
   void  Save_Rate_Of_Per_Minute_Temp_Rise();
//   void Alaram_LED_Call();
};
extern Bclass Butn;

#endif
