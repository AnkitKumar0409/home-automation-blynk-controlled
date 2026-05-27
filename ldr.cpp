#include "ldr.h"
#include "Arduino.h"
#include "main.h"

void init_ldr(void)
{
   pinMode(GARDEN_LIGHT, OUTPUT);
   pinMode(LDR_SENSOR, INPUT);
}
unsigned int adc_val;
void brightness_control(void)
{
  adc_val=analogRead(LDR_SENSOR);
  adc_val=255-(adc_val/4);
  //map(0,1023) -> (0,255)
  analogWrite(GARDEN_LIGHT, adc_val);
  delay(100);
  
}
