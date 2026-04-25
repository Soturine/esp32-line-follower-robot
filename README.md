# ESP32 Line Follower Robot

![PlatformIO](https://img.shields.io/badge/PlatformIO-ESP--IDF-orange?style=flat-square)
![ESP32](https://img.shields.io/badge/Board-ESP32-blue?style=flat-square)
![Language](https://img.shields.io/badge/Language-C-555555?style=flat-square)
![License](https://img.shields.io/badge/License-MIT-green?style=flat-square)

Robô segue linha acadêmico desenvolvido com **ESP32**, **PlatformIO** e **ESP-IDF**, utilizando sensores digitais de refletância para leitura da pista e controle de motores DC por meio de uma ponte H **L298N**.

Este repositório organiza e documenta um projeto já desenvolvido anteriormente em contexto universitário. O objetivo desta publicação é transformar o material original em um projeto de portfólio técnico, com estrutura reproduzível, documentação clara e código preservado em formato adequado para PlatformIO.

## Status do Projeto

Projeto acadêmico concluído e atualmente documentado para publicação no GitHub.

O protótipo físico e o código principal já haviam sido desenvolvidos anteriormente. O firmware foi organizado em uma estrutura PlatformIO + ESP-IDF, com documentação técnica para facilitar leitura, manutenção e reprodução do projeto. A lógica principal do robô foi preservada, com ajustes apenas de organização, comentários e legibilidade.

## Objetivo

Construir e controlar um robô capaz de seguir uma linha em uma pista usando:

- leitura digital de sensores de refletância;
- decisão de movimento com base na posição estimada da linha;
- acionamento de dois motores DC por ponte H;
- controle embarcado em ESP32;
- seleção de presets de comportamento pelo botão BOOT.

O projeto explora conceitos de robótica móvel, eletrônica embarcada, controle discreto, testes práticos em pista e iteração de ajustes em um protótipo físico.

## Features

- Leitura de dois sensores digitais para detecção de preto/branco.
- Controle de motor esquerdo e direito via ponte H L298N.
- Modos de movimento: frente, giro para a direita e giro para a esquerda.
- Presets de velocidade/resposta selecionáveis em tempo de execução.
- Filtro simples por maioria nas leituras dos sensores.
- Mecanismo de escape para condição prolongada de ambos os sensores no preto.
- Estrutura compatível com PlatformIO + ESP-IDF.

## Tecnologias

| Camada | Tecnologia |
| --- | --- |
| Microcontrolador | ESP32 |
| Framework | ESP-IDF |
| Ambiente | PlatformIO |
| Linguagem | C |
| RTOS | FreeRTOS, via ESP-IDF |
| Driver de GPIO | `driver/gpio.h` |

## Hardware Utilizado

A montagem física pode variar conforme a versão do protótipo, mas o projeto foi estruturado para uma base típica de robótica acadêmica com:

- ESP32 WROOM, versão DevKit/38 pinos;
- 2 sensores reflexivos digitais, como módulos TCRT5000;
- ponte H L298N;
- 2 motores DC N20 com rodas;
- chassi/base para robô móvel;
- alimentação para ESP32 e motores;
- fios jumper, chave liga/desliga e suporte mecânico.

Veja a lista detalhada em [docs/materials.md](docs/materials.md).

## Arquitetura Geral

```mermaid
flowchart LR
    A[Sensores de linha] --> B[ESP32 / ESP-IDF]
    C[Botão BOOT] --> B
    B --> D[L298N]
    D --> E[Motor esquerdo]
    D --> F[Motor direito]
    G[Alimentação] --> B
    G --> D
```

O ESP32 lê os sensores digitais, decide o modo de movimento e aciona as entradas da ponte H. Como os pinos ENA/ENB do L298N estão previstos como jumpeados, o controle de intensidade é feito por pulsos de acionamento, freio e coast dentro do loop principal.

## Lógica de Funcionamento

O código considera a seguinte convenção para os sensores:

| Valor lido | Interpretação |
| --- | --- |
| `0` | preto |
| `1` | branco |

Com dois sensores, a decisão principal é:

| Sensor esquerdo | Sensor direito | Ação |
| --- | --- | --- |
| branco | branco | seguir em frente |
| branco | preto | girar para a direita |
| preto | branco | girar para a esquerda |
| preto | preto | manter o último modo; após timeout, seguir em frente |

Essa lógica é comum em robôs segue linha simples com dois sensores: quando a linha aparece mais para um lado, o robô gira para corrigir a trajetória.

Uma explicação mais detalhada do algoritmo está em [docs/logic.md](docs/logic.md).

## Presets de Operação

O projeto possui três presets definidos no código:

- `RAPIDO`;
- `MAIS_RAPIDO_AINDA`;
- `MAIS_RAPIDO`.

O preset inicial é `RAPIDO`. O botão BOOT do ESP32 alterna entre os presets em tempo de execução. Cada preset ajusta tempos do loop, pulsos de motor, pulsos de giro, kick inicial ao voltar para frente e quantidade de leituras usadas no filtro por maioria.

## Tabela de Pinos

| Função | GPIO ESP32 | Observações |
| --- | ---: | --- |
| Sensor esquerdo | GPIO 35 | Entrada digital, `0=preto`, `1=branco` |
| Sensor direito | GPIO 34 | Entrada digital, `0=preto`, `1=branco` |
| L298N IN1 | GPIO 16 | Motor esquerdo |
| L298N IN2 | GPIO 17 | Motor esquerdo |
| L298N IN3 | GPIO 18 | Motor direito |
| L298N IN4 | GPIO 19 | Motor direito |
| Botão BOOT | GPIO 0 | Entrada com pull-up interno, ativo em nível baixo |

Detalhes de conexão e cuidados elétricos estão em [docs/wiring.md](docs/wiring.md).

## Estrutura do Repositório

```text
.
├── assets/
│   └── images/
│       └── README.md
├── docs/
│   ├── logic.md
│   ├── materials.md
│   ├── troubleshooting.md
│   └── wiring.md
├── src/
│   └── main.c
├── .gitignore
├── CHANGELOG.md
├── LICENSE
├── README.md
└── platformio.ini
```

## Como Reproduzir

1. Instale o [Visual Studio Code](https://code.visualstudio.com/) e a extensão PlatformIO.
2. Clone este repositório.
3. Abra a pasta no VS Code.
4. Revise a pinagem em `src/main.c` e em [docs/wiring.md](docs/wiring.md).
5. Conecte o ESP32 ao computador.
6. Compile e grave o firmware.
7. Ajuste os sensores e teste o robô em uma pista apropriada.

## Como Compilar

Com o PlatformIO CLI instalado:

```bash
pio run
```

Ou, no VS Code com PlatformIO, use a ação **Build**.

## Como Gravar no ESP32

```bash
pio run -t upload
```

Se o upload falhar, mantenha pressionado o botão BOOT do ESP32 no início da gravação e solte quando o processo começar.

## Monitor Serial

```bash
pio device monitor
```

Configuração padrão do projeto:

```ini
monitor_speed = 115200
```

O firmware imprime o preset ativo ao iniciar e a cada troca de preset.

## Demonstração

As fotos e vídeos da montagem podem ser adicionados futuramente em:

- `assets/images/robot-front.jpg`
- `assets/images/robot-side.jpg`
- `assets/images/wiring.jpg`
- link de vídeo no README

Enquanto esses arquivos não forem adicionados, a documentação permanece pronta para receber imagens reais do protótipo. Imagens fictícias não foram incluídas para não representar uma montagem diferente da que foi usada no projeto acadêmico.

## Aprendizados

Este projeto consolidou práticas importantes de sistemas embarcados e robótica móvel:

- leitura e interpretação de sensores digitais;
- relação entre calibração física dos sensores e comportamento do algoritmo;
- acionamento de motores DC por ponte H;
- depuração de pinagem, alimentação e sentido dos motores;
- uso de ESP-IDF em vez de abstrações Arduino;
- organização de firmware em torno de `app_main()` e loop de controle;
- importância de testes práticos e ajustes iterativos em pista.

## Possíveis Melhorias Futuras

- Registrar fotos, vídeo e diagrama elétrico real da montagem.
- Parametrizar os pinos em um arquivo de configuração.
- Adicionar suporte a PWM via LEDC para controle mais fino dos motores.
- Adicionar logs opcionais para depuração das leituras dos sensores.
- Documentar versões alternativas do chassi e da alimentação.
- Comparar presets com observações qualitativas de teste, sem assumir métricas não medidas.

## Projetos Relacionados

Este robô segue linha e o [ESP32 Sumo Robot](https://github.com/Soturine/esp32-sumo-robot) são projetos acadêmicos relacionados. Ambos partem de uma base robótica semelhante, com ESP32, motores DC, ponte H e sensores, mudando principalmente o objetivo do robô e a lógica de controle.

Este repositório documenta exclusivamente a versão **segue linha**. O repositório relacionado documenta a versão de **robô sumô autônomo**, mantendo os projetos como variações complementares de uma plataforma robótica acadêmica.

Repositório relacionado:

- [ESP32 Sumo Robot](https://github.com/Soturine/esp32-sumo-robot)

## Sobre o Projeto

Esta publicação tem foco em portfólio: o projeto já havia sido desenvolvido em ambiente acadêmico e agora foi organizado para apresentar melhor o raciocínio técnico, a estrutura de firmware e as decisões práticas envolvidas na construção de um robô móvel real.

A proposta não é vender o projeto como um produto acabado, mas mostrar uma experiência concreta de desenvolvimento embarcado, montagem, testes, ajustes e documentação técnica.

## Licença

Distribuído sob a licença MIT. Consulte [LICENSE](LICENSE) para mais detalhes.
