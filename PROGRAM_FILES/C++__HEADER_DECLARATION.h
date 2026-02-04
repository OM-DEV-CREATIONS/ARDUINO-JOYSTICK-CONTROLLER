//DECLARATION OF HEADER FILE <UNOJOY_H>

#ifndef UNOJOY_H
#define UNOJOY_H
    #include <stdint.h>
    #include <util/atomic.h>
    #include <Arduino.h>
	typedef struct dataForController_t

  //ACTIVATING ALL BUTTONS [1 - ON AND 0 - OFF]

	{
		uint8_t triangleOn : 1; 
		uint8_t circleOn : 1;   
		uint8_t crossOn : 1;    
		uint8_t l1On : 1;    
		uint8_t l2On : 1;        
		uint8_t l3On : 1;      
		uint8_t r1On : 1;      
                                 
		uint8_t r2On : 1;
		uint8_t r3On : 1;
		uint8_t selectOn : 1;
		uint8_t startOn : 1;
		uint8_t homeOn : 1;
		uint8_t dpadLeftOn : 1;
		uint8_t dpadUpOn : 1;
		uint8_t dpadRightOn : 1;

		uint8_t dpadDownOn : 1;
        uint8_t padding : 7;     
		uint8_t leftStickX : 8; 
		uint8_t leftStickY : 8;  
		uint8_t rightStickX : 8; 
		uint8_t rightStickY : 8; 
                                
	} dataForController_t;
    void setupUnoJoy(void);
    void setupUnoJoy(int);
    void setControllerData(dataForController_t);
    dataForController_t getBlankDataForController(void);
  dataForController_t controllerDataBuffer;
  void setControllerData(dataForController_t controllerData){
    ATOMIC_BLOCK(ATOMIC_FORCEON){
      controllerDataBuffer = controllerData;
    }
  }
  volatile int serialCheckInterval = 1;
  int serialCheckCounter = 0;
  void setupUnoJoy(void){
    controllerDataBuffer = getBlankDataForController();
    Serial.begin(38400);
    OCR0A = 128;
    TIMSK0 |= (1 << OCIE0A);
  }
  void setupUnoJoy(int interval){
    serialCheckInterval = interval;
    setupUnoJoy();
  }
  ISR(TIMER0_COMPA_vect){
    serialCheckCounter++;
    if (serialCheckCounter >= serialCheckInterval){
      serialCheckCounter = 0;
      while (Serial.available() > 0) {
        pinMode(13, OUTPUT);
        digitalWrite(13, HIGH);
        byte inByte = Serial.read();
        Serial.write(((uint8_t*)&controllerDataBuffer)[inByte]);
        digitalWrite(13, LOW);
      }
    }
  }
  
  dataForController_t getBlankDataForController(void){
    dataForController_t controllerData;
    controllerData.triangleOn = 0;
    controllerData.circleOn = 0;
    controllerData.squareOn = 0;
    controllerData.crossOn = 0;
    controllerData.l1On = 0;
    controllerData.l2On = 0;
    controllerData.l3On = 0;
    controllerData.r1On = 0;
    controllerData.r2On = 0;
    controllerData.r3On = 0;
    controllerData.dpadLeftOn = 0;
    controllerData.dpadUpOn = 0;
    controllerData.dpadRightOn = 0;
    controllerData.dpadDownOn = 0;  
    controllerData.selectOn = 0;
    controllerData.startOn = 0;
    controllerData.homeOn = 0;
    // 128 CENTERED ALIGNMENT FOR BUTTONS;
    controllerData.leftStickX = 128;
    controllerData.leftStickY = 128;
    controllerData.rightStickX = 128;
    controllerData.rightStickY = 128;
    return controllerData;
  }

#endif
