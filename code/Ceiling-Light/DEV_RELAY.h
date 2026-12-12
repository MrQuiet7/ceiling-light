struct DEV_RELAY : Service::Switch { 
  int ledPin;                                      
  SpanCharacteristic *power;                    

  
  DEV_RELAY(int ledPin) : Service::Switch(){

    power=new Characteristic::On();                 
    this->ledPin=ledPin;                            
    pinMode(ledPin, OUTPUT);
    digitalWrite(ledPin, HIGH);                     
    
  } 

  boolean update(){            

    digitalWrite(ledPin,power->getNewVal());        

    return(true);                                  
  }
};