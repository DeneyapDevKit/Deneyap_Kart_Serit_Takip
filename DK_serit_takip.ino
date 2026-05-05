#include <Deneyap_CiftKanalliCizgiAlgilama.h> 

// Deneyap Çift Kanallı Çizgi Algılayıcı kutuphanesinin eklenmesi #include <Deneyap_CiftKanalliMotorSurucu.h> // Deneyap Çift  Kanallı Motor Sürücü kütüphanesi eklenmesi 

DualMotorDriver MotorSurucu; // DualMotorDriver  için class tanımlanması 

LineFollower CizgiAlgilamaSensor; 

// LineFollower için class tanımlaması 

void setup() { 

Serial.begin(115200); 

// Seri haberleşme başlatılması 

if (!CizgiAlgilamaSensor.begin(0x07)) { 

// begin(slaveAdress) fonksiyonu ile cihazların haberleşmesi  başlatılması 

delay(3000); 

Serial.println("I2C bağlantısı başarısız "); 

// I2C bağlantısı başarısız olursa seri port ekranına yazdırılması while (1); 

} 

if (!MotorSurucu.begin(0x16)) { //  

begin(slaveAdress) fonksiyonu ile cihazların haberleşmesi başlatılması,  varsayılan: begin(0x16,500), frekans:500Hz 

delay(3000); 

Serial.println("I2C bağlantısı başarısız"); // I2C bağlantısı  başarısız olursa seri port ekranına yazdırılması 

while(1); 

}  

} 

void loop() { 

MotorSurucu.StandbyMode(ENABLE); // DC motorların  çalışmasının aktif edilmesi 

bool Sensor1Durum = CizgiAlgilamaSensor.ReadLineFollowerDigital1(); // 1.sensorun durumu okunması 

bool Sensor2Durum = CizgiAlgilamaSensor.ReadLineFollowerDigital2(); // 2.sensorun durumu okunması 

if(Sensor1Durum && Sensor2Durum){ // Sağ ve sol sensör 1 değerini  okuyorsa yani çizgi üzerindeyse

MotorSurucu.MotorDrive(MOTOR1, 80, 1); // Sağ motor 1 yönünde 80 hızla ilerle 

MotorSurucu.MotorDrive(MOTOR2, 80, 1); // Sol motor 1 yönünde 80  hızla ilerle 

} 

else{ // Sensörlerden birinden 0 değeri gelmiş ise 

if(!(Sensor1Durum) && !(Sensor2Durum)){ // İki sensör de çizgiden  çıkmış ise 

MotorSurucu.MotorDrive(MOTOR1, 0, 0); // Sağ motor durdur MotorSurucu.MotorDrive(MOTOR2, 0, 0); // Sol motor durdur } 

else if(!(Sensor1Durum)){ // Sağ sensör çizgiden çıkmış ise MotorSurucu.MotorDrive(MOTOR1, 80, 1); // Sağ motor ilerle MotorSurucu.MotorDrive(MOTOR2, 40, 1); // Sol yavaşla } 

else if(!(Sensor2Durum)){ // Sol sensör çizgiden çıkmış ise MotorSurucu.MotorDrive(MOTOR1, 40, 1); // Sağ yavaşla MotorSurucu.MotorDrive(MOTOR2, 80, 1); // Sol motor ilerle } 

} 

}