#include "ID_tag.h"


 
void setup() 
{

  
  Serial.begin(9600);   // Initiate a serial communication 
  delay(100);
  IniciarRFID();
  setup_mqtt();
  delay(100);   

/*
    //**************** TASK PARA LER CARTAO ********************///
//  xTaskCreatePinnedToCore(
//    LerID,         // Task function
//    "LerID_task",       // Task name
//    10000,             // Stack size (bytes)
//    NULL,              // Parameters
//    5,                 // Priority
//    &LerIDHandle,  // Task handle
//    0                  // Core 0
//  );
//

  Serial.println("Aproximar o cartao ao leitor...");

  
}
void loop() 
{
      
  // Reset the loop if no new card present on the sensor/reader. This saves the entire process when idle.
  if ( ! mfrc522.PICC_IsNewCardPresent())
    return;

  // Verify if the NUID has been readed
  if ( ! mfrc522.PICC_ReadCardSerial())
    return;

    content = ""; //limpar string

//**************** SALVAR ID    *********************//

  for (byte i = 0; i < mfrc522.uid.size; i++) 
  {
     content.concat(String(mfrc522.uid.uidByte[i] < 0x10 ? " 0" : " "));
     content.concat(String(mfrc522.uid.uidByte[i], HEX));
  }

  content.toUpperCase();  
  content.toCharArray(CARTAO.value, sizeof(CARTAO.value)); //converter String para char
    

  envia_dispositivo( "BS" , MQTT_TOPIC); //enviar chegada
  envia_dispositivo(CARTAO.value/*TAG*/ , MQTT_TOPIC); //envia tag
  
  // Halt PICC
  mfrc522.PICC_HaltA();
  // Stop encryption on PCD
  mfrc522.PCD_StopCrypto1();


  

}
  