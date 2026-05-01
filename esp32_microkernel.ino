#include "kernel.h"
#include "power_manager.h"
#include "driver_dht.h"
#include "driver_ina219.h"
#include "scheduler.h"
#include "logger.h"

void setup() {
  // Extra delay for board stabilization
  delay(5000);

  Serial.begin(115200);
  delay(1000);

  LOG_INFO("=== ESP32 Microkernel Booting ===");

  // Initialize kernel subsystems in order
  kernel_init();
  power_manager_init();
  driver_dht_init();
  driver_ina219_init();

  // Register tasks with cooperative scheduler
  scheduler_register_task("SensorRead",  task_sensor_read,   SENSOR_INTERVAL_MS);
  scheduler_register_task("PowerReport", task_power_report,  POWER_INTERVAL_MS);
  scheduler_register_task("SleepDecide", task_sleep_manager, SLEEP_CHECK_MS);

  ina219_set_state(STATE_IDLE);

  LOG_INFO("=== Kernel Ready. Entering scheduler loop ===");
}

void loop() {
  scheduler_run();
}