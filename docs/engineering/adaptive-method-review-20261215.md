# Adaptive engineering and evaluation review — esp32-line-follower-robot

2026-12-15 | Documentary review / PROPOSED / tests NOT_RUN. Scope: repository entrypoint and open PR metadata; not a full source, runtime or security audit. No change to existing release/requirements.

## Observed baseline
README: concluded academic ESP32/PlatformIO/ESP-IDF prototype, digital reflection sensors, L298N and majority filter/presets.

## Method selection and rationale
Use lightweight state modeling, deterministic tests of control decision boundaries and filter, simulation then bounded physical tests; characterize existing behavior before refactor. For physical response and tuning use empirical trials, not test-shaped constants.

## Candidate qualification scenarios
Synthetic sensor patterns cover left/right/both/none and transient noise according to documented policy; confirm safe stop/recovery under missing input; record repeatable track tests, speed preset, battery/lighting and revision. Host passing cannot prove physical line following.

## Boundaries and next evidence
Keep historic code and no invented competition results. Test only on safe isolated bench/track; don't force complex framework or exhaustive TDD on the completed course artifact.

## Adaptive lifecycle decision
Before material discovery, development, audit, correction or promotion inspect actual code, requirements, tests, prior decisions and risk. Compare current approach, alternative approaches (including novel ones), hybrid and simplification/no change. Research up-to-date primary sources when it can change a material decision; record date/version, evidence, fit, cost and limitations; if unavailable or unauthorized say so. No fixed methodology registry, mandatory TDD or indiscriminate removal of deterministic checks. Audit whether tests protect a capability or essential contract; accept alternate valid solutions; preserve approved criteria/frozen regressions, test negative and benign controls, distinguish real execution from mock, and qualify the grader. Reassess when evidence changes. Use the smallest sufficient process; no new dependencies, universal gate or metric-count target. All proposed examples NOT_RUN.

## Research leads (recheck at adoption)
- https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-guides/unit-tests.html
- https://standards.ieee.org/ieee/29119-4/7500/

## Preservation-oriented verification (NOT_RUN)

Trace sensor table, control logic and motor command contract from the original firmware/report before any change. Use synthetic recorded inputs to characterize existing left/right/center/lost-line behavior and safe stop under the documented policy; never infer an undocumented policy. Build/host checks are not physical proof. For any later authorized bench or track experiment, record firmware SHA, sensor calibration, surface, power and observed trajectory, with safe stop and no uncontrolled motion. Compare preserving the teaching implementation with minimal fix; no migration or hardware experiment in this PR. [NASA V&V](https://www.nasa.gov/reference/5-0-product-realization/).

### Auditoria da lógica embarcada e limites da evidência (2026-12-15)

Baseline `1c9ce6f45ada58d0a047deaa00562ef8040a76ec`, 11 blobs; lido [src/main.c](https://github.com/Soturine/esp32-line-follower-robot/blob/1c9ce6f45ada58d0a047deaa00562ef8040a76ec/src/main.c). O firmware contém filtro por maioria, debounce, conversão de ms em ticks, estados de avanço/tanque, condição de ambos sensores e contador BLACK_STUCK. São parâmetros de controle do protótipo, não medições universais. Não ajustar constantes ou pinos para passar teste sem evidência física e autorização.

Proposta proporcional: caracterizar tabela de sensores/estados conforme código e objetivo, replay sintético de sequências, testar transições e limites temporais, verificar comportamento de parada e estado seguro. Diferentes implementações de filtro podem ser comparadas se preservarem resposta e segurança; exigir o mesmo número de chamadas GPIO só quando contrato. Separar funções puras, integração ESP-IDF e observação HIL em bancada segura; nenhuma validação física é inferida de compilação. Medir repetibilidade, resposta, perda de linha e condições da pista em experimento futuro documentado, não inventar sucesso. Manter desenho atual se adequado; pesquisar práticas atuais de controle/ESP-IDF só para mudanças reais. [ESP-IDF unit testing](https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-guides/unit-tests.html). Sem execução ou alteração de firmware; NOT_RUN.
