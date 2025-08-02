// // 
// #include <freertos/FreeRTOS.h>
// #include <freertos/task.h>
// #include <freertos/semphr.h>
// #include "driver/gpio.h" 
// #include <Arduino.h>
// #define LED_PIN GPIO_NUM_2
// volatile bool led = false;
// SemaphoreHandle_t mutex;
// void arduinoTask1(void *pvParameter) ;
// void arduinoTask2(void *pvParameter) ;
// void arduinoTask3(void *pvParameter) ;
// void onTimer();
// void f1() {
//     // Set WiFi to station mode and disconnect from an AP if it was previously connected
//     pinMode(LED_PIN, GPIO_MODE_OUTPUT); // поставили на выввод
//     mutex = xSemaphoreCreateMutex();
//     hw_timer_t *timer = timerBegin(0,80, true); // оперделяем таймер 0 - номер таймера, 80 - предделитель (80000 - частота делим на 80 по итогу 1 мкс -такт таймера)
//     timerAttachInterrupt(timer, onTimer, true); // вешаем коллбэк
//     timerAlarmWrite(timer, 300000, true); // устанавливаем значение при котором вызывается прерывание
//     timerAlarmEnable(timer); // разрешаем прерывания
//     xTaskCreate(arduinoTask1, "arduino_task1", 2048, NULL, 2, NULL);
//     xTaskCreate(arduinoTask2, "arduino_task2", 2048, NULL, 3, NULL);
//     xTaskCreate(arduinoTask3, "arduino_task3", 2048, NULL, 5, NULL);
// }

// void f2() {}


// void arduinoTask1(void *pvParameter) {
//     while (1){
//         xSemaphoreTake(mutex, portMAX_DELAY);
//         printf("Running task 1 )\n");
//         xSemaphoreGive(mutex);
//         vTaskDelay(2000 / portTICK_PERIOD_MS );
//     }
// }

// void arduinoTask2(void *pvParameter) {
//     while (1){
//         xSemaphoreTake(mutex, portMAX_DELAY);
//         printf("Running task 2 )\n");
//         xSemaphoreGive(mutex);
//         vTaskDelay(2000 / portTICK_PERIOD_MS );
//     }
// }

// void arduinoTask3(void *pvParameter) {
//     while (1){
//         xSemaphoreTake(mutex, portMAX_DELAY);
//         printf("Running task 3 )\n");
//         xSemaphoreGive(mutex);
//         vTaskDelay(2000 / portTICK_PERIOD_MS );
//     }
// }
// void onTimer (){ // коллбэк
//     if(led){
        
//         digitalWrite(LED_PIN, LOW);
//         led = false;
//     }else if (!led){
//         digitalWrite(LED_PIN, HIGH);
//         led = true;
//     }
// }
