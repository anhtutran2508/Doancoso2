const int trig = 8; // Chân Trig HC-SR04
const int echo = 7; // Chân Echo HC-SR04

const int ledPin = 9;    // KHAI BÁO THÊM: Chân LED
const int buzzerPin = 6; // KHAI BÁO THÊM: Chân Buzzer

unsigned long thoigian; 
int khoangcach; 

#include <Wire.h> 
#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27,16,2); 

void setup()
{
  Serial.begin(9600); 
  pinMode(trig, OUTPUT); 
  pinMode(echo, INPUT); 
  
  // THÊM: Thiết lập chân LED và Buzzer là OUTPUT
  pinMode(ledPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);

  lcd.init(); 
  lcd.backlight(); 
  lcd.setCursor(1,0); 
  lcd.print("DO KHOANG CACH"); 
}

void loop()
{
  // Đo khoảng cách (Phần này giữ nguyên)
  digitalWrite(trig,0); 
  delayMicroseconds(2); 
  digitalWrite(trig,1); 
  delayMicroseconds(10); 
  digitalWrite(trig,0);

  thoigian = pulseIn (echo, HIGH);
  khoangcach = int(thoigian / 2 / 29.412); 

  // In lên Serial kết quả (Giữ nguyên)
  Serial.print("Khoảng cách: ");
  Serial.print(khoangcach);
  Serial.println("cm");
  
  // Hiển thị khoảng cách lên LCD (Giữ nguyên)
  lcd.setCursor(0,1);
  lcd.print("Don vi Cm:");
  lcd.setCursor(11,1);
  lcd.print(khoangcach);
  
  // Xóa ký tự thừa (Giữ nguyên)
  if (khoangcach < 10)
  {
    lcd.setCursor(12,1);
    lcd.print(" ");
  }
  
  if (khoangcach >= 10 && khoangcach < 100)
  {
    lcd.setCursor(13,1);
    lcd.print(" ");
  }
  
  // ===================================================
  // PHẦN CODE CẢNH BÁO MỚI
  // ===================================================
  
  if (khoangcach >= 4 && khoangcach <= 5) // Kiểm tra điều kiện 4cm đến 5cm
  {
    // Kích hoạt Cảnh báo
    digitalWrite(ledPin, HIGH);   // Bật LED
    digitalWrite(buzzerPin, HIGH); // Bật Buzzer
    
    // Hiển thị cảnh báo trên hàng 0 của LCD
    lcd.setCursor(1,0);
    lcd.print("** CANH BAO! **"); // Hiển thị thông báo trên hàng 0
  }
  else // Nếu khoảng cách ngoài phạm vi 4cm-5cm
  {
    // Tắt Cảnh báo
    digitalWrite(ledPin, LOW);    // Tắt LED
    digitalWrite(buzzerPin, LOW); // Tắt Buzzer
    
    // Trả lại thông báo bình thường trên hàng 0
    lcd.setCursor(1,0);
    lcd.print("DO KHOANG CACH"); // Trả lại thông báo ban đầu
  }

  delay(500); // Tốc độ cập nhật 0.5 giây

}
