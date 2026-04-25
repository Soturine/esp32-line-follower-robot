# Wiring

Este documento descreve as conexões elétricas previstas pelo firmware. A montagem real pode variar conforme chassi, módulos e fonte de alimentação usados no protótipo.

## Pinagem Principal

| Componente | Pino do componente | Pino do ESP32 | Observações |
| --- | --- | --- | --- |
| Sensor TCRT5000 esquerdo | D0 / OUT | GPIO 35 | Entrada digital. No código: `0=preto`, `1=branco`. |
| Sensor TCRT5000 direito | D0 / OUT | GPIO 34 | Entrada digital. No código: `0=preto`, `1=branco`. |
| Sensor TCRT5000 esquerdo | VCC | Ajustar conforme módulo | Use tensão compatível com o módulo e com o nível lógico aceito pelo ESP32. |
| Sensor TCRT5000 direito | VCC | Ajustar conforme módulo | Evite aplicar 5 V diretamente em GPIO do ESP32. |
| Sensores | GND | GND | Deve estar no mesmo terra do ESP32 e da ponte H. |
| L298N | IN1 | GPIO 16 | Controle do motor esquerdo. |
| L298N | IN2 | GPIO 17 | Controle do motor esquerdo. |
| L298N | IN3 | GPIO 18 | Controle do motor direito. |
| L298N | IN4 | GPIO 19 | Controle do motor direito. |
| L298N | ENA / ENB | Jumpeados no módulo | O código assume ENA/ENB habilitados fisicamente. |
| L298N | OUT1 / OUT2 | Motor esquerdo | Inverta os fios se o sentido físico ficar contrário ao esperado. |
| L298N | OUT3 / OUT4 | Motor direito | Inverta os fios se o sentido físico ficar contrário ao esperado. |
| L298N | +Vmotor | Alimentação dos motores | Ajustar conforme motores e bateria usados na montagem. |
| L298N | GND | GND comum | Obrigatório compartilhar GND com o ESP32. |
| ESP32 | GPIO 0 / BOOT | Botão BOOT onboard | Usado para alternar presets. Ativo em nível baixo. |
| ESP32 | USB / VIN / 5V | Alimentação do ESP32 | Ajustar conforme placa DevKit e fonte disponível. |

## Cuidados Elétricos

- O GND do ESP32, dos sensores e da ponte H deve ser comum. Sem referência comum, os sinais de controle podem ficar instáveis.
- GPIO 34 e GPIO 35 são pinos somente de entrada no ESP32, adequados para os sensores digitais usados no código.
- Os GPIOs do ESP32 não são tolerantes a 5 V. Se o módulo sensor for alimentado em 5 V, confirme se a saída digital fica em nível seguro para 3,3 V ou use adaptação de nível.
- Os motores podem inverter o sentido dependendo da ligação física nos terminais do L298N. Se o robô corrigir para o lado errado, revise tanto os fios dos motores quanto a associação entre motor esquerdo/direito no código.
- Sensores TCRT5000 digitais normalmente possuem potenciômetro de ajuste. A calibração altera o ponto de comutação entre preto e branco.
- A alimentação dos motores deve ser dimensionada para corrente de partida. Quedas de tensão podem reiniciar o ESP32 ou deixar o robô instável.

## Observações de Montagem

O código foi escrito para sensores digitais com saída já comparada pelo módulo. Ele não usa leitura analógica nem calibração por software. O ajuste fino da leitura preto/branco acontece principalmente:

- na altura dos sensores em relação ao chão;
- na posição lateral dos sensores em relação à linha;
- no potenciômetro do módulo;
- na iluminação do ambiente;
- no contraste entre pista e linha.
