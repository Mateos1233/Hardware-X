
// Pines para el módulo RS485
#define RX_PINA 32
#define TX_PINA 33
#define DE_RE_PINA 27// va con re y de juntos
// float   speed_mps;
// String  stspeed_mps;
SoftwareSerial rs485Serial(RX_PINA, TX_PINA); // Crea una instancia de SoftwareSerial

void setupanemometro() {
  pinMode(DE_RE_PINA, OUTPUT); // Configura el pin DE/RE como salida
  digitalWrite(DE_RE_PINA, LOW); // Inicia en modo recepción

  //Serial.begin(115200); // Inicia la comunicación serial con el PC
  rs485Serial.begin(4800); // Inicia la comunicación con el módulo RS485
}

void Leeranemometro() {
  // Envía un comando Modbus para leer la velocidad
  byte modbusCommand[] = {0x01, 0x03, 0x00, 0x00, 0x00, 0x01, 0x84, 0x0A}; // Ejemplo de comando Modbus
  sendModbusCommand(modbusCommand, sizeof(modbusCommand));

  // Espera y lee la respuesta del sensor
  //delay(100); // Espera a que el sensor responda
  speed_mps = readModbusResponse();

  if (speed_mps >= 0) {
    Serial.print("Velocidad: ");
    Serial.print(speed_mps);
    Serial.println(" km/h");
    Serial.print(speed_mps* 0.2778);
    Serial.println(" m/s");
  }

  ///delay(1000); // Espera 1 segundo antes de la siguiente lectura
}

void sendModbusCommand(byte* command, int length) {
  digitalWrite(DE_RE_PINA, HIGH); // Habilita la transmisión
  rs485Serial.write(command, length); // Envía el comando Modbus
  rs485Serial.flush(); // Espera a que se complete la transmisión
  digitalWrite(DE_RE_PINA, LOW); // Vuelve al modo recepción
}

float readModbusResponse() {
  if (rs485Serial.available()) {
    byte response[7]; // Buffer para almacenar la respuesta (ajusta el tamaño según el protocolo)
    int index = 0;

    // Lee la respuesta del sensor
    while (rs485Serial.available() && index < 7) {
      response[index] = rs485Serial.read();
      index++;
    }

    // Verifica si la respuesta es válida (ejemplo: 01 03 02 00 64)
    if (index == 7 && response[0] == 0x01 && response[1] == 0x03) {
      // Extrae el valor de velocidad (bytes 3 y 4)
      int rawValue = (response[3] << 8) | response[4];

      // Convierte el valor crudo a velocidad en m/s (ajusta la fórmula según el sensor)
      float speed_mps = convertToMetersPerSecond(rawValue);
      return speed_mps;
    }
  }
  return -1; // Retorna -1 si la respuesta no es válida
}

float convertToMetersPerSecond(int rawValue) {
  // Ajusta esta fórmula según la hoja de datos del sensor
  // Ejemplo 1: Si el valor crudo es en km/h, convierte a m/s
  float speed_kmh = rawValue * .2562;//0.5;.2150 medidor 1// Ajusta el factor de escala según el sensor 1.1962
  float speed_mps = speed_kmh *1;//* 0.2778; // 1 km/h = 0.2778 m/s

  // Ejemplo 2: Si el valor crudo es en pulsos por segundo, usa la relación del sensor
  // float speed_mps = rawValue * 0.01; // Ajusta según la hoja de datos

  return speed_mps;
  
}