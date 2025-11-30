#include <Servo.h>            //加载文件库
int degree = 120;
int pos = 0;
Servo myservo;
#define pin_myservo 9             //1号舵机信号引脚为9

#define step 5
#define dir 6
#define en 7
#define pulses 20000   //计算得到单程10cm
#define delay_us 1000   //速度为1cm/s

void setup() {

//mg996r
  // 将舵机信号引脚与Servo对象绑定
  myservo.attach(pin_myservo);  

//丝杆
  pinMode(step,OUTPUT);
  pinMode(dir,OUTPUT);
  pinMode(en,OUTPUT);
  digitalWrite(en,LOW);
}


void loop() {  
////mg996r
//  while(1){
//  // 将舵机旋转到120°
//  myservo.write(120);            // 设置舵机角度为120°
//  delay(1500);                 
//
//  // 将舵机旋转到0°
//  myservo.write(0);              // 设置舵机角度为0°
//  delay(700);                 
//  }
//  // 循环运动

      

//丝杆
  digitalWrite(dir,HIGH);
  delay(100);  //一个短暂延时，确保电机收到转向脉冲
  for(int i=1;i<=pulses;i++){
    digitalWrite(step,HIGH);
    delayMicroseconds(delay_us);
    digitalWrite(step,LOW);
    delayMicroseconds(delay_us);
  }
  delay(1000);
//转向
  digitalWrite(dir,LOW);
  delay(100);
  for(int i=1;i<=pulses;i++){
    digitalWrite(step,HIGH);
    delayMicroseconds(delay_us);
    digitalWrite(step,LOW);
    delayMicroseconds(delay_us);
  }
  delay(1000);


}
