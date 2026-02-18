#include <Wire.h>
#include <LiquidCrystal.h>
#include <MPU6050.h>
#include <I2Cdev.h>

LiquidCrystal lcd(2, 3, 4, 5, 6, 7);
MPU6050 mpu;

int flexPins[4] = {A0, A1, A2, A3};  // Index, Middle, Ring, Pinky
int flexValues[4];
int16_t ax, ay, az, gx, gy, gz;

String lastGesture = "";
unsigned long lastUpdate = 0;

void setup() {
  Serial.begin(9600);
  Wire.begin();
  mpu.initialize();
  lcd.begin(16, 2);
  lcd.print("Gesture System");
  delay(1500);
  lcd.clear();
}

void loop() {
  readFlexSensors();
  readMPU();
  String gesture = detectGesture();

  if (gesture != lastGesture || millis() - lastUpdate > 3000) {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Gesture:");
    lcd.setCursor(0, 1);
    lcd.print(gesture);
    lastGesture = gesture;
    lastUpdate = millis();
  }

  delay(200);
}

void readFlexSensors() {
  for (int i = 0; i < 4; i++) {
    flexValues[i] = analogRead(flexPins[i]);
    Serial.print(flexValues[i]);
    Serial.print(" ");
  }
  Serial.println();
}

void readMPU() {
  mpu.getMotion6(&ax, &ay, &az, &gx, &gy, &gz);
}


String detectGesture() {
  if (ay > 15000){
    lcd.setCursor(0,1);
    lcd.print("Right");
    lcd.print("    ");
  }
  if (ay < -15000) {
    lcd.setCursor(0,1);
    lcd.print("Left");
    lcd.print("    ");
  }
  if (flexValues[1] > 895 && flexValues[2] > 897 && flexValues[3] >800)  {
    lcd.setCursor(0,1);
    lcd.print("You");
    lcd.print("    ");
  }
  if (flexValues[2] > 897) && flexValues[3] >800{
    lcd.setCursor(0,1);
    lcd.print("Peace");
    lcd.print("    ");
  }
  // if (flexValues[0] > 895 && flexValues[2] > 890 && flexValues[3] >800){
  //   lcd.setCursor(0,1);
  //   lcd.print("F*ck you!");
  //   lcd.print("    ");
  // }
   if (ay > 15000 && flexValues[2] > 897 && flexValues[3] >800){
    lcd.setCursor(0,1);
    lcd.print("Gun");
    lcd.print("     ");
  }
   if (ay>1000 && ax > 15000 && az>500)  {
    lcd.setCursor(0,1);
    lcd.print("I");
    lcd.print("       ");
  }
  return "Unknown";
}

// // Flex gesture definitions
// bool isAllFingersStraight() {
//   for (int i = 0; i < 4; i++) {
//     if (flexValues[i] < 750) return false;
//   }
//   return true;
// }

// bool onlyIndexBent() {
//   return (flexValues[0] > 803) ;
//        //  (flexValues[1] < 783 && flexValues[2] < 767 && flexValues[3] < 974);
// }

// bool indexMiddleBent() {
//   return (flexValues[0] > 803 && flexValues[1] > 732) ;
//         // (flexValues[2] < 767 && flexValues[3] < 974);
// }

// bool ringPinkyBent() {
//   return (flexValues[2] > 767 && flexValues[3] > 974) ;
        // (flexValues[0] < 799 && flexValues[1] < 732);
//}

// bool allFingersBent() {
//   for (int i = 0; i < 4; i++) {
//     if (flexValues[i] < 600) return false;
//   }
//   return true;
// }
