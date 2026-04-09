#include <WiFi.h>
#include <WiFiUdp.h>

// Network Credentials for your private car network
const char *ssid = "BlindSpotMonitor";
const char *password = "HondaCivic2018";

WiFiUDP udp;
// Broadcasting to .255
// --- Any device on network .255 will revcieve the packet
const char *udpAddress = "192.168.4.255"; 
const int udpPort = 8080;

// 16x16 grid using 256 bytes
uint16_t matrixData[16] = {0}; 

void setup() {
  Serial.begin(115200);
  
  // Start the Access Point
  Serial.println("Initializing the network access point ...");
  WiFi.softAP(ssid, password); 
  
  // Print out the IP for this 
  Serial.print("ESP32 Router IP address: ");
  Serial.println(WiFi.softAPIP()); // Usually defaults to 192.168.4.1
}

void loop() {

  // Send the 32-byte array over UDP
  udp.beginPacket(udpAddress, udpPort);
  udp.write((uint8_t *)matrixData, sizeof(matrixData));
  udp.endPacket();

  // Delaying 100 ms makes sure we only send 10 packets/sec
  delay(100); 
}
