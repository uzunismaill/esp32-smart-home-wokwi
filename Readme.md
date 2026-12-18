# ESP32 Smart Home Simulation (Wokwi)
<img width="1915" height="978" alt="image" src="https://github.com/user-attachments/assets/dcf96877-124a-4a3c-b463-2eb55685635f" />
<img width="1917" height="938" alt="image" src="https://github.com/user-attachments/assets/197c9065-ea23-4824-aaa8-7778cd7cc272" />





DHT22, MQ-2, HC-SR04, PIR hareket sensörü, buzzer ve röle modülü kullanan ESP32 akıllı ev erken uyarı ve otomasyon simülasyonu.

- **Wokwi Projesi:** https://wokwi.com/projects/483744613050877953
- **Kütüphane:** `DHT sensor library` (`libraries.txt`)

## Pin Bağlantıları

| Bileşen | Pin / Hat | ESP32 GPIO |
| :--- | :--- | :--- |
| DHT22 | `SDA` (VCC: `3V3`, GND: `GND.1`) | `4` |
| HC-SR04 | `TRIG` / `ECHO` (VCC/GND: breadboard rayı) | `5` / `18` |
| PIR | `OUT` (VCC/GND: breadboard rayı) | `19` |
| MQ-2 | `AOUT` (VCC/GND: breadboard rayı) | `34` |
| Buzzer | `+` (`2`) (`1`: breadboard GND rayı) | `25` |
| Röle Modülü | `IN` (VCC/GND: breadboard rayı) | `23` |

## Eşik Değerleri ve Davranış

- **Gaz / Duman (`GAS_THRESHOLD`):** `1200` (12-bit ADC: 0–4095) veya sıcaklık `>= 55.0°C` olduğunda röleyi açar ve buzzer ile yangın alarmı çalar.
- **Yakınlık (`DIST_ALARM_CM`):** `<= 25.0 cm` olduğunda (yangın alarmı yokken) sesli uyarı verir.
- **Hareket (`PIR`):** Yangın/duman alarmı yoksa `HIGH` durumunda röleyi tetikler ve kısa buzzer sinyali üretir.
- **Not:** Wokwi simülasyon prototipidir; `fireAlarmTone()` ve uyarı satırlarındaki `delay()` çağrıları döngüyü bloklayabilir, fiziksel kartta röle aktif-düşük (`RELAY_ACTIVE_LOW`) ve besleme hatları kontrol edilmelidir.

## Dosyalar

- `sketch.ino`: Sensör okuma, eşik kontrolü ve alarm/röle mantığı.
- `diagram.json`: Wokwi yerleşim ve kablo bağlantıları.
- `libraries.txt`: Gerekli Wokwi kütüphane listesi.
- `wokwi-project.txt`: Proje bağlantı bilgisi.
