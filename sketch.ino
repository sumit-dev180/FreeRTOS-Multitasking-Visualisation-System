#include <Arduino.h>

// Pins define kar rahe hain
#define LED1_PIN 2
#define LED2_PIN 4

// Task Handles
TaskHandle_t Task1Handle;
TaskHandle_t Task2Handle;
TaskHandle_t Task3Handle;

// Task 1: LED 1 ko har 500ms par toggle karega
void Task1_LED(void *pvParameters) {
  pinMode(LED1_PIN, OUTPUT);
  for (;;) {
    digitalWrite(LED1_PIN, !digitalRead(LED1_PIN)); // LED state change
    vTaskDelay(pdMS_TO_TICKS(500)); // 500 ms wait (non-blocking)
  }
}

// Task 2: LED 2 ko har 1 second (1000ms) par toggle karega
void Task2_Status(void *pvParameters) {
  pinMode(LED2_PIN, OUTPUT);
  for (;;) {
    digitalWrite(LED2_PIN, !digitalRead(LED2_PIN)); // LED state change
    vTaskDelay(pdMS_TO_TICKS(1000)); // 1000 ms wait
  }
}

// Task 3: Har 2 second (2000ms) par Serial Monitor par message print karega
void Task3_Monitor(void *pvParameters) {
  int counter = 1;
  for (;;) {
    Serial.print("Task 3: System is running | Count: ");
    Serial.println(counter++);
    vTaskDelay(pdMS_TO_TICKS(2000)); // 2000 ms wait
  }
}

void setup() {
  Serial.begin(115200);
  delay(1000); // Serial monitor ready hone ke liye thoda wait
  Serial.println("--- FreeRTOS Multitasking System Started ---");

  // Teeno FreeRTOS tasks create kar rahe hain
  xTaskCreate(Task1_LED, "LED Task", 1024, NULL, 2, &Task1Handle);       // Priority 2
  xTaskCreate(Task2_Status, "Status Task", 1024, NULL, 1, &Task2Handle); // Priority 1
  xTaskCreate(Task3_Monitor, "Monitor Task", 2048, NULL, 1, &Task3Handle); // Priority 1
  
  // Note: ESP32 Arduino me FreeRTOS scheduler automatically start ho jata hai
}

void loop() {
  // Super-loop khali rahega kyunki saara kaam FreeRTOS tasks kar rahe hain
}
