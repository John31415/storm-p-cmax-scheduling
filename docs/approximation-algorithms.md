# Algoritmos de aproximación para $P||C_{\max}$

## 1. Alcance y resultados

Este documento estudia List Scheduling (LS) y Longest Processing Time First (LPT) para el problema de [formulación matemática](problem-formulation.md): $n$ trabajos independientes, duraciones enteras positivas conocidas, $m$ máquinas idénticas, asignación no preemptiva y objetivo de minimizar el makespan. Se consideran por separado el análisis para $m$ fijo y para $m$ variable; las garantías son válidas para todo $m\geq1$.

La cota inferior y la garantía de LS se demuestran aquí. La garantía clásica de LPT se cita como teorema de Graham (1969); no se presenta como una demostración original de este documento.

## 2. Notación y cotas inferiores

Sea $P=\sum_{j=1}^n p_j$, $p_{\max}=\max_j p_j$, y sea $OPT$ el makespan de una asignación óptima.

**Teorema 1 (cota inferior básica).**
$$OPT\geq LB:=\max\left\{\frac{P}{m},p_{\max}\right\}.$$

**Demostración.** Toda asignación pone cada trabajo completo en una máquina, así que la máquina que recibe un trabajo de duración $p_{\max}$ carga al menos $p_{\max}$. Además, las $m$ cargas suman $P$; su máximo es al menos su promedio $P/m$. Ambas desigualdades valen para toda asignación, incluida una óptima. $\square$

La cota puede ser fraccionaria aunque los datos sean enteros; eso no afecta la prueba ni las razones.

## 3. Especificación de LS y LPT

**LS (List Scheduling).** Se recibe una secuencia fija $j_1,\ldots,j_n$. Se procesa en ese orden; cada trabajo se asigna a una máquina de carga mínima actual. Si hay empate de carga, se elige la máquina de menor índice. Las cargas iniciales son cero. Esta regla determina una salida para toda secuencia.

**LPT.** Se ordenan los trabajos por duración no creciente; los empates se resuelven por índice original creciente. Se aplica LS a esa secuencia, manteniendo el desempate de máquinas anterior. El desempate no es necesario para las garantías, pero hace reproducible la salida.

Cada algoritmo asigna todos los trabajos una vez y no los divide. Máquinas vacías se consideran disponibles y tienen carga cero. Si $n\leq m$, las primeras $n$ tareas se asignan a máquinas distintas, y la solución resultante es óptima: su makespan es $p_{\max}$, igual a la cota inferior. Esto incluye el caso de igual duración. Para $m=1$, LS y LPT producen makespan $P=OPT$.

## 4. Garantía de List Scheduling

**Teorema 2 (garantía de LS).** Para cualquier orden de entrada, LS produce
$$C_{LS}\leq\left(2-\frac1m\right)OPT.$$

**Demostración.** Sea $i$ una máquina cuyo trabajo finaliza en el instante $C_{LS}$, y sea $k$ el último trabajo asignado a $i$. Denotemos por $s$ la carga de $i$ justo antes de asignar $k$. Como LS elige una máquina de carga mínima, en ese momento las $m$ máquinas tenían carga al menos $s$. Los trabajos ya asignados son exactamente los anteriores a $k$, de modo que
$$ms\leq\sum_{j\ne k}p_j=P-p_k.$$
Por tanto,
$$C_{LS}=s+p_k\leq\frac{P-p_k}{m}+p_k=\frac Pm+\left(1-\frac1m\right)p_k.$$
Por el Teorema 1, $P/m\leq OPT$ y $p_k\leq p_{\max}\leq OPT$. Sustituyendo resulta la garantía indicada. $\square$

La desigualdad es una garantía de peor caso respecto del óptimo, no una predicción de la calidad en una instancia particular. El orden dado puede afectar el resultado de LS; la prueba no exige que ese orden sea aleatorio ni que sea adversarial.

## 5. Garantía de LPT

La propiedad clave es que la última tarea de la máquina crítica, si es suficientemente grande, no puede dejar esa máquina por encima del óptimo.

**Teorema 3 (Graham, 1969).** Para LPT en máquinas paralelas idénticas,
$$C_{LPT}\leq\left(\frac43-\frac{1}{3m}\right)OPT.$$

La demostración se encuentra en la fuente primaria citada en §8. Su argumento considera una máquina crítica y su última tarea $k$. Si $p_k\leq OPT/3$, la cota de LS da
$$C_{LPT}\leq P/m+(1-1/m)p_k\leq\left(\frac43-\frac1m\right)OPT\leq\left(\frac43-\frac{1}{3m}\right)OPT.$$
Si $p_k>OPT/3$, el argumento de tareas largas de la demostración de Graham acota la carga crítica. Se cita el teorema completo como resultado externo; no se atribuye a este documento una prueba autocontenida de ese segundo caso.

## 6. Complejidad

Sea $q=\min\{n,m\}$. Si $m$ es variable y puede superar $n$, no es necesario crear ni recorrer máquinas vacías: se mantienen explícitamente solo las máquinas activas, hasta $q$ de ellas. Un heap mínimo por carga, con índice como segundo criterio, permite seleccionar la máquina en $O(\log q)$ y actualizarla en $O(\log q)$ por tarea; las primeras $q$ inserciones pueden tratarse directamente.

- **LS sobre un orden dado:** $O(n\log(q+1))$ tiempo y $O(n+q)$ espacio, contando la secuencia y la asignación de salida. La instancia de entrada ocupa además $O(n)$ valores.
- **LPT:** $O(n\log n+n\log(q+1))$ tiempo por ordenación y asignaciones; $O(n+q)$ espacio con una ordenación que almacena la secuencia y el heap. Para $q\geq1$, puede expresarse el tiempo como $O(n\log n)$.

Estas cotas cuentan comparaciones y operaciones aritméticas sobre cargas como operaciones de costo unitario. En el modelo de datos binarios del proyecto, las cargas son sumas de a lo sumo $n$ enteros y tienen longitud binaria polinomial en la entrada; si se mide costo bit a bit, debe multiplicarse el número de operaciones por el costo de comparar/sumar enteros de esa longitud. Para $m$ fijo, $q\leq m$ y la selección de máquina cuesta $O(1)$ por trabajo; el costo de LPT queda dominado por la ordenación $O(n\log n)$. Para $m$ variable, el heap evita un término $O(m)$ cuando $m\gg n$.

## 7. Lectura crítica y casos límite

- Con $m=1$, ambos métodos son óptimos. Con $n\leq m$, ambos son óptimos y su makespan es $p_{\max}$.
- Duraciones iguales hacen que el desempate de trabajos determine el orden concreto, pero no cambian la prueba de las cotas. El desempate determinista por índice permite reproducibilidad.
- LS depende del orden; LPT fija uno por duración y es una regla específica sobre la que se puede probar una garantía más fuerte.
- Las razones $2-1/m$ y $4/3-1/(3m)$ se comparan con $OPT$. En una evaluación sin conocer $OPT$, $C_A/LB$ solo compara el resultado con una cota inferior: no es la razón de aproximación real.
- Una garantía de peor caso limita todas las instancias, pero por sí sola no predice el desempeño de una instancia particular.
- Estos resultados conciernen exclusivamente a $P||C_{\max}$. No se trasladan automáticamente al scheduler distribuido de STORM.
- LS y LPT son heurísticas polinomiales con garantías constantes; no sustituyen los algoritmos exactos ni los esquemas PTAS/FPTAS.

## 8. Atribuciones y referencias consultadas

La cota inferior y la prueba de LS se derivan directamente de las cargas de una asignación. La fuente primaria de la garantía LPT es Ronald L. Graham, “Bounds on Multiprocessing Timing Anomalies”, *SIAM Journal on Applied Mathematics* 17(2), 416–429 (1969), Teorema 2, DOI [10.1137/0117039](https://doi.org/10.1137/0117039). El material docente `conferencias.txt`, capítulo 21 §5, presenta las cotas y LS; sus metadatos sobre Graham no sustituyen esta referencia primaria.
