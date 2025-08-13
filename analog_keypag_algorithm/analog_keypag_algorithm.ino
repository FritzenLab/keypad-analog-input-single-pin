#define analogpin D1

double returnedValue= 0;
double calculatedValue= 0;
double oldReturnedValue= 0;
long readingTime= 0;
long timePrint= 0;
double lowerlimit= 50;
double upperlimit= 3200;
double currentReading= 0;
double fourthadc= 0;
double thirdadc= 0;
double secondadc= 0;
double currentadc= 0;
double lastValue= 0;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  analogReadResolution(12);
}

void loop() {
  // put your main code here, to run repeatedly:
  returnedValue= readAndAverage();
  useValue(returnedValue);
}

int readAndAverage(){

  if(millis() - readingTime > 20){
    readingTime= millis();
    

    currentReading= analogRead(analogpin);
    if(currentReading >= lowerlimit && currentReading <= upperlimit){
      // Shift older values
      fourthadc = thirdadc;
      thirdadc  = secondadc;
      secondadc = currentadc;
      currentadc = currentReading;

      // Find smallest
      int minVal = currentadc;
      if (secondadc < minVal) minVal = secondadc;
      if (thirdadc  < minVal) minVal = thirdadc;
      if (fourthadc < minVal) minVal = fourthadc;

      // Sum all four readings
      int sum = currentadc + secondadc + thirdadc + fourthadc;

      // Remove smallest and largest
      sum -= minVal;
      //sum -= maxVal;

      // Average the three
      calculatedValue = sum / 3;
      return calculatedValue;
            
    }    
  }
  
}

void useValue(int returnedValue){
  if(millis() - timePrint > 300){
    timePrint= millis();
    // when the value is neither max nor min and is also new
    if(returnedValue >= lowerlimit && returnedValue <= upperlimit && oldReturnedValue != returnedValue){
      // when the value is not the same as before
      //if(((returnedValue >= (oldReturnedValue * 1.05)) || (returnedValue <= (oldReturnedValue * 0.95))) && returnedValue != 400){
      if(returnedValue != 400){ 
        Serial.println(returnedValue);
        oldReturnedValue= returnedValue;
      }
    }
  }
  

}