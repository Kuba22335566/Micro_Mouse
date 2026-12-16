# Ściągawka dla programistów – Micromouse (ESP32-WROVER)

Dokument zawiera aktualną mapę pinów oraz kluczowe zasady sprzętowe, które **muszą** zostać uwzględnione w kodzie, aby płytka działała poprawnie i bezpiecznie.

---

## 1. Aktualna pin mapa (ESP32-WROVER)

| Funkcja | GPIO | Podłączenie / Uwagi |
| :--- | :--- | :--- |
| **IMU (MPU-6050)** `SCL / SDA / INT` | **21 / 19 / 18** | Piny IMU: `3 / 4 / 8` (niestandardowe I2C!) |
| **MCP3208** `SCK / MISO / MOSI / CS` | **5 / 27 / 26 / 2** | `CLK / DOUT / DIN / CS` (⚠️ `GPIO 2` – pin rozruchowy) |
| **Lewy silnik** `IN3 / IN4` | **12 / 13** | L293D piny `10 / 15` (⚠️ `GPIO 12` – pin rozruchowy) |
| **Prawy silnik** `IN1 / IN2` | **14 / 25** | L293D piny `2 / 7` |
| **Lewy enkoder** (`OUT A / OUT B`) | **34 / 35** | Piny wyłącznie wejściowe (bez `INPUT_PULLUP`) |
| **Prawy enkoder** (`OUT A / OUT B`) | **36 / 39** | Piny wyłącznie wejściowe `VP / VN` (bez `INPUT_PULLUP`) |
| **Diody IR** (4 szt.) | **22, 23, 32, 33** | `22` (zewn. L), `23` (wewn. L), `32` (wewn. P), `33` (zewn. P) |
| **Przyciski** (2 szt.) | **4, 15** | Podpięte do `GND` (`INPUT_PULLUP`) |
| **ZAKAZANE / WOLNE** | **16, 17, 0, 1, 3, 6–11** | `16, 17` = PSRAM, `6–11` = Flash, `1, 3` = USB, `0` = BOOT |

---

## 2. Niestandardowe piny I2C i SPI (obowiązkowe w `setup()`)

Magistrale są przemapowane względem domyślnych pinów ESP32, więc standardowe `Wire.begin()` i `SPI.begin()` **nie zadziałają**.

* **MPU-6050 (I2C):** `SDA = 19`, `SCL = 21`, `INT = 18` (domyślny adres `0x68`).
  ```cpp
  Wire.begin(19, 21); // Składnia: Wire.begin(SDA, SCL);
  ```
* **MCP3208 (SPI):** `SCK = 5`, `MISO = 27`, `MOSI = 26`, `CS = 2`.
  ```cpp
  pinMode(2, OUTPUT);
  digitalWrite(2, HIGH);    // CS nieaktywny na starcie
  SPI.begin(5, 27, 26, 2);  // Składnia: SPI.begin(SCK, MISO, MOSI, CS);
  ```
  * **Uwaga:** MCP3208 jest **12-bitowy** (zwraca wartości `0–4095`). Jeśli przy testach zwraca ciągle `0` lub `4095`, zamień w kodzie `26` z `27`.

---

## 3. Silniki i mostek L293D (PWM bez pinów `EN`)

* **Brak sterowania przez `EN1`/`EN2`:** Piny `EN` są na stałe podpięte do `+5V`. Prędkość regulujemy podając **PWM bezpośrednio na piny `IN1–IN4`**:
  * Jazda do przodu: `IN1 = PWM`, `IN2 = 0`
  * Jazda do tyłu: `IN1 = 0`, `IN2 = PWM`
  * Hamowanie: oba na `HIGH`
* **Odwrócony układ:** Lewy silnik to `IN3 / IN4` (`GPIO 12, 13`), a prawy to `IN1 / IN2` (`GPIO 14, 25`).
* **Bezpieczny start:** W pierwszych linijkach `setup()` ustaw wszystkie 4 piny silników jako `OUTPUT` i stan `LOW`, aby robot nie ruszył samoczynnie po resecie.
* **Kierunek obrotów:** Jeśli któreś koło kręci się w złą stronę, nie przelutowujcie kabli – wystarczy zamienić definicje pinów w kodzie.

---

## 4. Enkodery (`34, 35, 36, 39`)

* **Brak wewnętrznego pull-upa:** Piny `34, 35, 36 (VP), 39 (VN)` są wyłącznie wejściowe i **nie mają** wbudowanych rezystorów `INPUT_PULLUP`. Zawsze konfiguruj je jako:
  ```cpp
  pinMode(pin, INPUT);
  ```
* **Zliczanie impulsów:** Używaj przerwań sprzętowych (`attachInterrupt` z funkcją oznaczoną `IRAM_ATTR`) lub wbudowanego w ESP32 sprzętowego licznika impulsów (**PCNT**), aby nie gubić kroków przy szybkiej jeździe.
* **Kierunek zliczania:** Jeśli enkoder zlicza w dół przy jeździe do przodu, zamień w kodzie pin `A` z `B`.

---

## 5. Czujniki ścian (Diody IR + MCP3208)

* **Pomiar różnicowy (odporność na światło otoczenia):** Nie świeć diodami IR (`GPIO 22, 23, 32, 33`) cały czas na stałe. Dla każdego czujnika wykonuj sekwencję:
  1. Odczytaj fototranzystor przy **wyłączonej** diodzie (`tlo`).
  2. Włącz diodę IR i odczekaj `50–100 µs` (`delayMicroseconds`).
  3. Odczytaj fototranzystor (`z_dioda`) i natychmiast wyłącz diodę.
  4. Wynik końcowy: `odczyt = z_dioda - tlo`.
* **Sekwencyjne odczyty:** Czytaj po jednej parze (dioda + fototranzystor) naraz. Zapobiega to wzajemnemu zakłócaniu się czujników i oszczędza prąd na linii `3.3V`.

---

## 6. Przyciski i piny zakazane

* **Przyciski (`GPIO 4` i `15`):** Podpięte do masy – używaj `pinMode(pin, INPUT_PULLUP);` (wciśnięcie = `LOW`). Pamiętaj o programowym debouncingu (`20–50 ms`). Nie trzymaj przycisku na `GPIO 15` w momencie włączania zasilania.
* **Nie używaj w kodzie:**
  * `GPIO 16, 17` – fizycznie zajęte przez pamięć PSRAM (specyficzne dla WROVERA).
  * `GPIO 6–11` – wewnętrzna pamięć Flash.
  * `GPIO 1, 3` – komunikacja USB / Serial.
  * `GPIO 0` – przycisk `BOOT`.

---

## 7. Wgrywanie kodu i debugowanie na biurku

* **Zawsze wgrywaj kod z odpiętą baterią LiPo** – unikniesz sytuacji, w której robot ucieknie z biurka przy restarcie.
* **Testy na samym USB:** Przy podpiętym samym kablu USB działają ESP32, MPU-6050, MCP3208, diody IR, przyciski i enkodery. Nie działają tylko silniki (brak `7.4V` na `Vs` w L293D) – można bezpiecznie testować elektronikę i kręcić kołami ręką, obserwując Serial Monitor.
* **Szybki test pinów rozruchowych (`GPIO 2` i `GPIO 12`):**
  1. Wgraj prosty szkic przez samo USB (jeśli przejdzie bez `Failed to connect`, `GPIO 2` nie przeszkadza).
  2. Zrestartuj płytkę (`EN`) i sprawdź, czy na Serial Monitorze nie ma błędów `flash read err`.
  3. Odepnij USB i podłącz baterię LiPo – jeśli program normalnie startuje, `GPIO 12` również nie wymaga przeróbek (w przeciwnym razie dolutuj rezystor `10 kΩ` między `GPIO 12` a `GND`).