void topic_generator(const String& did) {
  //////////////subscribe topics /////////////////

  ATC = "/" + did + "/ATC";
  T_SET = "/" + did + "/T_SET";
  ATC_AT = "/" + did + "/ATC_AT";
  CAL = "/" + did + "/CAL";
  CAL_MODE = "/" + did + "/CAL_MODE";


  B_1 = "/" + did + "/B_1";
  B_2 = "/" + did + "/B_2";
  B_3 = "/" + did + "/B_3";
  B_4 = "/" + did + "/B_4";
  B_5 = "/" + did + "/B_5";

  maxMV1 = "/" + did + "/maxMV1";
  maxMV2 = "/" + did + "/maxMV2";
  maxMV3 = "/" + did + "/maxMV3";
  maxMV4 = "/" + did + "/maxMV4";
  maxMV5 = "/" + did + "/maxMV5";

  minMV1 = "/" + did + "/minMV1";
  minMV2 = "/" + did + "/minMV2";
  minMV3 = "/" + did + "/minMV3";
  minMV4 = "/" + did + "/minMV4";
  minMV5 = "/" + did + "/minMV5";
  ///////////////////// LOG TALE  ////////////////////////
  AUTO_LOG = "/" + did + "/AUTO_LOG";
  /////////////////////  LOG TALE ////////////////////////

  ///////////////subscribe Topics ///////////////////////




  ////////////////publish topic ///////////////////////
  RESET = "/" + did + "/RESET";
  PH_VAL = "/" + did + "/PH_VAL";
  TEMP_VAL = "/" + did + "/TEMP_VAL";
  MV_VAL = "/" + did + "/MV_VAL";
  BATTERY = "/" + did + "/BATTERY";
  SLOPE = "/" + did + "/SLOPE";
  OFFSET = "/" + did + "/OFFSET";


  MV_1 = "/" + did + "/MV_1";
  MV_2 = "/" + did + "/MV_2";
  MV_3 = "/" + did + "/MV_3";
  MV_4 = "/" + did + "/MV_4";
  MV_5 = "/" + did + "/MV_5";


  POST_VAL_1 = "/" + did + "/POST_VAL_1";
  POST_VAL_2 = "/" + did + "/POST_VAL_2";
  POST_VAL_3 = "/" + did + "/POST_VAL_3";
  POST_VAL_4 = "/" + did + "/POST_VAL_4";
  POST_VAL_5 = "/" + did + "/POST_VAL_5";


  VAL_1 = "/" + did + "/VAL_1";
  VAL_2 = "/" + did + "/VAL_2";
  VAL_3 = "/" + did + "/VAL_3";
  VAL_4 = "/" + did + "/VAL_4";
  VAL_5 = "/" + did + "/VAL_5";


  TEMP_VAL_1 = "/" + did + "/TEMP_VAL_1";
  TEMP_VAL_2 = "/" + did + "/TEMP_VAL_2";
  TEMP_VAL_3 = "/" + did + "/TEMP_VAL_3";
  TEMP_VAL_4 = "/" + did + "/TEMP_VAL_4";
  TEMP_VAL_5 = "/" + did + "/TEMP_VAL_5";


  SLOPE_1 = "/" + did + "/SLOPE_1";
  SLOPE_2 = "/" + did + "/SLOPE_2";
  SLOPE_3 = "/" + did + "/SLOPE_3";
  SLOPE_4 = "/" + did + "/SLOPE_4";
  SLOPE_5 = "/" + did + "/SLOPE_5";

  //  MANUAL_CAL = " / " + did + " / MANUAL_CAL";
  //  AUTOLOG = " / " + did + " / AUTOLOG";

  /////////log table/////////////////////
  HOld = "/" + did + "/HOLD";
  // LOG_INTERVAL = "/" + did + "/LOG_INTERVAL";
  // LOG = "/" + did + "/LOG";


  LOG_MODE = "/" + did + "/LOG_MODE";
  LOG_DATA = "/" + did + "/LOG_DATA";
  LOG_MS = "/" + did + "/LOG_MS";
  CAL_LOG = "/" + did + "/CAL_LOG";



  //////////////log table end///////////

  //  Serial.println(path_count);
  //  Serial.println(path_speed);
  //  Serial.println(path_idle);
  //  Serial.println(path_backup);
  //  Serial.println(path_actions);
  //  Serial.println(backup_did);
  //  Serial.println(backup_count);
  //  Serial.println(backup_speed);
  //  Serial.println(backup_idle);
}
