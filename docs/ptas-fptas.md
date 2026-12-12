# Esquemas PTAS y FPTAS para $P||C_{\max}$

## 1. Alcance y resultados

Se estudia el modelo definido en [problem-formulation.md](problem-formulation.md): $n$ trabajos independientes, no preemptivos, con $p_j\in\mathbb Z_{>0}$, asignados a $m$ máquinas idénticas; se minimiza la carga máxima. Se distinguen $m$ fijo y $m$ parte de la entrada. El análisis no se extiende al scheduler completo de STORM.

Este documento contiene dos esquemas: un FPTAS explícito por redondeo de duraciones para cada $m$ fijo y un resumen del PTAS de aproximación dual publicado por Hochbaum y Shmoys para $m$ variable. Las pruebas del algoritmo de redondeo y de sus cotas son deducciones matemáticas desarrolladas aquí. Para el PTAS variable se resumen la estructura y el análisis del artículo, pero no se presenta una demostración autocontenida de la subrutina dual ni del argumento de dominancia para insertar trabajos pequeños. La existencia, atribución y tiempo de ese resultado se sustentan en la fuente publicada; el resultado de Sahni se cita con la limitación documental explicada en §8. Ninguna garantía es experimental.

Supondremos $0<\varepsilon\leq1$. Un esquema debe devolver una asignación factible de makespan a lo sumo $(1+\varepsilon)OPT$. Para PTAS, el tiempo es polinomial en la longitud de entrada para cada $\varepsilon$ fijo; para FPTAS también debe ser polinomial en $1/\varepsilon$.

## 2. Relación con resultados previos

El análisis de complejidad computacional establece que con $m\geq2$ fijo el problema de decisión es débilmente NP-completo, y que con $m$ variable es fuertemente NP-completo. El análisis de algoritmos exactos presenta una PD exacta pseudopolinomial para $m$ fijo. Es natural que esa dimensión fija admita redondeo con dependencia polinomial en $1/\varepsilon$; el mismo argumento no es polinomial cuando $m$ varía, porque el exponente de la dimensión crece con $m$.

El análisis de aproximación demuestra para LS la garantía $2-1/m$ y para LPT la garantía $4/3-1/(3m)$, además de $OPT\geq\max\{\sum_jp_j/m,p_{\max}\}$. Son algoritmos polinomiales de razón constante, cuyas garantías no dependen de $\varepsilon$. El FPTAS/PTAS permite fijar cualquier precisión de antemano, pagando una dependencia más costosa en $1/\varepsilon$. En el caso variable, el PTAS no contradice la fuerte NP-dureza: el exponente del tiempo depende de $1/\varepsilon$.

## 3. FPTAS cuando $m$ es fijo

### 3.1. Escala y tabla de cargas redondeadas

Sea $p_{\max}=\max_jp_j$, y defínase
$$K=\frac{\varepsilon p_{\max}}{n},\qquad q_j=\left\lfloor\frac{p_j}{K}\right\rfloor.$$
Los $q_j$ son enteros no negativos. Para una asignación $A$, su carga redondeada es $Q_i(A)=\sum_{j\in A_i}q_j$. El algoritmo encuentra una asignación que minimiza $\max_iQ_i(A)$ mediante la misma PD de vectores de cargas descrita en el análisis de algoritmos exactos, ahora con trabajos $q_j$.

**Esquema FPTAS-$m$-fijo$(I,\varepsilon)$.**

1. Si $m=1$, asignar todos los trabajos a la única máquina y terminar.
2. Calcular $K$ y los enteros $q_j$.
3. Iniciar la capa de estados con el vector $(0,\ldots,0)$ de $m-1$ coordenadas.
4. Para cada trabajo $j$, desde cada estado alcanzable, generar sus $m$ destinos: sumar $q_j$ a una de las primeras $m-1$ coordenadas, o dejar el vector intacto (destino máquina $m$). Con $s_j=\sum_{t\leq j}q_t$, la carga implícita de máquina $m$ es $s_j-\sum_{i<m}Q_i$. Conservar los estados alcanzables sin duplicados.
5. En la capa final elegir el estado que minimiza $\max(Q_1,\ldots,Q_{m-1},s_n-\sum_{i<m}Q_i)$ y reconstruir sus destinos mediante predecesores.
6. Devolver esa misma asignación aplicada a las duraciones originales $p_j$.

La recurrencia es exhaustiva: cada trabajo se asigna a exactamente una máquina y cada asignación induce una transición válida. Por inducción sobre el prefijo procesado, la tabla contiene todos y solo los vectores de carga redondeada alcanzables. El mínimo final es, por tanto, óptimo para la instancia redondeada, y la reconstrucción devuelve una asignación factible para la instancia original.

### 3.2. Garantía

Para todo trabajo, $p_j<K(q_j+1)$, así que $p_j<Kq_j+K$. En cualquier máquina, al sumar esta desigualdad para sus trabajos, el exceso respecto a $K$ veces su carga redondeada es menor que $K$ por el número de trabajos de esa máquina, y por tanto menor o igual que $nK$.

Sea $A^*$ una asignación óptima para los tiempos originales y $A'$ el óptimo redondeado devuelto por la PD. Al redondear hacia abajo, $K\max_iQ_i(A')\leq K\max_iQ_i(A^*)\leq OPT$. En consecuencia,
$$C_{\max}(A')<K\max_iQ_i(A')+nK\leq OPT+\varepsilon p_{\max}\leq(1+\varepsilon)OPT,$$
pues todo trabajo, incluido el mayor, debe caber por completo en algún calendario óptimo y $p_{\max}\leq OPT$. La salida es así una $ (1+\varepsilon)$-aproximación.

El argumento también cubre $q_j=0$: son ceros de la instancia auxiliar, pero en la instancia original el trabajo se asigna intacto y su pérdida queda incluida en el sumando de redondeo. Para $n\leq m$, la salida es óptima incluso sin redondear porque se puede asignar cada trabajo a una máquina distinta; el FPTAS no requiere un tratamiento especial de ese caso.

### 3.3. Complejidad y clasificación

Sea $Q=\sum_jq_j$. Como $p_j\leq p_{\max}$, $Q\leq n^2/\varepsilon$. La tabla tiene a lo sumo $(Q+1)^{m-1}$ estados por capa y cada estado produce $m$ transiciones por trabajo. El tiempo con dos capas es
$$O\!\left(nm(Q+1)^{m-1}\right)=O\!\left(nm(1+n^2/\varepsilon)^{m-1}\right),$$
y el espacio de dos capas es $O((Q+1)^{m-1})$. Guardar predecesores de todas las capas para reconstrucción requiere a lo sumo $O(n(Q+1)^{m-1})$ registros; alternativamente, se recomputan capas para reducir espacio. La representación de la asignación de salida requiere $O(n)$.

Las cotas cuentan sumas y comparaciones de enteros como operaciones aritméticas unitarias. Con datos binarios, cada carga tiene longitud polinomial en la entrada y el coste de bits añade un factor polinomial. Para cada constante fija $m$, el tiempo es polinomial tanto en $n$ como en $1/\varepsilon$: es un **FPTAS**. El exponente depende de $m$, por lo que esta afirmación no vale uniformemente si $m$ es entrada. El límite $Q=O(n^2/\varepsilon)$ no depende de la magnitud binaria de $p_{\max}$.

La construcción anterior demuestra aquí un FPTAS para $m$ fijo. La referencia a Sahni (1976) es bibliográfica: los metadatos y el resumen consultados no permiten verificar que ese artículo contenga exactamente esta construcción. No se atribuyen a Sahni la recurrencia ni la cota temporal presentadas aquí.

## 4. PTAS para $m$ variable: aproximación dual

### 4.1. Subrutina para un umbral

Un umbral $T>0$ convierte una instancia de scheduling en empaquetamiento: normalícese cada trabajo como $x_j=p_j/T$ y considérese que cada máquina es un bin de capacidad 1. Si existe una planificación de makespan $T$, los trabajos caben en $m$ bins. La subrutina dual $\delta$ publicada para bin packing devuelve un empaquetamiento en a lo sumo el número óptimo de bins, donde cada bin puede tener carga hasta $1+\delta$.

Hochbaum y Shmoys construyen tal subrutina (para la forma necesaria aquí) con esta estructura:

1. Apartar los trabajos pequeños $x_j\leq\delta$; empaquetar los demás.
2. Para los trabajos grandes, dividir $(\delta,1]$ en intervalos de longitud $\delta^2$ y reemplazar cada tamaño por el extremo inferior de su intervalo.
3. Enumerar configuraciones factibles en esos tamaños inferiores. Una configuración es un vector de conteos cuya suma de tamaños inferiores no excede 1.
4. Resolver por programación dinámica el empaquetamiento de mínimo número de bins para las multiplicidades de tipos redondeados.
5. Asignar los trabajos originales según las configuraciones. Cada bin de grandes trabajos carga a lo sumo $1+\delta$, porque hay como máximo $1/\delta$ objetos grandes por bin y cada redondeo pierde menos de $\delta^2$.
6. En el esquema publicado, insertar los trabajos pequeños en bins con carga a lo sumo 1, abriendo uno nuevo cuando no haya tal bin. El argumento de dominancia de Hochbaum y Shmoys garantiza que el total de bins no excede el óptimo para la instancia normalizada; la carga final sigue siendo a lo sumo $1+\delta$. Ese argumento se cita aquí, pero no se demuestra.

Para hacer explícito el conteo del componente de trabajos grandes, el número de tipos es $s=\lceil1/\delta^2\rceil$. Hay a lo sumo $n^s$ vectores de multiplicidades y un número constante (en $n$, aunque exponencial en $1/\delta$) de configuraciones por estado. La recurrencia resta una configuración factible de las multiplicidades disponibles. Así, para $\delta$ fijo, este componente tiene un número polinomial en $n$ de estados y transiciones. Se guardan predecesores para reconstruir las configuraciones. Este conteo por sí solo no demuestra la garantía dual ni la corrección de la inserción de trabajos pequeños; esos resultados se toman del análisis publicado.

### 4.2. Búsqueda del umbral y algoritmo completo

Usando las propiedades de la subrutina dual publicada, se prueba un umbral $T$ ejecutando el empaquetamiento. Si devuelve más de $m$ bins, se rechaza $T$; si devuelve a lo sumo $m$, se acepta y se asignan los bins a máquinas. Un umbral aceptado produce una planificación con makespan a lo sumo $(1+\delta)T$. Por tanto, cualquier umbral aceptado satisface $OPT\leq(1+\delta)T$; todo $T\geq OPT$ se acepta porque una planificación óptima es un empaquetamiento en $m$ bins y la subrutina no usa más bins que el óptimo.

**Esquema PTAS-HS$(I,\varepsilon)$.** Sea $\delta=\varepsilon/3$. Obtener un límite superior $U$ con LS y un límite inferior $L=\max\{p_{\max},\lceil\sum_jp_j/m\rceil\}$. Probar la secuencia geométrica $T_k=U/(1+\delta)^k$, para $k=0,1,\ldots$, mientras $T_k\geq L$. Guardar la asignación de la prueba aceptada con el menor umbral entre los probados y devolverla. La implementación puede conservar los umbrales racionales exactamente o usar una representación numérica con precisión certificada; no redondear un umbral hacia abajo sin ajustar la prueba.

```text
PTAS-HS(I, ε):
    δ ← ε / 3
    U ← makespan de LS(I)
    L ← max(p_max, ceil(sum(p_j) / m))
    mejor_umbral ← U
    mejor_asignación ← prueba_dual(I, U, δ).asignación
    T ← U / (1 + δ)
    while T ≥ L:
        R ← prueba_dual(I, T, δ)
        if R usa como máximo m bins:
            mejor_umbral ← T
            mejor_asignación ← R.asignación
        T ← T / (1 + δ)
    return mejor_asignación
```

`prueba_dual` normaliza $p_j/T$, ejecuta el empaquetamiento dual de §4.1 y devuelve las asignaciones y el número de bins. En la primera iteración, el LS de umbral $U$ asegura factibilidad de empaquetamiento en $m$ bins, así que la subrutina devuelve una asignación válida.

Como $U\geq OPT$, el primer umbral está por encima del óptimo y se acepta. Sea $T$ el candidato geométrico inmediatamente anterior al primer candidato menor que $OPT$; entonces $OPT\leq T<(1+\delta)OPT$. Se acepta, así que el menor umbral aceptado $T^*$ satisface $T^*\leq T<(1+\delta)OPT$. A la vez, por la propiedad de toda aceptación, $OPT\leq(1+\delta)T^*$. En particular, la planificación obtenida tiene
$$C_{\max}\leq(1+\delta)^2OPT\leq(1+\varepsilon)OPT,$$
porque $(1+\varepsilon/3)^2\leq1+\varepsilon$ para $0<\varepsilon\leq1$. La salida se construye con no más de $m$ bins y, por tanto, es una asignación factible en las $m$ máquinas originales.

La razón $U/L$ es a lo sumo $m$ usando $U\leq\sum_jp_j$ y $L\geq\sum_jp_j/m$, por lo que se prueban $O(\log(m)/\delta)$ umbrales. Los racionales de la secuencia tienen longitud binaria polinomial en la entrada y en el número de iteraciones. La subrutina corre en $O((n/\delta)^{1/\delta^2})$ según el análisis publicado (variantes de redondeo y convenciones de techo solo alteran la expresión en constantes/exponentes equivalentes). Por consiguiente, el algoritmo corre en tiempo $f(1/\varepsilon)\,n^{O(1/\varepsilon^2)}$ y espacio polinomial en $n$ para $\varepsilon$ fijo. Es **PTAS** porque para cada $\varepsilon$ fijo el exponente es constante; no se ha probado tiempo polinomial en $1/\varepsilon$ y esta dependencia no lo clasifica como FPTAS.

El esquema y las propiedades utilizadas corresponden al resultado publicado de Hochbaum y Shmoys; la descripción de §4 no constituye una prueba autocontenida de ese PTAS. Este resultado no debe confundirse con el PTAS para $m$ fijo: enumerar directamente las asignaciones de los trabajos grandes deja de ser polinomial si $m$ es variable. El esquema publicado funciona en el régimen variable.

## 5. Límites: por qué no hay FPTAS para $m$ variable (salvo $P=NP$)

El análisis de complejidad computacional establece que la decisión de $P||C_{\max}$ con $m$ variable es fuertemente NP-completa. El makespan es entero para los datos del proyecto y $OPT\leq\sum_jp_j$, que es polinomial en la longitud de la instancia unaria. Si hubiera un FPTAS, ejecutarlo con $\varepsilon<1/(2\sum_jp_j)$ devolvería un makespan entero estrictamente menor que $OPT+1$, por lo que sería óptimo. El tiempo sería polinomial en $n$, en la longitud binaria y en $1/\varepsilon=O(\sum_jp_j)$: un algoritmo exacto pseudopolinomial para el problema fuertemente NP-duro. Eso implicaría $P=NP$.

Esta deducción usa el teorema estándar de que un FPTAS para un problema de optimización entero adecuadamente acotado induce un algoritmo exacto pseudopolinomial. La fuerte NP-dureza excluye así un FPTAS, pero no un PTAS, porque el PTAS permite que el exponente en $n$ dependa de $1/\varepsilon$. El resultado publicado de Hochbaum y Shmoys establece que esa posibilidad se realiza para este problema; §4 resume su esquema y no reproduce su demostración completa.

En el régimen $m$ fijo, la barrera anterior no aplica: el análisis de complejidad computacional solo estableció NP-dureza débil y el análisis de algoritmos exactos obtuvo PD pseudopolinomial. El FPTAS de §3 no contradice esa dureza; para precisiones muy pequeñas su tiempo crece polinomialmente en $1/\varepsilon$.

## 6. Comparación de garantías

| Método | Régimen | Garantía | Tiempo (aritmético, forma representativa) | Clasificación |
|---|---|---:|---:|---|
| LS, análisis de aproximación | $m$ fijo o variable | $2-1/m$ | $O(n\log(\min(n,m)+1))$ | Aproximación constante |
| LPT, análisis de aproximación | $m$ fijo o variable | $4/3-1/(3m)$ | $O(n\log n)$ | Aproximación constante |
| Redondeo + PD | $m$ fijo | $1+\varepsilon$ | $O(nm(1+n^2/\varepsilon)^{m-1})$ | FPTAS para cada $m$ fijo |
| Dual HS | $m$ variable | $1+\varepsilon$ | $f(1/\varepsilon)n^{O(1/\varepsilon^2)}$ | PTAS |
| PD exacta | $m$ fijo | $1$ | Pseudopolinomial con exponente $m-1$ | Exacto, no polinomial en bits en general |
| Branch and Bound | $m$ variable | $1$ | Exponencial en peor caso | Exacto, sin garantía polinomial |

Las razones son cocientes $C_A/OPT$. Cuando $OPT$ no es conocido, comparar con $LB$ solo da una referencia basada en una cota inferior, no la razón real de aproximación. El PTAS de HS y el FPTAS de redondeo son resultados del modelo abstracto, no garantías para el scheduler de STORM.

## 7. Límites técnicos

- La tabla DP de §3 es una construcción demostrada en este documento; no se afirma que sea la variante más rápida disponible.
- La descripción del PTAS de §4 resume la arquitectura dual publicada, pero no demuestra el argumento de dominancia para insertar trabajos pequeños ni especifica una subrutina autocontenida. El prototipo omite este algoritmo y no atribuye a una implementación incompleta la garantía publicada.
- No se extrapolaron garantías a STORM.

## 8. Fuentes académicas verificadas

1. Dorit S. Hochbaum y David B. Shmoys, “Using Dual Approximation Algorithms for Scheduling Problems: Theoretical and Practical Results”, *Journal of the ACM* 34(1), 144–162 (1987), DOI [10.1145/7531.7535](https://doi.org/10.1145/7531.7535). Se consultó el texto completo disponible en copia académica: definición de aproximación dual y búsqueda de umbral (§2), reducción de objetos pequeños y redondeo por configuraciones (§3), tabla dinámica y cota de tiempo $O((n/\varepsilon)^{1/\varepsilon^2})$ (pp. 150–151). El propio artículo formula el problema con trabajos enteros y máquinas idénticas.
2. Sartaj K. Sahni, “Algorithms for Scheduling Independent Tasks”, *Journal of the ACM* 23(1), 116–127 (1976), DOI [10.1145/321921.321934](https://doi.org/10.1145/321921.321934). Se verificaron título, autoría, volumen, páginas, año y que el artículo trata trabajos independientes en procesadores idénticos, PD y técnicas de aproximación, mediante metadatos de ACM/JACM y el texto de vista previa alojado por Paperity. El texto completo no se pudo revisar en esta consulta, así que no se atribuye a Sahni la recurrencia concreta de §3 ni una cota temporal exacta.
3. Ronald L. Graham, “Bounds for Certain Multiprocessing Anomalies”, *Bell System Technical Journal* 45(9), 1563–1581 (1966), y “Bounds on Multiprocessing Timing Anomalies”, *SIAM Journal on Applied Mathematics* 17(2), 416–429 (1969). No son fuentes centrales para las pruebas de PTAS/FPTAS aquí.
