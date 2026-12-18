# ESP32 Smart Home Simulation (Wokwi)
<img width="1917" height="972" alt="image" src="https://github.com/user-attachments/assets/d9a2b1f0-7804-410f-9cc2-7a1e8395a8ce" />
<img width="1915" height="836" alt="image" src="https://github.com/user-attachments/assets/a50746a0-298a-4e2a-b007-3e46095b6f9b" />
<img width="1917" height="966" alt="image" src="https://github.com/user-attachments/assets/7d991c12-02cc-491d-8a32-2e2639f65ad8" />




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
