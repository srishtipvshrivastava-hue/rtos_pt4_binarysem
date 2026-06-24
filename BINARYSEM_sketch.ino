//-----------------wokvicode in c++ using nucleo c031c6

#include <stdio.h>
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"

// Semaphore Handle
SemaphoreHandle_t xBinarySemaphore = NULL;

//declarations
void StartTask1(void *argument); // Low Priority Task (LPT)
void StartTask2(void *argument); // Medium Priority Task (MPT)
void StartTask3(void *argument); // High Priority Task (HPT)

void setup() {
  Serial.begin(115200);
  while (!Serial) { ; } 

  // Create the semaphore
  xBinarySemaphore = xSemaphoreCreateBinary();
  if (xBinarySemaphore == NULL) {
    for(;;);
  }
  // A binary semaphore starts empty
  xSemaphoreGive(xBinarySemaphore);

  // Create 3 Tasks with Low, Med, High priorities
  xTaskCreate(StartTask1, "Task1", 128, NULL, 1, NULL); // LPT (Priority 1)
  xTaskCreate(StartTask2, "Task2", 128, NULL, 2, NULL); // MPT (Priority 2)
  xTaskCreate(StartTask3, "Task3", 128, NULL, 3, NULL); // HPT (Priority 3)

  vTaskStartScheduler();
}

void loop() {
  // Empty
}

void StartTask1(void *argument) {
    volatile uint32_t wait;
    vTaskDelay(pdMS_TO_TICKS(100));

    for(;;) {
        Serial.println("LPT acquiring semaphore");
        if (xSemaphoreTake(xBinarySemaphore, portMAX_DELAY) == pdPASS) {
            Serial.println("lpt acquired semaphore");

            // Simulated heavy work workload while HOLDING the semaphore
            Serial.println("lpt holding semaphore ");
            wait = 50000000; 
            while (wait--); 
            Serial.println("lpt releasing semaphore.");
            xSemaphoreGive(xBinarySemaphore);
        }
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

void StartTask2(void *argument) {
    vTaskDelay(pdMS_TO_TICKS(200));
    for(;;) {
      Serial.println("mpt acquiring sempahore");
        if (xSemaphoreTake(xBinarySemaphore, portMAX_DELAY) == pdPASS) {
            Serial.println("mpt acquired semaphore");
            xSemaphoreGive(xBinarySemaphore);
            Serial.println("mpt released semaphore");
            vTaskDelay(pdMS_TO_TICKS(200));
        }
        
    }
}

void StartTask3(void *argument) {
    for(;;) {
        Serial.println("inside hpt");
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}
