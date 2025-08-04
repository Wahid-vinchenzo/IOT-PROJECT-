#include <WiFi.h> 
// Replace these with your Wi-Fi credentials 
const char* ssid = "Your_SSID"; 
const char* password = "Your_PASSWORD"; 
#define SOIL_SENSOR_PIN 32  // Analog pin connected to soil sensor 
#define RELAY_PIN 23        
// Digital pin connected to relay module 
WiFiServer server(80);     
 // Start a web server on port 80 
bool manualControl = false; // Flag to toggle manual mode 
bool pumpState = false;     // Current state of the pump (ON/OFF) 
// Function to calculate soil moisture percentage 
int getSoilMoisturePercentage(int rawValue) { 
    const int dryValue = 4095; // Sensor value for completely dry soil 
    const int wetValue = 2800; // Sensor value for completely wet soil 
    int percentage = map(rawValue, wetValue, dryValue, 100, 0); // Map value to 
percentage 
    if (percentage < 0) percentage = 0; 
    if (percentage > 100) percentage = 100; 
    return percentage; 
} 
void setup() { 
    pinMode(SOIL_SENSOR_PIN, INPUT); 
    pinMode(RELAY_PIN, OUTPUT); 
    digitalWrite(RELAY_PIN, LOW);  // Ensure the pump is OFF initially (active 
LOW) 
    Serial.begin(115200); 
    delay(1000); 
    Serial.println("Starting..."); 
    // Connect to Wi-Fi 
    WiFi.begin(ssid, password); 
    Serial.print("Connecting to Wi-Fi"); 
    while (WiFi.status() != WL_CONNECTED) { 
        delay(500); 
        Serial.print("."); 
    } 
    Serial.println("\nWi-Fi connected!"); 
    Serial.print("IP Address: "); 
    Serial.println(WiFi.localIP()); // Print the IP Address to Serial Monitor 
    // Start the server 
    server.begin(); 
    Serial.println("Server started!"); 
} 
void loop() { 
    WiFiClient client = server.available(); 
    if (client) { 
        String request = client.readStringUntil('\r'); 
        client.flush(); 
        if (request.indexOf("/pump/on") != -1) { 
            pumpState = true; 
            manualControl = true; 
            Serial.println("Pump turned ON via Manual Mode."); 
        } else if (request.indexOf("/pump/off") != -1) { 
            pumpState = false; 
            manualControl = true; 
            Serial.println("Pump turned OFF via Manual Mode."); 
        } else if (request.indexOf("/auto") != -1) { 
            manualControl = false; 
            Serial.println("Switched to Auto Mode."); 
        } 
        int soilMoistureRaw = analogRead(SOIL_SENSOR_PIN); 
        int soilMoisturePercentage = getSoilMoisturePercentage(soilMoistureRaw); 
        // Handle AJAX request 
        if (request.indexOf("/data") != -1) { 
            client.print("HTTP/1.1 200 OK\r\nContent-Type: 
application/json\r\n\r\n"); 
            client.print("{\"moisture\":" + String(soilMoisturePercentage) + ","); 
            client.print("\"pump\":" + String(pumpState ? "true" : "false") + ","); 
            client.print("\"manual\":" + String(manualControl ? "true" : "false") + 
"}"); 
            client.stop(); 
            return; 
        } 
        // Send the web page 
        client.print("HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n"); 
        client.print("<!DOCTYPE html><html><head>"); 
        client.print("<title>Smart Plant Watering</title>"); 
        client.print("<style>"); 
        client.print("body { font-family: Arial, sans-serif; text-align: center; 
background: linear-gradient(to bottom, #000000, #0000ff); color: white; }"); 
        client.print(".button { padding: 15px 25px; font-size: 16px; margin: 10px; 
text-decoration: none; color: white; border-radius: 5px; display: inline-block; }"); 
        client.print(".on { background-color: #4CAF50; }"); 
        client.print(".off { background-color: #f44336; }"); 
        client.print(".auto { background-color: #008CBA; }"); 
        client.print(".indicator { font-size: 20px; margin-top: 20px; }"); 
        client.print(".on-indicator { color: #4CAF50; }"); 
        client.print(".off-indicator { color: #f44336; }"); 
        client.print("</style>"); 
        client.print("<script>"); 
        client.print("setInterval(function() {"); 
        client.print("fetch('/data').then(response => response.json()).then(data => 
{"); 
        client.print("document.getElementById('moisture').innerText = 
data.moisture + '%';"); 
        client.print("document.getElementById('pump-state').innerText = data.pump 
? 'ON' : 'OFF';"); 
        client.print("document.getElementById('pump-state').className = 
data.pump ? 'indicator on-indicator' : 'indicator off-indicator';"); 
        client.print("document.getElementById('mode').innerText = data.manual ? 
'Manual' : 'Auto';"); 
        client.print("}); }, 1000);"); 
        client.print("</script></head><body>"); 
        client.print("<h1>Smart Plant Watering System</h1>"); 
        client.print("<p>Soil Moisture: <span id='moisture'>0%</span></p>"); 
        client.print("<p>Current Mode: <span id='mode'>Auto</span></p>"); 
        client.print("<p>Pump State: <span id='pump-state' class='indicator off
indicator'>OFF</span></p>"); 
        client.print("<a href='/pump/on' class='button on'>Turn Pump ON</a>"); 
        client.print("<a href='/pump/off' class='button off'>Turn Pump OFF</a>"); 
        client.print("<a href='/auto' class='button auto'>Switch to Auto Mode</a>"); 
        client.print("</body></html>"); 
        client.stop(); 
    } 
    if (!manualControl) { 
        int soilMoistureRaw = analogRead(SOIL_SENSOR_PIN); 
        int soilMoisturePercentage = getSoilMoisturePercentage(soilMoistureRaw); 
        if (soilMoisturePercentage < 50) { 
            pumpState = true; 
        } else { 
            pumpState = false; 
        } 
    } 
    digitalWrite(RELAY_PIN, pumpState ? HIGH : LOW); 
    delay(1000); 
}
