// ================= CẤU HÌNH BLYNK =================
/* Nhớ điền ID của bạn vào dòng dưới */
#define BLYNK_TEMPLATE_ID   "TMPL6wVjZ6eT2" 
#define BLYNK_TEMPLATE_NAME "Canh bao khi Gas"
#define BLYNK_AUTH_TOKEN    "R5ahGA-fqPQxcFP7pIECGeNgrgLdRPW4"

#define BLYNK_PRINT Serial
#include <WiFi.h>
#include <BlynkSimpleEsp32.h>

// Thông tin WiFi
char ssid[] = "U-Living";
char pass[] = "0909825358";

// Cấu hình chân
#define MQ2_PIN 34
#define BUZZER_PIN 21
#define GAS_THRESHOLD 1000 

BlynkTimer timer; 

int systemState = 1; 

BLYNK_WRITE(V2) {
  systemState = param.asInt(); 
  
  if (systemState == 1) {
    Serial.println(">> LENH TU APP: BAT HE THONG");
  } else {
    Serial.println(">> LENH TU APP: DA TAT HE THONG");
    digitalWrite(BUZZER_PIN, LOW); 
  }
}

// --- Hàm xử lí
void myTimerEvent()
{
  // Chỉ xử lý khi hệ thống đang BẬT (systemState == 1)
  if (systemState == 1) 
  {
    int gasValue = analogRead(MQ2_PIN);
    int buzzerStatus = 0;

    // Logic báo động cũ
    if (gasValue > GAS_THRESHOLD) {
      digitalWrite(BUZZER_PIN, HIGH);
      buzzerStatus = 1;
    } else {
      digitalWrite(BUZZER_PIN, LOW);
      buzzerStatus = 0;
    }

    // Gửi dữ liệu lên App
    Blynk.virtualWrite(V0, gasValue);
    Blynk.virtualWrite(V1, buzzerStatus);
    
    Serial.print("[ON] Gas: ");
    Serial.print(gasValue);
    Serial.println(buzzerStatus ? " - CANH BAO!" : " - Binh thuong");
  }
  else 
  {
    // Khi hệ thống TẮT
    // Gửi số 0 về app để biết là đang không đo
    Blynk.virtualWrite(V0, 0); 
    Blynk.virtualWrite(V1, 0);
    Serial.println("[OFF] He thong dang ngu...");
  }
}

// --- HÀM ĐỒNG BỘ TRẠNG THÁI KHI MẤT ĐIỆN ---

BLYNK_CONNECTED() {
  Blynk.syncVirtual(V2);
}

void setup()
{
  Serial.begin(9600);

  pinMode(MQ2_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
  timer.setInterval(1000L, myTimerEvent);
}

void loop()
{
  Blynk.run();
  timer.run();
}