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
