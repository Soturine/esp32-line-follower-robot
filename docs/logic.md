# Logic

Este documento explica a lógica de controle do robô segue linha implementada em `src/main.c`.

## Visão Geral

O firmware usa o padrão do ESP-IDF: a execução começa em `app_main()`. Dentro dela há um `while (1)` que funciona como loop principal de controle.

A cada iteração o firmware:

1. verifica o botão BOOT para troca de preset;
2. lê os sensores de linha;
3. aplica uma leitura por maioria;
4. decide o modo de movimento;
5. aciona a ponte H;
6. aguarda o tempo configurado no preset ativo.

## Convenção dos Sensores

O código considera:

| Valor digital | Interpretação |
| --- | --- |
| `0` | preto |
| `1` | branco |

Essa convenção depende da calibração e do tipo do módulo sensor. Se o comportamento real ficar invertido, ajuste o módulo ou adapte a lógica.

## Decisão de Movimento

| Leitura esquerda | Leitura direita | Modo escolhido | Intenção |
| --- | --- | --- | --- |
| branco | branco | `MODO_FWD` | Seguir em frente. |
| branco | preto | `MODO_TANK_R` | Corrigir para a direita. |
| preto | branco | `MODO_TANK_L` | Corrigir para a esquerda. |
| preto | preto | mantém último modo | Continuar a última correção por um tempo. |
| preto | preto por mais de 3 s | `MODO_FWD` | Escape para evitar ficar preso. |

Em curvas ou cruzamentos, a condição `preto/preto` não força imediatamente uma ação nova. O firmware mantém o último modo, o que ajuda o robô a completar uma correção que já estava em andamento. Se a condição persistir por mais de `BLACK_STUCK_MS`, o robô volta a tentar seguir em frente.

## Fluxo Simplificado

```mermaid
flowchart TD
    A[Início do loop] --> B[Ler botão BOOT]
    B --> C{Clique detectado?}
    C -- Sim --> D[Trocar preset]
    C -- Não --> E[Ler sensores]
    D --> E
    E --> F[Aplicar maioria]
    F --> G{Esq branco e Dir branco?}
    G -- Sim --> H[Seguir em frente]
    G -- Não --> I{Esq branco e Dir preto?}
    I -- Sim --> J[Girar para direita]
    I -- Não --> K{Esq preto e Dir branco?}
    K -- Sim --> L[Girar para esquerda]
    K -- Não --> M{Preto/preto por timeout?}
    M -- Sim --> H
    M -- Não --> N[Manter último modo]
    H --> O[Acionar ponte H]
    J --> O
    L --> O
    N --> O
    O --> P[Aguardar loop_ms]
    P --> A
```

## Filtro por Maioria

A função `majority_read()` lê o mesmo pino algumas vezes e retorna o valor que apareceu em maioria.

No código atual, os presets usam `filtro_n = 3`, então cada leitura final considera três amostras rápidas. Isso ajuda a reduzir pequenas oscilações digitais, embora não substitua uma calibração física adequada dos sensores.

## Presets

Os presets ajustam a agressividade do controle por meio de tempos discretos:

| Campo | Função |
| --- | --- |
| `loop_ms` | intervalo do loop principal |
| `fwd_on` | tempo ligado ao seguir em frente |
| `fwd_brake` | tempo em freio dinâmico ao seguir em frente |
| `fwd_off` | tempo em coast ao seguir em frente |
| `tank_on` | tempo ligado ao girar |
| `tank_brake` | tempo em freio dinâmico ao girar |
| `tank_off` | tempo em coast ao girar |
| `kick_on` | pulso extra ao entrar no modo frente |
| `filtro_n` | quantidade de leituras usadas no filtro por maioria |

Como os pinos ENA/ENB da ponte H são previstos como jumpeados, o controle não usa PWM por hardware. Em vez disso, o firmware alterna rapidamente entre motor ligado, freio e coast.

## Botão BOOT

O botão BOOT do ESP32, ligado ao GPIO 0, é usado para trocar o preset ativo. Ele é ativo em nível baixo e usa pull-up interno.

O preset inicial é `RAPIDO`. A sequência de troca no código é:

```text
RAPIDO -> MAIS_RAPIDO_AINDA -> MAIS_RAPIDO -> RAPIDO
```

## Ações dos Motores

| Função | Motor esquerdo | Motor direito | Uso |
| --- | --- | --- | --- |
| `frente_on()` | frente | frente | seguir linha |
| `tank_right_on()` | frente | ré | giro para direita |
| `tank_left_on()` | ré | frente | giro para esquerda |
| `ambos_brake()` | freio | freio | freio dinâmico |
| `ambos_coast()` | solto | solto | coast/desligado |

Se a montagem física dos motores estiver invertida, esses comportamentos podem parecer trocados. Nesse caso, revise a ligação dos motores no L298N antes de alterar a lógica.
