# Sterownik LCD 16x2 (I2C) oraz UART na STM32G474RE

Własny sterownik wyświetlacza alfanumerycznego HD44780 (z konwerterem I2C PCF8574) napisany bez użycia gotowych bibliotek zewnętrznych, sterowany z poziomu terminala Linuxa (Bash).

## Sprzęt i połączenia
- **Mikrokontroler:** NUCLEO-G474RE (STM32G474RE)
- **Wyświetlacz:** LCD 16x2 + konwerter I2C PCF8574 (adres `0x27`)
- **I2C1:** `PB8` (SCL), `PB9` (SDA)
- **LPUART1 (ST-Link VCP):** `PA2` (TX), `PA3` (RX) – prędkość `115200 8N1`
- **TIM2 CH1 (PWM podświetlenia):** `PA0` (`A0`) przez rezystor do pinu LED

## Zaimplementowane funkcje
- Obsługa LCD w trybie 4-bitowym przez I2C
- Odbiór znaków z PC w oparciu o przerwania UART (`HAL_UART_Receive_IT`) i bufor kołowy (Ring Buffer)
- Dwukierunkowe przewijanie napisów dłuższych niż 16 znaków (`0x18` / `0x1C`)
- Regulacja jasności podświetlenia sygnałem PWM (w trakcie testów)

## Własny protokół sterujący z terminala (Bash)
Konfiguracja portu w Linuxie:
```bash
stty -F /dev/ttyACM0 115200 raw -echo
```

Komendy wysyłane na `/dev/ttyACM0`:
- `#` – wyczyść ekran i ustaw kursor na początku 1. linii
- `%` – przejdź na początek 2. linii
- `*XX` – ustaw jasność podświetlenia w zakresie `00`–`99`

Przykład użycia:
```bash
printf "%s" "#Linia 1%Linia 2" > /dev/ttyACM0
```
2026.12.13

# Sterownik wyświetlacza HD44780 i komunikacja UART (STM32G474RE)

Projekt obejmuje samodzielnie napisany driver ekranu 16x2 (z ekspanderem I2C) oraz dwukierunkowy interfejs sterujący z powłoki Bash bez zewnętrznych bibliotek.

## Konfiguracja sprzętowa
- **Płytka rozwojowa:** NUCLEO-G474RE
- **Wyświetlacz:** moduł 16x2 z konwerterem PCF8574 (adres `0x27`)
- **Magistrala I2C1:** `PB8` (SCL) oraz `PB9` (SDA)
- **Interfejs LPUART1:** `PA2` (TX) i `PA3` (RX), transmisja `115200 8N1`
- **Wyjście PWM (TIM2 CH1):** `PA0` (`A0`) podpięte przez rezystor `100 Ω` do pinu `LED` ekspandera

## Możliwości oprogramowania
- Sterowanie ekranem w trybie 4-bitowym po magistrali I2C.
- Nieblokujący odbiór danych na przerwaniach UART z buforem kołowym (64 bajty).
- Płynne przewijanie długich napisów w obie strony (`0x18` i `0x1C`) z korektą długości `char_count - 15`.
- Sprzętowa regulacja jasności podświetlenia (`0–100%`) za pomocą timera `TIM2` z automatycznym zatwierdzaniem po `5 ms` bezczynności.
- Obsługa bajtu ucieczki (`0x01`) umożliwiającego wyświetlanie znaków zastrzeżonych.

## Składnia poleceń z terminala
Inicjalizacja portu szeregowego pod Linuxem:
```bash
stty -F /dev/ttyACM0 115200 raw -echo
```

Dostępne rozkazy wysyłane na `/dev/ttyACM0`:
- `#` – wyczyszczenie ekranu i powrót kursora na początek 1. wiersza
- `%` – przejście na początek 2. wiersza
- `*0` do `*100` – ustawienie wypełnienia PWM podświetlenia (zatwierdzane znakiem sterującym lub po `5 ms`)
- `\x01` – bajt ucieczki przed znakiem specjalnym (np. `\x01%` wypisuje dosłowny symbol procenta)

Przykład użycia z powłoki Bash:
```bash
printf '%b' '*85#Jasność: 85\x01%' > /dev/ttyACM0
```
while :; do printf '%s\n' "*$x" > /dev/ttyACM0; sleep .1; printf '%b' "#backlight: ${x}\x01%" > /dev/ttyACM0; [ $x = "100" ] && direct=1; [ "$x" = "0" ] && direct=0; [ "$direct" = "0" ] && x=$(($x+10)) || x=$(($x-10)); echo $x; sleep 1; done
