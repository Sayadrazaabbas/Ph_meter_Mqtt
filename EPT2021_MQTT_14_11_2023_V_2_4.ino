#include "source.h"
long interval = 120000;

void side_button_init() {
  pinMode(19, INPUT);
  pinMode(14, INPUT);
  pinMode(4, INPUT);
  pinMode(13, INPUT);
  pinMode(26, OUTPUT);
  pinMode(25, OUTPUT);
  pinMode(15, INPUT);
  pinMode(34, INPUT_PULLDOWN);
  pinMode(18, OUTPUT);
  pinMode(19, INPUT);
  OTA_BUTTON = digitalRead(14);
  delay(250);
  OTA_BUTTON = digitalRead(14);
  digitalWrite(18, LOW);
  digitalWrite(25, HIGH);
  digitalWrite(26, HIGH);
}
void IRAM_ATTR isr() {
  if (manual_cal_mode == 0) {
    log_button_flag = 1;
  }
}

void isr_routines() {
  attachInterrupt(digitalPinToInterrupt(14), isr, FALLING);  //
}

void ota_init() {
  setup_ota_server();
  ota_server.begin();
}
void button_check() {
  int ok = digitalRead(14);
  int up = digitalRead(19);
  int dn = digitalRead(4);
  //  if (ok == 1) {
  //    probe_options_flag = 0;
  //    if (manual_cal_mode == 0) {
  //      Serial.println("entered isr OK Buuton");
  //      log_button_flag = 1;
  //    }
  //  }
  if (up == 1) {
    if (manual_cal_mode == 0) {
      Serial.println("entered isr2 UP Buuton");
      if (probe_options_flag == 1) {
        probe_options_flag = 0;
      } else if (probe_options_flag == 0) {
        probe_options_flag = 1;
      }
      buz_flag = 1;
    }
  }
  if (dn == 1) {
    probe_options_flag = 0;
    if (manual_calibration_flag == 1) {
      manual_cal_mode = 1;
      buz_flag = 1;
    }
  }
}

void probe_options() {
  if (probe_options_flag == 1) {
    probe_display();
    counter = counter + 1;
    if (counter > 5000) {
      probe_options_flag = 0;
    }
  }
}

void pH_main() {
  Serial.print("log_mode = ");
  Serial.print(log_Mode);
  displays();
  if (log_Mode == 1) log_on_stable();
  if (log_Mode == 3) log_on_interval();
  // if (log_Mode == 0 || log_Mode == 1 || log_Mode == 2) displays();
  // else if (log_Mode == 3) /*log_mode_disp();*/ displays();
  manual_cal_mode = 0;
  if (log_button_flag == 1) log_on_button();

  pH_read = pH_update();
  hold();
  // Serial.println(" ph main ");
  // Serial.println("pH_read=" + String(pH_read));
  room_temp();
  mV_update();
  if (currentMillis - previous > interval) {
    previous = currentMillis;  ////////////////////////////////////////////////////////////////////////////////
    battery();
  }
}

void EEPROM_reader() {
  read_buffer_EEPROM();
  read_phcal_EEPROM();
  readCoeffFromEEPROM();
  read_slopes();
  read_ip_did();
}

void wifi() {
  Serial.print("Reading Wifi EEPROM");
  read_wifi_eeprom();
  check_wifi_config();
  Serial.print("Cheking Wifi Configuration");
  connect_wifi();
  Serial.print("connecting To Wifi");
  setup_wifi_check();
}

void setup_wifi_check() {
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("Connection Status Positive");
    digitalWrite(26, HIGH);
    WIFI_FLAG = 1;
    fb_init = 1;
    //    firebase_initialization();
  } else {
    Serial.println("Wi-Fi Not Connected");
    WIFI_FLAG = 0;
  }
}

void led() {
  if (WiFi.status() != WL_CONNECTED) digitalWrite(26, LOW);
  else digitalWrite(26, HIGH);
}

void low_battery_trigger() {
  if (y < 25 && relay_test == 0) {
    relay_test = 1;
    digitalWrite(18, LOW);
    starter = millis();
    battery_warning();
  }
}

void charging_cycle() {
  if (starter != 0 && millis() > (starter + 1200000)) {
    digitalWrite(18, HIGH);
    relay_test = 0;
    starter = 0;
  }
}

void jason_send() {
  // String runningdisp;
  // jsonDoc["TIMER_RESET"] = "1";
  // serializeJson(jsonDoc, runningdisp);
  // Serial2.println(runningdisp);
}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////FUNCTIONS  END /////////////////////////////////
///////////////////////////////////////////////////////////////////////////////

void setup() {
  Serial.begin(115200);
  EEPROM.begin(600);
  uint8_t magic;
  EEPROM.get(EEPROM_MAGIC_ADDR, magic);

  if (magic != EEPROM_MAGIC) {
    Serial.println("EEPROM NOT INITIALIZED");
    esid = "";
    epass = "";
    // device_id = "PH_METER_001";
    mqtt_server = "";
    manual_calibration_flag = 0;
    EEPROM.put(EEPROM_MAGIC_ADDR, EEPROM_MAGIC);
    EEPROM.commit();
  }

  ads_config();        // External ADC Initialization
  display_init();      // Initialize OLED I2C
  side_button_init();  // Activate side buttons
  EEPROM_reader();     // Receive values saved in EEPROM
  Serial.println("void setup entered_2");
  wifi();  // Setup Wi-Fi from EEPROM and trigger flags (WiFi, Firebase)
  Serial.println("void setup entered_3");
  mqtt_setup();
  pH_update();         // pH Sensor Initialization
  room_temp();         // Temperature Sensor Initialization
  mV_update();         // mV Value Initialization
  displays();          // OLED Display UI Initialization
  setup_ota_server();  // OTA Server Initialization
  battery();           // Battery Indicator Function (Called once to avoid buffer overflow)
  isr_routines();      // Interrupt Routines for button calls
  topic_generator(did);
  Subscriptions();
  client.publish(RESET.c_str(), "1");
  delay(100);
  client.publish(RESET.c_str(), "0");
  client.publish("/METER/ID", did.c_str());
}

void loop() {
  if (!client.connected()) {
    reconnect();
  }
  client.loop();
  currentMillis = millis();
  currentMillis_pH = millis();
  if (start_ph_cal == 0) {
    if (millis() - relayinit_timer > 1200000) {
      low_battery_trigger();  // 25% detect-trigger relay-start timer
      charging_cycle();       // 20-min charging
    }
    led();                 // Indicator LEDs for power and Wi-Fi
    cal_button_check();    // Calibration Button Check
    manual_calibration();  // Button Calibration
    pH_main();             // Tab Calibration/pH-Temp-mV-Battery Reading Mode
    probe_options();       // Probe Display Screen
    button_check();
  }
  while (start_ph_cal == 1) {
    client.loop();
    phCalRoutine();
    cal_curve();
    cal_data();
  }
}
