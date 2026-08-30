# ESP32 RC Controller com PS4

MVP para controlar um carrinho RC (1 motor DC + 1 servo de direção) usando um
controle DualShock 4 (PS4) via Bluetooth, com um ESP32.

## Hardware

- ESP32 DevKit (ou similar)
- Ponte H (ex.: TB6612FNG, L298N ou BTS7960 para correntes maiores)
- Servo de direção (SG90 ou similar)
- Motor DC
- Fonte/BEC adequada à corrente do motor
- Controle DualShock 4 (PS4)

## Pinagem padrão (ajustável em `src/main.cpp`)

| Sinal          | Pino ESP32 |
|----------------|------------|
| MOTOR_PWM_PIN  | 25         |
| MOTOR_IN1_PIN  | 26         |
| MOTOR_IN2_PIN  | 27         |
| SERVO_PIN      | 13         |

## Pareamento do PS4

1. Descubra o endereço MAC Bluetooth do ESP32 (pode ser impresso via
   `Serial.println(WiFi.macAddress())` ou obtido com um sketch auxiliar).
2. No PC/celular, use uma ferramenta (ex. `sixaxispairer` no Linux, ou apps
   Android) para gravar esse MAC como "endereço do host" dentro do DualShock 4
   (conectando o controle via cabo USB uma vez).
3. Ligue o ESP32 e pressione o botão PS no controle. Ele deve conectar
   automaticamente nas próximas vezes.

Referência da biblioteca: https://github.com/aed3/PS4-esp32

## Funcionalidades atuais (MVP)

- Leitura do analógico esquerdo (X = direção, Y = aceleração/ré)
- Deadzone configurável (`STICK_DEADZONE`)
- Controle de motor DC via PWM (LEDC) + direção via ponte H
- Controle do servo de direção
- Failsafe: se o controle desconectar ou parar de enviar dados por mais de
  `FAILSAFE_TIMEOUT_MS`, o motor para e o servo centraliza

## Próximos passos sugeridos

- Suporte a 2 motores (diferencial/tanque) para carros sem servo de direção
- Modos de velocidade (normal/turbo) usando botões do PS4 (R2 como acelerador
  analógico, L2 como ré, botões de ombro para modos)
- Telemetria via Wi-Fi/BLE (bateria, RSSI, estado do failsafe)
- Indicação por LED/buzzer de status de conexão
