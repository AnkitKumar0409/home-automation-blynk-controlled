/*************************************************************
Title         :   Home automation using blynk
Description   :   To control light's brigntness with brightness,monitor temperature , monitor water level in the tank through blynk app
Pheripherals  :   Arduino UNO , Temperature system, LED, LDR module, Serial Tank, Blynk cloud, Blynk App.
 *************************************************************/

// Template ID, Device Name and Auth Token are provided by the Blynk.Cloud
// See the Device Info tab, or Template settings
#define BLYNK_TEMPLATE_ID "TMPL3YNX-trBX"
#define BLYNK_TEMPLATE_NAME "Home Automations Emertxe Internship"
#define BLYNK_AUTH_TOKEN "Vxv8-Vw5ISygJ0Ma8VdyXYt8dOmv27JU"


// Comment this out to disable prints 
//#define BLYNK_PRINT Serial

#include <SPI.h>
#include <Ethernet.h>
#include <BlynkSimpleEthernet.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#include "main.h"
#include "temperature_system.h"
#include "ldr.h"
#include "serial_tank.h"

char auth[] = BLYNK_AUTH_TOKEN;
bool heater_sw,inlet_sw,outlet_sw,cooler_sw;//bool is 1 bit i.e. 0 and 1.
unsigned int tank_volume;

BlynkTimer timer;

LiquidCrystal_I2C lcd(0x27, 16, 2); // set the LCD address to 0x27 for a 16 chars and 2 line display

// This function is called every time the Virtual Pin 0 state changes
/*To turn ON and OFF cooler based virtual PIN value*/
BLYNK_WRITE(COOLER_V_PIN)
{
  cooler_sw = param.asInt();
  if(cooler_sw) {
    cooler_control(ON);
    lcd.setCursor(8, 0);
    lcd.print("CLR_ON ");
  }
  else {
    cooler_control(OFF);
    lcd.setCursor(8, 0);
    lcd.print("CLR_OFF");
  }
}
/*To turn ON and OFF heater based virtual PIN value*/
BLYNK_WRITE(HEATER_V_PIN )
{
  heater_sw = param.asInt();
  if(heater_sw) {
    heater_control(ON);
    lcd.setCursor(8, 0);
    lcd.print("HTR_ON ");
  }
  else {
    heater_control(OFF);
    lcd.setCursor(8, 0);
    lcd.print("HTR_OFF");
  }
}
/*To turn ON and OFF inlet vale based virtual PIN value*/
BLYNK_WRITE(INLET_V_PIN)
{//to read status of inlet button
  inlet_sw=param.asInt();
  if(inlet_sw) {
    enable_inlet();
    lcd.setCursor(7, 1);
    lcd.print("IN_FL_ON ");
  }
  else {
    disable_inlet();
    lcd.setCursor(7, 1);
    lcd.print("IN_FL_OFF");
  }
}
/*To turn ON and OFF outlet value based virtual switch value*/
BLYNK_WRITE(OUTLET_V_PIN)
{
  outlet_sw = param.asInt();
  if(outlet_sw) {
    enable_outlet();
    lcd.setCursor(7, 1);
    lcd.print("OT_FL_ON ");
  }
  else {
    disable_outlet();
    lcd.setCursor(7, 1);
    lcd.print("OT_FL_OFF");
  }
}
/* To display temperature and water volume as gauge on the Blynk App*/  
void update_temperature_reading()
 {
  Blynk.virtualWrite(TEMPERATURE_GAUGE, read_temperature() );
  //write value to blynk app
}

/*To turn off the heater if the temperature raises above 35 deg C*/
void handle_temp(void)
{
  //read temp and compare with 35C 
  if (read_temperature() > (float) 35 && heater_sw) 
  {
    //Turn off the heater
    heater_sw=0;
    heater_control(OFF);
    Blynk.virtualWrite(HEATER_V_PIN, 0);
    //Blynk.virtualWrite(BLYNK_TERMINAL_V_PIN, "Temperature is more than 35 degree C\n");
    //Blynk.virtualWrite(BLYNK_TERMINAL_V_PIN, "Turning OFF the heater\n");
    lcd.setCursor(8, 0);
    lcd.print("HTR_OFF");
  }

}

/*To control water volume above 2000ltrs*/
void handle_tank(void)
{//read the volume and compare it with 2000, when inlet valve is off
  if((tank_volume < 2000) && (inlet_sw == 0)) 
  {
    enable_inlet();
    inlet_sw=1;
    //reflect the status of the sw on the blynk app
    Blynk.virtualWrite(INLET_V_PIN, 1);
    lcd.setCursor(7,1);
    lcd.print("IN_FL_ON ");
  }
    //if the tank is full turn off the inlet, if vol is 3000 and inlet valve is on
  if((tank_volume == 3000) && (inlet_sw == 1)) 
  {
    disable_inlet();
    inlet_sw=0;
    //reflect the status of the sw on the blynk app
    Blynk.virtualWrite(INLET_V_PIN, 0);
    lcd.setCursor(7,1);
    lcd.print("IN_FL_OFF");
    }

}


void setup(void)
{
  init_serial_tank();
  lcd.init();
  lcd.backlight();//turn on backlight of lcd
  lcd.clear();//clearing the screen of lcd
  lcd.home();//moving cursor back to (0,0)

  lcd.setCursor(0,0);//moving cursor back to (0,1)
  lcd.print("Home Automations");
  delay(1000);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("T=");

  lcd.setCursor(0, 1);
  lcd.print("V=");

  init_ldr();
  init_temperature_system();
  timer.setInterval(1000, update_temperature_reading ); //update temp on blynk app in every 1 seconds.

  Blynk.begin(BLYNK_AUTH_TOKEN);
}
String temp;
void loop(void) 
{
  //reading the value and controlling brightness of ldr.
  brightness_control();
 
  //read and  display temp of water
  temp = String (read_temperature() , 2); 
  lcd.setCursor(2,0);
  lcd.print(temp);

  //read and  display volume of water
  tank_volume = volume();
  lcd.setCursor(2,1);
  lcd.print(tank_volume);

  
  Blynk.run();//to connect device continously to the cloud.
  timer.run();//turning on the timer.

  //lcd.print(" C");
  handle_temp();
  handle_tank();
}
