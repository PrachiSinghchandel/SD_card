/*SD Card with Arduino UNO it uses SPI interface the built in ardunio EEPROM memory is only enough for couple of sentences so we'll use a micro 
SD Card SPI is a fast data transfer protocol we'hv 6 main contacts GND, VCC, MISO- Data from the card to arduino, MOSI- Data from Arduino to the 
card, SCK (clk line), CS(Chip Select if we have several devices working SPI). SD Cards strictly works with 3.3 volts but on the SD Card board we'hv
voltage regulator which converts 5 to 3v3 and a logic lvl converter to protect the data lines*/ 
/* Module VCC - 5V ard, MISO - Pin D12, MOSI - Pin D11, SCK - Pin 13, CS - Pin 10*/
#include <SPI.h>
#include <SD.h>

const int cs = 10;
void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);

  Serial.print("Starting SD Card...");
  if(!SD.begin(cs)) {
    Serial.println("SD Card failed or not present");
    return;
  }
  Serial.println("SD Card connected");

  //-------- Writing Data-------
  File dataFile = SD.open("data.txt", FILE_WRITE);

  if(dataFile) {
    Serial.println("Writing text to data.txt...");
    dataFile.println("This project was done on Monday");
    dataFile.close();
    Serial.println("Writing Complete");
  } else {
    Serial.println("Could not open data.txt for writing");
  }

  //-------- Read Data --------
  Serial.println("--- Reading saved file---");
  // Open the same file again but this time for reading 
  File readFile = SD.open("data.txt");

  if(readFile) {
    //Read the file byte by byte until the end
    while(readFile.available()) {
      Serial.write(readFile.read()); // for printing the data to  the serial monitor 
    } 
    //close the file 
    readFile.close();
    Serial.println("Completed reading");
  } else {
    Serial.println("could not open data.txt to read");
  }
}

void loop() {
  // put your main code here, to run repeatedly:

}
