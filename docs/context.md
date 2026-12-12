# Contexto del problema y decisiones de investigación

## Propósito

Estudiar, formalizar y analizar el problema de scheduling de máquinas paralelas idénticas $P||C_{\max}$, junto con algoritmos exactos, algoritmos de aproximación y una implementación de referencia.

## Relación con STORM

El modelo ofrece una abstracción teórica para la asignación de trabajos independientes a recursos idénticos. No describe por sí solo el scheduler distribuido completo de STORM, por lo que sus resultados no se extrapolan sin comprobar las hipótesis del sistema real.

## Modelo y alcance

Se consideran $n$ trabajos independientes, no preemptivos, de duración entera positiva conocida, asignados a $m$ máquinas paralelas idénticas. El objetivo es minimizar el makespan. Se estudian tanto el régimen de $m$ fijo como el de $m$ variable.

El alcance excluye máquinas heterogéneas, precedencias, comunicación, llegadas dinámicas, fallos, replicación y restricciones de recursos múltiples. Esas características requieren modelos distintos.

# Registro de decisiones de investigación

## Propósito

Este documento conserva las decisiones metodológicas, matemáticas y algorítmicas del proyecto.

Su objetivo es documentar las justificaciones de las decisiones de alcance, modelo y método.

## Estados de las decisiones

- **Provisional:** propuesta inicial que todavía debe analizarse o validarse.
- **Aprobada:** decisión revisada y aceptada para el desarrollo de la investigación.
- **Revisada:** decisión anterior que ha sido modificada, conservando su historial.

Ninguna decisión provisional debe presentarse como un resultado demostrado.

---

## D-001 — Problema objeto de estudio

**Estado:** Provisional.

Se estudiará el problema clásico de scheduling de máquinas idénticas:

$$
P||C_{\max}
$$

El objetivo es minimizar el máximo tiempo de finalización entre las máquinas.

**Justificación:** Es una abstracción adecuada para estudiar la asignación de trabajos independientes a máquinas idénticas y proporciona fundamentos algorítmicos relevantes para una parte del scheduler de STORM.

## D-002 — Modelo de máquinas

**Estado:** Provisional.

Se considerarán máquinas paralelas idénticas. Cada trabajo se asignará a exactamente una máquina y no podrá interrumpirse una vez iniciado.

No se modelarán inicialmente diferencias de velocidad, capacidades o recursos entre máquinas.

## D-003 — Tiempos de procesamiento

**Estado:** Provisional.

Se considerarán tiempos de procesamiento enteros positivos:

$$
p_j\in\mathbb{Z}_{>0}
$$

Se asumirá una representación binaria de los valores en la entrada para el análisis de complejidad.

La elección permite estudiar de forma precisa la diferencia entre algoritmos polinomiales, pseudopolinomiales y exponenciales.

Cualquier extensión a tiempos reales o racionales deberá especificar cómo se representan y cómo afecta esto al análisis.

## D-004 — Número de máquinas

**Estado:** Provisional.

Se estudiarán dos escenarios:

1. $m$ fijo: el número de máquinas es una constante.
2. $m$ variable: el número de máquinas forma parte de la entrada.

Esta distinción se mantendrá explícita en los resultados de complejidad y aproximación.

## D-005 — Versiones del problema

**Estado:** Provisional.

Se distinguirán:

- **Versión de optimización:** encontrar una asignación que minimice $C_{\max}$.
- **Versión de decisión:** determinar si existe una asignación cuyo makespan no supere un umbral $B$.

La pertenencia a NP y las reducciones se formularán sobre la versión de decisión. La relación con la versión de optimización se explicará por separado.

## D-006 — Certificado de la versión de decisión

**Estado:** Provisional.

Un certificado podrá especificar la máquina asignada a cada trabajo.

El verificador comprobará:

1. Que cada trabajo aparece asignado exactamente una vez.
2. Que la asignación utiliza máquinas válidas.
3. Que la suma de los tiempos de procesamiento de cada máquina no supera $B$.

También se analizará el coste de las operaciones aritméticas según la representación binaria de los datos.

## D-007 — Reducción desde PARTITION

**Estado:** Provisional.

Se estudiará una reducción desde PARTITION para establecer la NP-dureza débil del caso de dos máquinas.

La construcción deberá contemplar correctamente instancias cuya suma total sea impar, evitando depender de una hipótesis no garantizada sobre la paridad.

## D-008 — Reducción desde 3-PARTITION

**Estado:** Provisional.

Se estudiará una reducción desde 3-PARTITION para demostrar la fuerte NP-dureza cuando el número de máquinas es variable.

Se analizará la construcción con $3q$ trabajos y $q$ máquinas, verificando las condiciones de las duraciones y el umbral de makespan.

## D-009 — Distinción entre NP-dureza débil y fuerte

**Estado:** Provisional.

La investigación distinguirá explícitamente:

- NP-dureza débil.
- NP-dureza fuerte.
- NP-completitud de la versión de decisión.
- NP-dureza de la versión de optimización.

No se utilizarán estas expresiones como sinónimos.

## D-010 — Algoritmos exactos candidatos

**Estado:** Provisional.

Se estudiarán:

- Enumeración exhaustiva.
- Branch and Bound.
- Programación dinámica en los casos en que resulte pertinente.

Branch and Bound es el candidato principal para la implementación exacta, debido a la posibilidad de utilizar cotas y simetrías entre máquinas idénticas.

Esta selección no es definitiva: deberá justificarse mediante el análisis teórico.

## D-011 — Algoritmos de aproximación

**Estado:** Provisional.

Se estudiarán como algoritmos principales:

- List Scheduling (LS), también denominada regla de Graham.
- Longest Processing Time First (LPT).

Se analizarán sus garantías de peor caso y complejidad.

## D-012 — Cotas inferiores

**Estado:** Provisional.

Se utilizará como cota inferior básica:

$$
LB(I)=\max\left\{
\frac{\sum_{j=1}^{n}p_j}{m},
\max_{1\leq j\leq n}p_j
\right\}
$$

Cuando se conozca el óptimo, se podrá calcular la razón real:

$$
\rho(A,I)=\frac{C_{\max}(A(I))}{OPT(I)}
$$

Cuando el óptimo sea desconocido, se podrá utilizar:

$$
\frac{C_{\max}(A(I))}{LB(I)}
$$

Este último cociente es una comparación respecto a una cota inferior y no debe presentarse como la razón real respecto al óptimo.

## D-013 — PTAS y FPTAS

**Estado:** Provisional.

Se estudiarán por separado:

- El caso de $m$ fijo.
- El caso de $m$ variable.

El material docente señala un FPTAS para $m$ fijo, asociado a Sahni, y un PTAS para $m$ variable, asociado a Hochbaum y Shmoys.

También señala que la fuerte NP-dureza excluye un FPTAS para el caso variable bajo $P\neq NP$, pero no excluye por sí sola un PTAS.

Estos resultados deberán verificarse y desarrollarse a partir de las fuentes correspondientes.

## D-014 — Lenguaje de implementación

**Estado:** Provisional.

La implementación se realizará en C++.

La implementación en C++ requiere elegir estructuras de datos, estándar del lenguaje, sistema de compilación y herramientas de pruebas. Esas elecciones no cambian las garantías matemáticas del modelo.

## D-015 — Independencia de las garantías teóricas

**Estado:** Provisional.

Las garantías teóricas se demostrarán mediante argumentos matemáticos.

Las observaciones sobre el código no sustituyen una demostración matemática ni justifican por sí solas una garantía universal.

## D-016 — Relación con STORM

**Estado:** Provisional.

Los resultados de $P||C_{\max}$ se interpretarán como resultados de un modelo abstracto de asignación estática.

No se afirmará que un algoritmo para $P||C_{\max}$ resuelve automáticamente el scheduling distribuido de STORM.

Toda extrapolación deberá identificar las hipótesis adicionales necesarias.

---
