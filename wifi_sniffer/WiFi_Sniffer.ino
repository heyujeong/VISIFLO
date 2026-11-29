/*
  Copyright 2017 Andreas Spiess

  Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated documentation files (the "Software"),
  to deal in the Software without restriction, including without limitation the rights to use, copy, modify, merge, publish, distribute, sublicense,
  and/or sell copies of the Software, and to permit persons to whom the Software is furnished to do so, subject to the following conditions:

  The above copyright notice and this permission notice shall be included in all copies or substantial portions of the Software.

  THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
  MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE
  FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION
  WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.

  This software is based on the work of Ray Burnette: https://www.hackster.io/rayburne/esp8266-mini-sniff-f6b93a
*/

#include <ESP8266WiFi.h>
#include <ArduinoJson.h>
#include "credentials.h"
#include <set>
#include <string>
#include "./functions.h"
#include "./mqtt.h"

#define disable 0
#define enable  1
#define SENDTIME 30000
#define MAXDEVICES 60
#define JBUFFER 15+ (MAXDEVICES * 40)
#define PURGETIME 180000
#define MINRSSI -80

#define SCANNER "S00-80"

// uint8_t channel = 1;
unsigned int channel = 1;
int clients_known_count_old, aps_known_count_old;
unsigned long sendEntry, deleteEntry;
char jsonString[JBUFFER];
unsigned long epoch;

String device[MAXDEVICES];
int nbrDevices = 0;
int usedChannels[15];



StaticJsonDocument<JBUFFER>  jsonBuffer;

void setup() {
  Serial.begin(115200);

  ntp_time(&epoch);
  epoch = epoch + 3600 * 9;     // convert UTC(GMT) to KST
  delay(1000);

  wifi_set_opmode(STATION_MODE);            // Promiscuous works only with station mode
  wifi_set_channel(channel);
  wifi_promiscuous_enable(disable);
  wifi_set_promiscuous_rx_cb(promisc_cb);   // Set up promiscuous callback
  wifi_promiscuous_enable(enable);

  Serial.println("WiFi Sniffing is started.");
}


void loop() {
  
  channel = 1;        // channel = 1 unless specific range monitoring is intended.
  
  boolean sendMQTT = false;
  wifi_set_channel(channel);
  while (true) {
    nothing_new++;                          // Array is not finite, check bounds and adjust if required
    if (nothing_new > 500) {                // monitor channel for 200 ms (minimum)
      nothing_new = 0;
      channel++;
      if (channel > 13) break;             // Only scan channels 1 to 13
      wifi_set_channel(channel);
    }
    
    
    delay(1);  // critical processing timeslice for NONOS SDK! No delay(0) yield()

    if (clients_known_count > clients_known_count_old) {
      clients_known_count_old = clients_known_count;
      sendMQTT = true;
    }
    if (aps_known_count > aps_known_count_old) {
      aps_known_count_old = aps_known_count;
      sendMQTT = true;
    }
    if (millis() - sendEntry > SENDTIME) {
      sendEntry = millis();
      sendMQTT = true;
    }
  }
  purgeDevice();
//  showDevices();
//  delay(50);
  
  if (sendMQTT) {
    showDevices();
    sendDevices();
    delay(50);
  }
}


void connectToWiFi() {
  delay(10);
  // We start by connecting to a WiFi network
  Serial.println();
  Serial.print("Connecting to ");
  Serial.println(mySSID);

  WiFi.mode(WIFI_STA);
  WiFi.begin(mySSID, myPASSWORD);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("");
  Serial.println("WiFi connected");
  Serial.println("IP address: ");
  Serial.println(WiFi.localIP());
}

void purgeDevice() {
  for (int u = 0; u < clients_known_count; u++) {
    if ((millis() - clients_known[u].lastDiscoveredTime) > PURGETIME) {
      Serial.print("\npurge Client : " );
      Serial.println(u);
      for (int i = u; i < clients_known_count; i++) memcpy(&clients_known[i], &clients_known[i + 1], sizeof(clients_known[i]));
      clients_known_count--;
      break;
    }
  }
  for (int u = 0; u < aps_known_count; u++) {
    if ((millis() - aps_known[u].lastDiscoveredTime) > PURGETIME) {
      Serial.print("\npurge Beacon :" );
      Serial.println(u);
      for (int i = u; i < aps_known_count; i++) memcpy(&aps_known[i], &aps_known[i + 1], sizeof(aps_known[i]));
      aps_known_count--;
      break;
    }
  }
}


void showDevices() {
  Serial.println("");
  Serial.print("-------------------");
  print_time(epoch + millis()/1000);
//  Serial.printf("%4d Devices.\n",aps_known_count); // show count
//  Serial.printf("%4d Clients.\n", clients_known_count); // show count

  // show Beacons
//  for (int u = 0; u < aps_known_count; u++) {
//    Serial.printf( "%4d ",u); // Show beacon number
//    Serial.print("B ");
//    Serial.print(formatMac1(aps_known[u].bssid));
//    Serial.print(" RSSI ");
//    Serial.print(aps_known[u].rssi);
//    Serial.print(" channel ");
//    Serial.println(aps_known[u].channel);
//  }

  // show Clients
  for (int u = 0; u < clients_known_count; u++) {

    Serial.printf("%4d ",u); // Show client number
    Serial.print(SCANNER);
    Serial.print("  ");
    Serial.print(formatMac1(clients_known[u].station));
    Serial.print(" RSSI ");
    Serial.print(clients_known[u].rssi);
//    Serial.print(" LastDiscovered ");
//    Serial.print(clients_known[u].lastDiscoveredTime);
    Serial.print(" channel #");
    Serial.print(clients_known[u].channel);
    print_time(epoch + clients_known[u].lastDiscoveredTime / 1000);
  }
}

void sendDevices() {
  String deviceMac;

  // Setup MQTT
  wifi_promiscuous_enable(disable);
  connectToWiFi();
  client.setBufferSize(2048); // Avoids tampering with PubSubClient.h
  client.setServer(mqttServer, 1883);
  while (!client.connected()) {
    Serial.println("Connecting to MQTT...");
    if (client.connect("ESP32Client", MQTT_USERNAME, MQTT_PASSWORD)) {
      Serial.println("connected");
    } else {
      Serial.print("failed with state ");
      Serial.println(client.state());
      wifi_promiscuous_enable(enable);
      sendEntry = millis();
      return;     // mqtt not available      
    }
    yield();
  }

  // Purge json string
//  jsonBuffer.clear();
//  JsonArray mac = jsonBuffer.createNestedArray("MAC");
//  JsonArray& rssi = root.createNestedArray("RSSI");

  // add Beacons
//  for (int u = 0; u < aps_known_count; u++) {
//    deviceMac = formatMac1(aps_known[u].bssid);
//    if (aps_known[u].rssi > MINRSSI) {
//      mac.add(deviceMac);
//      //    rssi.add(aps_known[u].rssi);
//    }
//  }

  // Add Clients
  unsigned long  thisTime = millis();
  for (int u = 0; u < clients_known_count; u++) {
    deviceMac = formatMac1(clients_known[u].station);
//    if (clients_known[u].rssi > MINRSSI) {
//      mac.add(deviceMac);
//      rssi.add(clients_known[u].rssi);
//    }

    String_time(jsonString, epoch + thisTime/1000);
    jsonBuffer["Seq"] = jsonString;
    jsonBuffer["Node"] = SCANNER;
    jsonBuffer["MAC"] = deviceMac.c_str();
    jsonBuffer["RSSI"] = clients_known[u].rssi;
    String_time(jsonString, epoch + clients_known[u].lastDiscoveredTime/1000);
    jsonBuffer["Last"] = jsonString;
    
    serializeJson(jsonBuffer, jsonString);
    client.publish("Sniffer", jsonString);   
  }
//  Serial.println();
//  Serial.printf("number of devices: %02d\n", mac.size());
//  serializeJsonPretty(jsonBuffer,Serial);

//  serializeJson(jsonBuffer,jsonString);
  
//    Serial.println((jsonString));
//    Serial.println(root.measureLength());
//  if (client.publish("Sniffer", jsonString) == 1) Serial.println("Successfully published");
//  else {
//    Serial.println();
//    Serial.println("!!!!! Not published. Please add #define MQTT_MAX_PACKET_SIZE 2048 at the beginning of PubSubClient.h file");
//    Serial.println();
//  }
  client.loop();
  client.disconnect ();
  delay(100);
  wifi_promiscuous_enable(enable);
  sendEntry = millis();
  Serial.println("MQTT message sent.");
}
