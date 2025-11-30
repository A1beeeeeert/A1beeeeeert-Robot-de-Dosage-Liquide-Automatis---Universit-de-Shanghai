#include <Servo.h>            //加载文件库
int pos = 0;
Servo myservo;

#define pin_myservo 9      //1号舵机信号引脚为9

#define switchPin1 2     //1号舵机的控制按键引脚为2
#define switchPin2 3     //丝杆的控制按键引脚为3

#define step 5
#define dir 6
#define en 7

#define pulses 20000   //计算得到单程10cm
#define delay_us 1000   //速度为1cm/s


//函数声明
void servo_0_120();
void sigan_one_time();

void setup()
{
  myservo.attach(pin_myservo, 500, 2500);          //修正脉冲宽度

  pinMode(step,OUTPUT);
  pinMode(dir,OUTPUT);
  pinMode(en,OUTPUT);
  digitalWrite(en,LOW);

  pinMode(switchPin1, INPUT_PULLUP);
  pinMode(switchPin2, INPUT_PULLUP);
}


  //对于180度舵机，可以控制角度
  //对于360舵机，只能控制速度，90不转，0度180度正反向速度最大

//舵机相关代码
void servo_0_120(){
  if(pos==0){
    for (pos = 0; pos <= 120; pos += 1) {       //pos+=1等价于pos=pos+1
         myservo.write(pos);
         delay(15);
    } 
  }
  else if(pos==120){
    for (pos = 120; pos >= 0; pos -= 1) {
        myservo.write(pos);
        delay(15);          
    }
  }

  
    for (pos = 0; pos <= 120; pos += 1) {       //pos+=1等价于pos=pos+1
    myservo.write(pos);
    delay(15);          
  }
  for (pos = 120; pos >= 0; pos -= 1) {
    myservo.write(pos);
    delay(15);          
  }

}

//丝杆相关代码
void sigan_one_time(){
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
 
void loop()
{
  //servo_0_120();

  delay(1000);
  sigan_one_time();

  //按键消抖
//
//  if (digitalRead(switchPin1) == LOW)
//  {
//    delay(10);
//    if (digitalRead(switchPin1) == LOW)servo_0_120();
//  }
//
//  if (digitalRead(switchPin2) == LOW)
//  {
//    delay(10);
//    if (digitalRead(switchPin2) == LOW)sigan_one_time();
//  }
  
}
