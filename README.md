# 🎛️ Raspberry Pi Pico Macro Pad + Controle de Volume

Macro pad com 9 botões programáveis (F13–F21) e encoder rotativo para controle de volume nativo do Windows.

## ✨ Recursos

- 🎹 9 teclas macro (F13–F21)
- 🔊 Controle de volume nativo do Windows
- 🔇 Botão de mute
- ⚡ Baixa latência
- 🖥️ Overlay de volume igual teclado multimídia
- 🔌 Funciona sem Python ou software extra

---

# 📦 Instalação

## 1. Adicione a URL da board RP2040

Na Arduino IDE:

```text
File → Preferences
```

Em:

```text
Additional boards manager URLs
```

adicione:

```text
https://github.com/earlephilhower/arduino-pico/releases/download/global/package_rp2040_index.json
```

---

## 2. Instale a board da Raspberry Pi Pico

Vá em:

```text
Tools → Board → Boards Manager...
```

Pesquise por:

```text
Raspberry Pi Pico/RP2040
```

e instale a versão de:

```text
Earle F. Philhower
```

---

## 3. Selecione a placa

Depois da instalação:

```text
Tools → Board → Raspberry Pi Pico/RP2040/2350
```

Selecione sua Raspberry Pi Pico.

---

## 4. Configure o USB Stack

Em:

```text
Tools → USB Stack
```

selecione:

```text
Adafruit TinyUSB
```

---

# 🚀 Upload do Firmware

## Entrar em modo BOOTSEL

1. Desconecte a Pico do USB
2. Segure o botão **BOOTSEL**
3. Conecte a Pico no PC
4. Solte o botão

A Pico aparecerá como um dispositivo de armazenamento USB.

---

## Upload

Abra o arquivo:

```text
F19SI4ZIJ0A7ZCD.ino
```

e clique em:

```text
Upload
```

---

# 🎮 Funcionamento

## Botões

Os 9 botões enviam:

| Botão | Tecla |
|---|---|
| 1 | F13 |
| 2 | F14 |
| 3 | F15 |
| 4 | F16 |
| 5 | F17 |
| 6 | F18 |
| 7 | F19 |
| 8 | F20 |
| 9 | F21 |

---

## Encoder

| Ação | Função |
|---|---|
| Girar para direita | Volume + |
| Girar para esquerda | Volume - |
| Pressionar | Mute |

---

# 🛠️ Requisitos

- Arduino IDE
- Raspberry Pi Pico
- Biblioteca:
  - Adafruit TinyUSB Library

---

# 🎉 Pronto!

Agora sua Pico funciona como um teclado multimídia USB nativo.

Divirta-se 😄
