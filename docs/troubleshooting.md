# Troubleshooting

Guia prático de problemas comuns em robôs segue linha com ESP32, sensores digitais e ponte H.

## Sensor lendo errado

Verifique:

- distância do sensor até a pista;
- contraste entre linha e fundo;
- ajuste do potenciômetro no módulo;
- se a saída digital do sensor está ligada ao GPIO correto;
- se o GND do sensor está comum ao GND do ESP32.

No código, `0` significa preto e `1` significa branco. Se o módulo entregar o inverso, o robô pode tomar decisões erradas.

## Sensor invertendo preto e branco

Alguns módulos podem inverter a saída dependendo do circuito comparador e da calibração. Confirme a leitura real com logs temporários ou medindo o pino de saída.

Possíveis correções:

- ajustar o potenciômetro do módulo;
- trocar a posição física dos sensores;
- inverter a interpretação no firmware, se a montagem exigir.

## Motor invertido

Se um motor gira para trás quando deveria ir para frente, inverta os fios desse motor na saída do L298N.

Evite alterar a lógica antes de confirmar a ligação física, porque motores DC mudam de sentido apenas invertendo a polaridade.

## Robô corrigindo para o lado errado

Possíveis causas:

- sensor esquerdo e direito trocados;
- motores esquerdo e direito trocados no L298N;
- um motor com fios invertidos;
- interpretação preto/branco invertida;
- sensores posicionados de forma diferente da esperada.

Compare a tabela de pinos em [wiring.md](wiring.md) com a montagem real.

## Robô girando em vez de seguir linha

Verifique se os dois sensores estão lendo branco quando a linha está centralizada entre eles. Pela lógica atual, `branco/branco` faz o robô seguir em frente.

Se um sensor ficar constantemente em preto, o robô tentará corrigir o tempo todo.

## Comportamento instável na pista

Possíveis causas:

- sensores muito altos ou muito baixos;
- pista com pouco contraste;
- iluminação ambiente variando;
- alimentação fraca;
- fios soltos;
- motores com velocidades muito diferentes;
- preset agressivo demais para a montagem física.

Teste primeiro com o preset inicial `RAPIDO` e ajuste a calibração dos sensores antes de tentar presets mais rápidos.

## Queda de tensão ou reset do ESP32

Motores DC podem puxar corrente alta na partida e durante giros. Se o ESP32 reiniciar:

- separe melhor a alimentação lógica e a alimentação dos motores;
- garanta GND comum entre as fontes;
- use bateria/fonte com corrente suficiente;
- revise conexões no L298N;
- evite alimentar motores diretamente pelo 5 V do ESP32.

## PlatformIO não compila

Verifique:

- se o PlatformIO está instalado;
- se a placa selecionada é `esp32dev`;
- se o framework é `espidf`;
- se o arquivo principal está em `src/main.c`;
- se o terminal está aberto na raiz do repositório.

Com CLI instalado, rode:

```bash
pio run
```

## ESP32 não entra em modo upload

Algumas placas exigem interação manual:

1. inicie o upload;
2. pressione e segure BOOT;
3. solte BOOT quando a gravação começar.

Também teste outro cabo USB, pois muitos cabos carregam energia mas não transferem dados.

## Porta serial não aparece

Verifique:

- cabo USB de dados;
- driver USB-serial da placa;
- porta correta no PlatformIO;
- se outro programa está usando a serial.

## Diferença entre ligação física e código

O firmware define a pinagem em `src/main.c`. Se a montagem usar outros GPIOs, atualize as constantes:

```c
#define SENSOR_ESQ GPIO_NUM_35
#define SENSOR_DIR GPIO_NUM_34
#define IN1 GPIO_NUM_16
#define IN2 GPIO_NUM_17
#define IN3 GPIO_NUM_18
#define IN4 GPIO_NUM_19
```

Depois de qualquer alteração de pinagem, compile e grave novamente o firmware.
