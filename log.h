void log_on_stable() {
  Serial.println(" >> log_on_Stable");
  if (hodl == 1 && !is_stable_logged) {
    float phValue = pH_update();
    float tempValue = room_temp();
    snprintf(log_data, sizeof(log_data), "%.2f/%.2f", phValue, tempValue);
    client.publish(LOG_DATA.c_str(), log_data);
    is_stable_logged = true;
  }
  if (hodl == 0) {
    is_stable_logged = false;
  }
}




void log_on_interval() {
  unsigned long currentMillis = millis();
  unsigned long elapsed = currentMillis - lastLogTime;

  // Calculate remaining time in milliseconds
  long remainingMs = log_Ms - elapsed;
  if (remainingMs < 0) remainingMs = 0;

  // Convert remaining time to seconds
  float remainingSec = remainingMs / 1000.0;

  // Print countdown
  Serial.print(" >> Next log in: ");
  Serial.print(remainingSec, 1);  // one decimal place
  Serial.println(" sec");

  // Check if log_Ms is valid before proceeding
  if (log_Ms > 0 && elapsed >= log_Ms) {
    lastLogTime = currentMillis;  // reset timer

    float phValue = pH_update();
    float tempValue = room_temp();

    snprintf(log_data, sizeof(log_data), "%.2f/%.2f", phValue, tempValue);
    client.publish(LOG_DATA.c_str(), log_data);
  }
}




void log_on_button() {
  // Log only when log mode is set to 3
  if (log_Mode == 2) {
    Serial.println(">> log_on_button");
    // Trigger only once when button is pressed
      float phValue = pH_update();
      float tempValue = room_temp();
      snprintf(log_data, sizeof(log_data), "%.2f/%.2f", phValue, tempValue);
      client.publish(LOG_DATA.c_str(), log_data);
      Serial.print("Published (Button): ");
      Serial.println(log_data);
      buz_flag = 1;   // optional buzzer feedback
  }
  // Reset after action is complete
  log_button_flag = 0;
}
