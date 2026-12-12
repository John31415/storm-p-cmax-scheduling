# Formulación matemática de $P||C_{\max}$

**Proyecto:** Scheduling de máquinas paralelas idénticas, motivado por STORM

## 1. Introducción y alcance

Se estudia el problema clásico de scheduling no preemptivo de trabajos independientes sobre máquinas paralelas idénticas, denotado por $P||C_{\max}$. Dada una colección de trabajos y un conjunto de máquinas, cada trabajo debe asignarse íntegramente a una máquina. El objetivo es minimizar el instante en que termina el último trabajo.

La investigación considera dos escenarios: un número de máquinas $m$ fijo y un número de máquinas $m$ que forma parte de la entrada. También distingue la versión de optimización de la versión de decisión.

La formulación representa una asignación estática de trabajos independientes a máquinas idénticas. Su motivación es estudiar fundamentos algorítmicos relacionados con una parte del scheduler de STORM; no constituye un modelo completo del sistema distribuido.

## 2. Notación y parámetros

Sean $n,m\in\mathbb Z_{>0}$ el número de trabajos y el número de máquinas, respectivamente. Se definen los conjuntos

$$
J=\{1,2,\ldots,n\},\qquad M=\{1,2,\ldots,m\}.
$$

Para cada trabajo $j\in J$, $p_j$ denota su tiempo de procesamiento. El vector de tiempos es

$$
\mathbf p=(p_1,p_2,\ldots,p_n).
$$

Cuando se formule la versión de decisión, $B$ denotará el umbral de makespan.

La notación utilizada es:

| Símbolo | Significado |
|---|---|
| $n$ | Número de trabajos |
| $m$ | Número de máquinas |
| $J$ | Conjunto de trabajos |
| $M$ | Conjunto de máquinas |
| $j$ | Índice de un trabajo, $j\in J$ |
| $i$ | Índice de una máquina, $i\in M$ |
| $p_j$ | Tiempo de procesamiento del trabajo $j$ |
| $\mathbf p$ | Vector de tiempos de procesamiento |
| $A_i$ | Conjunto de trabajos asignados a la máquina $i$ |
| $L_i$ | Carga de la máquina $i$ |
| $C_{\max}(A)$ | Makespan de la asignación $A$ |
| $OPT(I)$ | Valor óptimo del makespan para la instancia $I$ |
| $B$ | Umbral de la versión de decisión |

## 3. Supuestos del modelo

Una instancia de $P||C_{\max}$ satisface los siguientes supuestos.

1. **Máquinas paralelas idénticas.** Todas las máquinas tienen la misma capacidad de procesamiento. El tiempo requerido por un trabajo $j$ no depende de la máquina a la que se asigne.
2. **Trabajos independientes.** La ejecución de un trabajo no requiere que otro trabajo haya terminado. No existen restricciones de precedencia entre trabajos.
3. **Disponibilidad inicial.** Todos los trabajos están disponibles para comenzar en el instante $t=0$. No se modelan fechas de liberación individuales.
4. **No preempción.** Una vez iniciado, un trabajo se ejecuta sin interrupción hasta terminar. Por tanto, no puede dividirse entre varias máquinas ni ejecutarse en fragmentos separados.
5. **Asignación única.** Cada trabajo se asigna a exactamente una máquina durante toda su ejecución.
6. **Tiempos conocidos.** El tiempo de procesamiento de cada trabajo es un dato conocido de la instancia, no una variable que deba estimarse durante la planificación.
7. **Capacidad uniprocesador por máquina.** Cada máquina ejecuta como máximo un trabajo a la vez.

La disponibilidad de todos los trabajos en $t=0$ forma parte del modelo porque elimina las restricciones temporales asociadas a llegadas posteriores. Junto con la independencia, permite considerar una asignación estática de la colección completa de trabajos. Si los trabajos tuvieran fechas de liberación distintas, la factibilidad y el makespan dependerían también de esos tiempos y del orden temporal de ejecución; se trataría de un modelo más general, fuera del alcance actual.

La hipótesis de no preempción y la asignación única implican que el procesamiento completo de cada trabajo se contabiliza en una sola máquina. La identidad de las máquinas permite representar ese procesamiento mediante un único valor $p_j$, sin un índice de máquina.

## 4. Instancia y representación computacional

### 4.1. Modelo matemático general

En el modelo matemático general, un tiempo de procesamiento es una duración positiva. Por tanto, puede considerarse

$$
 p_j\in\mathbb R_{>0},\qquad j\in J.
$$

Esta formulación describe duraciones como magnitudes matemáticas y no presupone por sí misma una codificación computacional particular.

### 4.2. Dominio adoptado para las instancias de esta investigación

Para el estudio computacional, los tiempos de procesamiento son enteros positivos:

$$
 p_j\in\mathbb Z_{>0},\qquad \forall j\in J.
$$

La positividad excluye trabajos de duración nula y hace que cada trabajo represente una cantidad estrictamente positiva de procesamiento. La integralidad fija un dominio discreto para las instancias y permite estudiar explícitamente la dependencia de los algoritmos respecto de los valores numéricos y de su longitud de representación. También hace que el makespan de toda asignación sea entero.

Esta restricción es una convención de la familia de instancias estudiada; no significa que el concepto abstracto de tiempo de procesamiento solo pueda tomar valores enteros.

### 4.3. Codificación binaria

Cada entero $p_j$ se representa en binario. La codificación binaria es una propiedad de cómo se suministra la instancia al algoritmo, no del dominio matemático de los tiempos.

La instancia computacional se representa como

$$
 I=(n,m,p_1,p_2,\ldots,p_n),
$$

con $n,m\in\mathbb Z_{>0}$ y $p_j\in\mathbb Z_{>0}$. En el escenario de $m$ variable, $m$ forma parte de la entrada y se codifica también en binario. En el escenario de $m$ fijo, se estudia una familia de instancias para un valor constante de $m$, independiente del tamaño de la entrada.

La longitud binaria de un tiempo $p_j$ es $\Theta(\log(p_j+1))$. En consecuencia, el tamaño de la entrada depende de la cantidad de trabajos y de las longitudes binarias de sus valores, no del valor numérico de $\sum_j p_j$ considerado como si cada unidad requiriese un símbolo. Esta distinción es esencial al analizar complejidad polinomial y pseudopolinomial.

Para la versión de decisión se adopta $B\in\mathbb Z_{\geq 0}$, también codificado en binario. Dado que los tiempos son enteros positivos, los makespans factibles son enteros; por ello, un umbral entero es suficiente para expresar las preguntas de decisión de esta investigación.

## 5. Asignaciones factibles

**Definición 1 (asignación).** Una asignación es una función

$$
 a:J\longrightarrow M.
$$

Para cada trabajo $j$, el valor $a(j)$ identifica la única máquina a la que se asigna dicho trabajo.

**Definición 2 (conjuntos asignados).** Dada una asignación $a$, para cada máquina $i\in M$ se define

$$
 A_i(a)=\{j\in J:a(j)=i\}.
$$

Los conjuntos $A_1(a),\ldots,A_m(a)$ forman una partición de $J$:

$$
 \bigcup_{i=1}^{m}A_i(a)=J,
 \qquad A_i(a)\cap A_k(a)=\varnothing\quad(i\neq k).
$$

Se permite que alguno de los conjuntos $A_i(a)$ sea vacío; esto representa una máquina a la que no se asignó ningún trabajo. La función $a$ garantiza que ningún trabajo queda sin asignar ni se asigna a más de una máquina.

**Definición 3 (asignación factible).** Toda función $a:J\to M$ es una asignación factible bajo los supuestos de este modelo. No existen restricciones adicionales de compatibilidad entre trabajos y máquinas, ya que las máquinas son idénticas y no se consideran precedencias ni otros recursos.

El conjunto de todas las asignaciones factibles se denota por

$$
 \mathcal A(I)=\{a\mid a:J\to M\}.
$$

## 6. Cargas y makespan

**Definición 4 (carga de una máquina).** La carga de la máquina $i$ bajo la asignación $a$ es la suma de los tiempos de procesamiento de los trabajos asignados a ella:

$$
 L_i(a)=\sum_{j\in A_i(a)}p_j
       =\sum_{j=1}^{n}p_j\,\mathbf 1[a(j)=i],
$$

donde $\mathbf 1[Q]$ vale 1 si la proposición $Q$ es verdadera y 0 en caso contrario. Por convención, una suma sobre un conjunto vacío vale 0.

**Definición 5 (makespan).** El makespan de la asignación $a$ es la mayor carga entre las máquinas:

$$
 C_{\max}(a)=\max_{i\in M}L_i(a)
 =\max_{1\leq i\leq m}\sum_{j=1}^{n}p_j\,\mathbf 1[a(j)=i].
$$

### 6.1. Por qué la asignación determina el makespan

Bajo los supuestos del modelo, una asignación determina la carga total de procesamiento que debe ejecutar cada máquina. Todos los trabajos están disponibles desde $t=0$, no tienen precedencias y no pueden interrumpirse. En cada máquina, los trabajos que le fueron asignados pueden ejecutarse secuencialmente, sin solapamiento y sin introducir tiempos ociosos. El instante de terminación de esa máquina en tal ejecución es la suma de sus tiempos de procesamiento, es decir, $L_i(a)$.

Por tanto, para cualquier asignación $a$, existe una ejecución que termina en cada máquina $i$ en el instante $L_i(a)$, y el último instante de terminación es $\max_i L_i(a)$. Cambiar el orden de los trabajos dentro de una misma máquina no altera esa suma ni el makespan. Introducir tiempos ociosos tampoco puede reducirlo.

En consecuencia, una vez fijada la asignación, no es necesario optimizar un orden de ejecución para calcular su mejor makespan: basta sumar las duraciones asignadas a cada máquina y tomar el máximo. El problema estudiado puede formularse directamente como un problema de asignación.

## 7. Versión de optimización

**Definición 6 (problema de optimización).** Dada una instancia

$$
 I=(n,m,p_1,\ldots,p_n),
$$

se busca una asignación factible $a^*\in\mathcal A(I)$ que minimice el makespan:

$$
 \boxed{OPT(I)=\min_{a\in\mathcal A(I)}C_{\max}(a)}.
$$

Una solución óptima es cualquier asignación $a^*$ que satisfaga

$$
 C_{\max}(a^*)=OPT(I).
$$

La salida de la versión de optimización comprende una asignación óptima; su valor objetivo es $OPT(I)$.

Como $J$ y $M$ son finitos y existe al menos una función $a:J\to M$, el conjunto de asignaciones factibles es finito y no vacío. Por tanto, el mínimo está bien definido y se alcanza.

## 8. Versión de decisión

**Definición 7 (problema de decisión).** Dada una instancia $I=(n,m,p_1,\ldots,p_n)$ y un umbral $B\in\mathbb Z_{\geq0}$, se pregunta:

$$
 \boxed{\text{¿Existe }a\in\mathcal A(I)\text{ tal que }C_{\max}(a)\leq B\text{?}}
$$

Una instancia tiene respuesta **sí** si y solo si existe una asignación factible en la que la carga de cada máquina no supera $B$:

$$
 \exists a:J\to M\quad\forall i\in M,\qquad
 \sum_{j=1}^{n}p_j\,\mathbf 1[a(j)=i]\leq B.
$$

En caso contrario, la respuesta es **no**.

### 8.1. Certificado y verificación

Un certificado para una respuesta afirmativa puede ser el vector

$$
 (a(1),a(2),\ldots,a(n)),
$$

que especifica la máquina asignada a cada trabajo. El verificador comprueba:

1. Que el certificado contiene exactamente una etiqueta de máquina por trabajo.
2. Que cada etiqueta pertenece a $M=\{1,\ldots,m\}$.
3. Que, al sumar los tiempos de los trabajos asignados a cada máquina, todas las cargas son menores o iguales que $B$.

Si las tres condiciones se cumplen, el certificado describe una asignación factible con makespan a lo sumo $B$, por lo que constituye una prueba verificable de respuesta afirmativa. Si alguna condición falla, ese certificado no acredita una respuesta afirmativa.

Un verificador que también sea adecuado cuando $m$ está codificado en binario no debe necesitar inicializar ni recorrer un arreglo de $m$ posiciones: el valor de $m$ puede ser mucho mayor que $n$, aunque su representación tenga longitud pequeña. Basta mantener las cargas de las máquinas que aparecen en el certificado, pues hay como máximo $n$ máquinas no vacías. Una implementación puede agrupar los trabajos por etiqueta de máquina mediante una estructura ordenada o una tabla de dispersión y comprobar cada suma frente a $B$. Con una estructura ordenada, el agrupamiento requiere $O(n\log n)$ comparaciones de etiquetas, además de las operaciones aritméticas sobre enteros. Con codificación binaria, las sumas y comparaciones deben contabilizarse según la longitud de los operandos: cada carga es como máximo $\sum_jp_j$, por lo que su longitud binaria es polinómica en la longitud de la entrada. Esta observación permite analizar formalmente el verificador sin desarrollar aquí una prueba de pertenencia a NP.

## 9. Relación entre las versiones

La versión de decisión y la versión de optimización describen el mismo criterio objetivo mediante preguntas distintas.

**Propiedad 1.** Para toda instancia $I$ y todo umbral entero $B\geq0$, la respuesta a la versión de decisión es afirmativa si y solo si

$$
 OPT(I)\leq B.
$$

**Justificación.** Si existe una asignación $a$ con $C_{\max}(a)\leq B$, por definición del mínimo se tiene $OPT(I)\leq C_{\max}(a)\leq B$. Recíprocamente, si $OPT(I)\leq B$, existe una asignación óptima $a^*$ que alcanza ese valor; entonces $C_{\max}(a^*)=OPT(I)\leq B$, y la instancia de decisión es afirmativa.

La propiedad implica que las respuestas afirmativas son monótonas respecto de $B$: si la respuesta es sí para un umbral $B$, también lo es para cualquier umbral entero $B'\geq B$.

Además, un algoritmo que resuelva la versión de optimización permite responder la versión de decisión comparando el valor óptimo con $B$. En sentido inverso, bajo la restricción de tiempos enteros positivos, el valor óptimo puede recuperarse mediante consultas a la versión de decisión sobre umbrales enteros. Por ejemplo, se sabe que

$$
 \max_{j\in J}p_j\leq OPT(I)\leq\sum_{j=1}^{n}p_j,
$$

por lo que una búsqueda binaria en ese intervalo identifica $OPT(I)$ usando un número logarítmico en la amplitud numérica del intervalo de consultas. Esta observación describe la relación entre las formulaciones; no afirma que las dos versiones tengan automáticamente el mismo coste computacional bajo cualquier medida o representación.

## 10. Número de máquinas: fijo y variable

Se estudian dos regímenes de entrada, que deben mantenerse diferenciados en los análisis posteriores.

### 10.1. Número de máquinas fijo

En el caso de $m$ fijo, se selecciona una constante positiva $m_0$ y todas las instancias consideradas tienen $m=m_0$. El valor de $m$ no crece con el tamaño de la entrada ni constituye un parámetro de entrada variable dentro de esa familia.

La constante $m_0$ puede influir en los factores constantes y exponentes de expresiones que dependan de $m$, pero no se contabiliza como una dimensión variable de la entrada. Las conclusiones de complejidad deben indicar que se refieren a cada valor fijo de $m$.

### 10.2. Número de máquinas variable

En el caso de $m$ variable, el número de máquinas forma parte de la instancia y se codifica en binario. Por tanto, el análisis debe contabilizar su representación y no tratar $m$ como constante.

La diferencia no modifica las definiciones de asignación, carga ni makespan. Modifica el régimen de parámetros respecto del cual se mide el coste de los algoritmos y verificadores. En particular, una expresión cuyo exponente depende de $m$ puede ser polinomial para cada $m$ fijo y dejar de ser polinomial cuando $m$ forma parte de la entrada.

La distinción es central para los análisis de complejidad y aproximación. Aquí no se adelantan resultados de NP-completitud ni sobre PTAS/FPTAS.

## 11. Relación y límites de la abstracción respecto a STORM

STORM es una plataforma distribuida para entrenamiento y despliegue de modelos de Machine Learning.

La correspondencia conceptual con $P||C_{\max}$ se limita al problema de asignar trabajos a recursos de procesamiento y estudiar la carga máxima resultante. En el modelo abstracto, los trabajos son independientes, las máquinas idénticas, los tiempos conocidos y la asignación estática. Bajo esas hipótesis, minimizar el makespan equivale a minimizar la mayor carga asignada.

No debe inferirse que esas hipótesis describan necesariamente el funcionamiento real de STORM. En un sistema distribuido pueden existir, entre otros aspectos:

- workers con capacidades y recursos heterogéneos;
- tiempos de ejecución desconocidos antes de ejecutar los trabajos;
- costes de comunicación y transferencia de datos;
- dependencias entre tareas;
- llegadas dinámicas de trabajos;
- fallos, reintentos y recuperación;
- restricciones de memoria, GPU y otros recursos;
- sobrecostes de coordinación y persistencia.

Estos aspectos no están representados por la formulación actual. Incorporarlos requeriría definir otro modelo de scheduling. Los resultados para $P||C_{\max}$ se limitan a la abstracción matemática definida aquí; su utilidad para STORM depende de qué hipótesis del modelo se satisfagan en el sistema real.

## 12. Convenciones del modelo

Se adoptan las convenciones siguientes:

- $n,m\in\mathbb Z_{>0}$.
- $J=\{1,\ldots,n\}$ y $M=\{1,\ldots,m\}$.
- Todos los trabajos están disponibles desde $t=0$.
- Los trabajos son independientes y no preemptivos.
- Las máquinas son paralelas e idénticas.
- Cada trabajo se asigna a exactamente una máquina.
- Los tiempos de procesamiento de las instancias computacionales satisfacen $p_j\in\mathbb Z_{>0}$ y se codifican en binario.
- El umbral de decisión satisface $B\in\mathbb Z_{\geq0}$ y se codifica en binario.
- Se estudian por separado $m$ fijo y $m$ variable.
- La función objetivo es minimizar $C_{\max}$.
- La formulación no pretende modelar el scheduler distribuido completo de STORM.

---

**Material docente de referencia:** `conferencias.txt`, capítulo 21, §5 («Balanceo de carga: la regla de Graham») y capítulo 19, §8 («3-partición y el makespan»). Se conserva la terminología de trabajos/tareas, máquinas idénticas, carga y makespan empleada en el material. Esta formulación desarrolla explícitamente los supuestos y las definiciones necesarios para el alcance de la investigación.
