
#include <EEPROM.h>

  
void setup() { 
  for (unsigned int i = 0 ; i < EEPROM.length() ; i++) {
    EEPROM.write(i, 0);
  }         

  EEPROM.put(2, 460);  
  EEPROM.write(5, 0);
  EEPROM.put(70, 0);  
  EEPROM.write(7, 0);      
  EEPROM.write(21, 1);  
  EEPROM.write(8, 0); 
  EEPROM.put(80, 0);
  EEPROM.put(90, 0);
  EEPROM.put(100, 0);
  EEPROM.put(110, 0); 
  EEPROM.put(60, 5);
  EEPROM.put(50, 10); 
  
}

void loop() {
  // put your main code here, to run repeatedly:

}
