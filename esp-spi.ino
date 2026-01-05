//pinout definitions
//P_CS to pin 1
const int P_CS = 5, P_SCK = 18, P_MOSI = 23, P_MISO = 19;

byte transfer(byte b) {
  byte res = 0;
  for (int i = 0; i < 8; i++) {
    digitalWrite(P_MOSI, (b & 0x80) ? HIGH : LOW);
    b <<= 1;
    digitalWrite(P_SCK, HIGH);
    delayMicroseconds(2); 
    res <<= 1;
    if (digitalRead(P_MISO)) res |= 1;
    digitalWrite(P_SCK, LOW);
    delayMicroseconds(2);
  }
  return res;
}

void setup() {
  Serial.begin(921600);
  pinMode(P_CS, OUTPUT); 
  pinMode(P_SCK, OUTPUT);
  pinMode(P_MOSI, OUTPUT); 
  pinMode(P_MISO, INPUT);
  digitalWrite(P_CS, HIGH);
  digitalWrite(P_SCK, LOW);
}

void loop() {
  if (Serial.available() > 0) {
    char c = Serial.read();
    
    // Heartbeat: Echo back what was received to prove connection

    if (c == 'i' || c == 'I') {
      digitalWrite(P_CS, LOW);
      transfer(0x9F);
      byte m = transfer(0x00);
      byte t = transfer(0x00);
      byte d = transfer(0x00);
      digitalWrite(P_CS, HIGH);

      Serial.print("CHIP_ID:");
      Serial.print(m, HEX); Serial.print("-");
      Serial.print(t, HEX); Serial.print("-");
      Serial.println(d, HEX);
    }
    if (c == 'e' || c == 'E') {
      Serial.println("ERASING_START");
      
      // 1. Write Enable
      digitalWrite(P_CS, LOW);
      transfer(0x06);
      digitalWrite(P_CS, HIGH);
      delayMicroseconds(10);

      // 2. Bulk Erase
      digitalWrite(P_CS, LOW);
      transfer(0x60);
      digitalWrite(P_CS, HIGH);

      // 3. Poll Status Register until WIP (Bit 0) is 0
      byte status = 0x01;
      while (status & 0x01) {
        delay(500); // Check every half second
        digitalWrite(P_CS, LOW);
        transfer(0x05);
        status = transfer(0x00);
        digitalWrite(P_CS, HIGH);
      }
      Serial.println("ERASE_COMPLETE");
    }
    if (c == 'c' || c == 'C') {
      Serial.print("CHECK_DATA:");
      digitalWrite(P_CS, LOW);
      transfer(0x03); // Read command
      transfer(0x00); // Addr High
      transfer(0x00); // Addr Mid
      transfer(0x00); // Addr Low
      
      for (int i = 0; i < 10; i++) {
        byte b = transfer(0x00);
        Serial.print(b, HEX);
        if (i < 9) Serial.print(",");
      }
      digitalWrite(P_CS, HIGH);
      Serial.println(); // Newline to finish string
    }
        

    if (c == 'w' || c == 'W') {
      byte addr[3];
      byte pageData[256];

      // Read 3 bytes for address
      Serial.readBytes(addr, 3);
      // Read 256 bytes for the page
      Serial.readBytes(pageData, 256);

      // Execute Hardware Write
      digitalWrite(P_CS, LOW);
      transfer(0x06); // Write Enable
      digitalWrite(P_CS, HIGH);
      delayMicroseconds(5);

      digitalWrite(P_CS, LOW);
      transfer(0x02); // Page Program
      transfer(addr[0]);
      transfer(addr[1]);
      transfer(addr[2]);
      for (int i = 0; i < 256; i++) transfer(pageData[i]);
      digitalWrite(P_CS, HIGH);

      // Wait for completion (WIP poll)
      byte status = 0x01;
      while (status & 0x01) {
        digitalWrite(P_CS, LOW);
        transfer(0x05);
        status = transfer(0x00);
        digitalWrite(P_CS, HIGH);
      }
      Serial.println("P_OK"); // Signal page finished
    }

    if (c == 'r' || c == 'R') {
      byte addr[3];
      Serial.readBytes(addr, 3);
      
      digitalWrite(P_CS, LOW);
      transfer(0x03); // Read Command
      transfer(addr[0]); transfer(addr[1]); transfer(addr[2]);
      
      for (int i = 0; i < 256; i++) {
        Serial.write(transfer(0x00)); // Send raw binary back
      }
      digitalWrite(P_CS, HIGH);
    }
  }
}
