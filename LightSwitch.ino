#include <Stepper.h>

int ledPin = 3;
int microphonePin = A0;
int state = 0;
int exitLoop = 0;

Stepper myStepper = Stepper(2048, 8, 10, 9, 11);


void setup() {
  Serial.begin(9600);
  pinMode(ledPin, OUTPUT);
  pinMode(microphonePin, INPUT);
}

void loop() {
  state = digitalRead(microphonePin);
  long originalTime = 0;
  exitLoop = 0;
  if(state == HIGH) {
    Serial.println("first sound heard");
    delay(250);
    originalTime = millis();
    while((millis() - originalTime) < 3000 && exitLoop == 0) {
      state = digitalRead(microphonePin);
      if(state == HIGH) {
        exitLoop = 1;
        myStepper.setSpeed(10);
        myStepper.step(298);
        delay(1000);

        // Rotate CCW
        myStepper.setSpeed(10);
        myStepper.step(-170);
        delay(1000);
      }
    }
    Serial.println("out of the LOOPPPPPPPPPPPPPPPPPPPPPPPPPP");

  }
}
