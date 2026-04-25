# Materials

Lista de materiais organizada para documentar a montagem física do robô. Alguns itens podem variar conforme a versão do protótipo acadêmico.

| Item | Quantidade | Observações |
| --- | ---: | --- |
| ESP32 WROOM DevKit, 38 pinos ou equivalente | 1 | Controlador principal do robô. |
| Sensor reflexivo digital TCRT5000 ou equivalente | 2 | Usados como sensor esquerdo e direito de linha. |
| Ponte H L298N | 1 | Acionamento dos motores DC. O código assume ENA/ENB habilitados por jumper. |
| Motor DC N20 com caixa de redução | 2 | Ajustar conforme a montagem física. |
| Rodas compatíveis com os motores | 2 | Podem variar conforme o chassi. |
| Roda boba, esfera ou apoio frontal/traseiro | 1 | Usado para estabilidade mecânica. |
| Chassi/base do robô | 1 | Pode ser acrílico, MDF, impressão 3D ou caixa adaptada. |
| Alimentação dos motores | 1 | Bateria ou pack adequado aos motores e ao L298N. |
| Alimentação do ESP32 | 1 | USB, power bank ou regulador, conforme a montagem. |
| Chave liga/desliga | 1 | Recomendada para alimentação dos motores. |
| Fios jumper | diversos | Para sinais, alimentação e GND comum. |
| Protoboard ou placa de distribuição | 1 | Opcional, conforme organização da montagem. |
| Parafusos, espaçadores e fixadores | diversos | Ajustar conforme chassi. |
| Pista com linha preta/branca | 1 | Contraste deve ser compatível com a calibração dos sensores. |

## Observações

- A lista reflete uma montagem típica e coerente com o código, mas deve ser ajustada caso o protótipo físico use componentes diferentes.
- O ESP32 deve receber níveis lógicos seguros nos GPIOs.
- A alimentação dos motores deve fornecer corrente suficiente, principalmente durante partida e giro.
- Para documentação futura de portfólio, é recomendado adicionar fotos reais da montagem em `assets/images/`.
