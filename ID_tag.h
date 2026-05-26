#include "freertos/FreeRTOS.h"
#include "HardwareSerial.h"
#include "esp32-hal.h"
//#include "freertos/FreeRTOS.h"
#include "esp32-hal-gpio.h"
#include "esp32-hal-spi.h"
#include <stdint.h>
#include <SPI.h>
#include <MFRC522.h>

#include "mqtt_comunicacao.h"

TaskHandle_t LerIDHandle = NULL;

//pinos de dados
#define MISO_PIN        19
#define MOSI_PIN        23
#define SCK_PIN         18
#define SS_PIN          5
#define RST_PIN         22

MFRC522 mfrc522; // Create MFRC522 instance.
MFRC522::MIFARE_Key key;
MFRC522::StatusCode status_rfid;

byte bufferATQA[3]; // Buffer to store the ATQA response
byte bufferSize = sizeof(bufferATQA); // Size of the buffer

void mfrc522_fast_Reset(uint8_t reader);


 String content;//= ""; armazenar conteudo



void LerID(void *parameter){

  while(1){

       vTaskDelay(10);


}//end while task


} //end LerID; 


void IniciarRFID(){

	SPI.begin(SCK_PIN, MISO_PIN, MOSI_PIN, SS_PIN);			// Init SPI bus
	mfrc522.PCD_Init();		// Init MFRC522
	delay(40);				// Optional delay. Some board do need more time after init to be ready, see Readme
  for (byte i = 0; i < 6; i++) key.keyByte[i] = 0xFF;
}// end IniciarRFID