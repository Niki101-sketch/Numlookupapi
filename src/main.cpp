#include <WiFi.h>
#include <WebServer.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>
#include <ArduinoJson.h>

const char* ssid = "WI-UC1";
const char* password = "UbiComp4";

WebServer server(80);

// NumLookup API Konfiguration
const char* apiURL = "https://api.numlookupapi.com/v1/validate/";
const char* apiKey = "num_live_hjp3Rpd4jyASUO6WvGLAuLmetnZYmKjdxaCVXRhZ";

String phoneResult = "Gib eine Nummer ein";

void validatePhoneNumber(String phoneNumber) {
  WiFiClientSecure client;
  client.setInsecure();

  // URL mit Telefonnummer und API Key zusammenstellen
  String fullURL = String(apiURL) + phoneNumber + "?apikey=" + apiKey;
  
  HTTPClient https;
  https.begin(client, fullURL);
  int httpResponseCode = https.GET();

  if (httpResponseCode == 200) {
    String payload = https.getString();
    Serial.println("API Response:");
    Serial.println(payload);

    DynamicJsonDocument doc(2048);
    DeserializationError error = deserializeJson(doc, payload);
    
    if (error) {
      phoneResult = "JSON Parse Error!";
      Serial.println("JSON Error: " + String(error.c_str()));
      return;
    }

    // Daten aus API Response extrahieren
    bool isValid = doc["valid"];
    String country = doc["country"].isNull() ? "Nicht verfuegbar" : (const char*)doc["country"];
    String carrier = doc["carrier"].isNull() ? "Unbekannt" : (const char*)doc["carrier"];
    String lineType = doc["line_type"].isNull() ? "Unbekannt" : (const char*)doc["line_type"];
    
    // Ergebnis formatieren
    if (isValid) {
      phoneResult = "OK: Gueltig | Land: " + country + " | Carrier: " + carrier + " | Typ: " + lineType;
    } else {
      phoneResult = "FEHLER: Ungueltig";
    }
    
    Serial.println("Resultat: " + phoneResult);
  } else {
    phoneResult = "Fehler beim Abrufen! Code: " + String(httpResponseCode);
    Serial.println(phoneResult);
  }

  https.end();
}

void handleRoot() {
  String html = R"(
<!DOCTYPE html>
<html lang="de">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>PhoneVault - Pro Validator</title>
    <style>
        * {
            margin: 0;
            padding: 0;
            box-sizing: border-box;
        }

        body {
            font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif;
            background: linear-gradient(135deg, #0f0f23 0%, #1a1a4d 50%, #0f0f23 100%);
            min-height: 100vh;
            display: flex;
            align-items: center;
            justify-content: center;
            position: relative;
            overflow: hidden;
        }

        .bg-glow {
            position: fixed;
            width: 500px;
            height: 500px;
            background: radial-gradient(circle, rgba(0, 200, 255, 0.1) 0%, transparent 70%);
            border-radius: 50%;
            filter: blur(40px);
            top: -10%;
            left: -10%;
            animation: float 20s infinite ease-in-out;
            z-index: 0;
        }

        .bg-glow:nth-child(2) {
            width: 400px;
            height: 400px;
            background: radial-gradient(circle, rgba(100, 0, 255, 0.08) 0%, transparent 70%);
            bottom: -5%;
            left: 50%;
            animation: float 25s infinite ease-in-out reverse;
        }

        .bg-glow:nth-child(3) {
            width: 300px;
            height: 300px;
            background: radial-gradient(circle, rgba(0, 255, 136, 0.08) 0%, transparent 70%);
            top: 50%;
            right: -5%;
            animation: float 30s infinite ease-in-out;
        }

        @keyframes float {
            0%, 100% { transform: translate(0px, 0px); }
            25% { transform: translate(30px, -30px); }
            50% { transform: translate(-30px, 30px); }
            75% { transform: translate(30px, 30px); }
        }

        .container {
            position: relative;
            z-index: 1;
            width: 100%;
            max-width: 600px;
            padding: 40px;
        }

        .card {
            background: rgba(20, 20, 50, 0.7);
            backdrop-filter: blur(20px);
            border: 2px solid rgba(0, 200, 255, 0.3);
            border-radius: 20px;
            padding: 50px 40px;
            box-shadow: 0 20px 60px rgba(0, 200, 255, 0.2),
                        inset 0 1px 0 rgba(255, 255, 255, 0.1);
            animation: slideInUp 0.8s ease-out;
        }

        @keyframes slideInUp {
            from {
                opacity: 0;
                transform: translateY(30px);
            }
            to {
                opacity: 1;
                transform: translateY(0);
            }
        }

        .header {
            text-align: center;
            margin-bottom: 40px;
        }

        .logo {
            font-size: 48px;
            font-weight: 800;
            background: linear-gradient(135deg, #00c8ff 0%, #00ff88 100%);
            -webkit-background-clip: text;
            -webkit-text-fill-color: transparent;
            background-clip: text;
            margin-bottom: 10px;
            animation: glow 3s ease-in-out infinite;
        }

        @keyframes glow {
            0%, 100% { filter: drop-shadow(0 0 10px rgba(0, 200, 255, 0.5)); }
            50% { filter: drop-shadow(0 0 20px rgba(0, 255, 136, 0.7)); }
        }

        .subtitle {
            color: rgba(255, 255, 255, 0.6);
            font-size: 14px;
            letter-spacing: 2px;
            text-transform: uppercase;
        }

        .form-group {
            margin-bottom: 25px;
            position: relative;
        }

        .input-wrapper {
            display: flex;
            gap: 10px;
            align-items: stretch;
        }

        input {
            flex: 1;
            padding: 16px 20px;
            background: rgba(255, 255, 255, 0.08);
            border: 2px solid rgba(0, 200, 255, 0.2);
            border-radius: 12px;
            color: #fff;
            font-size: 16px;
            transition: all 0.3s ease;
            font-weight: 500;
        }

        input::placeholder {
            color: rgba(255, 255, 255, 0.4);
        }

        input:focus {
            outline: none;
            background: rgba(0, 200, 255, 0.08);
            border-color: rgba(0, 200, 255, 0.6);
            box-shadow: 0 0 20px rgba(0, 200, 255, 0.3);
        }

        button {
            padding: 16px 35px;
            background: linear-gradient(135deg, #00c8ff 0%, #00ff88 100%);
            border: none;
            border-radius: 12px;
            color: #000;
            font-weight: 700;
            font-size: 16px;
            cursor: pointer;
            transition: all 0.3s ease;
            text-transform: uppercase;
            letter-spacing: 1px;
            position: relative;
            overflow: hidden;
            box-shadow: 0 10px 30px rgba(0, 200, 255, 0.4);
        }

        button:hover {
            transform: translateY(-2px);
            box-shadow: 0 15px 40px rgba(0, 200, 255, 0.6);
        }

        button:active {
            transform: translateY(0);
        }

        .result-container {
            margin-top: 35px;
            min-height: 100px;
            padding: 25px;
            background: rgba(0, 200, 255, 0.05);
            border: 2px solid rgba(0, 200, 255, 0.2);
            border-radius: 12px;
            display: ) + (phoneResult == "Gib eine Nummer ein" ? "none" : "block") + R"(;
            animation: slideInUp 0.6s ease-out;
        }

        .result-status {
            display: flex;
            align-items: center;
            gap: 12px;
            margin-bottom: 15px;
            font-size: 18px;
            font-weight: 700;
        }

        .status-icon {
            width: 30px;
            height: 30px;
            border-radius: 50%;
            display: flex;
            align-items: center;
            justify-content: center;
            font-size: 16px;
            font-weight: bold;
        }

        .status-valid .status-icon {
            background: rgba(0, 255, 136, 0.2);
            color: #00ff88;
            border: 2px solid #00ff88;
        }

        .status-invalid .status-icon {
            background: rgba(255, 0, 88, 0.2);
            color: #ff0058;
            border: 2px solid #ff0058;
        }

        .status-valid {
            color: #00ff88;
        }

        .status-invalid {
            color: #ff0058;
        }

        .result-details {
            display: grid;
            gap: 12px;
        }

        .detail-item {
            display: grid;
            grid-template-columns: 120px 1fr;
            gap: 15px;
            padding: 10px 0;
            border-bottom: 1px solid rgba(0, 200, 255, 0.1);
            color: rgba(255, 255, 255, 0.8);
        }

        .detail-item:last-child {
            border-bottom: none;
        }

        .detail-label {
            color: rgba(0, 200, 255, 0.7);
            font-weight: 600;
            font-size: 13px;
            text-transform: uppercase;
            letter-spacing: 1px;
        }

        .detail-value {
            color: #fff;
            font-weight: 500;
        }

        @media (max-width: 600px) {
            .container {
                padding: 20px;
            }

            .card {
                padding: 30px 20px;
            }

            .logo {
                font-size: 36px;
            }

            .input-wrapper {
                flex-direction: column;
            }

            button {
                width: 100%;
            }
        }
    </style>
</head>
<body>
    <div class="bg-glow"></div>
    <div class="bg-glow"></div>
    <div class="bg-glow"></div>
    <div class="container">
        <div class="card">
            <div class="header">
                <div class="logo">PhoneVault</div>
                <div class="subtitle">⚡ Pro Validator</div>
            </div>
            <form method="GET" action="/lookup">
                <div class="form-group">
                    <div class="input-wrapper">
                        <input
                            type="tel"
                            name="number"
                            placeholder="+1 (555) 123-4567"
                            required
                            autocomplete="off"
                        >
                        <button type="submit">Prüfen</button>
                    </div>
                </div>
            </form>
            <div class="result-container" style="display: )" + String(phoneResult == "Gib eine Nummer ein" ? "none" : "block") + R"(">
                <div class="result-status status-)" + String(phoneResult.indexOf("OK:") >= 0 ? "valid" : "invalid") + R"(">
                    <div class="status-icon">)" + String(phoneResult.indexOf("OK:") >= 0 ? "✓" : "✕") + R"(</div>
                    <span>)" + phoneResult + R"(</span>
                </div>
            </div>
            <div class="footer" style="text-align: center; margin-top: 30px; color: rgba(255, 255, 255, 0.4); font-size: 12px;">
                🔐 Secure | Real-time Validation | v1.0
            </div>
        </div>
    </div>
</body>
</html>
)";
  server.send(200, "text/html", html);
}


void handleLookup() {
  if (server.hasArg("number")) {
    String phoneNumber = server.arg("number");
    Serial.println("Prüfe Nummer: " + phoneNumber);
    validatePhoneNumber(phoneNumber);
  }
  server.sendHeader("Location", "/");
  server.send(303);
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  WiFi.begin(ssid, password);
  Serial.print("Verbinde mit WLAN");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.println("WLAN verbunden!");
  Serial.print("IP-Adresse: ");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.on("/lookup", handleLookup);
  server.begin();
}

void loop() {
  server.handleClient();
  
  static unsigned long lastPrint = 0;
  if (millis() - lastPrint > 30000) {
    Serial.println("IP: " + WiFi.localIP().toString());
    lastPrint = millis();
  }
}