# WTR VOCAL — auditoría de presets (actualizada con capturas)

**Confirmado** = número visible en pantalla. **Estimado** = leído de la posición de una perilla. Las capturas coinciden con tu orden de cadena.

## 1. EQ 1
| Banda | Tipo | Frecuencia | Ganancia | Q | Rango dinámico | Pendiente |
|---|---|---|---|---|---|---|
| 1 | Low Cut | 103,2 Hz | — | 0,80 | — | 48 dB/oct |
| 2 | Bell | 433,5 Hz | −0,43 dB | 1,59 | −4,51 dB | 12 |
| 3 | Bell | 3641 Hz | −0,87 dB | 2,25 | −2,50 dB | 12 |
| 4 | Low Shelf | 290,7 Hz | −1,03 dB | 1,00 | −4,44 dB | 12 |
| 5 | Bell | 614,7 Hz | −1,06 dB | 1,72 | −3,10 dB | 12 |
| 6 | High Cut | 19 714 Hz | — | 1,00 | — | 6 dB/oct |

## 7. EQ 2
| Banda | Tipo | Frecuencia | Ganancia | Q | Rango dinámico | Pendiente |
|---|---|---|---|---|---|---|
| 1 | High Cut | 14 948 Hz | — | 1,00 | — | 12 dB/oct |
| 2 | Bell | 3819 Hz | 0 dB | 4,89 | −4,48 dB | 12 |
| 3 | Bell | 148,9 Hz | 0 dB | 3,54 | −2,64 dB | 12 |

EQ 2 no tiene ganancia estática en las campanas: recorta solo de forma dinámica. El motor necesita EQ dinámico; con un EQ estático esas dos bandas no harían nada. El threshold dinámico está en automático.

Las capturas de Pro-Q 3 coinciden en bandas y forma de la curva.

## 4. RVox — confirmado
Gate −69,9 · Comp −6,4 · Gain −3,7

## 5 y 6. DeEsser — confirmado
| | DeEsser 1 | DeEsser 2 |
|---|---|---|
| Frequency | 3939 Hz | 5752 Hz |
| Threshold | −21,4 | −19,6 |
| Audio / SideChain / Monitor | Split / High-pass / Audio | Split / High-pass / Audio |

## 3. SSL 4000 E — estimado
| Sección | Valores |
|---|---|
| Filtros | HPF ≈95 Hz, LPF ≈12,4 kHz |
| LF (shelf) | ≈200 Hz, −1 dB |
| LMF | ≈270 Hz, −2 dB, Q ≈2 |
| HMF | ≈3,4 kHz, −1,5 dB, Q ≈2,8 |
| HF (shelf) | ≈8,7 kHz, +2 dB |
| Compresor | Threshold ≈−4, ratio ≈5:1, release 0,1 s, mix ≈44 % |
| Expander | Range 0: sin efecto (no implementado) |
| Fader de salida | Sin confirmar (el motor usa 0 dB) |

## 2. McDSP 6050
Módulos cargados: British E (EQ), sst '77 (compresor), Opto-C2 (nivelador). Input y Output en 0.

| Módulo | Estimado |
|---|---|
| sst '77 | Threshold ≈−30, ratio ≈2:1, gain ≈+10, attack ≈5,4, release ≈1 (escala 1–7) |
| Opto-C2 | Peak Reduction ≈50, gain ≈+5,5 |
| British E (posición de 0 a 100 %) | HF gain 72, freq 83; P gain 58, freq 90; LF gain 41, freq 52; HPF 40 |

British E no muestra unidades, así que **no está aplicado** en el motor. Hacen falta los valores en dB y Hz.

## Supuestos del motor, por calibrar de oído
- Ratios del RVox y del Opto-C2 (3:1), y todos los tiempos de attack y release salvo el release del SSL.
- Curva de Peak Reduction del Opto-C2 (threshold = −0,5 × valor).
- Threshold del SSL referido a −18 dBFS.
- Threshold automático de las bandas dinámicas del EQ.
