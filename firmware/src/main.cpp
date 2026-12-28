// Foco motorizado do suporte do microscópio
// ESP32-S3 DevKitC-1 + motor de passo 28BYJ-48 (placa ULN2003) + 2 botões
//
// Botões 8×8 COM TRAVA (aperta e fica travado, aperta de novo e solta):
//   travar um botão ........ anda: 1 s bem devagar (~0,4 mm/s, ajuste fino), depois acelera
//   destravar .............. para
//   os dois travados por 3 s marca a posição atual como o TOPO (zero) e liga os limites de curso
//   Só a mudança do botão conta: se ligar com um botão travado, o motor não anda até destravar.
// Serial (115200): digite ? para ver os comandos.
//
// A posição fica salva na memória do ESP32 quando o motor para. Desligado, a redução 1:64 do
// motor segura a cremalheira, então ao religar a posição continua valendo.

#include <Arduino.h>
#include <Preferences.h>

// ---------------- Ligações ----------------
const uint8_t PIN_BOBINA[4] = {4, 5, 6, 7};  // ULN2003 IN1, IN2, IN3, IN4
const uint8_t PIN_SOBE = 15;                 // botão entre o pino e o GND
const uint8_t PIN_DESCE = 16;                // botão entre o pino e o GND
const bool INVERTE = false;                  // troque para true se "sobe" fizer a lente descer

// ---------------- Mecânica ----------------
const float PASSOS_POR_VOLTA = 2048.0f;      // passo cheio, redução 1:64
const float RAIO_PINHAO_MM = 5.4f;           // raio primitivo do pinhão (medido no CAD)
const float MM_POR_PASSO = 2.0f * PI * RAIO_PINHAO_MM / PASSOS_POR_VOLTA;  // ~0,0166 mm
const float CURSO_MM = 88.0f;                // curso útil da cremalheira a partir do topo

// ---------------- Movimento ----------------
const uint32_t US_LENTO = 6000;              // ~5 rpm: movimentos pedidos pela serial
const uint32_t US_FINO = 40000;              // ~0,4 mm/s: primeiro segundo com o botão travado
const uint32_t US_RAPIDO = 2900;             // ~10 rpm (~5,7 mm/s): velocidade máxima
const uint32_t MS_FINO = 1000;               // tempo no fino antes de acelerar
const uint32_t MS_RAMPA = 2000;              // tempo para ir do fino ao rápido
const uint32_t MS_DEBOUNCE = 25;
const uint32_t MS_DESLIGA_BOBINAS = 400;     // parado: desliga as bobinas (o motor não esquenta)
const uint32_t MS_SALVAR = 2000;             // parado: grava a posição
const uint32_t MS_ZERAR = 3000;

// Passo cheio com duas bobinas ligadas: é o modo de mais força do 28BYJ-48
const uint8_t SEQUENCIA[4][4] = {
  {1, 1, 0, 0},
  {0, 1, 1, 0},
  {0, 0, 1, 1},
  {1, 0, 0, 1},
};

Preferences memoria;
// ordem[i] = qual IN do ULN recebe a coluna i da SEQUENCIA. Muda pela serial (comando o) e fica salva:
// serve para achar a ordem certa sem trocar os jumpers de lugar.
uint8_t ordem[4] = {0, 1, 2, 3};

long posicao = 0;            // em passos; + = sobe
bool calibrado = false;      // com zero marcado, os limites de curso valem
const long PASSOS_CURSO = (long)(CURSO_MM / MM_POR_PASSO);

int fase = 0;
bool bobinasLigadas = false;
uint32_t usUltimoPasso = 0;
uint32_t msParado = 0;
bool posicaoSalva = true;

// movimento atual
int sentido = 0;             // +1 sobe, -1 desce, 0 parado
long passosRestantes = 0;    // >0: anda essa quantidade; -1: contínuo
uint32_t msInicioContinuo = 0;

struct Botao {
  uint8_t pino;
  bool estado = false;       // true = apertado (já sem ruído)
  bool leitura = false;
  uint32_t msMudou = 0;
  explicit Botao(uint8_t p) : pino(p) {}
};
Botao bSobe{PIN_SOBE}, bDesce{PIN_DESCE};
// passos do jog pelas setas, em mm
const float JOG_MM[] = {0.02f, 0.05f, 0.1f, 0.2f, 0.5f, 1.0f, 2.0f, 5.0f, 10.0f};
const int N_JOG = sizeof(JOG_MM) / sizeof(JOG_MM[0]);
int jogIdx = 2;  // começa em 0,1 mm
uint32_t usSerial = US_LENTO;  // tempo entre passos da serial; muda com o comando v
bool zerando = false;
uint32_t msZerando = 0;

// ---------------- Motor ----------------
void aplicaFase() {
  for (int i = 0; i < 4; i++) digitalWrite(PIN_BOBINA[ordem[i]], SEQUENCIA[fase][i]);
  bobinasLigadas = true;
}

void desligaBobinas() {
  for (int i = 0; i < 4; i++) digitalWrite(PIN_BOBINA[i], LOW);
  bobinasLigadas = false;
}

bool podeAndar(int s) {
  if (!calibrado) return true;
  long nova = posicao + s;
  return nova <= 0 && nova >= -PASSOS_CURSO;
}

void umPasso(int s) {
  int giro = INVERTE ? -s : s;
  fase = (fase + (giro > 0 ? 1 : 3)) % 4;
  aplicaFase();
  posicao += s;
  posicaoSalva = false;
}

void inicia(int s, long passos) {
  if (!podeAndar(s)) {
    Serial.println(s > 0 ? "Limite de cima." : "Limite de baixo.");
    return;
  }
  if (!bobinasLigadas) {     // religa na mesma fase antes de andar, para o rotor não pular
    aplicaFase();
    usUltimoPasso = micros();
  }
  sentido = s;
  passosRestantes = passos;
  msInicioContinuo = millis();
}

void para() {
  sentido = 0;
  passosRestantes = 0;
  msParado = millis();
}

uint32_t intervaloAtual() {
  if (passosRestantes != -1) return usSerial;
  uint32_t t = millis() - msInicioContinuo;
  if (t < MS_FINO) return US_FINO;
  t -= MS_FINO;
  if (t >= MS_RAMPA) return US_RAPIDO;
  // a velocidade (não o intervalo) sobe em linha reta do fino ao rápido
  float v0 = 1e6f / US_FINO, v1 = 1e6f / US_RAPIDO;
  return (uint32_t)(1e6f / (v0 + (v1 - v0) * t / MS_RAMPA));
}

void atualizaMotor() {
  if (sentido == 0) {
    if (bobinasLigadas && millis() - msParado > MS_DESLIGA_BOBINAS) desligaBobinas();
    if (!posicaoSalva && millis() - msParado > MS_SALVAR) {
      memoria.putLong("pos", posicao);
      posicaoSalva = true;
    }
    return;
  }
  if (micros() - usUltimoPasso < intervaloAtual()) return;
  if (!podeAndar(sentido)) {
    Serial.println(sentido > 0 ? "Limite de cima." : "Limite de baixo.");
    para();
    return;
  }
  usUltimoPasso = micros();
  umPasso(sentido);
  if (passosRestantes > 0 && --passosRestantes == 0) para();
}

// ---------------- Botões ----------------
// Devolve +1 quando o botão acabou de ser apertado, -1 quando acabou de ser solto, 0 sem mudança
int leBotao(Botao &b) {
  bool agora = digitalRead(b.pino) == LOW;
  if (agora != b.leitura) {
    b.leitura = agora;
    b.msMudou = millis();
  }
  if (b.estado != b.leitura && millis() - b.msMudou > MS_DEBOUNCE) {
    b.estado = b.leitura;
    if (b.estado) return 1;
    return -1;
  }
  return 0;
}

void marcaZero() {
  posicao = 0;
  calibrado = true;
  memoria.putLong("pos", 0);
  memoria.putBool("cal", true);
  posicaoSalva = true;
  Serial.println("Topo marcado. Limites de curso ligados.");
  // aviso: dá um tranquinho de vai e volta
  for (int i = 0; i < 2; i++) {
    inicia(-1, 1); while (sentido) atualizaMotor();
    inicia(+1, 1); while (sentido) atualizaMotor();
  }
}

void atualizaBotoes() {
  int eS = leBotao(bSobe), eD = leBotao(bDesce);

  // os dois juntos: para tudo e, se segurar 3 s, marca o zero
  if (bSobe.estado && bDesce.estado) {
    if (!zerando) {
      zerando = true;
      msZerando = millis();
      para();
    } else if (msZerando && millis() - msZerando > MS_ZERAR) {
      msZerando = 0;  // só uma vez por aperto
      marcaZero();
    }
    return;
  }
  if (zerando) {     // espera soltar os dois antes de aceitar outro comando
    if (!bSobe.estado && !bDesce.estado) zerando = false;
    return;
  }

  int eventos[2] = {eS, eD};
  for (int i = 0; i < 2; i++) {
    int s = (i == 0) ? +1 : -1;
    if (eventos[i] == 1) {
      inicia(s, -1);                               // travou: anda (fino e depois acelera)
    } else if (eventos[i] == -1 && sentido == s) {
      para();                                      // destravou: para
    }
  }
}

// ---------------- Serial ----------------
void ajuda() {
  Serial.println();
  Serial.println("Foco motorizado — comandos:");
  Serial.println("  s <mm>   sobe essa distância (ex.: s 5)");
  Serial.println("  d <mm>   desce essa distância");
  Serial.println("  p        mostra a posição");
  Serial.println("  z        marca a posição atual como topo e liga os limites");
  Serial.println("  l        desliga os limites (até marcar o topo de novo)");
  Serial.println("  v <us>   tempo entre passos da serial (agora " + String(usSerial) + "; maior = mais lento e mais forte)");
  Serial.printf("  o <abcd> ordem das bobinas (agora %d%d%d%d). Teste 1234, 1324 e 1243 com s 5\n",
                ordem[0] + 1, ordem[1] + 1, ordem[2] + 1, ordem[3] + 1);
  Serial.println("  b        liga IN1, IN2, IN3 e IN4 um de cada vez (veja os LEDs do ULN)");
  Serial.printf("  setas    cima/baixo: sobe/desce um passo de jog; direita/esquerda: muda o passo (agora %.2f mm)\n",
                JOG_MM[jogIdx]);
  Serial.println("  ?        esta ajuda");
}

void mostraPosicao() {
  Serial.printf("Posição: %ld passos = %.2f mm do topo%s\n", posicao, -posicao * MM_POR_PASSO,
                calibrado ? "" : " (sem topo marcado, limites desligados)");
}

// ---------------- Jog pelas setas (como numa CNC) ----------------
// ↑ sobe e ↓ desce um passo de jog; → aumenta e ← diminui o tamanho do passo.
// Segurar a seta repete, mas a fila nunca passa de 2 passos de jog: soltou, para logo.

void jog(int s) {
  long n = lroundf(JOG_MM[jogIdx] / MM_POR_PASSO);
  if (n < 1) n = 1;
  if (sentido == s && passosRestantes > 0) {
    passosRestantes = min(passosRestantes + n, 2 * n);
  } else {
    if (sentido) para();
    inicia(s, n);
  }
  Serial.printf("%s %.2f mm   (posição %.2f mm do topo)\n", s > 0 ? "SOBE " : "DESCE",
                JOG_MM[jogIdx], -posicao * MM_POR_PASSO);
}

void mudaJog(int d) {
  jogIdx = constrain(jogIdx + d, 0, N_JOG - 1);
  Serial.printf("Passo do jog: %.2f mm\n", JOG_MM[jogIdx]);
}

void atualizaSerial() {
  static String linha;
  static int escape = 0;      // 0 normal, 1 depois do ESC, 2 depois do ESC [
  while (Serial.available()) {
    char c = Serial.read();
    if (c == 27) { escape = 1; continue; }
    if (escape == 1) { escape = (c == '[' || c == 'O') ? 2 : 0; continue; }
    if (escape == 2) {
      if (isalpha(c) || c == '~') {
        escape = 0;
        if (c == 'A') jog(+1);
        else if (c == 'B') jog(-1);
        else if (c == 'C') mudaJog(+1);
        else if (c == 'D') mudaJog(-1);
      }
      continue;
    }
    if (c == 8 || c == 127) {                 // backspace
      if (linha.length()) { linha.remove(linha.length() - 1); Serial.print("\b \b"); }
      continue;
    }
    if (c != '\n' && c != '\r') {
      if (c >= 32 && c < 127) { linha += c; Serial.print(c); }   // eco do que foi digitado
      continue;
    }
    Serial.println();
    linha.trim();
    if (linha.length() == 0) continue;
    char cmd = linha[0];
    float mm = linha.length() > 1 ? linha.substring(1).toFloat() : 0;
    long passos = lroundf(fabsf(mm) / MM_POR_PASSO);
    if ((cmd == 's' || cmd == 'd') && passos > 0) {
      Serial.printf("%s %.2f mm (%ld passos, %lu us/passo)\n", cmd == 's' ? "Subindo" : "Descendo",
                    fabsf(mm), passos, (unsigned long)usSerial);
      inicia(cmd == 's' ? +1 : -1, passos);
    }
    else if (cmd == 'v' && mm >= 1500) { usSerial = (uint32_t)mm; Serial.printf("Serial: %lu us por passo\n", (unsigned long)usSerial); }
    else if (cmd == 'p') mostraPosicao();
    else if (cmd == 'z') marcaZero();
    else if (cmd == 'o') {
      String t = linha.substring(1);
      t.trim();
      bool ok = t.length() == 4;
      uint8_t n[4];
      for (int i = 0; ok && i < 4; i++) {
        n[i] = t[i] - '1';
        ok = n[i] < 4;
        for (int j = 0; ok && j < i; j++) ok = n[j] != n[i];
      }
      if (ok) {
        desligaBobinas();
        memcpy(ordem, n, 4);
        memoria.putBytes("ordem", ordem, 4);
        Serial.printf("Ordem das bobinas: %s (salva)\n", t.c_str());
      } else Serial.println("Use 4 algarismos de 1 a 4 sem repetir, ex.: o 1324");
    }
    else if (cmd == 'b') {
      para();
      for (int i = 0; i < 4; i++) {
        desligaBobinas();
        Serial.printf("IN%d ligado\n", i + 1);
        digitalWrite(PIN_BOBINA[i], HIGH);
        delay(1000);
      }
      desligaBobinas();
      Serial.println("Fim. Cada IN tem que acender um LED diferente (A, B, C, D, nessa ordem).");
    }
    else if (cmd == 'l') { calibrado = false; memoria.putBool("cal", false); Serial.println("Limites desligados."); }
    else ajuda();
    linha = "";
  }
}

void setup() {
  Serial.begin(115200);
  for (int i = 0; i < 4; i++) {
    pinMode(PIN_BOBINA[i], OUTPUT);
    digitalWrite(PIN_BOBINA[i], LOW);
  }
  pinMode(PIN_SOBE, INPUT_PULLUP);
  pinMode(PIN_DESCE, INPUT_PULLUP);
  memoria.begin("foco", false);
  if (memoria.getBytesLength("ordem") == 4) memoria.getBytes("ordem", ordem, 4);
  posicao = memoria.getLong("pos", 0);
  calibrado = memoria.getBool("cal", false);
  delay(500);
  // botão já travado ao ligar não conta como aperto: só a próxima mudança
  for (Botao *b : {&bSobe, &bDesce}) b->estado = b->leitura = digitalRead(b->pino) == LOW;
  ajuda();
  mostraPosicao();
  if (bSobe.estado || bDesce.estado) Serial.println("Botão travado: destrave para poder usar.");
}

void loop() {
  atualizaBotoes();
  atualizaSerial();
  atualizaMotor();
}
