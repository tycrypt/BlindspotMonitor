#include <WiFiS3.h>
#include <WiFiUdp.h>

// Match the ESP network cred.
const char *ssid = "BlindSpotMonitor";
const char *password = "HondaCivic2018";

WiFiUDP udp;
const int udpPort = 8080; // Match the ESP port

// Holding for the revieved packet
uint16_t receivedMatrixData[16];

void setup() {
  
  Serial.begin(115200); // Init serial monitor in baud
  pinMode(LED_BUILTIN, OUTPUT);

  while (!Serial){;} // delay until Serial is up
  Serial.println("\nSearching for ESP32 Blind Spot Sensor...");

  // Connect to the ESP32 WiFi/UDP Network
  int status = WL_IDLE_STATUS;
  while (status != WL_CONNECTED) {
    Serial.print(".");
    
    // Blink the LED to indicate searching for network
    digitalWrite(LED_BUILTIN, HIGH);
    delay(250);
    digitalWrite(LED_BUILTIN, LOW);
    delay(250);
    status = WiFi.begin(ssid, password); // Attempt connection
  }

  // Connection established
  digitalWrite(LED_BUILTIN, HIGH); // Turn the LED on solid (successful connect)

  Serial.println("\n--- CONNECTION ESTABLISHED ---");
  Serial.print("SSID: ");
  Serial.println(WiFi.SSID());
  
  // This prints the IP address the ESP32 assigned to this Arduino R4
  IPAddress ip = WiFi.localIP();
  Serial.print("Arduino R4 IP Address: ");
  Serial.println(ip);

  //  Start listening for UDP packets 
  udp.begin(udpPort);
  Serial.print("Listening for UDP data on port: ");
  Serial.println(udpPort);
}

void loop() {
  // Check if a packet has been recieved
  int currPackSize = udp.parsePacket();
  if ( currPackSize == sizeof(recievedMatrixData) ){
    // Read the packet into our buffer 
    udp.read( (uint16_t*)recievedMatrixData, sizeof(recievedMatrixData) );

    // Here is where we will work with our matrix to update output devices
    Serial.print("\n--- Packet received, updating screen ---");
  }
}