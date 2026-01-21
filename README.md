# Face Recognition Project

Acest proiect implementează un sistem de recunoaștere facială utilizând un ESP32, un Arduino și o aplicație web bazată pe Flask. Proiectul este destinat să detecteze și să recunoască fețele, afișând informații pe un ecran LCD și controlând LED-uri pentru a indica starea.

## Structura Proiectului

```
face_recognition_project/
├── app.py                 # Aplicația Flask pentru recunoașterea facială
├── capture_face.py        # Script pentru capturarea și salvarea fețelor
├── esp32/
│   └── esp.ino            # Cod pentru ESP32 (conectare la server și control LED-uri)
├── arduino/
│   └── arduino.ino        # Cod pentru Arduino (afișare pe LCD și control 7-segment)
├── templates/
│   └── index.html         # Interfața web pentru aplicația Flask
├── faces/                 # Director pentru salvarea fețelor recunoscute
└── .vscode/               # Configurații pentru Visual Studio Code
```

## Cerințe

### Hardware
- **ESP32**: Conectează-te la WiFi și comunică cu serverul Flask.
- **Arduino**: Controlează un ecran LCD și un afișaj cu 7 segmente.
- **Cameră web**: Pentru capturarea imaginilor în aplicația Flask.
- **LED-uri**: Indică starea (verde pentru recunoscut, roșu pentru nerecunoscut).

### Software
- **Python 3.8+**
- **Flask**: Framework pentru aplicația web.
- **OpenCV**: Pentru procesarea imaginilor.
- **face_recognition**: Bibliotecă pentru recunoașterea facială.
- **Arduino IDE**: Pentru programarea ESP32 și Arduino.

## Configurare

1. **Instalare Dependențe Python**
   În directorul proiectului, rulează:
   ```bash
   pip install -r requirements.txt
   ```

2. **Configurare ESP32**
   - Deschide fișierul [esp32/esp.ino](esp32/esp.ino) în Arduino IDE.
   - Modifică variabilele `ssid` și `password` cu datele rețelei WiFi.
   - Selectează placa ESP32 din meniul **Tools > Board**.
   - Încarcă codul pe ESP32.

3. **Configurare Arduino**
   - Deschide fișierul [arduino/arduino.ino](arduino/arduino.ino) în Arduino IDE.
   - Conectează ecranul LCD și afișajul cu 7 segmente conform pinilor specificați.
   - Selectează placa Arduino din meniul **Tools > Board**.
   - Încarcă codul pe Arduino.

4. **Capturare Fețe**
   - Rulează scriptul [capture_face.py](capture_face.py) pentru a captura și salva fețele:
     ```bash
     python capture_face.py
     ```

5. **Pornire Server Flask**
   - Rulează aplicația Flask:
     ```bash
     python app.py
     ```
   - Accesează interfața web la `http://localhost:8080`.

## Rulare Proiect

1. **Pregătire Hardware**
   - Conectează ESP32 și Arduino la computer prin USB.
   - Asigură-te că LED-urile, ecranul LCD și afișajul cu 7 segmente sunt conectate corect.

2. **Programare ESP32 și Arduino**
   - Deschide fișierele `esp.ino` și `arduino.ino` în Arduino IDE.
   - Selectează placa corespunzătoare (ESP32 sau Arduino) din meniul **Tools > Board**.
   - Încarcă codul pe dispozitivele respective.

3. **Pornire Server**
   - Rulează aplicația Flask:
     ```bash
     python app.py
     ```
   - Asigură-te că serverul este accesibil la adresa `http://localhost:8080`.

4. **Testare**
   - Deschide interfața web pentru a verifica feed-ul video și starea recunoașterii faciale.
   - Verifică LED-urile și afișajele pentru a confirma funcționarea corectă.

## Funcționalitate

1. **ESP32**
   - Se conectează la serverul Flask și primește starea curentă (`status`) și numărul de fețe recunoscute (`count`).
   - Controlează LED-urile:
     - Verde: Față recunoscută.
     - Roșu: Nicio față recunoscută.

2. **Arduino**
   - Primește date de la ESP32 prin UART.
   - Afișează starea pe ecranul LCD și numărul de fețe pe afișajul cu 7 segmente.

3. **Aplicația Flask**
   - Detectează și recunoaște fețele utilizând camera web.
   - Trimite datele către ESP32 și actualizează interfața web.

4. **Interfața Web**
   - Afișează feed-ul video și starea curentă a recunoașterii faciale.

## Exemple

### Interfața Web
![Interfața Web](https://via.placeholder.com/640x360?text=Interfa%C8%9B%C4%83+Web)

### ESP32
- **LED Verde**: Față recunoscută.
- **LED Roșu**: Nicio față detectată.

### Arduino
- **LCD**: Afișează starea curentă.
- **Afișaj 7-segment**: Afișează numărul de fețe recunoscute.

## Autori

- **Georgiana Murariu** - Proiect pentru facultate, semestrul 1, anul 3.

## Licență

Acest proiect este realizat pentru uz educațional și nu este destinat utilizării comerciale.