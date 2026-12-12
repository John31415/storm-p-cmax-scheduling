# Trazabilidad científica y técnica

| Afirmación | Fuente del proyecto | Fuente académica | Límite |
|---|---|---|---|
| Modelo, codificación binaria y versiones de decisión/optimización | `docs/problem-formulation.md`; decisiones D-001–D-009 y D-016 en `docs/PROJECT_CONTEXT.md` | Modelo clásico expuesto en el artículo | Abstracción; no describe el scheduler completo de STORM |
| NP-completitud débil para $m$ fijo y fuerte para $m$ variable | `docs/complexity.md` | Garey y Johnson (1978, 1979) | La optimización se clasifica como NP-dura, no NP-completa |
| Enumeración, simetría, B&B y PD | `docs/exact-algorithms.md` | Dell'Amico–Martello; Haouari–Jemmali; Mokotoff | Los pseudocódigos genéricos son análisis del proyecto; no heredan resultados computacionales publicados |
| Cota inferior, LS y su garantía | `docs/approximation-algorithms.md` | Graham (1969) | La cota y prueba de LS se desarrollan en el documento; el coste se analiza con heaps |
| Garantía LPT | `docs/approximation-algorithms.md`; `docs/ptas-fptas.md` | Graham (1969), Teorema 2 | Se cita el teorema primario; no se presenta una demostración completa propia |
| FPTAS para $m$ fijo | `docs/ptas-fptas.md`; `src/scheduling.cpp` | Sahni (1976), metadatos y resumen | La recurrencia concreta se demuestra en el documento y no se atribuye literalmente a Sahni |
| PTAS dual para $m$ variable | `docs/ptas-fptas.md` | Hochbaum–Shmoys (1987) | Resultado teórico; no está implementado en el prototipo |
| Interfaces, límites numéricos y verificaciones del prototipo | `README.md`, `Makefile`, `include/sched/scheduling.hpp`, `src/`, `tests/`, `docs/implementation-cpp.md` | Código y suite de correctitud incluidos | Las verificaciones pequeñas no miden rendimiento, memoria ni escalabilidad |

## Fuentes académicas

- Graham, *Bounds on Multiprocessing Timing Anomalies*, SIAM Journal on Applied Mathematics 17(2), 416–429 (1969), DOI `10.1137/0117039`. El Teorema 2 prueba la cota LPT $4/3-1/(3m)$.
- Hochbaum y Shmoys, *Using Dual Approximation Algorithms for Scheduling Problems: Theoretical and Practical Results*, JACM 34(1), 144–162 (1987), DOI `10.1145/7531.7535`. Se consultó el texto completo; establece el PTAS dual y su tiempo publicado $O((n/\varepsilon)^{1/\varepsilon^2})$.
- Sahni, *Algorithms for Scheduling Independent Tasks*, JACM 23(1), 116–127 (1976), DOI `10.1145/321921.321934`. Se consultaron metadatos y resumen, no el texto completo.
- Garey y Johnson (1978), DOI `10.1145/322077.322090`, y *Computers and Intractability* (1979), para NP-completitud fuerte y 3-PARTITION.
- Dell'Amico–Martello (1995), Haouari–Jemmali (2008) y Mokotoff (2004), para contextualizar algoritmos exactos especializados.
