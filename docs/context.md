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

**Estado:** Aprobada.

El objeto de estudio es el problema clásico de scheduling de máquinas idénticas:

$$
P||C_{\max}
$$

El objetivo es minimizar el máximo tiempo de finalización entre las máquinas.

**Justificación:** Es una abstracción adecuada para estudiar la asignación de trabajos independientes a máquinas idénticas y proporciona fundamentos algorítmicos relevantes para una parte del scheduler de STORM.

## D-002 — Modelo de máquinas

**Estado:** Aprobada.

Se consideran máquinas paralelas idénticas. Cada trabajo se asigna a exactamente una máquina y no puede interrumpirse una vez iniciado.

No se modelan diferencias de velocidad, capacidades o recursos entre máquinas.

## D-003 — Tiempos de procesamiento

**Estado:** Aprobada.

Se consideran tiempos de procesamiento enteros positivos:

$$
p_j\in\mathbb{Z}_{>0}
$$

Se asume una representación binaria de los valores en la entrada para el análisis de complejidad.

Esta elección permite distinguir entre algoritmos polinomiales, pseudopolinomiales y exponenciales.

Cualquier extensión a tiempos reales o racionales deberá especificar cómo se representan y cómo afecta esto al análisis.

## D-004 — Número de máquinas

**Estado:** Aprobada.

Se distinguen dos escenarios:

1. $m$ fijo: el número de máquinas es una constante.
2. $m$ variable: el número de máquinas forma parte de la entrada.

Esta distinción se mantiene explícita en los resultados de complejidad y aproximación.

## D-005 — Versiones del problema

**Estado:** Aprobada.

Se distinguen:

- **Versión de optimización:** encontrar una asignación que minimice $C_{\max}$.
- **Versión de decisión:** determinar si existe una asignación cuyo makespan no supere un umbral $B$.

La pertenencia a NP y las reducciones se formulan sobre la versión de decisión. Su relación con la versión de optimización se trata por separado.

## D-006 — Certificado de la versión de decisión

**Estado:** Aprobada.

El certificado especifica la máquina asignada a cada trabajo.

El verificador comprueba:

1. Que cada trabajo aparece asignado exactamente una vez.
2. Que la asignación utiliza máquinas válidas.
3. Que la suma de los tiempos de procesamiento de cada máquina no supera $B$.

El coste de las operaciones aritméticas se analiza según la representación binaria de los datos.

## D-007 — Reducción desde PARTITION

**Estado:** Aprobada.

Se utiliza una reducción desde PARTITION para establecer la NP-dureza débil del caso de dos máquinas.

La construcción contempla instancias cuya suma total es impar, sin depender de una hipótesis no garantizada sobre la paridad.

## D-008 — Reducción desde 3-PARTITION

**Estado:** Aprobada.

Se utiliza una reducción desde 3-PARTITION para demostrar la fuerte NP-dureza cuando el número de máquinas es variable.

La construcción con $3q$ trabajos y $q$ máquinas verifica las condiciones de las duraciones y el umbral de makespan.

## D-009 — Distinción entre NP-dureza débil y fuerte

**Estado:** Aprobada.

La investigación distingue explícitamente:

- NP-dureza débil.
- NP-dureza fuerte.
- NP-completitud de la versión de decisión.
- NP-dureza de la versión de optimización.

Estas expresiones no se utilizan como sinónimos.

## D-010 — Algoritmos exactos candidatos

**Estado:** Aprobada.

Se analizan:

- Enumeración exhaustiva.
- Branch and Bound.
- Programación dinámica en los casos en que resulte pertinente.

Branch and Bound es el método exacto implementado, con cotas y simetrías entre máquinas idénticas.

La enumeración y la programación dinámica se analizan como métodos exactos de referencia.

## D-011 — Algoritmos de aproximación

**Estado:** Aprobada.

Se estudian como algoritmos principales:

- List Scheduling (LS), también denominada regla de Graham.
- Longest Processing Time First (LPT).

Se analizan sus garantías de peor caso y complejidad.

## D-012 — Cotas inferiores

**Estado:** Aprobada.

Se utiliza como cota inferior básica:

$$
LB(I)=\max\left\{
\frac{\sum_{j=1}^{n}p_j}{m},
\max_{1\leq j\leq n}p_j
\right\}
$$

Cuando se conoce el óptimo, se calcula la razón real:

$$
\rho(A,I)=\frac{C_{\max}(A(I))}{OPT(I)}
$$

Cuando el óptimo es desconocido, se utiliza:

$$
\frac{C_{\max}(A(I))}{LB(I)}
$$

Este último cociente es una comparación respecto a una cota inferior y no debe presentarse como la razón real respecto al óptimo.

## D-013 — PTAS y FPTAS

**Estado:** Aprobada.

Se distinguen por separado:

- El caso de $m$ fijo.
- El caso de $m$ variable.

El FPTAS para $m$ fijo se construye y demuestra en el proyecto. El PTAS para $m$ variable se presenta como resumen del resultado publicado de Hochbaum y Shmoys, sin atribuir al proyecto una demostración autocontenida. La atribución histórica a Sahni se limita a lo respaldado por las fuentes consultadas.

También se demuestra que la fuerte NP-dureza excluye un FPTAS para el caso variable bajo $P\neq NP$, sin excluir por sí sola un PTAS.

## D-014 — Lenguaje de implementación

**Estado:** Aprobada.

La implementación se realiza en C++17.

El proyecto utiliza las estructuras de datos, el estándar, el sistema de compilación y las herramientas de pruebas descritas en la documentación de implementación. Estas elecciones no modifican las garantías matemáticas del modelo.

## D-015 — Independencia de las garantías teóricas

**Estado:** Aprobada.

Las garantías teóricas se establecen mediante argumentos matemáticos.

Las observaciones sobre el código no sustituyen una demostración matemática ni justifican por sí solas una garantía universal.

## D-016 — Relación con STORM

**Estado:** Aprobada.

Los resultados de $P||C_{\max}$ se interpretan como resultados de un modelo abstracto de asignación estática.

No se afirma que un algoritmo para $P||C_{\max}$ resuelva automáticamente el scheduling distribuido de STORM.

Toda extrapolación debe identificar las hipótesis adicionales necesarias.

---
