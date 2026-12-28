# Foco motorizado — ESP32-S3 + 28BYJ-48

Firmware do motor que gira o pinhão do suporte do microscópio. As peças impressas ficam em
`imprimir/4_foco_motorizado/` (pinhão de peça única e espaçador) e `imprimir/5_caixa_controle/`
(caixa dos botões e das placas).

Testado com a placa **ESP32-S3 YD** (compatível com a DevKitC-1), um 28BYJ-48 de **5 V** e a placa ULN2003.

## Ligação

Todos os pinos usados ficam no mesmo lado da placa (J1): só esse lado precisa de barra de pinos.

| De | Para |
|---|---|
| ULN2003 IN1 | GPIO 4 |
| ULN2003 IN2 | GPIO 5 |
| ULN2003 IN3 | GPIO 6 |
| ULN2003 IN4 | GPIO 7 |
| ULN2003 `+` | 5V |
| ULN2003 `−` | GND |
| Botão **sobe** | GPIO 15 ↔ GND |
| Botão **desce** | GPIO 16 ↔ GND |

- O motor 28BYJ-48 encaixa no conector branco da placa ULN2003.
- Os botões não precisam de resistor: o ESP32 usa o pull-up interno.
- Alimentação pelo USB: o motor puxa ~350 mA andando e o firmware desliga as bobinas quando ele para.
- Na placa YD, se o pino 5V não tiver tensão com a placa ligada pelo USB, feche o jumper de solda
  **IN-OUT** perto do conector.

## Uso

Os botões são 8×8 **com trava** (aperta e fica travado; aperta de novo e solta).

| Ação | O que faz |
|---|---|
| Travar um botão | anda: 1 s bem devagar (~0,4 mm/s, para o ajuste fino), depois acelera em 2 s até ~10 rpm (~5,7 mm/s) |
| Destravar | para |
| Os dois travados por 3 s | marca a posição atual como **topo** e liga os limites de curso; o motor dá um tranquinho para confirmar. Destrave os dois depois |

- **Ajuste fino:** trave e destrave logo em seguida.
- Ligou com um botão travado? O motor não anda até você destravar (só a mudança conta).
- **Primeira vez:** suba a lente até o ponto mais alto que você quer usar e marque o topo (os dois botões
  por 3 s, ou `z` na serial). A partir daí o firmware não deixa passar do topo nem descer mais que 88 mm,
  então a cremalheira nunca sai da caixa.
- A posição fica gravada quando o motor para. Desligado, a redução do motor segura a cremalheira, então
  ao religar continua valendo. Se mexer na cremalheira com o motor desligado, marque o topo de novo.
- Se **sobe** fizer a lente descer, troque `INVERTE` para `true` no começo do `src/main.cpp`.

### Serial (115200)

O firmware ecoa o que você digita. Os comandos terminam com Enter; as setas funcionam direto, como o
jog de uma CNC.

| Comando | O que faz |
|---|---|
| ↑ / ↓ | sobe / desce um passo de jog |
| → / ← | aumenta / diminui o passo de jog (0,02 · 0,05 · 0,1 · 0,2 · 0,5 · 1 · 2 · 5 · 10 mm) |
| `s 5` | sobe 5 mm |
| `d 2.5` | desce 2,5 mm |
| `p` | mostra a posição |
| `z` | marca o topo aqui e liga os limites |
| `l` | desliga os limites (até marcar o topo de novo) |
| `v 4000` | tempo entre passos dos movimentos da serial, em µs (mínimo 1500; maior = mais lento e mais forte) |
| `o 1234` | ordem das bobinas, se o motor só vibrar (fica salva) |
| `b` | liga IN1…IN4 um de cada vez por 1 s, para conferir nos LEDs do ULN |
| `?` | ajuda |

## Gravar

Ligue a placa pela porta USB-C marcada **COM** (conversor CH343) e rode, dentro desta pasta:

```bash
~/.platformio/penv/bin/pio run -t upload
```

```bash
~/.platformio/penv/bin/pio device monitor -b 115200 --eol LF
```

Para usar a porta USB **nativa** do S3, descomente a linha `build_flags` do `platformio.ini`.
Feche o monitor antes de gravar de novo: ele prende a porta.

## Ajustes no topo do `src/main.cpp`

- `US_FINO` / `US_RAPIDO`: tempo entre passos no começo e na velocidade máxima. Se o motor perder
  passo subindo com o microscópio, aumente o `US_RAPIDO` (ex.: 3500).
- `MS_FINO` / `MS_RAMPA`: quanto tempo fica no fino e quanto leva para acelerar.
- `US_LENTO`: velocidade inicial dos movimentos pedidos pela serial (muda na hora com `v`).
- `CURSO_MM`: curso a partir do topo.
