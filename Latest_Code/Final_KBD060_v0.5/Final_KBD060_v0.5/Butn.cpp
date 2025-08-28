
#include "Arduino.h"
#include "Ext_var.h"


#define PERIOD_EXAMPLE_VALUE  250
//#define Rate_Of_Per_Minute_Temp_Rise 0.1
Bclass::Bclass()
{}
//********************************************************LONGPRESS***************************************
float ERROR_CAL, CAL2_CALCULATED_LOW_CAL_VALUE, CAL2_CALCULATED_HIGH_CAL_VALUE ;
float CAL2_RAW_LOW_VALUE=0.00, CAL2_RAW_HIGH_VALUE=0.00, RAW_LOW_VALUE=0.00, RAW_HIGH_VALUE=0.00, MASTER_LOW=0.00, MASTER_HIGH=0.00;

uint8_t Hold_Time=0, Hold_Time_Process=0, Scruber_Delay_Time=0, ScrubDelayTime=0;
bool Hold_Time_Timer_Start,Scrubber_On_Flag=0;
bool LED_STATE=HIGH,  RST_BUTT=0, TIME_SOCK_OR_TOTAL=0; 
bool PRO_STOP_WITH_LONG_PRESS=0, CAL2_START=0;
bool BLINK_STATS=0, EXECUTE_PID_LOOP=0;
//bool START_COUNTDOWN_FLAG=false;
double  ERROR_CAL1;
long CAL2_RAW_LOW_VALUE_CONV, CAL2_RAW_HIGH_VALUE_CONV,MASTER_LOW_CONV, MASTER_HIGH_CONV;
bool STIR_VALUE_SET=0, DEGREE_VALUE_SET=0, START_CAL_VALUE=0;
int  SAFE_VALUE_SET_DEG,SAFE_VALUE_SET_FAH=0, ERROR_VALUE_SET=0;
int  LOW_CAL_VALUE_SET=90, HIGH_CAL_VALUE_SET=400, CAL_SELECT_VALUE=0;
int  CAL2_LOW1_VALUE_SET=0, CAL2_LOW2_VALUE_SET=0, CAL2_HIGH1_VALUE_SET=0, CAL2_HIGH2_VALUE_SET=0;
int  CAL1_VALUE_SAVED_DEG1=0,CAL1_VALUE_SAVED_DEG2=0, CAL1_VALUE_SAVED_FAH=0;
int  SELECTION_PARAMETER=1;
int  SET_LONG_VALUE[25]={0}; // safe  calb  
                              //0   1    2   3    4    5    6   7   8   9   10  11  12
int  MAX_SET_VALUE_LONG[13] = { 4,  30, 460, 1,  500, 120, 450, 500, 9, 500, 9,  0,   30 };
int  MIN_SET_VALUE_LONG[13] = { 1,  0,  100, 0,    0, 90 , 400,  0,  0,  0,  9,  0,    0 };    /*60, 300,*/
//********************************************************SINGLEPRESS***************************************
float SET_TEMP_DEG=0.00;
int SET_TEMP_FAH=0,SET_TEMP=0, SET_HOUR=0, SET_MIN=0, SET_MINUTE=0;
int i=0, j=0, TIME_INC=0, REMAIN_MIN=0; 
int INC=0;
double DISP_INC;
int SET_VALUE[6]    ={0, 0, 0, 0, 0, 0};
//                    0   1   2   3  4
int MAX_SET_VALUE[6]={0, 500, 10, 59, 1};
int SPEED_SW[5]={1, 2, 4, 5, 10};
bool COUNTDOWN_START=0;
int  currentMillis=0;
int  currentMillis1=0;
long previousMillis = 0;  
//------------------------------------------------------------------------------------------------------------------------------------
int INTERATION=0, TOLERANCE_VALUE=0;
unsigned int FOR_INTERATION=0;
int VALUE_FOR_BLINK=25, TOTAL_VALUE_FOR_BLINK=50;
float PREVIOUS_TEMP_COOLING_RATE=0.00, CURRENT_TEMP_COOLING_RATE=0.00;
float COOLING_RATE=0.00, COOLOING_RATE_COMP_VAL=0.04;
unsigned long  PREVIOUS_COOLING_RATE_TIME=0 , CURRENT_COOLING_RATE_TIME=0, CAL_OF_10_MIN=0, TO_CHECK_REPETATION_WITHIN_TIME=0;
int COOLING_CYCLE_COUNT=0;
bool FILL_BATH_ERROR_NOT_CLEAR=0;
bool FOR_BUZZ=0;
//------------------------------------------------------------------------------------------------------------------------------------
int T=0;
int MIN_SET_TEMP=0, MIN_SET_FAH=0;
bool IN_ERROR=0, REPETATION_FLAG=0;
unsigned short  TIMER_LED_BLINK=0;
uint8_t Blinking_Freq=0;
//----------------------------------------------------------------------------------------------------------------------------------
uint8_t Set_Ramp=0,Temp_No=1; 
bool Switch_Flag=0;
int SET_TEMP_DEG_Array[5];
float Minimum_Time_Prediction=0;
//---------------------------------------------------------Minute/deg rise cal---------------------------------------------------------------------
unsigned long Ambient_Temp_Start_Time=0 , Set_Temp_Reached_Time=0;
float Ambient_Temp, Final_Ambient_Temp ;
float Rate_Of_Per_Minute_Temp_Rise;
bool Once=0;
//----------------------------------------------------------new changes-------------------------------------------------------------------------------------
//int Get_time=0;
bool checkTempRaised=0;
//--------------------------------------------------------------------------------------------------------------------------------------------

void Bclass:: SETUP()
{ 
  pinMode(HEATER_STATUS_LED, OUTPUT);
  pinMode(CURRENT_PARA_LED, OUTPUT);
  pinMode(SET_PARA_LED, OUTPUT);
  pinMode(ALARM_LED, OUTPUT);
  
  pinMode(BUZZER, OUTPUT);
  pinMode(HEATER, OUTPUT);
  pinMode(PUMP, OUTPUT);
  
  digitalWrite(PUMP, LOW);  
  digitalWrite(BUZZER, LOW);
  digitalWrite(HEATER, LOW);

   pinMode(safteyRelay, OUTPUT);      
  // digitalWrite(safteyRelay, HIGH);  //HIGH  //---------------------
   digitalWrite(safteyRelay, LOW);
  
  ALL_LED_OFF();  
   
   cli();
   TCA0.SINGLE.INTCTRL = TCA_SINGLE_OVF_bm;
   TCA0.SINGLE.CTRLB = TCA_SINGLE_WGMODE_NORMAL_gc;
   TCA0.SINGLE.EVCTRL &= ~(TCA_SINGLE_CNTEI_bm);
   TCA0.SINGLE.PER = PERIOD_EXAMPLE_VALUE;
   TCA0.SINGLE.CTRLA = TCA_SINGLE_CLKSEL_DIV1024_gc | TCA_SINGLE_ENABLE_bm;
   sei();

   
}

void  Bclass:: TIME_CAL()
{
  if(COUNTDOWN_START || Hold_Time_Timer_Start || ScrubDelayStart)
  {
    TIME_INC++;   
    if(TIME_INC == 3760)   //3760
    {
      if(COUNTDOWN_START)  SET_MIN--;   
      if(Hold_Time_Timer_Start)   Hold_Time_Process ++;
      if(ScrubDelayStart) ScrubDelayTime--;
      TIME_INC=0; 
      if(SET_MIN==0 && COUNTDOWN_START)  COUNTDOWN_START=0; 
//       if(Hold_Time_Process ==0 && Hold_Time_Timer_Start) Hold_Time_Timer_Start=0;
    }
 } 
}

ISR(TCA0_OVF_vect)
{
    Butn.TICKER_UPDATE();
    i++;
    Butn.TIME_CAL();
    currentMillis++;
    currentMillis1++;
    INTERATION++;
    TCA0.SINGLE.INTFLAGS = TCA_SINGLE_OVF_bm;  
}

void Bclass :: SET_CHANGE_UP()
{
  if(LONG_PRESS )
  {
    SET_LONG_VALUE[SELECTION_PARAMETER] += SPEED_SW[INC]; 
    if(SET_LONG_VALUE[SELECTION_PARAMETER] > MAX_SET_VALUE_LONG[SELECTION_PARAMETER])
    SET_LONG_VALUE[SELECTION_PARAMETER] = MIN_SET_VALUE_LONG[SELECTION_PARAMETER];    //MAX_SET_VALUE[6]={0, 500, 10, 59, 1};
  }
  else
  {
    switch(ENTER_BUT)
    {
      case 1 :     
             SET_VALUE[ENTER_BUT] += SPEED_SW[INC];
               if(SET_VALUE[ENTER_BUT] > SAFE_VALUE_SET_DEG ) SET_VALUE[ENTER_BUT] = 0;
             break;
      case 2 : 
             SET_VALUE[ENTER_BUT] +=SPEED_SW[INC];
                if(SET_VALUE[ENTER_BUT] > MAX_SET_VALUE[ENTER_BUT]) SET_VALUE[ENTER_BUT] = 10; 
              break;
      case 3 : 
             SET_VALUE[ENTER_BUT] +=SPEED_SW[INC];
                if(SET_VALUE[ENTER_BUT] > MAX_SET_VALUE[ENTER_BUT]) 
                {
                  SET_VALUE[ENTER_BUT -1] = SET_VALUE[ENTER_BUT -1] + 1 ; 
                  if(SET_VALUE[ENTER_BUT-1] > MAX_SET_VALUE[ENTER_BUT-1]) SET_VALUE[ENTER_BUT-1] = 0; 
                  SET_VALUE[ENTER_BUT] = 0; 
                }
              break;               
        default :
               break; 
      }  
  }      
}

void Bclass :: SET_CHANGE_DOWN()
{
  if(LONG_PRESS )
  {
    SET_LONG_VALUE[SELECTION_PARAMETER] -= SPEED_SW[INC];
    if(SET_LONG_VALUE[SELECTION_PARAMETER] <  MIN_SET_VALUE_LONG[SELECTION_PARAMETER]) 
       SET_LONG_VALUE[SELECTION_PARAMETER] = MAX_SET_VALUE_LONG[SELECTION_PARAMETER];
  }
  else
  {
    switch(ENTER_BUT)
    {
      case 1 : 
             SET_VALUE[ENTER_BUT] -= SPEED_SW[INC];                                         //------temp set
               if(SET_VALUE[ENTER_BUT] < 0) SET_VALUE[ENTER_BUT] = SAFE_VALUE_SET_DEG; 
             break;
      case 2 :                                                                              //------hour set
             

             SET_VALUE[ENTER_BUT] -= SPEED_SW[INC]; 

               if(SET_VALUE[ENTER_BUT] < (Get_time/60)) SET_VALUE[ENTER_BUT] = (Get_time/60);



//              if(SET_VALUE[ENTER_BUT] < 0) SET_VALUE[ENTER_BUT] = MAX_SET_VALUE[ENTER_BUT]; 

//              if(SET_VALUE[ENTER_BUT + 1] + ( SET_VALUE[ENTER_BUT] * 60 ) < (Get_time%60)+(Get_time/60))
//              {   
//                SET_VALUE[ENTER_BUT] = Get_time/60; 
//                SET_VALUE[ENTER_BUT + 1] =  Get_time%60;
//              }
              

             break;
      case 3 :                                                                               //------minute set
             SET_VALUE[ENTER_BUT] -= SPEED_SW[INC]; 

                if(SET_VALUE[ENTER_BUT - 1] >= SET_VALUE[ENTER_BUT - 1])
                {
                  if(SET_VALUE[ENTER_BUT]  < 0 )
                    {   
                      SET_VALUE[ENTER_BUT - 1 ] = SET_VALUE[ENTER_BUT -1] - 1 ; 
                      if(SET_VALUE[ENTER_BUT-1] < Get_time/60) SET_VALUE[ENTER_BUT-1] = Get_time/60; 
                      SET_VALUE[ENTER_BUT] =  MAX_SET_VALUE[ENTER_BUT];
                    }
                 }
             if(SET_VALUE[ENTER_BUT] + ( SET_VALUE[ENTER_BUT - 1] * 60 ) < Get_time)   //(Get_time%60)+((Get_time/60)*60)
              {   
                SET_VALUE[ENTER_BUT - 1 ] = Get_time/60; 
                SET_VALUE[ENTER_BUT] =  Get_time%60;
              }
              
                 
//                  if(SET_VALUE[ENTER_BUT] < (Get_time%60)) 
//                    {   
//                      SET_VALUE[ENTER_BUT - 1 ] = SET_VALUE[ENTER_BUT -1] - 1 ; 
//                      if(SET_VALUE[ENTER_BUT-1] < 0) SET_VALUE[ENTER_BUT-1] = 0; 
//                      SET_VALUE[ENTER_BUT] =  Get_time%60;
//                    }

              
             break;
        default :
              break; 
     }
  }
}

void Bclass :: SET_SHORT_PRESS_FUNCTION()
{
  switch (ENTER_BUT)
  {
    case 0 :
          DOT1_1=DOT1_0=DOT1_2=0;
          DOT2_0= DOT2_1=0;
          REP=0;
          FOR_REP=0;
          FOR_REP2=0;
          Temp_No =1;
          LED_Off_Call();   
          Blinking_Freq=0;
          Hold_Time_Process = 0;
          Hold_Time_Timer_Start=0;  
          CAL2_START=0;
          PID_SETPOINT=0;
          BUZZ_TICK_STOP();
          Button_Press_In_Settings=0;
          EXECUTE_PID_LOOP=0;
          REPETATION_FLAG=0;
          SELECTION_PARAMETER=0;  
          Pid.PID_Stop();
          digitalWrite(HEATER, LOW);      
//          digitalWrite(TIMER_LED1, HIGH);                        
          PRO_STOP_WITH_LONG_PRESS=0;  
          
          if(TEMP_DEG >=480)  checkTempRaised=1;

       if(!checkTempRaised)
       { 
              ALL_LED_OFF();
              if(ScrubDelayStart)
              {
              digitalWrite(TIMER_LED1, HIGH);      
              led.DISPLAY_DIGIT2(12, 36, 17, 14) ;  
              led.BREAK_NUMBER1(ScrubDelayTime);
              digits1[0] = 23;
              digits1[1] = 20;
              DOT2_2 = 0; 
              if(ScrubDelayTime ==0)
              {
                ScrubberOff(); 
              }
            }
            else
            {
              if(Display_Process_Start_flag)
              {
                 digitalWrite(TIMER_LED1, LOW);           
                DOT2_2 = 0;
                led.DISPLAY_DIGIT2(11, 17, 23, 12);  //pros
                led.DISPLAY_DIGIT1(12, 16, 17, 16);  //strt
              }
              else if(Display_GoTo_Menu_flag)
              {          
                 digitalWrite(TIMER_LED1, LOW);           
                DOT2_2 = 0;    
                led.DISPLAY_DIGIT2(27, 23, 16, 23);   //Goto
                led.DISPLAY_DIGIT1(18, 15, 20, 34);   //menu
              }
              else
              {  
                 digitalWrite(TIMER_LED1, HIGH);
                 digitalWrite(CURRENT_PARA_LED, HIGH);            
                 DOT2_2 = 0;        
                 DOT2_2 = 1; 
    //            led.BREAK_NUMBER2(TEMP_DEG_RAW*10);
                 led.BREAK_NUMBER2(TEMP_DEG*10); 
                 digits2[3] = 10;               
                led.BREAK_NUMBER1((SET_HOUR *100) + SET_MINUTE);
              }          
            }
//            ALL_LED_OFF();
//          Serial2.println( SET_VALUE[1] );
       }
       else
       {
          digitalWrite(safteyRelay, LOW); //--------Contactor OFF
          digitalWrite(SET_PARA_LED, HIGH);
          digitalWrite(CURRENT_PARA_LED, HIGH);
          digitalWrite(HEATER_STATUS_LED, HIGH);  //
           digitalWrite(ALARM_LED, LOW); 
          digitalWrite(TIMER_LED2, LOW);
          digitalWrite(TIMER_LED1, LOW);
          DOT2_1=0;
          DOT2_2=0;      
          if(i<VALUE_FOR_BLINK) 
          {  
            digitalWrite(BUZZER, LOW);                 
            led.DISPLAY_DIGIT2(24, 24, 24, 24) ; 
            led.DISPLAY_DIGIT1(24, 24, 24, 24) ;
          }
          else 
          {       
            digitalWrite(BUZZER, HIGH);
            led.DISPLAY_DIGIT2(12, 12, 17, 24);// ssr 
            led.DISPLAY_DIGIT1(21, 13, 25, 26);// FAiL
          }
          if(i>TOTAL_VALUE_FOR_BLINK)    i=0;
        
      }
          
          break;
    case 1 :                                  //temprature set
          DOT2_2 = 1; 
          digitalWrite(SET_PARA_LED, LOW);      
          if(i< VALUE_FOR_BLINK)  
          {
              if(!BLINK_STATS)           led.DISPLAY_DIGIT2(24, 24, 24, 10); 
              else i=VALUE_FOR_BLINK; 
          }      
          else                           led.BREAK_NUMBER2(SET_VALUE[ENTER_BUT ]*10);  //temp set
          if(i>TOTAL_VALUE_FOR_BLINK)   i=0;
          digits2[3] = 10;  

//             led.BREAK_NUMBER1((SET_HOUR *100) + SET_MINUTE);
            led.BREAK_NUMBER1((SET_VALUE[ENTER_BUT+1] *100) + SET_VALUE[ENTER_BUT+2]);
          break;
    case 2 :                                 //hour set
            digitalWrite(SET_PARA_LED, LOW);  
            digitalWrite(CURRENT_PARA_LED, HIGH);  
//          DOT1_1=0;
//          Set_Ramp = SET_VALUE[2] + 1 ;       
            led.BREAK_NUMBER2(SET_VALUE[1]*10);
            digits2[3] = 10;                     
          if(i<VALUE_FOR_BLINK)
          {
             if(!BLINK_STATS)    { digits1[0] = 24; digits1[1] = 24; DOT1_1=0;}
             else i=VALUE_FOR_BLINK;  
          }
          else 
          {
            DOT1_1=0;
            led.BREAK_NUMBER1((SET_VALUE[ENTER_BUT] *100) + SET_VALUE[ENTER_BUT+1]);
          }
          if(i>TOTAL_VALUE_FOR_BLINK)   i=0;
          break;
    case 3:                                                           //set time in minutes
          digitalWrite(SET_PARA_LED, LOW);  
          digitalWrite(CURRENT_PARA_LED, HIGH);  
          led.BREAK_NUMBER2(SET_VALUE[1]*10);
          digits2[3] = 10;              
          if(i<VALUE_FOR_BLINK)
          {
             if(!BLINK_STATS)    { digits1[2] = 24; digits1[3] = 24;}
             else i=VALUE_FOR_BLINK;  
          }
          else 
          {
            led.BREAK_NUMBER1((SET_VALUE[ENTER_BUT - 1] *100) + SET_VALUE[ENTER_BUT]);  //show time hour and minute
          }
          if(i>TOTAL_VALUE_FOR_BLINK)   i=0;
          currentMillis = currentMillis1=0;   
         break;
    case 4:            
          SET_HOUR = SET_VALUE[ENTER_BUT - 2];              
          SET_MINUTE  = SET_VALUE[ENTER_BUT - 1];          
          SET_TEMP_DEG = SET_VALUE[1]; 
          Process_Set_Values_Store_On_Eeprom();                      
          SET_MIN = (SET_HOUR*60) + SET_MINUTE ; 
//          Set_Temp = SET_VALUE[1]; 
          Ambient_Temp = TEMP_DEG;
          Ambient_Temp_Start_Time = millis();
          switch(Set_Ramp)
          {
            case 1:                   
                  SET_TEMP_DEG_Array[1] = SET_VALUE[1]; 
                  break;
            case 2:
                  SET_TEMP_DEG_Array[1] =  SET_VALUE[1] / 2;
                  SET_TEMP_DEG_Array[2] =  SET_VALUE[1];
                  break;
            case 3:
                  SET_TEMP_DEG_Array[1] =  SET_VALUE[1] / 3;
                  SET_TEMP_DEG_Array[2] =  SET_TEMP_DEG_Array[1] * 2;                  
                  SET_TEMP_DEG_Array[3] =  SET_VALUE[1];
                  break;
            case 4:
                  SET_TEMP_DEG_Array[1] =  SET_VALUE[1] / 4;
                  SET_TEMP_DEG_Array[2] =  SET_TEMP_DEG_Array[1] * 2;                  
                  SET_TEMP_DEG_Array[3] =  SET_TEMP_DEG_Array[1] +  SET_TEMP_DEG_Array[2];
                  SET_TEMP_DEG_Array[4] =  SET_VALUE[1];
                  break;
            default :
                  break;
          }
          Pid.PID_Start(); 
          
        if(SET_MIN >= (Get_time))  //check time is greter than prediction time or not
        {
          digitalWrite(safteyRelay, HIGH);           
          while(SET_MIN > 0) //&& !PRO_STOP_WITH_LONG_PRESS)
          {
//            Pid.PID_RUN2();
            if(TEMP_DEG >=480)  //if temp greater than 400 ,it will show SSR fail
            {
              checkTempRaised=1;
              digitalWrite(safteyRelay, LOW);  //--------if temp raises beyond 480, Contactor will get OFF, heater circuit will be open.
              i = 0; 
              ENTER_BUT=0;
              SET_MIN=0;
            }
            else
            {
              checkTempRaised=0;
            }
            
            digitalWrite(SET_PARA_LED, HIGH);
            digitalWrite(HEATER_STATUS_LED, LOW);                  
//            digitalWrite(TIMER_LED1, HIGH);     
            digitalWrite(PUMP, HIGH);  
            COUNTDOWN_START=1;         
            DISP_UPDATE();
           TIMER_LED_BLINK++;
           if(TEMP_DEG >= SET_TEMP_DEG)
           {                                       
              Butn.BUZZ_INTERVAL2(400); 
              Butn.BUZZ_INTERVAL1(800);   
              if(REP == 0)  
              {
                REPETATION_FLAG=1;
                BUZZ_TICK_START();
                REP++;
              }                    
              if(FOR_REP==2) 
              {
                BUZZ_TICK_STOP();
                REPETATION_FLAG=0;  
              }
            }                  
            DISP_INC++;
            TIMER_LED_BLINK++;
            DOT1_1=0;          
            DOT2_2=1;

           if((TEMP_DEG >= 400) && !Once)
           {
              Final_Ambient_Temp  = TEMP_DEG;
              Set_Temp_Reached_Time =millis();              
              Minute_Per_Degree_Rice_Cal();
              Once=1;
           }
           
           SET_HOUR = SET_MIN/60;
           REMAIN_MIN = SET_MIN % 60 ;
           led.BREAK_NUMBER1((SET_HOUR *100) + REMAIN_MIN);
           PID_SETPOINT = SET_TEMP_DEG_Array[Temp_No];
           
           if((TEMP_DEG >= PID_SETPOINT) && !Hold_Time_Timer_Start && (Temp_No < Set_Ramp) )
           {                             
             Hold_Time_Process = 0;
             Hold_Time_Timer_Start=1;                                                         
           }
           
           if(Hold_Time_Process ==  Hold_Time && Hold_Time_Timer_Start)
           {
             if(Temp_No != Set_Ramp) Temp_No++;
             Hold_Time_Process = 0;
             Hold_Time_Timer_Start = 0;
           }
          
           if(TIMER_LED_BLINK>=0 && TIMER_LED_BLINK<3760)                    digitalWrite(TIMER_LED1, HIGH); //2200
           else  if(TIMER_LED_BLINK>=3760 && TIMER_LED_BLINK<7520)           digitalWrite(TIMER_LED1, LOW);   //4400
           else                                                              TIMER_LED_BLINK=0;
                    
           if(DISP_INC>0 && DISP_INC<=15000)
           {
             digitalWrite(CURRENT_PARA_LED, HIGH);
             digitalWrite(SET_PARA_LED, LOW);
             led.BREAK_NUMBER2(SET_TEMP_DEG*10);  
           }
           else if(DISP_INC>15000 && DISP_INC<=30000)
           {
             digitalWrite(CURRENT_PARA_LED, LOW);
             digitalWrite(SET_PARA_LED, HIGH);
             led.BREAK_NUMBER2(TEMP_DEG*10); 
           }
           else DISP_INC=0; 
           currentMillis = currentMillis1=0;   
        }  
         digitalWrite(safteyRelay, LOW);
         ALL_LED_OFF();
         LED_On_Call(1000, 500);              
         PID_SETPOINT=0; 
         EXECUTE_PID_LOOP=0;    
         Display_Process_Start_flag=0;    
//         ScrubberOn(Scruber_Delay_Time);
        if(REST == 0)
        {
         while(Blinking_Freq<3)
         {  
           Butn.BUZZ_INTERVAL(1000);
           DISP_UPDATE(); 
           REST = 0;       
         } 
        }
         else 
         {
          Butn.BUZZ_INTERVAL(1000);
          DISP_UPDATE(); 
          REST = 0; 
         }
         ScrubberOn();
         SET_HOUR = SET_VALUE[2];     
         SET_MINUTE = SET_VALUE[3];        
         ENTER_BUT=0;                          
        break;
    default:
        break;
   }
   else ENTER_BUT=0;
  }
}

void Bclass :: SET_LONG_PRESS_FUNCTION()
{
  digitalWrite(TIMER_LED1, LOW);  
  DOT2_2 = 0; 
  if(Button_Press_In_Settings)                                                  //edit or blinkig state
  {
    switch (SELECTION_PARAMETER)                //   
    {
      case 0:                                    //ramp
           DOT1_0=0;
           DOT1_1=0;
           DOT2_1=0; 
           ALL_LED_OFF(); 
           led.DISPLAY_DIGIT2(17, 13, 18, 11) ; // ramp
           led.DISPLAY_DIGIT1(24, 24, 24, 24) ;
           if(i<VALUE_FOR_BLINK)  
           {
             if(!BLINK_STATS)   digits1[3] = 24;
             else               i=VALUE_FOR_BLINK; 
           }
           else                digits1[3] = SET_LONG_VALUE[SELECTION_PARAMETER];    //ramp
           if(i>TOTAL_VALUE_FOR_BLINK)   i=0;
           break;
      case 1:                            //hold time
           DOT1_0=0;
           DOT1_1=0;
           DOT2_1=0; 
           ALL_LED_OFF();
//             led.DISPLAY_DIGIT2(30, 23, 31, 32) ; // hold
           led.DISPLAY_DIGIT2(16, 25, 18, 15) ; // time
           if(i<VALUE_FOR_BLINK)  
           {
             if(!BLINK_STATS)   led.DISPLAY_DIGIT1(24, 24, 24, 24) ;
             else i=VALUE_FOR_BLINK; 
           }
           else 
           {
             led.BREAK_NUMBER1(SET_LONG_VALUE[SELECTION_PARAMETER] );    //time
             digits1[0] = 24;
             digits1[1] = 24;
           }
           if(i>TOTAL_VALUE_FOR_BLINK)   i=0;
           break;   
       case 2  :                                            //safe
           ALL_LED_OFF();
           DOT1_1=0;
           led.DISPLAY_DIGIT2(12, 13, 21, 15) ;
                //i++;
           if(i<VALUE_FOR_BLINK) 
           {
             if(!BLINK_STATS)    led.DISPLAY_DIGIT1(24, 24, 24, 24) ;
             else i=VALUE_FOR_BLINK;      
           }
           else 
           {       
              led.BREAK_NUMBER1(SET_LONG_VALUE[SELECTION_PARAMETER] * 10);  
//                    digits1[0] = 24;  
           }
           digits1[3] = 10;    
           if(i>TOTAL_VALUE_FOR_BLINK)   i=0;
           break;
                
    case 3  :                             //calb selection                                              //calb  
           DOT1_1=0;
           ALL_LED_OFF();
           led.DISPLAY_DIGIT2(10, 13, 26, 14) ;
           if(i<VALUE_FOR_BLINK)    led.DISPLAY_DIGIT1(24, 24, 24, 24) ;
           else 
           {
             if(SET_LONG_VALUE[SELECTION_PARAMETER])   led.DISPLAY_DIGIT1(10, 13, 26, 2) ;
             else                                      led.DISPLAY_DIGIT1(10, 13, 26, 1) ;
           }
           if(i>TOTAL_VALUE_FOR_BLINK)   i=0;
           break;
               
     case 4  :                       //one point calibration                                         // one pt calb - edit temp
           DOT1_0=0;
           ALL_LED_OFF();  
           led.DISPLAY_DIGIT2(10, 13, 26, 1) ;
           if(i<VALUE_FOR_BLINK)  
           {
             if(!BLINK_STATS)    led.DISPLAY_DIGIT1(24, 24, 24, 24);
             else                i= VALUE_FOR_BLINK;         
           } 
           else  led.BREAK_NUMBER1(SET_LONG_VALUE[SELECTION_PARAMETER] * 10);
           digits1[3] = 10;
           if(i>TOTAL_VALUE_FOR_BLINK)   i=0;
           break;
               
      case 5  :                               //cal2-L                                                                        
           DOT1_0=1;
           DOT1_1=0;
           ALL_LED_OFF();
           CAL2_START=1;
           led.DISPLAY_DIGIT2(10, 13, 26, 2) ;
           //i++;
           if(i<VALUE_FOR_BLINK)   
           {
             if(!BLINK_STATS) led.DISPLAY_DIGIT1(24, 24, 24, 24) ;
             else i=VALUE_FOR_BLINK; 
           }
           else        
           {
             led.BREAK_NUMBER1(SET_LONG_VALUE[SELECTION_PARAMETER] );   //  *10
           }
           digits1[0] = 26;
//         digits1[3] = 10; 
           if(i>TOTAL_VALUE_FOR_BLINK)   i=0;
           break;
//         SET_LONG_VALUE[7] = SET_LONG_VALUE[6] + 10;
               
     case 6  :                                       //cal2-H
           ALL_LED_OFF();
           led.DISPLAY_DIGIT2(10, 13, 26, 2) ;
          //i++;
           if(i<VALUE_FOR_BLINK)  
           {
             if(!BLINK_STATS)   led.DISPLAY_DIGIT1(24, 24, 24, 24) ;
             else i=VALUE_FOR_BLINK; 
           }
           else 
           {       
              led.BREAK_NUMBER1(SET_LONG_VALUE[SELECTION_PARAMETER] ); //*10
           }
           digits1[0] = 30;
//         digits1[3] = 10; ;
           if(i>TOTAL_VALUE_FOR_BLINK)   i=0;
           break;               
           
     case 7 :                                 //Inprocess-Entering value
//              Serial2.println( "15" );
           ALL_LED_OFF();
           DOT1_2=1;
           led.BREAK_NUMBER2(LOW_CAL_VALUE_SET);
           digits2[0] = 26;
//              digits2[1] = 23;
              //i++;
           if(i<VALUE_FOR_BLINK)
           {  
                if(!BLINK_STATS)  {digits1[0] = 24; digits1[1] = 24; digits1[2] = 24; }
                else i=VALUE_FOR_BLINK; 
           }
           else        
           {
              led.BREAK_NUMBER1((SET_LONG_VALUE[SELECTION_PARAMETER] *10) + SET_LONG_VALUE[SELECTION_PARAMETER+1] );  
//            digits1[3] = 10; 
           }
              if(i>TOTAL_VALUE_FOR_BLINK)   i=0;              
              break; 
              
       case 8 :                                           //Inprocess-Entering value decimal
//              Serial2.println( "16" );
              ALL_LED_OFF();
              led.BREAK_NUMBER2(LOW_CAL_VALUE_SET);
              digits2[0] = 26;
              if(i<VALUE_FOR_BLINK)
              {
                if(!BLINK_STATS)  digits1[3] = 24; 
                else i=VALUE_FOR_BLINK;
              }
              else        
              {
                led.BREAK_NUMBER1((SET_LONG_VALUE[SELECTION_PARAMETER -1] *10) + SET_LONG_VALUE[SELECTION_PARAMETER] );  
              }
//              digits1[3] = 10; 
              if(i>TOTAL_VALUE_FOR_BLINK)   i=0;                   
              
              CAL2_CALCULATED_LOW_CAL_VALUE  = ((SET_LONG_VALUE[SELECTION_PARAMETER -1] ) + (SET_LONG_VALUE[SELECTION_PARAMETER] / 10.0));   //f;
                     
             break;  
       case 9 :                                                          //Inprocess-Entering value High
//              Serial2.println( "17" );
              ALL_LED_OFF();
              led.BREAK_NUMBER2(HIGH_CAL_VALUE_SET);
              digits2[0] = 30;
//              digits2[1] = 25;
//              DOT1_0=1;
              //i++;
              if(i<VALUE_FOR_BLINK)
              {
                  if(!BLINK_STATS)  {digits1[0] = 24; digits1[1] = 24; digits1[2] = 24; }
                  else i=VALUE_FOR_BLINK;
              }
              else        
              {
                led.BREAK_NUMBER1((SET_LONG_VALUE[SELECTION_PARAMETER] *10) + SET_LONG_VALUE[SELECTION_PARAMETER+1] );  
              }
//              digits1[3] = 10; 
              if(i>TOTAL_VALUE_FOR_BLINK)   i=0;
              
              break; 
              
       case 10 :                                                            //Inprocess-Entering value High
              ALL_LED_OFF();
              led.BREAK_NUMBER2(HIGH_CAL_VALUE_SET);
              digits2[0] = 30;
//              DOT1_0 = 0;
              //i++;
              if(i<VALUE_FOR_BLINK) 
              {
                  if(!BLINK_STATS)  digits1[3] = 24; 
                  else i=VALUE_FOR_BLINK;
              }
              else        
              {
                led.BREAK_NUMBER1((SET_LONG_VALUE[SELECTION_PARAMETER -1] *10) + SET_LONG_VALUE[SELECTION_PARAMETER] );  
              }
//              digits1[3] = 10; 
              if(i>TOTAL_VALUE_FOR_BLINK)   i=0;               
               CAL2_CALCULATED_HIGH_CAL_VALUE = ((SET_LONG_VALUE[SELECTION_PARAMETER -1]) + (SET_LONG_VALUE[SELECTION_PARAMETER] / 10.0)); //f; 
              break; 
        case 11:            // for cal save  (make equal case value)
//             Serial2.println( "19" );
             LONG_PRESS=0;
             break;
        case 12:     //scruber delay
             DOT1_0=0;
             DOT1_1=0;
             DOT2_1=0; 
             ALL_LED_OFF();
//             led.DISPLAY_DIGIT2(12, 36, 17, 15) ;                                   //scrub 
             led.DISPLAY_DIGIT2(32, 15, 26, 35) ; // delay
              if(i<VALUE_FOR_BLINK)  
               {
                   if(!BLINK_STATS)   led.DISPLAY_DIGIT1(24, 24, 24, 24) ;
                   else i=VALUE_FOR_BLINK; 
               }
               else 
               {       
                 led.BREAK_NUMBER1(SET_LONG_VALUE[SELECTION_PARAMETER] );    ////delay
                 digits1[0] = 24;
                 digits1[1] = 24;
               }
               if(i>TOTAL_VALUE_FOR_BLINK)   i=0;              
             break;    
        case 13 :                      // asking sure to reset?
               DOT1_0=0;
               DOT1_1=0;
               DOT2_1=0; 
               ALL_LED_OFF();
               led.DISPLAY_DIGIT2(12, 28, 17, 15) ; // sure
               led.DISPLAY_DIGIT1(17, 15, 12, 16) ;  //rest
               currentMillis=0;        
               break;
        case 14:    //EEPROM CLEAR
             DOT1_0=0;
             DOT1_1=0;
             DOT2_1=0; 
             ALL_LED_OFF();
//               Butn.EEPROM_CLEAR();
             if(currentMillis >= 0 && currentMillis <= 30) 
             { 
              digitalWrite(BUZZER, HIGH); 
              led.DISPLAY_DIGIT2(22, 22, 22, 22) ;
              led.DISPLAY_DIGIT1(22, 22, 22, 22) ;             
             }
             else if(currentMillis > 40  &&  currentMillis <= 170) 
             { 
             digitalWrite(BUZZER, LOW); 
             led.DISPLAY_DIGIT2(17, 15, 12, 16)  ;
             led.DISPLAY_DIGIT1(32, 23, 20, 15) ;
             }
             else  if(currentMillis > 170) 
             {                 
               Butn.EEPROM_CLEAR();
             }
             break;      
        default:
            break;          
      }
  }
  else 
  { 
      switch (SELECTION_PARAMETER)
      {
        case 0:           //ramp selection
             DOT1_0=0;
             DOT1_1=0;
             DOT2_1=0; 
             ALL_LED_OFF();
             led.DISPLAY_DIGIT2(17, 13, 18, 11) ; // ramp
             led.DISPLAY_DIGIT1(24, 24, 24, 24) ; // blank
             digits1[3] = Set_Ramp;
             break;             
       case 1:                                              // hold time selection
             DOT1_0=0;
             DOT1_1=0;
             DOT2_1=0; 
             ALL_LED_OFF();
             led.DISPLAY_DIGIT2(30, 23, 26, 32) ; // hold
             led.DISPLAY_DIGIT1(16, 25, 18, 15) ; // time
//             led.BREAK_NUMBER1(Hold_Time);
             break;
        case 2  :            //safe
                ALL_LED_OFF();
                led.DISPLAY_DIGIT2(12, 13, 21, 15) ;
                led.BREAK_NUMBER1(SAFE_VALUE_SET_DEG * 10);  
                digits1[3] = 10;                        
                break;
       case 3  :          //calb  
               DOT1_1=0;
               ALL_LED_OFF();
               led.DISPLAY_DIGIT2(10, 13, 26, 14) ;
               if(CAL_SELECT_VALUE)   led.DISPLAY_DIGIT1(10, 13, 26, 2) ;
               else                   led.DISPLAY_DIGIT1(10, 13, 26, 1) ;
               break;
               
       case 4  :          //cal1
               DOT1_0=0;
               ALL_LED_OFF();  
               led.DISPLAY_DIGIT2(10, 13, 26, 1) ;
               led.BREAK_NUMBER1(TEMP_DEG_RAW*10);  //DOT1_1=1;}
               digits1[3] = 10; 
               break;               
       case 5  :  //cal2-L   
//        Serial2.println( "03" );                                                                   
               DOT1_0=1;
               DOT1_1=0;
               ALL_LED_OFF();
               led.DISPLAY_DIGIT2(10, 13, 26, 2) ;
               led.BREAK_NUMBER1(LOW_CAL_VALUE_SET );  // *10 
               digits1[0] = 26;
//               digits1[3] = 10; 
               break;
       case 6  : //cal2-H
//              Serial2.println( "04" );
               ALL_LED_OFF();
               led.DISPLAY_DIGIT2(10, 13, 26, 2) ;
               led.BREAK_NUMBER1(HIGH_CAL_VALUE_SET ); //*10
               digits1[0] = 30;
//               digits1[3] = 10; 
               break;
        case 7  :                                               //cal2-strt  process heat
              DOT1_0=0;
              DOT2_0=1;
              DOT1_1=0;
              ALL_LED_OFF();       
              Pid.PID_Start();
              PID_SETPOINT = SET_LONG_VALUE[5];        
               digitalWrite(safteyRelay, HIGH);      
              while((PID_INPUT < PID_SETPOINT) && RST_BUTT)
              {
                DISP_UPDATE();
                digitalWrite(HEATER_STATUS_LED, LOW);  
                if(i<VALUE_FOR_BLINK)    led.DISPLAY_DIGIT1(24, 24, 24, 24) ;
                else                     led.DISPLAY_DIGIT1(30, 15, 13, 16) ;  //heat
                if(i>TOTAL_VALUE_FOR_BLINK)    i=0;
                led.BREAK_NUMBER2(LOW_CAL_VALUE_SET);
                digits2[0] = 26;
             }
             digitalWrite(safteyRelay, LOW);
//             LED_Off_Call();
             SET_MIN=30;
             currentMillis1=0;
             COUNTDOWN_START=1; 
             SELECTION_PARAMETER++;
             break;
     case 8  :                   //maintaining temp until user interrupt
//              Serial2.println( "06" );
              PID_SETPOINT = SET_LONG_VALUE[5]; 
                digitalWrite(ALARM_LED, LOW);
                digitalWrite(HEATER_STATUS_LED, HIGH);                       
              LED_On_Call(2000, 1000);    
              digitalWrite(safteyRelay, HIGH);  
             while((!Button_Press_In_Settings) && RST_BUTT  && COUNTDOWN_START)
             {                
                DISP_UPDATE();
                led.BREAK_NUMBER2(LOW_CAL_VALUE_SET);                
//                digitalWrite(ALARM_LED, LOW);
                digits2[0] = 26;
//                digits2[1] = 23;
                DOT2_0=1;             
                if(i<VALUE_FOR_BLINK)  
                {
                  led.DISPLAY_DIGIT1(24, 24, 24, 24) ;
                  DOT1_2=0;
                }
                else         
                {
                   led.BREAK_NUMBER1(TEMP_DEG_RAW*10); 
                   DOT1_2=1; 
                }
                if(i>TOTAL_VALUE_FOR_BLINK)   i=0;            
             }
             digitalWrite(safteyRelay, LOW);  
             
             LED_Off_Call(); 
             if(COUNTDOWN_START)    
             {
                SELECTION_PARAMETER = 7;        
             }
             else         
             {
                SELECTION_PARAMETER = 9;   
                Button_Press_In_Settings=0;     
             }
             break; 
     case 9 :                                               //cal2-strt heat  high temp
            DOT1_0=0;
            DOT1_1=0;
            DOT2_0=1;
            DOT1_2=0; 
             Pid.PID_Start();  
            PID_SETPOINT = SET_LONG_VALUE[6];            
            digitalWrite(HEATER_STATUS_LED, LOW);
            digitalWrite(safteyRelay, HIGH);  
            while((PID_INPUT < PID_SETPOINT) && RST_BUTT  )
            {
                DISP_UPDATE();
                if(i<VALUE_FOR_BLINK)    led.DISPLAY_DIGIT1(24, 24, 24, 24) ;
                else                     led.DISPLAY_DIGIT1(30, 15, 13, 16) ;   //heat
                if(i>TOTAL_VALUE_FOR_BLINK)   i=0;            
                led.BREAK_NUMBER2(HIGH_CAL_VALUE_SET);
                digits2[0] = 30;
            }       
            digitalWrite(safteyRelay, LOW);           
            currentMillis1=0;    
            SET_MIN=30;
            COUNTDOWN_START=1; 
            SELECTION_PARAMETER++;
            break; 
     case 10 :                                                // maintain temp till user interupt for entering temp
//              Serial2.println( "08" );
              PID_SETPOINT = SET_LONG_VALUE[6];
                digitalWrite(ALARM_LED, LOW);
                digitalWrite(HEATER_STATUS_LED, HIGH);  
              LED_On_Call(2000, 1000);   
              digitalWrite(safteyRelay, HIGH); 
             while((!Button_Press_In_Settings)&& RST_BUTT && COUNTDOWN_START )
             {  
                DISP_UPDATE();
                led.BREAK_NUMBER2(HIGH_CAL_VALUE_SET);
                digits2[0] = 30;
//                digits2[1] = 25;
                DOT2_0=1;   if(i<VALUE_FOR_BLINK)    led.DISPLAY_DIGIT1(24, 24, 24, 24) ;
                else         
                {
                  
//                  digitalWrite(ALARM_LED, LOW);
                  led.BREAK_NUMBER1(TEMP_DEG_RAW *10 ) ; 
//                    digits1[3] = 10; 
                  DOT1_2=1; 
                }
                if(i>TOTAL_VALUE_FOR_BLINK)   i=0;            
             } 
             digitalWrite(safteyRelay, LOW);  
             LED_Off_Call();
             PID_SETPOINT=0; 
             EXECUTE_PID_LOOP=0;    
             if(COUNTDOWN_START)        SELECTION_PARAMETER = 9;        
             else
             {
                LONG_PRESS =0;   
                Button_Press_In_Settings=0;     
             }                   
           break;
      case 11:                                         //
//              Serial2.println( "09" );
             DOT2_0 = 0;
             DOT1_2 = 0;
             DOT1_0 = 0;         
             Display_GoTo_Menu_flag=0;
             Display_Process_Start_flag=0;
             if(i<TOTAL_VALUE_FOR_BLINK + 150) 
             {
                led.DISPLAY_DIGIT2(10, 13, 26, 14) ;    //calb
                led.DISPLAY_DIGIT1(12, 13, 28, 15) ;    //saue
             }
             else
             {
                Button_Press_In_Settings = 0; 
                LONG_PRESS=0;
             }
             break;
       case 12:                                          //scrub delay
             DOT1_0=0;
             DOT1_1=0;
             DOT2_1=0; 
             ALL_LED_OFF();
             led.DISPLAY_DIGIT2(12, 36, 17, 14) ;  // scrub
             led.DISPLAY_DIGIT1(32, 15, 26, 35) ; // delay
//             led.BREAK_NUMBER1(Scruber_Delay_Time);
             break;
       case 13:                     //factory reset
             DOT1_0=0;
             DOT1_1=0;
             DOT2_1=0; 
             ALL_LED_OFF();
             led.DISPLAY_DIGIT2(21, 13, 10, 16) ;
             led.DISPLAY_DIGIT1(17, 15, 12, 16) ;
             break;
        default:
            break;          
      }   
  }
}

void Bclass :: ALL_LED_OFF()
{
  digitalWrite(ALARM_LED, HIGH);
  digitalWrite(SET_PARA_LED, HIGH);
  digitalWrite(CURRENT_PARA_LED, HIGH);
  digitalWrite(HEATER_STATUS_LED, HIGH);
}

int Bclass :: Minimum_Time_Prediction_Call()
{
  Minimum_Time_Prediction =((SET_VALUE[1] - TEMP_DEG) * Rate_Of_Per_Minute_Temp_Rise) +  ((Set_Ramp - 1) * Hold_Time);
  return float(Minimum_Time_Prediction);
}

void Bclass :: Minute_Per_Degree_Rice_Cal()
{
  Rate_Of_Per_Minute_Temp_Rise=(((Set_Temp_Reached_Time - Ambient_Temp_Start_Time)/60000) /(Final_Ambient_Temp  - Ambient_Temp ));  //----------------------ms to min conversion
  Save_Rate_Of_Per_Minute_Temp_Rise();
}

Bclass Butn =Bclass();
