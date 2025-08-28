/************************************CODE UPDATED POINTS**************************************** 
 * Code Name : Final_KBD060_v0.4
 *
 * Updated Points:
 * Previously at home page raw temperature display while at process it display calibrated temperature
 * Now at home page and at process it display calibrated temperature
 * KBD060 handover code from  having issue of calibration set, 
 * temperature after calibration goes to negative due to which it shows garbage value
 * Change location of eeprom as primary suspect is that lot of microcontroller is having issue on that perticular memeory location
 ***********************************************************************************************/

/**********************************************************************************************
*Gayatri Nimbalkar
*KBD060_V0.4
*Last Modified Date : 20_02_2024
*
*Set Temp 120 
*Reached 127
*125. 7 RAW : corrected 114.9
*
*Set Temp  400
*\Reached 402.5
*401.7 Raw  415.7
***********************************************************************************************/

/************************************CODE UPDATED POINTS****************************************
 * Code Name : Final_KBD060_v0.3
 *
 * Updated Points:
 * 1.Temp set and long press menu proccess start.
 * 2.Time not set less than predicted time.
 * 3.ESC(RESET) Long press buzzer on only for 1 sec and alaram led not blink.
 * 4.Default Scruber time value 15 min.
 * 5.If previous Hold time is less than 10 min it will set default 30 min    
 * 6.if previous ramp value is less than 2 it will set default 2 
 * 
 * 
 * 
 * MENU OPTION Sequence change
 * 
 *    Previous Sequence              New Sequence 
 * 
 *    1.Ramp Selction                1.Ramp Selection
 *    2.Hold Time Selection          2.Hold Time Selection
 *    3.Safe Value                   3.Safe value
 *    4.calb                         4.Scruber Delay
 *    5.Cal1                         5.Calb
 *    6.Cal2                         6.Cal1
 *    7.Scruber Delay                7.Cal2
 *    8.Factory Reset                8.Factory Reset
 *    
 *    
 ***********************************************************************************************/


 
#include "Arduino.h"
#include "Ext_var.h"
#include <EEPROM.h>
//#include <cmath>

long data=0;
void DISP_REFRESH();
void STOP_BUZZER();
void RTD_TEMP_CAL();
void STOP_BUZZER1();
void STOP_BUZZER2();
void _VerDisp();
//void ScrubberOff();
void LED_on();
void LED_off();

//********************************************************************************************************
Ticker BUZZ(STOP_BUZZER, 100, 1);
Ticker BUZZ_TICK1(STOP_BUZZER1, 2000, 0);
Ticker BUZZ_TICK2(STOP_BUZZER2, 1000, 1);
Ticker DISP(DISP_REFRESH, 4000, 0,MICROS_MICROS);
Ticker _VersionDisplay(_VerDisp, 1000, 1);
//Ticker ScrubberControl(ScrubberOff, 60000, 1);
Ticker Blink_LED_ON(LED_on,1000,0);
Ticker Blink_LED_OFF(LED_off,500,0);
//*************************************************Button**************************************************
OneButton button1(MODE_KEY,  true);
OneButton button2(UP_KEY,    true);
OneButton button3(DOWN_KEY,  true);
OneButton button4(RST_KEY,   true);
int8_t ENTER_BUT = 0, Button_Press_In_Settings = 0, LONG_PRESS = 0, INC5 = 0, TIME_WASTE_FLAG=0;
//*********************************************************************************************************
float  TEMPERARY_SAVED_VARIABLE_FOR_CAL1_FAH, TEMP_CAL2_RAW_LOW_VALUE, TEMP_CAL2_RAW_HIGH_VALUE; 
int TEMPERARY_SAVED_VARIABLE_FOR_CAL1_DEG;
//uint16_t 
//**********************************************************************************************************
bool ERROR_SET_IN_DEG_FLAG=0, ERROR_SET_IN_FAH_FLAG=0;
bool PUMP_FLAG=0;
//float TEMP_DEG_RAW2, TEMP_FAH_RAW2; 
int FOR_REP=0, FOR_REP2=0,  REP=0, REP1=0,Get_time=0,REST = 0; 
long PRES=0;
//************************************************LONGPRESS Function***********************************************
unsigned long Long_Press_Continuous_Time_Count =0, Long_Press_Start_Time_Count =0;
bool Display_Process_Start_flag =0, Display_GoTo_Menu_flag =0,  Long_Press_Stopped=0;; 
//**************************************************************************************************************************
bool ScrubDelayStart=0;
bool _stopVerDisplay=1;

void setup()
{
  Serial2.swap(1);
//SPI.pins(30,31,32,33);
  Serial2.pins(38, 39); 
Serial2.begin(9600); 
////  SPI.swap(2);
//SPI.pins(30,31,32,33);
//  SPI.begin();
  Temp.Setup();
  led.SETUP();  
  Butn.SETUP();
  Pid.Setup();
  
  pinMode(MODE_KEY, INPUT_PULLUP);
  pinMode(UP_KEY,   INPUT_PULLUP);
  pinMode(DOWN_KEY, INPUT_PULLUP);
  pinMode(RST_KEY,  INPUT_PULLUP);
  
  button1.attachClick(MODE_CLICK);
  button1.attachLongPressStart(MODE_LONG_PRESS_START);
  button1.attachDuringLongPress(MODE_During_LONG_PRESS);
  button1.attachLongPressStop(MODE_LONG_PRESS_STOP);
  
  button2.attachClick(INC_CLICK);
//  button2.attachLongPressStart(INC_LONG_PRESS_START);
  button2.attachDuringLongPress(INC_LONGPRESS);
  button2.attachLongPressStop(INC_LONGPRESS_STOP);
  
//  button3.attachLongPressStart(DEC_LONG_PRESS_START);
  button3.attachClick(DEC_CLICK);
  button3.attachDuringLongPress(DEC_LONGPRESS);
  button3.attachLongPressStop(DEC_LONGPRESS_STOP);
  
  button4.attachClick(RESET_CLICK);
  button4.attachLongPressStart(RESET_START);
//  button4.attachLongPressStop(RESET_STOP);
  
  EEPROM.get(2, SAFE_VALUE_SET_DEG);  
  CAL_SELECT_VALUE = EEPROM.read(5);
  EEPROM.get(70, ERROR_CAL1);  
  SIGN = EEPROM.read(7);  
  ERROR_SET_IN_DEG_FLAG = EEPROM.read(8);
  EEPROM.get(150, CAL2_RAW_LOW_VALUE_CONV);
  EEPROM.get(160, CAL2_RAW_HIGH_VALUE_CONV);
  EEPROM.get(170, MASTER_LOW_CONV);
  EEPROM.get(180, MASTER_HIGH_CONV); 
  Set_Ramp = EEPROM.read(21);
  if(Set_Ramp < 2 )Set_Ramp = 2;
  EEPROM.get(60, Hold_Time);
  if(Hold_Time < 10 ) Hold_Time = 30;
  EEPROM.get(50, Scruber_Delay_Time);
  if(Scruber_Delay_Time <= 0) Scruber_Delay_Time=15;
  EEPROM.get(10, SET_TEMP_DEG);
  SET_VALUE[1]= SET_TEMP_DEG;
  EEPROM.put(15, 0.1);
  EEPROM.get(15, Rate_Of_Per_Minute_Temp_Rise);
  SET_HOUR = EEPROM.read(25);
  SET_VALUE[2] =  SET_HOUR  ; 
  
  SET_MINUTE = EEPROM.read(30);  
  SET_VALUE[3] =  SET_MINUTE ;  //22-12/21
  
  SET_MIN = (SET_HOUR*60) + SET_MINUTE ; 
  PRES=0;
  DISP.start();
  _VersionDisplay.start();
}

void loop()
{ 
//    Serial2.println(TEMP_DEG_RAW);
    DISP.update();   
    if( _stopVerDisplay)   
    {  
      Butn.BUZZ_INTERVAL(25);   //25
      led.DISPLAY_DIGIT2(34, 24, 24, 24) ;   //display version v
      led.DISPLAY_DIGIT1(24, 24, 0, 5) ;   // 0.5
      DOT1_2=1; 
      DOT2_0=1;      
    }
    else
    {       
      if(TEMP_DEG_RAW <= 0 )  //check condition
      {        
        DOT1_1=0;
        DOT1_0=0;
        DOT1_2=0;
        DOT2_1=0;
        DOT2_2=0;
        DOT2_0=0;  
        ENTER_BUT = 0;    
        LONG_PRESS = 0;
        PID_SETPOINT = 0;
        Button_Press_In_Settings=0;
        digitalWrite(TIMER_LED1, LOW);        //LED ON
        digitalWrite(TIMER_LED2, LOW);        //led on
        led.DISPLAY_DIGIT2(11, 17, 23, 14) ;  //display prob
        led.DISPLAY_DIGIT1(15, 17, 23, 17) ;  //display eror
        Butn.BUZZ_INTERVAL2(1000);         //buzzer on 
        Butn.BUZZ_INTERVAL1(2000); 
        if(REP == 0)  
        {
          BUZZ_TICK1.start();   //start ticker
          REP++;         //increment flag
        }
      }
      else
      {
        if ( LONG_PRESS )    Butn.SET_LONG_PRESS_FUNCTION();  //function call
        else                 Butn.SET_SHORT_PRESS_FUNCTION(); //function call
      }
    }
}

void Bclass :: Save_Rate_Of_Per_Minute_Temp_Rise()  //Save_Rate_Of_Per_Minute_Temp_Rise() fuction defination
{
   EEPROM.put(15, Rate_Of_Per_Minute_Temp_Rise);  //value save into eeprom
}

void _VerDisp()   //_VerDisp() fuction defination
{
  _stopVerDisplay=0;
}

void Bclass :: ScrubberOff()  //scrubber off fuction defination
{
  ScrubDelayStart=0;
  digitalWrite(PUMP, LOW);  
//  ScrubberControl.stop();
}

void Bclass :: ScrubberOn()  //scrubber on fuction defination
{
  ScrubDelayTime = Scruber_Delay_Time ;
  ScrubDelayStart=1;
//  ScrubberControl.interval(i * 60000 );
//  ScrubberControl.start();
}

void STOP_BUZZER()  //buzzer off fuction defination
{
  BUZZ.stop();
  digitalWrite(BUZZER, LOW); 
}

void DISP_REFRESH()  //display refresh fuction defination
{
  button1.tick();   //start ticker
  button2.tick();
  button3.tick();
  button4.tick();
  led.DISPLAY_NUMBER1();   //call DISPLAY_NUMBER1 function from led object 
  led.DISPLAY_NUMBER2();
}

void Bclass :: LED_On_Call(int Interval_On, int Interval_Off)  // LED on function with some time interval
{
  Blink_LED_OFF.interval(Interval_Off);  //Blink led off function call 
  Blink_LED_ON.interval(Interval_On);
  Blink_LED_ON.start();   //start blink led on ticker
}

void Bclass :: LED_Off_Call()  //LED off fuction defination
{
  Blink_LED_ON.stop();     //stop Blink_LED_ON ticker
  Blink_LED_OFF.stop();    //stop Blink_LED_OFF ticker
}

void LED_on()   //led on function defination
{  
  if ( LONG_PRESS )
  {
    digitalWrite(BUZZER, HIGH); //flag check condition
//    digitalWrite(ALARM_LED, LOW);  
  }
  else              digitalWrite(ALARM_LED, HIGH); 
  Blink_LED_OFF.start();   //Blink_LED_OFF ticker start
}

void LED_off()  //led off function defination
{
  if ( LONG_PRESS )
  {
    digitalWrite(BUZZER, LOW); 
//    digitalWrite(ALARM_LED, HIGH); 
  }
  else              digitalWrite(ALARM_LED, LOW);  
  Blinking_Freq++;  
//    Blinking_Freq = 1;
}

void Bclass :: BUZZ_INTERVAL(int i)  //BUZZ_INTERVAL function defination with some argument 
{
  BUZZ.interval(i);
  digitalWrite(BUZZER, HIGH);
  BUZZ.start();
}

void STOP_BUZZER2()  //stop buzzer function defination
{
   digitalWrite(BUZZER, LOW);  
   if(REPETATION_FLAG) FOR_REP++;
   FOR_REP2++;
}

void Bclass :: BUZZ_TICK_STOP() //  BUZZ_TICK_STOP defination
{
  BUZZ_TICK1.stop();  //stop ticker
}

void Bclass :: BUZZ_TICK_START() //BUZZ_TICK_START function defination
{
  BUZZ_TICK1.start();
}

void STOP_BUZZER1() //STOP_BUZZER1 function defination
{
  BUZZ_TICK2.start();
  digitalWrite(BUZZER, HIGH);  
}

void Bclass :: BUZZ_INTERVAL1(int i) //BUZZ_INTERVAL1 function defination
{
  BUZZ_TICK1.interval(i);
}

void Bclass :: BUZZ_INTERVAL2(int i) // BUZZ_INTERVAL2 function defination
{
  BUZZ_TICK2.interval(i);
}

void Bclass :: DISP_UPDATE() //DISP_UPDATE() function defination
{
  DISP.update();
}

void MODE_CLICK() //MODE_CLICK() function defination
{
  BLINK_STATS=0;  
  currentMillis1=0;
  if (!LONG_PRESS )
  {
     i = 0;      
     if(ENTER_BUT==1)  
     {
       Get_time = Butn.Minimum_Time_Prediction_Call();
       SET_VALUE[2] = Get_time/60;        //for hour set
       SET_VALUE[3] = Get_time%60;        //for minute set
       if(SET_VALUE[2] >10) SET_VALUE[2]=10;     //hour set 
//       if(SET_VALUE[2] <0 ) SET_VALUE[2]=0;      
       if(SET_VALUE[3] >59) SET_VALUE[3]=59;      //minute set
       if(SET_VALUE[3] <0 ) SET_VALUE[3]=0;
     }                              
     if(!ScrubDelayStart)   ENTER_BUT++;             
  }
  else
  {
    if (!Button_Press_In_Settings)
    {
      SET_LONG_VALUE[0] = Set_Ramp ;       
      SET_LONG_VALUE[1] = Hold_Time;
      SET_LONG_VALUE[2] = SAFE_VALUE_SET_DEG;
      SET_LONG_VALUE[3] = CAL_SELECT_VALUE;      
      SET_LONG_VALUE[4] = TEMP_DEG_RAW;   //TEMP_DEG;                    //CAL1_VALUE_SAVED_DEG1;
      TEMPERARY_SAVED_VARIABLE_FOR_CAL1_DEG =  TEMP_DEG_RAW * 10;       
      SET_LONG_VALUE[5] =  LOW_CAL_VALUE_SET ;
      SET_LONG_VALUE[7] =  TEMP_DEG_RAW; //TEMP_DEG ;
      int CONV = (TEMP_DEG_RAW * 10); 
      SET_LONG_VALUE[8]  =  CONV % 10 ;
      if(SELECTION_PARAMETER == 8 )                   TEMP_CAL2_RAW_LOW_VALUE  = TEMP_DEG_RAW;
      if(SELECTION_PARAMETER == 10 )                  TEMP_CAL2_RAW_HIGH_VALUE = TEMP_DEG_RAW;
       SET_LONG_VALUE[9] = TEMP_DEG_RAW;   //TEMP_DEG;
      int CONV2 = (TEMP_DEG_RAW * 10);
      SET_LONG_VALUE[10]  = ( CONV2 % 10 ) ;       
     SET_LONG_VALUE[12] = Scruber_Delay_Time;
      if(SELECTION_PARAMETER == 13 )  currentMillis=0;
      Button_Press_In_Settings = 1;      
//      Serial2.print("8  :");   Serial2.println(TEMP_CAL2_RAW_LOW_VALUE); 
//      Serial2.print("10 :");   Serial2.println(TEMP_CAL2_RAW_HIGH_VALUE); 
    }
    else
    {
      switch (SELECTION_PARAMETER)
      {              
        case 0 :    
              Set_Ramp = SET_LONG_VALUE[SELECTION_PARAMETER];    
              EEPROM.write(21, Set_Ramp );
              break; 
        case 1 :
               Hold_Time = SET_LONG_VALUE[SELECTION_PARAMETER];
               EEPROM.put(60, Hold_Time);
              break;         
        case 2 :
              SAFE_VALUE_SET_DEG = SET_LONG_VALUE[SELECTION_PARAMETER];
              EEPROM.put(2, SAFE_VALUE_SET_DEG);  
           break;
        case 3 :
              CAL_SELECT_VALUE = SET_LONG_VALUE[SELECTION_PARAMETER];
              EEPROM.write(5, CAL_SELECT_VALUE);
          break;
        case 4 :
              ERROR_CAL =( SET_LONG_VALUE[SELECTION_PARAMETER]* 10  - TEMPERARY_SAVED_VARIABLE_FOR_CAL1_DEG ) /10;      // EEPROM.write(6, CAL1_VALUE_SAVED_DEG1);           
              if(ERROR_CAL < 0)  { SIGN=1;  ERROR_CAL1 = (( ERROR_CAL *10 )* (-1));}  //*10
              else               { SIGN=0;  ERROR_CAL1 = ERROR_CAL *10 ;}             //*10
              EEPROM.put(70, ERROR_CAL1);  
              EEPROM.write(7, SIGN);      
          
//          EEPROM.write(8, ERROR_SET_IN_DEG_FLAG);
          break;
        case 5 :
              LOW_CAL_VALUE_SET   =  SET_LONG_VALUE[SELECTION_PARAMETER];
              SET_LONG_VALUE[SELECTION_PARAMETER + 1]   =  HIGH_CAL_VALUE_SET; //(SET_LONG_VALUE[SELECTION_PARAMETER] + 10);
            break;
        case 6 :
             HIGH_CAL_VALUE_SET  = SET_LONG_VALUE[SELECTION_PARAMETER];
             TEMP_CAL2_RAW_LOW_VALUE = TEMP_DEG_RAW;
//          Serial2.print("6  :");   Serial2.println(TEMP_CAL2_RAW_LOW_VALUE); 
//          Serial2.print("6  :");   Serial2.println(HIGH_CAL_VALUE_SET); 
           break;
        case 8: 
             TEMP_CAL2_RAW_HIGH_VALUE = TEMP_DEG_RAW;
//             Serial2.print("6  :");Serial2.print("\t");Serial2.println(TEMP_CAL2_RAW_HIGH_VALUE);
             break;
        case 10 :
              CAL2_RAW_LOW_VALUE_CONV  = ( TEMP_CAL2_RAW_LOW_VALUE*10);
              CAL2_RAW_HIGH_VALUE_CONV =( TEMP_CAL2_RAW_HIGH_VALUE *10);              
              EEPROM.put(150, CAL2_RAW_LOW_VALUE_CONV);
              EEPROM.put(160, CAL2_RAW_HIGH_VALUE_CONV);
              MASTER_LOW_CONV  = (CAL2_CALCULATED_LOW_CAL_VALUE *10);
              MASTER_HIGH_CONV = (CAL2_CALCULATED_HIGH_CAL_VALUE *10);
              EEPROM.put(170, MASTER_LOW_CONV);
              EEPROM.put(180, MASTER_HIGH_CONV);  
//             Serial2.print("CAL2_RAW_LOW_VALUE_CONV");Serial2.print("\t");Serial2.println(CAL2_RAW_LOW_VALUE_CONV);
//             Serial2.print("CAL2_RAW_HIGH_VALUE_CONV");Serial2.print("\t");Serial2.println(CAL2_RAW_HIGH_VALUE_CONV);
//             Serial2.print("MASTER_LOW_CONV");Serial2.print("\t");Serial2.println(MASTER_LOW_CONV);
//             Serial2.print("MASTER_HIGH_CONV");Serial2.print("\t");Serial2.println(MASTER_HIGH_CONV);
             break; 
        case 12 :
              Scruber_Delay_Time = SET_LONG_VALUE[SELECTION_PARAMETER];
              EEPROM.put(50, Scruber_Delay_Time);
          break;          
        
        default :
          break;
      }
      if (  SELECTION_PARAMETER == 5  ||  SELECTION_PARAMETER == 7  ||  SELECTION_PARAMETER == 9 ||  SELECTION_PARAMETER == 13 ) 
      {
        Button_Press_In_Settings = 1;
        SELECTION_PARAMETER++;
      }
      else if ( SELECTION_PARAMETER == 6  ||  SELECTION_PARAMETER == 8 ||   SELECTION_PARAMETER == 10)        
      {
        Button_Press_In_Settings = 0;
        SELECTION_PARAMETER++;
      }
      else        Button_Press_In_Settings = 0;
    }
    i = VALUE_FOR_BLINK +1;
  }
  
   if ( ENTER_BUT >= 4) 
   {
      ENTER_BUT = 4;  
//      if(PUMP_FLAG)   PUMP_FLAG=0;
//      else            PUMP_FLAG =1;
   }

   if(ENTER_BUT >= 4 && REP1<1)  {  Butn.BUZZ_INTERVAL(1000);  REP1++; }
   else                             Butn.BUZZ_INTERVAL(50);    
}

void MODE_During_LONG_PRESS() //MODE_During_LONG_PRESS() function defination
{
  if (!ENTER_BUT && !ScrubDelayStart)
  { 
    Long_Press_Continuous_Time_Count =  millis();
    if((Long_Press_Continuous_Time_Count - Long_Press_Start_Time_Count) >= 2000 && (Long_Press_Continuous_Time_Count - Long_Press_Start_Time_Count) <= 7000) { Display_Process_Start_flag =1; Display_GoTo_Menu_flag =0;}
    else if((Long_Press_Continuous_Time_Count - Long_Press_Start_Time_Count) >7000)  { Display_Process_Start_flag =0;  Display_GoTo_Menu_flag =1; }
  }
  if( ENTER_BUT == 1 && SET_VALUE[1] != 0  )//&& SET_VALUE[3] >= Get_time%60)
  {
    
    Butn.BUZZ_INTERVAL(1500);
    if((SET_MINUTE) < Get_time%60) SET_MINUTE = Get_time%60;
    ENTER_BUT = 4;

  }
}

void MODE_LONG_PRESS_STOP() //MODE_LONG_PRESS_STOP() function defination
{
  if (!ENTER_BUT && !ScrubDelayStart)
  { 
    Long_Press_Stopped=1;
    if(Display_Process_Start_flag)    
    {
      if(!ENTER_BUT)  Ambient_Temp = TEMP_DEG;  
      ENTER_BUT =4;    
    }
    else if(Display_GoTo_Menu_flag)      LONG_PRESS=1;
    else       
    {
       Display_GoTo_Menu_flag=0;
       Display_Process_Start_flag=0;
       ENTER_BUT=0;
    }
}     
  Butn.BUZZ_INTERVAL(200);  
}

void MODE_LONG_PRESS_START() //MODE_LONG_PRESS_START() function defination
{   
  if (!ENTER_BUT && !ScrubDelayStart)
  {    
   Long_Press_Start_Time_Count = millis();  //start millis
   Long_Press_Stopped=0;
    if (!LONG_PRESS )     
    {
      i = 350;
      RST_BUTT = 1;
    }
  }
}

void DEC_CLICK() //DEC_CLICK() function defination
{
  if (LONG_PRESS && !Button_Press_In_Settings )
  {
    if (SELECTION_PARAMETER == 7 )                   SELECTION_PARAMETER = 5;
    else if(SELECTION_PARAMETER == 13)               SELECTION_PARAMETER = 5;  //fact reset to cal2
    else if(SELECTION_PARAMETER == 3)                SELECTION_PARAMETER = 12;  //calb to scruber delay
    else if(SELECTION_PARAMETER == 12)               SELECTION_PARAMETER = 2;  //scruber delay to safe value
    else                                             SELECTION_PARAMETER--;

    if (SELECTION_PARAMETER < 0) SELECTION_PARAMETER = 0;
  }
  if (!LONG_PRESS  || (LONG_PRESS && Button_Press_In_Settings ))    Butn.SET_CHANGE_DOWN();
}

void INC_LONGPRESS() //INC_LONGPRESS() function defination
{
  BLINK_STATS=1;
  INC5++;
  if (INC5 >= 25)
  {
    Butn.SET_CHANGE_UP();
    INC5 = 0;
  }
}

void INC_LONGPRESS_STOP() //INC_LONGPRESS_STOP() function defination
{
  BLINK_STATS=0;  
}

void INC_CLICK() //INC_CLICK() function defination
{
  if (LONG_PRESS && !Button_Press_In_Settings )
  {
    if (SELECTION_PARAMETER == 5 &&  CAL2_START )            SELECTION_PARAMETER = 6;
    else if(SELECTION_PARAMETER == 2)                       SELECTION_PARAMETER = 12;  //safe value to scruber delay
    else if(SELECTION_PARAMETER == 12)                       SELECTION_PARAMETER = 3;  //scruber delay to calb
    else if (!CAL2_START && SELECTION_PARAMETER >= 5 && SELECTION_PARAMETER <= 11  )              SELECTION_PARAMETER = 13;  //cal2 to fact reset        // else if (CAL2_START == 0 && SELECTION_PARAMETER >= 6 )   SELECTION_PARAMETER = 0;
    else if(SELECTION_PARAMETER >= 13)                       SELECTION_PARAMETER = 13; 
    else                                                     SELECTION_PARAMETER++;
  }
  if (!LONG_PRESS  || (LONG_PRESS && Button_Press_In_Settings ))       Butn.SET_CHANGE_UP();
}

void DEC_LONGPRESS() //DEC_LONGPRESS() function defination
{
  BLINK_STATS=1;
  INC5++;
  if (INC5 >= 25)
  {
    Butn.SET_CHANGE_DOWN();
    INC5 = 0;
  }
}

void DEC_LONGPRESS_STOP() //DEC_LONGPRESS_STOP() function defination
{
  BLINK_STATS=0;
}

void RESET_CLICK() //RESET_CLICK() function defination
{
   if (SELECTION_PARAMETER == 8 || SELECTION_PARAMETER == 10 )  SELECTION_PARAMETER--;   //SELECTION_PARAMETER == 5  ||
   else
   {
      if (SELECTION_PARAMETER == 7 || SELECTION_PARAMETER == 9 )  Button_Press_In_Settings =1;
      else
      {
        if(Button_Press_In_Settings) Button_Press_In_Settings=0;
      }
   }
   if (!LONG_PRESS &&  ENTER_BUT >= 1 && ENTER_BUT <= 4)  
   {
     Display_GoTo_Menu_flag=0;
     Display_Process_Start_flag=0;
     ENTER_BUT--;
   }
  Butn.BUZZ_INTERVAL(50); 
}

void RESET_START() //RESET_START() function defination
{
  REST = 1; 
  if (LONG_PRESS ) 
  {
    Display_Process_Start_flag = Display_GoTo_Menu_flag = 0; 
    LONG_PRESS = 0;
  }
  
  if(!ENTER_BUT)
  {
    RST_BUTT =  LONG_PRESS = SELECTION_PARAMETER = 0;
    Butn.ScrubberOff();
  }
  if(ENTER_BUT > 0)
  {
    Display_Process_Start_flag = Display_GoTo_Menu_flag = 0; 
    ENTER_BUT = SET_MIN =0;
  }
  
  
 if (LONG_PRESS ) 
 {
  switch (SELECTION_PARAMETER)
  {
    case 0 :  
      Set_Ramp  = SET_LONG_VALUE[SELECTION_PARAMETER];
          break;
     case 1 :
      Hold_Time = SET_LONG_VALUE[SELECTION_PARAMETER];
      break;
    case 2 :
      SAFE_VALUE_SET_DEG = SET_LONG_VALUE[SELECTION_PARAMETER];
      break;
    case 3 :
      CAL_SELECT_VALUE = SET_LONG_VALUE[SELECTION_PARAMETER];
      break;
    case 4 :
        CAL1_VALUE_SAVED_DEG1 = SET_LONG_VALUE[SELECTION_PARAMETER];
//        CAL1_VALUE_SAVED_DEG2 = SET_LONG_VALUE[5];     
      break;
    case 5 :      
      LOW_CAL_VALUE_SET   = SET_LONG_VALUE[SELECTION_PARAMETER];
      break;
    case 6 :
//      SET_LONG_VALUE[SELECTION_PARAMETER];   = (SET_LONG_VALUE[3] + 10);
      HIGH_CAL_VALUE_SET  = SET_LONG_VALUE[SELECTION_PARAMETER];
      break;
    case 7 :
      CAL2_LOW1_VALUE_SET  = SET_LONG_VALUE[SELECTION_PARAMETER];
      break;
    case 8 :
      CAL2_LOW2_VALUE_SET  = SET_LONG_VALUE[SELECTION_PARAMETER];
      break;
    case 9 :
      CAL2_HIGH1_VALUE_SET = SET_LONG_VALUE[SELECTION_PARAMETER];
      break;
    case 10 :
      CAL2_HIGH2_VALUE_SET = SET_LONG_VALUE[SELECTION_PARAMETER];
      break;
    case 12 :
      Scruber_Delay_Time = SET_LONG_VALUE[SELECTION_PARAMETER];
      break;
    default :
      break;
  }
 }
  Butn.BUZZ_INTERVAL(100); 
}

void Bclass :: TICKER_UPDATE() //TICKER_UPDATE() function defination
{
  BUZZ.update();
  Pid.PID_Tick_Update();
  BUZZ_TICK1.update();
  BUZZ_TICK2.update(); 
  Temp.Temp_Tick_Update();
  _VersionDisplay.update();
  Blink_LED_ON.update();  
  Blink_LED_OFF.update();  
//  ScrubberControl.update();
}

void Bclass :: Process_Set_Values_Store_On_Eeprom() //Process_Set_Values_Store_On_Eeprom() function defination
{
  EEPROM.put(10, SET_TEMP_DEG);
//  EEPROM.write(21, Set_Ramp );
  EEPROM.write(25, SET_HOUR );  
  EEPROM.write(30, SET_MINUTE );
}

void Bclass ::EEPROM_CLEAR() //EEPROM_CLEAR() function defination
{
  SAFE_VALUE_SET_DEG = 460;
  CAL_SELECT_VALUE = 0;
  ERROR_CAL1  = SIGN=0;
  CAL2_RAW_LOW_VALUE_CONV = 100;        
  CAL2_RAW_HIGH_VALUE_CONV  = 400;
  MASTER_LOW_CONV  = 98;
  MASTER_HIGH_CONV  = 391;   
  Hold_Time = Scruber_Delay_Time = 0; 
  Set_Ramp = 1;               
  LONG_PRESS=0;
  SET_LONG_VALUE[0] = SAFE_VALUE_SET_DEG;
  SET_LONG_VALUE[1] = CAL_SELECT_VALUE;
  SET_LONG_VALUE[2] = SAFE_VALUE_SET_DEG;
  SET_LONG_VALUE[10] = Hold_Time;
  SET_LONG_VALUE[11] = Scruber_Delay_Time;;

  EEPROM.put(2, SAFE_VALUE_SET_DEG);  
  EEPROM.write(5, CAL_SELECT_VALUE);
  EEPROM.put(70, ERROR_CAL1);  
  EEPROM.write(7, SIGN);      
  EEPROM.write(21, Set_Ramp);  
  EEPROM.write(8, ERROR_SET_IN_DEG_FLAG); 
  EEPROM.put(150, CAL2_RAW_LOW_VALUE_CONV);
  EEPROM.put(160, CAL2_RAW_HIGH_VALUE_CONV);
  EEPROM.put(170, MASTER_LOW_CONV);
  EEPROM.put(180, MASTER_HIGH_CONV); 
  EEPROM.put(60, Hold_Time);
  EEPROM.put(50, Scruber_Delay_Time); 
  Display_GoTo_Menu_flag=0;
  Display_Process_Start_flag=0;
  Button_Press_In_Settings = 0;
  currentMillis=0; 
}
