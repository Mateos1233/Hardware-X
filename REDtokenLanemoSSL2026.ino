// Libraries for SD card funciona bien en grabar memoria
#include "FS.h"
#include "SD.h"
#include <SPI.h>
 //librerias web sever
#include <WebServer.h>
#include <EEPROM.h>

//***********Para enviar a codigo a google sheet************************************************************

const String Nmedidor ="MP-000";  //"MP-002";  
const String VersionF = "Version 2.6.Gsh15.nem485SSLfeb26";              
const int httpsPort = 443;
//*******************************************************************************************************//

//******************************
//Libreria del envio a google con clave
#include <ESP_Google_Sheet_Client.h>

// Google Project ID
#define PROJECT_ID "lofty-hybrid-447805-c2" ///Con correo mateosrodriguez23@gmail.com


#define CLIENT_EMAIL "iotlomas4@lofty-hybrid-447805-c2.iam.gserviceaccount.com"   //Con correo mateosrodriguez23@gmail.com


// Service Account's private key 
const char PRIVATE_KEY[] PROGMEM = "-----BEGIN PRIVATE KEY-----\nMIIEvwIBADANBgkqhkiG9w0BAQEFAASCBKkwggSlAgEAAoIBAQCsgvb4PwEmzrK/\nEvAsoA6BIE9WjgTkAOai7C0pyKClHI/Z6zzZjTVQivT7Dbz3bHH1obAuYhlIkdax\ndEc3MNdJXQbCZX3po54KPqKDtFoIAaDha3CdRcntzs/zQeO1qKPOnEXNogAUNEWl\nyoVwtyTP3IvwNdzlRRtQZlVrkXfY7Wst6Gxrl/5jDrnSyO0iLl9SHZIcyQ9Qz3Ev\nkVMy+iWoFMTe7NaKiwi2HdM0Y1aIPmO2r30C5vPQrYk2aCv/xwyUj7mtxh55FppZ\npvURssYsEOMgS6rpb/FAG1QJMkb5J+/UPV5fJpvXFjzRjaN0GShDYYlXjjhQp1Si\nUKsFeef/AgMBAAECggEAA0KxFZ1l5tcz8as99tn07DkxcVqwek66DTeW3Zn5JKXB\njPDb7uYIV+6zFVD70qwDYLfJngF5+4Z7dFHU9r9pkkK72fi+bygJ2KUOapwsshy1\nxGJEzUmAY4pBIUE24zwTZy2fnsoCY7Sz4Z+jngRtdwWdb3t/zVAyZUv0hAVKf+2/\nfCKwoTBseGR3xFtjEjsU4wXfpaJkao+pQrozvUmSwjjF6YHtA+OmDJnXp9XtXHiP\nbfsR9+dAARfelbKSKKkMspSiyikZvkx2fWpdzKGJHGOjndA4XIPmVqDHwyHmv6pK\nX3wfi/zmk+Chm2d7GY4zYnjIdWLe0C4VDkxeKRLCwQKBgQDvzHWhvr3klGFE4jB8\nquL+tBZKHBl6MqESbmxmQs0AqHdedrvuQrIbCTNmp26JFP2SRXqmlN9itPMk0GQq\nZOF5YzV2u2sjebvA1HEvhOWdtXj5nmjDiSST9/z8bj/nMH4YYohSh6XQ/n+S3PrL\n5SFPqq/obvy9mDlJYRwCVTqd1wKBgQC4KrZsLmzo3RawkSYyrjz0b7bQyOA1k0fC\nSnyYuIQ2rVFQ/iHH8KGwuVarCFud1TuaWuuMPUc90RN3XTv5xcXhQQ9M1xjdXFDE\nMG9AYjnr/gQ1Q13oU5B+GkgCeUJzTP7YdH+C3OwCEuVxu5UUhQ34+WHvjB3588RQ\n5N9qHOeyGQKBgQCzegkU3SlNWs0OfGij9lbdIbaJE0zyS9CIdgNF6nt7IZvuJNn1\nsw+Q8qr5CxnNGdvLzZrF8SjcvOg6xoohvM2RR/KtAgtnSuZ+pcJtOX+OMVPxKGHq\n78tjwDkmSfIkPAQ0hhLYClTN/p1HM4O2dbEf6nWsdt1NnhBKXpdTG606kwKBgQCc\ncqRfSBz6wH365oMVgJCFcbVSraJRwNivw0kPD4g5ToiKjigySkeA8iEez83MSY0F\ndgEtNA0mBUtNFiXR6+FKllMiCoOz4C04TJDll8vunu4CNUU8DGjtxvOvLkV1302K\noYSErZnLtTO2pwxgzxrsiyVYMqZwZFU8BwGHiiCFWQKBgQC+i7rydlP9Rs6Tb9RC\n0RXH42ApkcwIJ00CPEiZ3TmsZszsFIQPD9xAKerq4abolUGJMyb2CkyKGMiURgAM\nOhSspxL7deMqUSzyEdrkhClGZxoNrYggb3mElfEOe3lzdlhldyqHqCJppiE0yccO\nxbUL2Ot6s2KXNW2W74evPAi7iw==\n-----END PRIVATE KEY-----\n";
// Con correo mateosrodriguez23@gmail.com


// The ID of the spreadsheet where you'll publish the data
const char spreadsheetId[] ="1j01d_ib4mRFAajcXZKTXniZew0KMgwyeOkegCNSWP7g"; //Con correo mateosrodriguez23@gmail.com


// Token Callback function
void tokenStatusCallback(TokenInfo info);

bool ready;
//******


//Libreria necesaria  del Pm
#include <SoftwareSerial.h>
SoftwareSerial pmsSerial(16, 17); //(rx,tx) del PMS5003
#include <MHZ19.h> //Libreria del MHZ19 

// Pin RX Arduino conectado al pin TX del MHZ19
#define RX_PIN 26//7
// Pin TX Arduino conectado al pin RX del MHZ19
#define TX_PIN 25//6

// Objeto para sensor MHZ19
MHZ19 myMHZ19;
// Serial requerido por el MHZ19
SoftwareSerial mySerial(RX_PIN, TX_PIN);
float nivelCO2;

// Libreria bosh para PMS680

#include "bsec.h"
//#define SEALEVELPRESSURE_HPA (1013.25)
String output;

// Create an object of the class Bsec
Bsec iaqSensor;
#include <Wire.h>

 
// Libraries to get time from NTP Server
#include <WiFi.h>
#include "time.h"
#include <ESP32Time.h>
////Valores del tiempo

  //Parametros de configuración de NPT server
const char* ntpServer = "mx.pool.ntp.org";
const long  gmtOffset_sec =-6*3600;
const int  daylightOffset_sec=0;
 
///
//Declaracion de las entradas analogicas 3 del sensor 
#define ADC0 39                              // 36 NH3  
#define ADC1 35                              // 35 
#define ADC2 36                              // 39 NO2  
#define ADC3 33                              // 32  
#define ADC4 34                              // 34 CO 
#define ADC5 32                              // 33  
int relayPin = 13;
int buzzerPin = 14;
//Variables de salidas
// pinMode(12,OUTPUT);                // 12 VERDE - Funcionamiento Correcto
#define LVerde 12
#define BotonWifi 4   //D4
// Replace with your network credentials
 const char* ssid2     = "Tarimoya Instrument";
 const char* password2 = "oro07235perro";


//-------------------VARIABLES GLOBALES--------------------------
int contconexion = 0;
char ssid[50];      
char pass[50];
const char *ssidConf = "Configuracion WIFI PM";
const char *passConf = "12345678";

String mensaje = "";

//-----------CODIGO HTML PAGINA DE CONFIGURACION---------------
String pagina = "<!DOCTYPE html>"
"<html>"
"<head>"
"<title>Tutorial Eeprom</title>"
"<meta charset='UTF-8'>"
"</head>"
"<body>"
"</form>"
"<form action='guardar_conf' method='get'>"
"SSID:<br><br>"
"<input class='input1' name='ssid' type='text'><br>"
"PASSWORD:<br><br>"
"<input class='input1' name='pass' type='password'><br><br>"
"<input class='boton' type='submit' value='GUARDAR'/><br><br>"
"</form>"
"<a href='escanear'><button class='boton'>ESCANEAR</button></a><br><br>";

String paginafin = "</body>"
"</html>";





// Timer variables
unsigned long lastTime = 0, lastTime2 = 0;
unsigned long timerDelay = 998;// Tiempo de muestreo en el sistema
 /* tiempo1y5y15() */
unsigned long tiempo1, tiempo2, tiempo3, timeimprimir=1000;
int s15 = 0, s5 = 0, envio15 = 0, checktime=0;// variables de control de envio a los 15 minutos y muestras cada 500ms, el envio de grabacion en micro sd a los minutos 15
int Ge=0, fechn=0;  //Se envia a google positivamente =0  si no se envia es 1 error
bool microsd=0;// Variable que indica que si se guardo en micro sd los datos
String s5st;
int errorssl=0;
// Variables to hold sensor readings
float temp,hum,pres,alt,gas,iaq,co2b,Bvoce;

String dataMessage;
String minuto;
int minuto2;
String hora,dia,mes,AA,temps,hums,press,alts,gass,iaqs,co2bs,Bvoces,ppm_pwms;

//Variables de sensor pm 2.5
String val1;
String val2;
String val3;
float pm10=0,pm25=0,pm100=0,acpm1=0,acpm2=0,acpm3=0,acpm4=0,prom1=0,prom2=0,prom3=0,prom4=0;// acumulador de mustras para promedio en 15 minutos 
float  NO2;//NO2
float  NH3;//NH3
float  CO;//CO   int16_t
float ppm_pwm;
String  fecha1;
String  fecha2;
String  fecha3;
float   speed_mps;
String  stspeed_mps;
String  ip1;
int      svel=0;
WebServer server(80);


//configuracion del reloj
ESP32Time rtc;

// Variable to save current epoch time

// Function that gets current epoch time
unsigned long getTime() {
  time_t now;
  struct tm timeinfo;
  if (!getLocalTime(&timeinfo)) {
    Serial.println("Failed to obtain time");
    return(0);
  }
  time(&now);
  return now;
}
 
// Initialize WiFi
void initWiFi() { ///setup_wifi() son diferentes funciones
  WiFi.mode(WIFI_STA);
  Serial.print("Nombre de la Red WiFi: ");
  Serial.println(ssid);
  WiFi.begin(ssid2, password2);
  Serial.print("Connecting to WiFi ..");
  while (WiFi.status() != WL_CONNECTED) {
    Serial.print('.');
    delay(1000);
  }
  Serial.println(WiFi.localIP());
}
 
// Helper function definitions chequeo de sensor
void checkIaqSensorStatus(void)
{
  if (iaqSensor.bsecStatus != BSEC_OK) {
    if (iaqSensor.bsecStatus < BSEC_OK) {
      output = "BSEC error code : " + String(iaqSensor.bsecStatus);
      Serial.println(output);
      //for (;;)
       // errLeds(); /* Halt in case of failure */
    } else {
      output = "BSEC warning code : " + String(iaqSensor.bsecStatus);
      Serial.println(output);
    }
  }

  if (iaqSensor.bme68xStatus != BME68X_OK) {
    if (iaqSensor.bme68xStatus < BME68X_OK) {
      output = "BME68X error code : " + String(iaqSensor.bme68xStatus);
      Serial.println(output);
      //for (;;)
       // errLeds(); /* Halt in case of failure */
    } else {
      output = "BME68X warning code : " + String(iaqSensor.bme68xStatus);
      Serial.println(output);
    }
  }
}
//termina funcion de revisar status de sensor
//incio de bme680

void initBME680 (void)
{
   
   iaqSensor.begin(BME68X_I2C_ADDR_HIGH, Wire);


  checkIaqSensorStatus();

  bsec_virtual_sensor_t sensorList[13] = {
    BSEC_OUTPUT_IAQ,
    BSEC_OUTPUT_STATIC_IAQ,
    BSEC_OUTPUT_CO2_EQUIVALENT,
    BSEC_OUTPUT_BREATH_VOC_EQUIVALENT,
    BSEC_OUTPUT_RAW_TEMPERATURE,
    BSEC_OUTPUT_RAW_PRESSURE,
    BSEC_OUTPUT_RAW_HUMIDITY,
    BSEC_OUTPUT_RAW_GAS,
    BSEC_OUTPUT_STABILIZATION_STATUS,
    BSEC_OUTPUT_RUN_IN_STATUS,
    BSEC_OUTPUT_SENSOR_HEAT_COMPENSATED_TEMPERATURE,
    BSEC_OUTPUT_SENSOR_HEAT_COMPENSATED_HUMIDITY,
    BSEC_OUTPUT_GAS_PERCENTAGE
  };

  iaqSensor.updateSubscription(sensorList, 13, BSEC_SAMPLE_RATE_LP);
  checkIaqSensorStatus();
} 


// Initialize SD card
void initSDCard(){
   if (!SD.begin()) {
    Serial.println("Card Mount Failed");
    return;
  }
  uint8_t cardType = SD.cardType();
 
  if(cardType == CARD_NONE){
    Serial.println("No SD card attached");
    return;
  }
  Serial.print("SD Card Type: ");
  if(cardType == CARD_MMC){
    Serial.println("MMC");
  } else if(cardType == CARD_SD){
    Serial.println("SDSC");
  } else if(cardType == CARD_SDHC){
    Serial.println("SDHC");
  } else {
    Serial.println("UNKNOWN");
  }
  uint64_t cardSize = SD.cardSize() / (1024 * 1024);
  Serial.printf("SD Card Size: %lluMB\n", cardSize);
}
 
// Write to the SD card
void writeFile(fs::FS &fs, const char * path, const char * message) {
  Serial.printf("Writing file: %s\n", path);
 
  File file = fs.open(path, FILE_WRITE);
  if(!file) {
    Serial.println("Failed to open file for writing");
    return;
  }
  if(file.print(message)) {
    Serial.println("File written");
  } else {
    Serial.println("Write failed");
  }
  file.close();
}
 
// Append data to the SD card
void appendFile(fs::FS &fs, const char * path, const char * message) {
  Serial.printf("Appending to file: %s\n", path);
 
  File file = fs.open(path, FILE_APPEND);
  if(!file) {
    Serial.println("Failed to open file for appending");
    microsd=0; //variable que indica fallo en sd
    return;
  }
  if(file.print(message)) {
    Serial.println("Message appended");
     microsd=1; //variable que indica grabo en sd
  } else {
    Serial.println("Append failed");
     microsd=0; //variable que indica fallo en sd
  }
  file.close();
}
 
//------------------------SETUP WIFI-----------------------------
void setup_wifi() {
// Conexión WIFI
  WiFi.mode(WIFI_STA); //para que no inicie el SoftAP en el modo normal
  Serial.print("Nombre de la Red WiFi: ");
  Serial.println(ssid);
  Serial.print("Contraseña: ");
  Serial.println(pass);
  WiFi.begin(ssid, pass);
  while (WiFi.status() != WL_CONNECTED and contconexion <50) { //Cuenta hasta 50 si no se puede conectar lo cancela
    ++contconexion;
    delay(250);
    Serial.print(".");
    digitalWrite(LVerde, HIGH);
    delay(250);
    digitalWrite(LVerde, LOW);
  }
  if (contconexion <150) {   
      Serial.println("");
      Serial.println("WiFi conectado");
      Serial.println(WiFi.localIP());
      //ip1= WiFi.localIP().toString();
      Serial.print("ESP Mac Address: ");
      Serial.println(WiFi.macAddress());
      Serial.print("Subnet Mask: ");
      Serial.println(WiFi.subnetMask());
      Serial.print("Gateway IP: ");
      Serial.println(WiFi.gatewayIP());
      Serial.print("DNS: ");
      Serial.println(WiFi.dnsIP());
      digitalWrite(LVerde, HIGH);  

  }
  else { 
      Serial.println("");
      Serial.println("Error de conexion");
      digitalWrite(LVerde, LOW);
  }
}

//--------------------------------------------------------------
WiFiClient espClient;
//WebServer server(80);
//--------------------------------------------------------------

//-------------------PAGINA DE CONFIGURACION--------------------
void paginaconf() {
  server.send(200, "text/html", pagina + mensaje + paginafin); 
}

//--------------------MODO_CONFIGURACION------------------------
void modoconf() {
   
  delay(100);
  digitalWrite(LVerde, HIGH);
  delay(100);
  digitalWrite(LVerde, LOW);
  delay(100);
  digitalWrite(LVerde, HIGH);
  delay(100);
  digitalWrite(LVerde, LOW);

  WiFi.softAP(ssidConf, passConf);
  IPAddress myIP = WiFi.softAPIP(); 
  Serial.print("IP del acces point: ");
  Serial.println(myIP);
  Serial.println("WebServer iniciado...");

  server.on("/", paginaconf); //esta es la pagina de configuracion

  server.on("/guardar_conf", guardar_conf); //Graba en la eeprom la configuracion

  server.on("/escanear", escanear); //Escanean las redes wifi disponibles
  
  server.begin();

  while (true) {
      server.handleClient();
  }
}

//---------------------GUARDAR CONFIGURACION-------------------------
void guardar_conf() {
  
  Serial.println(server.arg("ssid"));//Recibimos los valores que envia por GET el formulario web
  grabar(0,server.arg("ssid"));
  Serial.println(server.arg("pass"));
  grabar(50,server.arg("pass"));

  mensaje = "Configuracion Guardada...";
  paginaconf();
}

//----------------Función para grabar en la EEPROM-------------------
void grabar(int addr, String a) {
  int tamano = a.length(); 
  char inchar[50]; 
  a.toCharArray(inchar, tamano+1);
  for (int i = 0; i < tamano; i++) {
    EEPROM.write(addr+i, inchar[i]);
  }
  for (int i = tamano; i < 50; i++) {
    EEPROM.write(addr+i, 255);
  }
  EEPROM.commit();
}

//-----------------Función para leer la EEPROM------------------------
String leer(int addr) {
   byte lectura;
   String strlectura;
   for (int i = addr; i < addr+50; i++) {
      lectura = EEPROM.read(i);
      if (lectura != 255) {
        strlectura += (char)lectura;
      }
   }
   return strlectura;
}

//---------------------------ESCANEAR----------------------------
void escanear() {  
  int n = WiFi.scanNetworks(); //devuelve el número de redes encontradas
  Serial.println("escaneo terminado");
  if (n == 0) { //si no encuentra ninguna red
    Serial.println("no se encontraron redes");
    mensaje = "no se encontraron redes";
  }  
  else
  {
    Serial.print(n);
    Serial.println(" redes encontradas");
    mensaje = "";
    for (int i = 0; i < n; ++i)
    {
      // agrega al STRING "mensaje" la información de las redes encontradas 
      mensaje = (mensaje) + "<p>" + String(i + 1) + ": " + WiFi.SSID(i) + " (" + WiFi.RSSI(i) + ") Ch: " + WiFi.channel(i) + " Enc: " + WiFi.encryptionType(i) + " </p>\r\n";
      
      delay(10);
    }
    Serial.println(mensaje);
    paginaconf();
  }
}





void setup() {
Serial.begin(115200);
// sensor baud rate is 9600
pmsSerial.begin(9600);
EEPROM.begin(512);

//******************
mySerial.begin(9600);
  myMHZ19.begin(mySerial);
  // Turn auto calibration ON (OFF autoCalibration(false))
  myMHZ19.autoCalibration();
//*****************

//pinMode(CO2_IN, INPUT); // Declaramos como entrada el pin de PWM 
   //configuración de salidas
//pinMode(BotonWifi, INPUT_PULLUP);  //D4
  if (digitalRead(BotonWifi) == 0) {
    modoconf();
  }

leer(0).toCharArray(ssid, 50);
  leer(50).toCharArray(pass, 50);

 GSheet.printf("ESP Google Sheet Client v%s\n\n", ESP_GOOGLE_SHEET_CLIENT_VERSION);

// Connect to Wi-Fi
  setup_wifi();


  pinMode(relayPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);
  pinMode(LVerde,OUTPUT);                // 12 VERDE - Funcionamiento Correcto
  digitalWrite(relayPin, LOW);
  digitalWrite(buzzerPin, LOW);
  digitalWrite(LVerde,LOW);

 

pinMode(ADC0, INPUT);
pinMode(ADC2, INPUT);
pinMode(ADC4, INPUT);
pinMode(ADC1, INPUT);  
  initBME680();
  initSDCard();
 

  // If the data.txt file doesn't exist
  // Create a file on the SD card and write the data labels
  File file = SD.open("/dato.csv");
  if(!file) {
    Serial.println("File doesn't exist");
    Serial.println("Creating file...");
    writeFile(SD, "/dato.csv", "Fecha ,hora ,PM1.0 ,PM2.5 ,PM10,°C,%,hPa,m,k,IAQ,CO2b,BVOCe,NO2,NH3,CO,CO2a,s,MP,Vm,Vp \r\n");
  }
  else {
    Serial.println("File already exists");  
  }
  file.close();


  //Parametros de configuración de NPT server

 
//   /*---------set with NTP---------------*/
 configTime(gmtOffset_sec, daylightOffset_sec, ntpServer);
  struct tm timeinfo;
 if (getLocalTime(&timeinfo)){
  delay(200);
  rtc.setTimeStruct(timeinfo); }
 

    // Set the callback for Google API access token generation status (for debug only)
    GSheet.setTokenCallback(tokenStatusCallback);

    // Set the seconds to refresh the auth token before expire (60 to 3540, default is 300 seconds)
    GSheet.setPrerefreshSeconds(10 * 60);

    // Begin the access token generation for Google API authentication
    GSheet.begin(CLIENT_EMAIL, PROJECT_ID, PRIVATE_KEY);


/*Inicio del anemometro*/

 setupanemometro() ;

//inicio de servidor

server.on("/", handle_OnConnect);
  server.onNotFound(handle_NotFound);
 
  server.begin();
  Serial.println("HTTP server started");




  Serial.println(VersionF);
  Serial.println(Nmedidor);

}
 


//Parte del codigo de la estructura del PMS5003
struct pms5003data {
  uint16_t framelen;
  uint16_t pm10_standard, pm25_standard, pm100_standard;
  uint16_t pm10_env, pm25_env, pm100_env;
  uint16_t particles_03um, particles_05um, particles_10um, particles_25um, particles_50um, particles_100um;
  uint16_t unused;
  uint16_t checksum;
};
 
struct pms5003data data;




void loop() {
  
  
  
  //se obtiene fecha y datos para etiquetar información

  fecha1 = rtc.getTime("%d/%m/%Y");
    
    AA = rtc.getTime("%Y");
    mes = rtc.getTime("%m");
    dia = rtc.getTime("%d");
    hora = rtc.getTime("%H");
    minuto = rtc.getTime("%M");
    minuto2= minuto.toInt();  
    fecha2 = rtc.getTime("%H:%M:%S");
     fecha3=fecha1+" "+fecha2;// se envia en formato de computadora



     //Actualizar fecha de hora en la red en caso de no actualzar por alguna razon
      
      if( AA<"2000" ){
       fechn++;
        
        if (fechn==1)
        {envio15 = 0; //est se puso para evitar que envie dos veces
        s15 =0;
        }

       if (fechn==13   )//Cuenta doce veces para eliminar el contador y este libre en el proximo envio
       {  fechn=0; }


        /*Esta funcion se agrega para que una vez verifique que esta conectado*/
     if (WiFi.status() == WL_CONNECTED) {
    Serial.println("Conectado a WIFI");//  No hace nada
    //Revisa la hora si esta correcta
           configTime(gmtOffset_sec, daylightOffset_sec, ntpServer);
      delay(10);
      struct tm timeinfo;
    if (getLocalTime(&timeinfo)){
      delay(10);
        rtc.setTimeStruct(timeinfo); 
            }


      }else { 
        WiFi.disconnect();
     Serial.println("Reconectando a WiFi...");
     // Connect to Wi-Fi
      WiFi.reconnect();
             }
        /* fin de prueba de conexión*/

   
            }
      

  
if(minuto2 == 0 || minuto2 == 15 || minuto2 == 30 || minuto2 == 45)
{envio15 = 1;    checktime=0;//reinicia la bandera de checar un minuto antes la hora correcta
     
} 
  else { envio15 = 0; s15 =0; }



 //if( minuto2 == 58 || minuto2 == 13 || minuto2 == 28 || minuto2 == 43 )
 if( minuto2 == 14 )
 {// Se encarga de cada hora en el minuto 15 realizar un ajuste de hora
     
     if(checktime==0)
     {

        //check time se encarga de que solo se revise una vez el tiempo antes de los 15  minutos
      
                /*Esta funcion se agrega para que una vez verifique que esta conectado*/
     if (WiFi.status() == WL_CONNECTED) {
    Serial.println("Conectado a WIFI");//  No hace nada
    //Revisa la hora si esta correcta
           configTime(gmtOffset_sec, daylightOffset_sec, ntpServer);
      delay(10);
      struct tm timeinfo;
    if (getLocalTime(&timeinfo)){
      delay(10);
        rtc.setTimeStruct(timeinfo); 
            }


      }else { 
        WiFi.disconnect();
     Serial.println("Reconectando a WiFi...");
     // Connect to Wi-Fi
      WiFi.reconnect();
             }
        /* fin de prueba de conexión*/


   checktime=1;     
      }    
          
            }



if (readPMSdata(&pmsSerial))// adquicisión de la medición
   {
       //Get sensor readings
   
    pm10 = data.pm10_env;
    pm25= data.pm25_env;
    pm100= data.pm100_env;
   
  }  




   
if (iaqSensor.run()) { // If new data is available
    //Get sensor readings
    temp =iaqSensor.temperature;
    hum = iaqSensor.humidity;
    pres =iaqSensor.pressure/100.0;
    //alt=iaqSensor.pressure;//(SEALEVELPRESSURE_HPA);
    gas=iaqSensor.gasResistance/1000;
    iaq=iaqSensor.iaq;
    co2b=iaqSensor.co2Equivalent;
    Bvoce=iaqSensor.breathVocEquivalent;

    output = "IAQ:" + String(iaqSensor.iaq);
    output += ",IAQAcu:" + String(iaqSensor.iaqAccuracy);
    output += ",SIAQ:" + String(iaqSensor.staticIaq);
    output += ",CO2b:" + String(iaqSensor.co2Equivalent);
    output += "ppm,BVOCe:" + String(iaqSensor.breathVocEquivalent);
    output += "ppm,RTem:" + String(iaqSensor.rawTemperature);
    output += "°C,RHum:" + String(iaqSensor.rawHumidity);
    output += "%,GasR:" + String(iaqSensor.gasResistance/1000);
    output += "K,Establestatus:" + String(iaqSensor.stabStatus);
    output += "(1=ok),Runstatus:" + String(iaqSensor.runInStatus);
    output += "(1=ok),Gas%:" + String(iaqSensor.gasPercentage);
    //output = " IAQ, IAQ accuracy, Static IAQ, CO2 equivalent, breath VOC equivalent, raw temp[°C],raw relative humidity [%], gas [Ohm], Stab Status, run in status, comp temp[°C], comp humidity [%], gas percentage";
    }else {
   checkIaqSensorStatus();
 }

 //Seccion de impresion de valores
  if ((millis() - lastTime) > timerDelay)
  { s5++;// acumulador de cuenta de cada muestra a 500ms
    acpm1=acpm1+pm10;
    acpm2=acpm2+pm25;
    acpm3=acpm3+pm100;
    
       lastTime = millis();

  }

  NO2= analogRead(ADC2);//NO2
  NH3= analogRead(ADC0);//NH3
  CO= analogRead(ADC4);//CO   int16_t
  //velocidad=analogRead(ADC1);
if ((millis() - lastTime2) > 6000)
{//Leer cada 5 segundos el CO2


nivelCO2 = myMHZ19.getCO2();
 




lastTime2 = millis();


}



  if ((millis() - tiempo1) > timeimprimir)
  {   
    // Envía un comando Modbus para leer la velocidad
  byte modbusCommand[] = {0x01, 0x03, 0x00, 0x00, 0x00, 0x01, 0x84, 0x0A}; // Ejemplo de comando Modbus
  sendModbusCommand(modbusCommand, sizeof(modbusCommand));
   // Espera y lee la respuesta del sensor
 
    //Codigo para calcular altura e función de la presión
  float p0 = 1013.25; //milibares
  float tk = temp + 273.15;
  float pd = pow((p0 / pres), (1 / 5.25611));
  float alt = (pd - 1) * tk / 0.0065;
    //termina codigo para calcular altura

      val1= String(pm10,1);
      val2= String(pm25,1);
      val3= String(pm100,1);
      temps= String(temp,1);
      hums= String(hum,1);
      press= String(pres,1);
      alts= String(alt,1);
      gass=String(gas,1);
      iaqs=String(iaq,1);
      co2bs=String(co2b,1);
      Bvoces=String(Bvoce*10,1);
      ppm_pwms=String(nivelCO2,1);
      stspeed_mps=String(speed_mps,1);   

    Serial.println("Monitor de Calidad de Aire");
 
    Serial.println("PM1.0 :" + val1 + "(ug/m3)");
 
    Serial.println("PM2.5 :" + val2 + "(ug/m3)");
 
    Serial.println("PM10  :" + val3 + "(ug/m3)");
 
    //Serial.println("");
    Serial.println(rtc.getTime("%d/%m/%Y %H:%M:%S"));   // (String) returns time with specified format 
   // fecha3=fecha1+" "+fecha2;
   //Serial.println(fecha3);
    //porbar la union de fecha 1 y 2 en fecha 3
    //Serial.println(pm10);
    //Serial.println(pm25);
   // Serial.println(pm100);
    Serial.print(temp); Serial.print("°C ");
    Serial.print(hum);Serial.println(" %");
    Serial.print(pres); Serial.print(" hPa ");
    Serial.print(alt);Serial.println(" m");
     Serial.print(gas);Serial.println(" Kohms");
    Serial.println(s5);
    Serial.println(acpm1);
    Serial.println(output);
    Serial.println("NO2:" + String(NO2,1) + "ppm");
    Serial.println("NH3:" + String(NH3,1) + "ppm");
    Serial.println("CO:" + String(CO,1) + "ppm");
    Serial.println("CO2:" + String(nivelCO2,1) + "ppm");
   
   speed_mps = readModbusResponse();
  acpm4=acpm4 + speed_mps;// suma las velocidades cada segundo
            svel++;
  if (speed_mps >= 0) {
    Serial.print("Velocidad: ");
    Serial.print(speed_mps);
    Serial.println(" km/h");
    Serial.print(speed_mps* 0.2778);
    Serial.println(" m/s");
  }

   digitalWrite(LVerde, !digitalRead(LVerde));//Enciende y apaga un led verde
   tiempo1 = millis();
  }

 
  if (envio15 == 1 && s15 == 0) {

    /*Esta funcion se agrega para que una vez verifique que esta conectado*/
     if (WiFi.status() == WL_CONNECTED) {
    Serial.println("Conectado a WIFI");//  No hace nada
   
      }else { 
        WiFi.disconnect();// se desconecta
          Serial.println("Reconectando a WiFi...");
      WiFi.reconnect();
       // WiFi.setAutoReconnect(true);
             }
      /*   fin de prueba de conexión*/

        // Call ready() repeatedly in loop for authentication checking and processing
    ready = GSheet.ready(); //Llamar a ready()  para verificar y procesar la autenticación antes de enviar cada 15min
//Calculo del promedio para guardar
        prom1=acpm1/s5;//Calculo del promedio en cada una de las muestras durante los 15 minutos
        prom2=acpm2/s5;
        prom3=acpm3/s5;
         prom4=acpm4/svel;
       // if (Ge==0)
        s5st=s5;
        
        
    //Concatenate all info separated by commas
    

    dataMessage = String(fecha1) + "," + String(fecha2) + "," + String(prom1,1) + "," + String(prom2,1) + "," + String(prom3,1)+ "," + String(temp,2) + "," + String(hum,2) + "," + String(pres,2) + "," + alts + ","+ String(gas,2) + ","+ String(iaq,2) + ","+ String(co2b,2) + ","+ String(Bvoce,2) + "," + String(NO2,1) + "," + String(NH3,1) + ","+ String(CO,1) + ","+ ppm_pwms + ","+ s5st +","+ Nmedidor + ","+ stspeed_mps + "," + String(prom4,1) +"\r\n";
    Serial.print("Saving dato: ");
    Serial.println(dataMessage);
        //Append the data to file
    appendFile(SD, "/dato.csv", dataMessage.c_str());

    
    s15 =1; //Bandera de aseguramiento que solo un dato se envia
    acpm1=0;//resetea los acumuladores de información
    acpm2=0;
    acpm3=0;
    acpm4=0;
    //enviarMedida();
    enviargoogle(); //Envia ala hoja de google la información NORMAL
    s5=0;// resetea los conteos de las 900 muestras de los 15 minutos a cada 1000ms
    svel=0; // acumulador de contes de sensor de velocidad

  }


  if (envio15 == 1 &&   Ge == 1) //Funcion para enviar otra vez en caso de recibir un error desconocido de la pagina
{ 
 enviargoogle(); //Envia ala hoja de google la información aqui por falla
 //WiFi.disconnect();// se desconecta
 //WiFi.reconnect(); //setup_wifi();// Reconecta con todos los parametros despues de un segundo intento de enviar los datos
  errorssl++;
 if(errorssl==2)
  {   WiFi.disconnect();// se desconecta
       leer(0).toCharArray(ssid, 50);// lee las claves de la eeprom es lo unico que cambia
      leer(50).toCharArray(pass, 50);
       setup_wifi();// Carga nuevamente la clave de todo
   Serial.println("Reconectando a WiFi...");
      //WiFi.reconnect();
    }

  // if(errorssl==4)  //Reinicio pero no sabemos si alcanzara en un minuto
  //  {Serial.println("Reinciando...");
  //   ESP.restart();
  //  } 

}


if(errorssl==4) //  Colocar aqui en caso de que no se reinicie
   {Serial.println("Reinciando...");
    ESP.restart();
   }


if (val2.toFloat() >= 150)
  {
    digitalWrite(relayPin, HIGH);
    digitalWrite(buzzerPin, HIGH);
  }
  else
  {
    digitalWrite(relayPin, LOW);
    digitalWrite(buzzerPin, LOW);
  }

  server.handleClient();



}

void tokenStatusCallback(TokenInfo info){
    if (info.status == token_status_error){
        GSheet.printf("Token info: type = %s, status = %s\n", GSheet.getTokenType(info).c_str(), GSheet.getTokenStatus(info).c_str());
        GSheet.printf("Token error: %s\n", GSheet.getTokenError(info).c_str());
    }
    else{
        GSheet.printf("Token info: type = %s, status = %s\n", GSheet.getTokenType(info).c_str(), GSheet.getTokenStatus(info).c_str());
    }
}

//Seccion de adquision de datos en buffer
boolean readPMSdata(Stream *s) {
  if (! s->available()) {
    return false;
  }
  
  // Read a byte at a time until we get to the special '0x42' start-byte
  if (s->peek() != 0x42) {
    s->read();
    return false;
  }
 
  // Now read all 32 bytes
  if (s->available() < 32) {
    return false;
  }
    
  uint8_t buffer[32];    
  uint16_t sum = 0;
  s->readBytes(buffer, 32);
 
  // get checksum ready
  for (uint8_t i=0; i<30; i++) {
    sum += buffer[i];
  }
 
  /* debugging
  for (uint8_t i=2; i<32; i++) {
    Serial.print("0x"); Serial.print(buffer[i], HEX); Serial.print(", ");
  }
  Serial.println();
  */
  
  // The data comes in endian'd, this solves it so it works on all platforms
  uint16_t buffer_u16[15];
  for (uint8_t i=0; i<15; i++) {
    buffer_u16[i] = buffer[2 + i*2 + 1];
    buffer_u16[i] += (buffer[2 + i*2] << 8);
  }
 
  // put it into a nice struct :)
  memcpy((void *)&data, (void *)buffer_u16, 30);
 
  if (sum != data.checksum) {
    Serial.println("Checksum failure");
    return false;
  }
  // success!
  return true;
}



void handle_OnConnect()
{
  server.send(200, "text/html", SendHTML(val1.toFloat(), val2.toFloat(), val3.toFloat(),temps.toFloat(),hums.toFloat(),press.toFloat(),alts.toFloat(),gass.toFloat(),iaqs.toFloat(),co2bs.toFloat(),Bvoces.toFloat(),ppm_pwms.toFloat(),stspeed_mps.toFloat(),AA.toFloat(),mes.toFloat(),dia.toFloat(),hora.toFloat(),minuto.toFloat() )  );
  
}
 
 
void handle_NotFound()
{
  server.send(404, "text/plain", "Not found");
}
 
String SendHTML(int val1, int val2, int val3,int temps,int hums,int press,int alts,int gass,int iaqs,int co2bs,int Bvoces,int ppm_pwms,float stspeed_mps, int AA,int mes,int dia,int hora,int minuto)
{
  String ptr = "<!DOCTYPE html> <html>\n";
  ptr += "<head><meta name=\"viewport\" content=\"width=device-width, initial-scale=1.0, user-scalable=no\">\n";
  ptr += "<title>Estacion Meteorologica Inalambrica </title>\n";
  ptr += "<style>html { font-family: Helvetica; display: inline-block; margin: 0px auto; text-align: center;}\n";
  ptr += "body{margin-top: 50px;} h1 {color: #444444;margin: 50px auto 30px;}\n";
  ptr += "p {font-size: 24px;color: #444444;margin-bottom: 10px;}\n";
  ptr += "</style>\n";
  ptr += "<script>\n";
  ptr += "setInterval(loadDoc,1000);\n";
  ptr += "function loadDoc() {\n";
  ptr += "var xhttp = new XMLHttpRequest();\n";
  ptr += "xhttp.onreadystatechange = function() {\n";
  ptr += "if (this.readyState == 4 && this.status == 200) {\n";
  ptr += "document.body.innerHTML =this.responseText}\n";
  ptr += "};\n";
  ptr += "xhttp.open(\"GET\", \"/\", true);\n";
  ptr += "xhttp.send();\n";
  ptr += "}\n";
  ptr += "</script>\n";
  ptr += "</head>\n";
  ptr += "<body>\n";
  ptr += "<div id=\"webpage\">\n";
  ptr += "<h1>Monitor de Material Particulado Lomas4 Interior </h1>\n";
 
  ptr += "<p>PM1.0: ";
  ptr += val1;
  ptr += " ug/m3</p>";
 
  ptr += "<p>PM2.5: ";
  ptr += val2;
  ptr += " ug/m3</p>";
 
  ptr += "<p>PM10: ";
  ptr += val3;
  ptr += " ug/m3</p>";
  
  ptr += "<p>Temperatura: ";
  ptr += temps;
  ptr += " °C </p>";

   ptr += "<p>Humedad: ";
  ptr += hums;
  ptr += " % </p>";
 
  ptr += "<p>Presión: ";
  ptr += press;
  ptr += " hPa </p>";
 
  ptr += "<p>Altura: ";
  ptr += alts;
  ptr += " m </p>";

  ptr += "<p>Gas: ";
  ptr += gass;
  ptr += " Kohms </p>";

  ptr += "<p>IAQ: ";
  ptr += iaqs;
  ptr += "</p>";

  ptr += "<p>CO2b: ";
  ptr += co2bs;
  ptr += " ppm </p>";

  ptr += "<p>VOC en el aliento: ";
  ptr += Bvoces;
  ptr += " ppm </p>";

  // ptr += "<p>CO2 MHZ: ";
  // ptr += ppm_pwms;
  // ptr += " ppm </p>";

  ptr += "<p>Velocidad: ";
  ptr += stspeed_mps;
  ptr += " Km/h </p>";


  ptr += "<p>Año: ";
  ptr += AA;
  ptr += " ";

  ptr += "Mes: ";
  ptr += mes;
  ptr += " ";
  
  ptr += "Dia: ";
  ptr += dia;
  
  ptr += "<p>Hora: ";
  ptr += hora;
  ptr += ":";
  ptr += minuto;
  
  ptr += "</div>\n";
  ptr += "</body>\n";
  ptr += "</html>\n";
  return ptr;
}
