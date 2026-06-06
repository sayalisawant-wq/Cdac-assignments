/*
  WiFiAccessPoint_Blink.ino creates a WiFi access point and provides a web server on it.
  Additionally, it blinks the built-in LED 2 times upon successful AP configuration.
*/

#include <Arduino.h>
#include <WiFi.h>
#include <NetworkClient.h>
#include <WiFiAP.h>

#ifndef LED_BUILTIN
#define LED_BUILTIN 2  // Set the GPIO pin where your test LED is connected
#endif

// Set these to your desired credentials.
const char *ssid = "ESP32_Access_Point";
const char *password = "yourPassword";

NetworkServer server(80);

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);

  Serial.begin(115200);
  Serial.println();
  Serial.println("Configuring access point...");

  // Soft AP settings configuration
  int channel = 1;
  int ssid_hidden = 0;
  int max_connections = 8; // Allows up to 8 client devices to connect simultaneously

  if (!WiFi.softAP(ssid, password, channel, ssid_hidden, max_connections)) {
    log_e("Soft AP creation failed.");
    while (1);
  }
  
  IPAddress myIP = WiFi.softAPIP();
  Serial.print("AP IP address: ");
  Serial.println(myIP);
  server.begin();

  Serial.println("Server started successfully.");

  // -------------------------------------------------------------
  // LED BLINKING LOGIC UPON SUCCESSFUL CONNECTION STARTS HERE
  // -------------------------------------------------------------
  Serial.println("Access Point Ready! Blinking LED 2 times...");
  
  // First Blink Cycle
  digitalWrite(LED_BUILTIN, HIGH);  // Turn the built-in LED ON
  delay(1000);                      // Wait for 1 second
  digitalWrite(LED_BUILTIN, LOW);   // Turn the built-in LED OFF
  delay(1000);                      // Wait for 1 second

  // Second Blink Cycle
  digitalWrite(LED_BUILTIN, HIGH);  // Turn the built-in LED ON
  delay(1000);                      // Wait for 1 second
  digitalWrite(LED_BUILTIN, LOW);   // Turn the built-in LED OFF
  delay(1000);                      // Wait for 1 second
  // -------------------------------------------------------------
}

void loop() {
  NetworkClient client = server.accept();  // Listen for incoming clients

  if (client) {                             // If a client connects,
    Serial.println("New Client Connected."); // Log to the serial monitor
    String currentLine = "";                // String to hold incoming data from the client
    while (client.connected()) {            // Loop while the client remains connected
      if (client.available()) {             // If there are bytes available to read,
        char c = client.read();             // Read a byte
        Serial.write(c);                    // Print it out to the serial monitor
        if (c == '\n') {                    // If the byte is a newline character

          // If the current line is blank, you received two newline characters in a row.
          // This marks the end of the client HTTP request, so send a response:
          if (currentLine.length() == 0) {
            // HTTP headers always start with a response code (e.g., HTTP/1.1 200 OK)
            // and a content-type so the client knows what data is coming, followed by a blank line:
            client.println("HTTP/1.1 200 OK");
            client.println("Content-type:text/html");
            client.println();

            // The content of the HTTP response follows the header:
            client.print("Click <a href=\"/H\">here</a> to turn ON the LED.<br>");
            client.print("Click <a href=\"/L\">here</a> to turn OFF the LED.<br>");

            // The HTTP response ends with another blank line:
            client.println();
            // Break out of the while loop to end transmission:
            break;
          } else {  // If you got a newline, clear the currentLine tracking string:
            currentLine = "";
          }
        } else if (c != '\r') {  // If you got any character other than a carriage return,
          currentLine += c;      // Add it to the end of the currentLine string
        }

        // Check if the client web request matches "GET /H" or "GET /L":
        if (currentLine.endsWith("GET /H")) {
          digitalWrite(LED_BUILTIN, HIGH);  // Turn the built-in LED ON
        }
        if (currentLine.endsWith("GET /L")) {
          digitalWrite(LED_BUILTIN, LOW);   // Turn the built-in LED OFF
        }
      }
    }
    // Terminate the network connection:
    client.stop();
    Serial.println("Client Disconnected.");
  }
}
