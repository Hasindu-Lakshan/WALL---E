#include <Servo.h>

Servo servo1;  // create first servo object
Servo servo2;  // create second servo object
Servo servo3;
Servo servo4;
Servo servo5;
Servo servo6;

void setup() {
  servo1.attach(11);   // Servo 1 connected to D9 head left start -- 0 , end -- 130
  servo2.attach(10);  // Servo 2 connected to D10 hade right 130 -- 0
  servo3.attach(9); // arm down 0 - up 120
  servo4.attach(6); // finger start(70) -- end (0)
  servo5.attach(5); // neck start -- 35,middel --80, end -- 115
  servo6.attach(3); // eare 0-130
}

void loop() {
  servo6.write(0);
  servo1.write(0);
  servo2.write(130);
  servo3.write(120);
  servo4.write(70);
  servo5.write(80);
  servo6.write(0);
  delay(2000);
  servo6.write(130);
  delay(500);
  servo6.write(0);
  delay(3000);

  servo1.write(130);
  servo2.write(0);
  delay(1000);
  servo6.write(130);
  delay(1000);
  servo6.write(0);
  servo1.write(0);
  servo2.write(130);
  delay(3000);

  for(int i = 80; i <= 115; ++i){
     servo5.write(i);
     delay(40);
   }//11900
  servo1.write(130);
  servo2.write(0);

  servo6.write(130);
  delay(1000);
  servo6.write(0);
  servo1.write(0);
  servo2.write(130);
  delay(1000);
  servo3.write(0);
  delay(2000);
  servo4.write(70);
  delay(500);
  servo4.write(0);
  delay(500);
  servo4.write(70);
  delay(500);
  servo4.write(0);
  delay(500);
  servo4.write(70);//6000
  for(int i = 0; i <= 120; ++i){
    servo3.write(i);
    delay(30);
  }//3600
  delay(3000);
  for(int i = 115; i >= 80; --i){
    servo5.write(i);
    delay(40);
  }//1400
  for(int i = 80; i >= 35; --i){
     servo5.write(i);
     delay(40);
   }//1400
   delay(1000);
   servo6.write(130);
   delay(2000);
   servo1.write(130);
   servo2.write(0);
   delay(1000);
   servo1.write(0);
  servo2.write(130);//4000
  for(int i = 35; i <= 80; ++i){
    servo5.write(i);
    delay(40);
  }//5400
  servo6.write(130);
  servo1.write(0);
  servo2.write(130);
  delay(3000);
  //3000



  
  // delay(5000);
  // servo5.write(35);
  // for(int i = 80; i >= 35; --i){
  //   servo5.write(i);
  //   delay(40);
  // }
  // delay(1000);
  // for(int i = 35; i <= 80; ++i){
  //   servo5.write(i);
  //   delay(40);
  // }
  // delay(1000);
  // delay(2000);
  // for(int i = 80; i <= 115; ++i){
  //   servo5.write(i);
  //   delay(40);
  // }
  // delay(3000);
  // for(int i = 115; i >= 80; --i){
  //   servo5.write(i);
  //   delay(40);
  // }
  // delay(2000);
  
  
//   servo1.write(90);
//   servo2.write(0);
//   servo5.write(45);
//   servo6.write()
//   delay(3000);
//   for(int i = 45; i >= 0 ; --i){
//     servo5.write(i);
//     delay(20);
//   }
//   for(int i= 0; i <= 90; i++){
//     for(int j= 90; j >= 0 ; j--){
//       servo1.write(j);
//       servo2.write(i);
//       delay(20);
//       break;
//     }
//   }
//   delay(2000);
//   for(int i= 0; i <= 90; i++){
//     for(int j= 90; j >= 0 ; j--){
//       servo1.write(i);
//       servo2.write(j);
//       delay(20);
//       break;
//     }
//   }
//   delay(1000);
//   for(int i= 0; i <= 90; i++){
//       servo3.write(i);
//       delay(20);
//     }
  
//     servo4.write(90);
//     delay(1500);
//     servo4.write(0);
//     delay(1500);

//   for(int i= 90; i >= 0; --i){
//       servo3.write(i);
//       delay(20);
//     }
//   for(int j= 0; j <=90 ; j++){
//       servo3.write(j);
//       delay(20);
//     }
//   for(int i= 90; i >= 45; --i){
//       servo3.write(i);
//       delay(20);
//     }
//     servo1.write(90);
//   servo2.write(0);
//   servo5.write(45);
//   servo3.write(0); // arm
//   servo4.write(0);
//   //for(int i= 45; i >= 0; i--){
//     //servo1.write(i);
//    // servo2.write(i);
//     //delay(30);
//  // }
 }
  
  