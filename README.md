<div align="center">

# 🚗 Sistema Automatizado de Controle de Acesso e Sinalização

**Cancela automática de estacionamento com Arduino UNO**

🇧🇷 Português | [🇺🇸 English](README.en.md)

![Arduino](https://img.shields.io/badge/Arduino-UNO-00979D?logo=arduino&logoColor=white)
![C++](https://img.shields.io/badge/linguagem-C%2B%2B-00599C?logo=cplusplus&logoColor=white)
![Tinkercad](https://img.shields.io/badge/esquemático-Tinkercad-F15A24)
![Status](https://img.shields.io/badge/status-concluído-success)
![License](https://img.shields.io/badge/licença-MIT-blue)

<img src="docs/fotos/01-visao-geral.jpg" alt="Visão geral do protótipo" width="600">

</div>

---

## 📑 Sumário

- [Sobre o projeto](#-sobre-o-projeto)
- [Integrantes](#-integrantes)
- [Funcionalidades](#-funcionalidades)
- [Componentes](#-componentes)
- [Diagrama de blocos](#-diagrama-de-blocos)
- [Diagrama elétrico](#-diagrama-elétrico)
- [Pinagem](#-pinagem)
- [Como funciona](#-como-funciona)
- [Fluxograma da lógica](#-fluxograma-da-lógica)
- [Como executar](#-como-executar)
- [Testes e resultados](#-testes-e-resultados)
- [Registro fotográfico](#-registro-fotográfico)
- [Dificuldades e soluções](#-dificuldades-e-soluções)
- [Melhorias futuras](#-melhorias-futuras)
- [Estrutura do repositório](#-estrutura-do-repositório)
- [Licença](#-licença)

---

## 📌 Sobre o projeto

Uma empresa que mantém um estacionamento precisa controlar a entrada de veículos **sem depender de uma pessoa** para abrir e fechar a cancela a cada chegada. Este projeto resolve esse problema: o sistema **identifica automaticamente** a aproximação de um veículo, **libera a passagem** e **informa o motorista**, por sinais visuais e sonoros, sobre o estado do acesso.

O protótipo foi desenvolvido em escala reduzida com **Arduino UNO**, integrando sensores, um elemento de ajuste e atuadores em um único sistema de controle.

| | |
|---|---|
| **Instituição** | Faculdade Engenheiro Salvador Arena (FESA) |
| **Curso** | Bacharelado em Engenharia da Computação |
| **Disciplina** | Eletricidade Aplicada |
| **Semestre** | 2º semestre |
| **Data de apresentação** | 13/11/2026 — São Bernardo do Campo |

---

## 👥 Integrantes

| Nome |
|---|
| Gustavo Ferreira Prudêncio Leal |
| Eric Macedo Carvalho |
| Wictor Carlos |
| Rian |
| João |
| Eduardo |

---

## ✨ Funcionalidades

- 📡 **Detecção de aproximação** com sensor ultrassônico HC-SR04, com distâncias exibidas no Monitor Serial.
- 🎛️ **Distância de detecção ajustável** de **10 cm a 50 cm** por potenciômetro, sem alterar o código.
- 🚧 **Cancela com servomotor SG90**: fechada em 0°, abre até 90° com **movimento suave** (1° a cada 25 ms).
- ⏱️ **Fechamento temporizado**: aguarda **7 segundos** após a saída do veículo.
- 🛡️ **Segurança anti-esmagamento**: a cancela **não fecha** enquanto houver veículo detectado.
- 🔘 **Abertura manual** por botão, com tratamento contra acionamentos repetidos.
- 🚦 **Sinalização luminosa** com LED RGB (azul / verde / vermelho).
- 🔊 **Sinalização sonora** com buzzer passivo: bipes que **aceleram** conforme o fechamento se aproxima.

---

## 🧰 Componentes

| Qtd. | Componente | Observação |
|:---:|---|---|
| 1 | Arduino UNO | Alimentado pelo cabo USB |
| 1 | Sensor ultrassônico HC-SR04 | Medição de distância |
| 1 | Servomotor SG90 | Representa a cancela (~180° de curso) |
| 1 | LED RGB | **Cátodo comum** |
| 3 | Resistores 1 kΩ | Limitadores dos canais do LED RGB |
| 1 | Buzzer passivo | Sinal sonoro |
| 1 | Botão pushbutton | Abertura manual (pull-up interno) |
| 1 | Potenciômetro | Ajuste da distância de detecção |
| 1 | Protoboard | Montagem |
| — | Fios jumper | Conexões |
| 1 | Cabo USB | Alimentação e programação |

---

## 🧩 Diagrama de blocos

<div align="center">
<img src="docs/diagramas/diagrama-blocos.png" alt="Diagrama de blocos" width="750">
</div>

- **Entradas:** sensor ultrassônico (distância), potenciômetro (distância de detecção) e botão (abertura manual).
- **Processamento:** o Arduino UNO lê as entradas, compara a distância medida com a configurada, decide entre modo automático e manual e controla a temporização.
- **Saídas:** servomotor (cancela), LED RGB (estado) e buzzer (sinal sonoro).

---

## ⚡ Diagrama elétrico

<div align="center">
<img src="docs/diagramas/diagrama-eletrico.jpg" alt="Diagrama elétrico" width="750">
</div>

Esquemático gerado no **Tinkercad**, correspondente à montagem real da equipe, com alimentação 5 V, GND comum, resistores do LED RGB e identificação de todos os pinos.

---

## 📍 Pinagem

| Componente | Terminal | Pino Arduino | Função |
|---|---|:---:|---|
| HC-SR04 | TRIG | **D2** | Envia o pulso que dispara a medição |
| HC-SR04 | ECHO | **D4** | Retorna o pulso cuja duração indica a distância |
| Servo SG90 | Sinal | **D3** | Comando de posição da cancela (0° e 90°) |
| Buzzer passivo | Sinal | **D8** | Sinais sonoros de abertura e fechamento |
| Pushbutton | Sinal | **D7** | Solicitação de abertura manual |
| Potenciômetro | Terminal central | **A0** | Ajuste da distância de detecção (10–50 cm) |
| LED RGB | Vermelho (R) | **D9** | Cancela fechada |
| LED RGB | Verde (G) | **D10** | Cancela aberta |
| LED RGB | Azul (B) | **D11** | Espera, sem objeto detectado |

> Resistores de **1 kΩ** em cada canal do LED RGB (**cátodo comum**). VCC dos módulos em **5 V** e todos os GND interligados.

---

## ⚙️ Como funciona

### 1. Identificação da aproximação
O Arduino envia um pulso de **10 µs** ao pino TRIG. O HC-SR04 emite uma rajada ultrassônica e mantém o ECHO em nível alto pelo tempo de ida e volta do som. A distância é calculada por:

```
distância (cm) = tempo (µs) × 0,0343 / 2   ≈   tempo / 58,2
```

Se não houver eco em 30 ms, a leitura é descartada (`-1`). Leituras menores que 2 cm também são ignoradas como inválidas. Quando a distância fica **≤ ao limite configurado**, o sistema considera que há um veículo.

### 2. Influência do potenciômetro
A leitura analógica de A0 (0 a 1023) é convertida linearmente para **10 a 50 cm** com `map()`. O potenciômetro é relido **a cada medição**, então o limite pode ser alterado com o sistema em funcionamento, inclusive com a cancela aberta.

### 3. Abertura e fechamento da cancela
- Em condição normal a cancela fica **fechada em 0°**.
- Ao detectar um veículo, o servo gira **devagar até 90°** (1° a cada 25 ms ≈ 2,25 s).
- A cancela permanece aberta por **no mínimo 7 segundos** e só fecha quando **um segundo inteiro passa sem veículo detectado**.
- O fechamento também é **lento**, evitando acidentes.

### 4. Acionamento manual
- Pressionar o botão abre a cancela imediatamente, independente do sensor.
- O programa reage apenas à **transição solto → pressionado** e fica aguardando enquanto o botão é mantido, evitando acionamentos repetidos (debounce lógico).
- **Retorno ao automático:** ao soltar o botão, a cancela fecha se não houver veículo; se houver, o modo automático assume e mantém a cancela aberta.

### 5. Sinalização luminosa e sonora

| Estado | LED RGB | Buzzer |
|---|:---:|---|
| Em espera, sem veículo | 🔵 Azul | Silencioso |
| Cancela aberta | 🟢 Verde | Bipes de 262 Hz (nota Dó) |
| Contagem para fechar | 🟢 Verde | Bipes **acelerando**: 1, 2, 3… até 7 por segundo |
| Cancela fechando / fechada | 🔴 Vermelho | Silencioso (vermelho por 1 s) |

A troca de cor é feita **no mesmo trecho** do código que move o servo, garantindo que o LED sempre corresponda ao estado real da cancela. Os bipes acelerando permitem que o motorista perceba que a cancela vai fechar **mesmo sem olhar para ela**.

---

## 🔁 Fluxograma da lógica

```mermaid
flowchart TD
    A([Início do loop]) --> B[LED azul - em espera]
    B --> C{Botão pressionado?}
    C -- Sim --> D[Abre cancela até 90°<br/>LED verde]
    D --> E[Aguarda soltar o botão]
    E --> F{Há veículo?}
    F -- Não --> G[Fecha cancela<br/>LED azul]
    F -- Sim --> H
    G --> H{Há veículo dentro<br/>do limite?}
    C -- Não --> H
    H -- Não --> I[Serial: nenhum veículo]
    H -- Sim --> J[Serial: distância<br/>LED verde<br/>Abre cancela até 90°]
    J --> K[Segundo s: toca s+1 bipes<br/>máx. 7, e lê o sensor]
    K --> L{s ≥ 7 E segundo livre<br/>E botão solto?}
    L -- Não --> K
    L -- Sim --> M[LED vermelho<br/>Fecha cancela devagar<br/>Espera 1 s]
    I --> N[Espera 100 ms]
    M --> N
    N --> A
```

---

## 🚀 Como executar

1. Instale a [Arduino IDE](https://www.arduino.cc/en/software).
2. Clone o repositório:
   ```bash
   git clone https://github.com/SEU-USUARIO/controle-acesso-arduino.git
   ```
3. Monte o circuito conforme o [diagrama elétrico](#-diagrama-elétrico) e a [pinagem](#-pinagem).
4. Abra `firmware/controle_acesso/controle_acesso.ino` na Arduino IDE.
5. Selecione **Ferramentas → Placa → Arduino UNO** e a porta correta.
6. Clique em **Carregar** (Upload).
7. Abra o **Monitor Serial** em **9600 baud** para acompanhar as leituras.

> A biblioteca `Servo.h` já vem instalada com a Arduino IDE.

**Exemplo de saída no Monitor Serial:**
```
Sensor ultrassônico iniciado
Nenhum veículo detectado no limite definido de 30 cm
Veículo detectado! Abrindo cancela...
Distância medida: 12.45 cm
ACIONAMENTO MANUAL DETECTADO! ABRINDO CANCELA
```

---

## 🧪 Testes e resultados

| # | Condição aplicada | Resultado esperado | Resultado obtido |
|:---:|---|---|---|
| 1 | Objeto fora da distância ajustada | Cancela fechada | ✅ Cancela fechada |
| 2 | Objeto dentro da distância ajustada | Cancela aberta | ✅ Cancela aberta |
| 3 | Alteração do potenciômetro | Mudança da distância de detecção | ✅ Mudança da distância de detecção |
| 4 | Acionamento do botão | Abertura manual | ✅ Abertura manual |
| 5 | Saída do objeto | Fechamento após o tempo definido | ✅ Fechamento após o tempo definido e sem veículo detectado |
| 6 | Mudança de estado | Sinalização luminosa e sonora correspondente | ✅ Sinalização correspondente |

Além do exigido, foi incluída a função que **impede o fechamento da cancela enquanto houver veículo detectado**.

---

## 📸 Registro fotográfico

| | |
|:---:|:---:|
| <img src="docs/fotos/01-visao-geral.jpg" width="380"><br>**Figura 3** – Visão geral do protótipo | <img src="docs/fotos/02-protoboard.jpg" width="380"><br>**Figura 4** – Montagem na protoboard |
| <img src="docs/fotos/03-sensor-servo.jpg" width="380"><br>**Figura 5** – Conexões do HC-SR04 e do SG90 | <img src="docs/fotos/04-sinalizacao.jpg" width="380"><br>**Figura 6** – Circuito de sinalização (LED RGB e buzzer) |
| <img src="docs/fotos/05-cancela-fechada.jpg" width="380"><br>**Figura 7** – Protótipo com a cancela fechada | <img src="docs/fotos/06-cancela-aberta.jpg" width="380"><br>**Figura 8** – Protótipo com a cancela aberta |

---

## 🛠️ Dificuldades e soluções

| Dificuldade | Solução |
|---|---|
| Cancela poderia fechar sobre um veículo ainda passando | Contagem mínima de 7 s e fechamento só após **um segundo inteiro sem detecção** |
| Botão mantido pressionado gerando acionamentos repetidos | Laço que aguarda o botão ser solto antes de continuar |
| Movimento brusco do servo | Função `moveCancela()` que move 1° a cada 25 ms |
| Leituras falsas do sensor (sem eco ou < 2 cm) | Timeout de 30 ms no `pulseIn()` e descarte de leituras inválidas |
| Ajuste do limite com a cancela aberta | Potenciômetro relido a cada medição dentro de `temVeiculo()` |
| Corrente do SG90 pode instabilizar a placa | Ponto observado nos testes; alimentação independente sugerida como melhoria |

---

## 🔮 Melhorias futuras

- Alimentação **independente** do servomotor, evitando quedas de tensão no Arduino.
- **Média de várias leituras** do sensor antes de decidir a abertura, reduzindo falsas detecções.
- **Display LCD/OLED** para mostrar a distância ajustada e o estado do sistema.
- Substituir `delay()` por `millis()` para uma lógica **não bloqueante**.

---

## 📂 Estrutura do repositório

```
controle-acesso-arduino/
├── README.md                    # Documentação em português
├── README.en.md                 # Documentation in English
├── LICENSE
├── firmware/
│   └── controle_acesso/
│       └── controle_acesso.ino  # Código-fonte completo e comentado
└── docs/
    ├── diagramas/
    │   ├── diagrama-blocos.png
    │   └── diagrama-eletrico.jpg
    ├── fotos/                   # Registro fotográfico da montagem
    └── relatorio/
        └── Relatorio_Tecnico_Controle_de_Acesso.docx
```

---

## 📄 Licença

Distribuído sob a licença **MIT**. Veja [LICENSE](LICENSE) para mais detalhes.

<div align="center">

Feito pelos alunos de Engenharia da Computação da **FESA** — 2026

</div>
