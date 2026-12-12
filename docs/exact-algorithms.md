# Algoritmos exactos para scheduling de máquinas idénticas

**Proyecto:** Algoritmos exactos para $P||C_{\max}$

## 1. Alcance, notación y procedencia

Se considera una instancia con $n$ trabajos independientes, tiempos enteros positivos $p_1,\ldots,p_n$, y $m\geq1$ máquinas paralelas idénticas. Cada trabajo se asigna íntegramente a una máquina. Para una asignación $a:[n]\to[m]$, la carga de la máquina $i$ es

$$
L_i(a)=\sum_{j:a(j)=i}p_j,\qquad C_{\max}(a)=\max_{1\leq i\leq m}L_i(a),\qquad T=\sum_{j=1}^n p_j.
$$

El objetivo es encontrar una asignación que minimice $C_{\max}$. Se usan los supuestos de la formulación matemática y se distinguen $m$ fijo y $m$ incluido en la entrada; las duraciones se codifican en binario.

Este documento desarrolla tres enfoques exactos: enumeración, búsqueda Branch and Bound (B&B) y programación dinámica (PD). Las pruebas de enumeración, simetría y cotas son deducciones explícitas para este proyecto. La literatura se cita para contextualizar algoritmos exactos especializados; no se atribuyen a los artículos los pseudocódigos genéricos desarrollados aquí.

## 2. Contexto bibliográfico

Dell’Amico y Martello presentan cotas y un procedimiento B&B exacto [1]; Haouari y Jemmali describen una versión posterior con cotas reforzadas y una estrategia de ramificación que rompe simetría [2]; Mokotoff estudia una formulación poliédrica y un algoritmo exacto basado en relajaciones lineales y desigualdades válidas [3]. Son métodos más sofisticados que el B&B genérico expuesto aquí; sus experimentos no dan una cota polinomial de peor caso.

El material `conferencias.txt`, capítulo 21 §5, presenta el problema, la regla de Graham y LPT; capítulo 19 §8 trata la reducción de 3-PARTITION. No desarrolla B&B ni la PD exacta; el análisis se basa en las definiciones y referencias académicas.

## 3. Enumeración exhaustiva

### 3.1. Espacio de soluciones etiquetadas

Una asignación es una función $a:[n]\to[m]$. Cada trabajo tiene $m$ destinos, por lo que hay exactamente

$$
|\mathcal A|=m^n
$$

funciones etiquetadas, incluyendo máquinas vacías. Evaluar una asignación desde cero requiere acumular las cargas de a lo sumo $n$ máquinas usadas y tomar su máximo, en $O(n)$ operaciones con una representación dispersa. No conviene inicializar un vector de longitud $m$ cuando $m$ está codificado en binario y puede ser mucho mayor que $n$.

### 3.2. Algoritmo

```text
ENUMERAR(j, cargas, asignación):
    si j = n:
        C ← máximo de las cargas almacenadas (las demás son cero)
        si C < mejor_valor:
            mejor_valor ← C
            mejor_asignación ← asignación
        retornar

    para i = 1,...,m:
        si i no tiene entrada en cargas:
            cargas[i] ← 0
        cargas[i] ← cargas[i] + p[j]
        asignación[j] ← i
        ENUMERAR(j+1, cargas, asignación)
        cargas[i] ← cargas[i] - p[j]
        si cargas[i] = 0:
            eliminar cargas[i]
```

Antes de la llamada se inicializa `mejor_valor ← T` y `mejor_asignación` asignando todos los trabajos a la máquina 1. Así la incumbente inicial es factible y siempre se devuelve una asignación, incluso si su valor ya es óptimo.

### 3.3. Correctitud y complejidad

En el nivel $j$, cada rama elige una máquina para el trabajo $j+1$. Por inducción, cada prefijo de una función de asignación aparece una vez y las hojas son exactamente todas las asignaciones factibles. El algoritmo calcula el makespan de cada hoja y conserva el menor; por tanto, devuelve una asignación factible óptima.

El árbol tiene $\sum_{k=0}^n m^k$ nodos y $m^n$ hojas. Una cota conservadora del tiempo es $O(nm^n)$, incluyendo la evaluación de hojas en tiempo lineal. El espacio adicional es $O(n)$ registros de asignación/carga (con etiquetas de máquina de hasta $O(\log m)$ bits cada una), sin crear una estructura de tamaño $m$. Si $m\geq2$ es fijo, $m^n$ sigue siendo exponencial en $n$; si $m$ es variable, la expresión muestra dependencia exponencial en ambos parámetros. Para $m=1$, se resuelve directamente en $O(n)$.

## 4. Simetría de máquinas idénticas

### 4.1. Equivalencia y conteo

Sea $\pi$ una permutación de $[m]$. Las asignaciones $a$ y $\pi\circ a$ solo difieren en los nombres de máquinas; sus cargas se permutan y el makespan no cambia. La clase de equivalencia también se describe como una partición de los trabajos en hasta $\min(m,n)$ subconjuntos no vacíos. El número de clases es

$$
\sum_{k=1}^{\min(m,n)} S(n,k),
$$

donde $S(n,k)$ es un número de Stirling de segunda especie. Las máquinas restantes están vacías. Esto cuenta asignaciones módulo renombrado, no calendarios distintos dentro de una máquina.

Con un orden fijo de trabajos, estas particiones se generan como cadenas de crecimiento restringido: el siguiente trabajo va a un bloque existente o al único siguiente bloque nuevo permitido.

### 4.2. Eliminación segura de ramas equivalentes

En un prefijo fijo, si dos máquinas tienen igual carga, asignar el siguiente trabajo a una u otra produce ramas equivalentes: intercambiar sus nombres en el prefijo y en cualquier continuación establece una biyección de igual makespan. Basta ramificar a una máquina por cada valor de carga. Además, si se usan $q$ máquinas, basta introducir la máquina vacía canónica $q+1$, en vez de crear ramas para todas las máquinas vacías.

**Preservación.** Tome cualquier asignación completa y recorra los trabajos en el orden fijado. Renombre las máquinas vacías para que la primera usada tenga la etiqueta canónica. En cada decisión donde haya máquinas de igual carga, permute sus nombres en la asignación parcial y en su continuación para escoger la rama canónica. Estas transformaciones preservan las cargas finales salvo por permutación. Así, toda clase contiene una asignación canónica visitada y no se descartan todos sus representantes óptimos.

La simetría no convierte el peor caso en polinomial: las hojas pueden seguir siendo tantas como particiones de $n$ elementos. Para búsqueda, dos prefijos con el mismo multiconjunto de cargas son equivalentes para el resto, pues comparten los trabajos pendientes y el makespan depende de las cargas, no de las identidades de los trabajos ya asignados.

Haouari y Jemmali (2008) presentan una representación más elaborada mediante permutaciones de trabajos y condiciones de orden entre máquinas y cargas iguales. Se cita como antecedente especializado, no como el mismo esquema elemental probado aquí.

## 5. Branch and Bound

### 5.1. Estado y cotas

Se fija un orden de trabajos $j_1,\ldots,j_n$. Un estado de profundidad $k$ contiene las cargas de las máquinas usadas (las otras tienen carga cero), la asignación de los primeros $k$ trabajos y los trabajos restantes $j_{k+1},\ldots,j_n$. La representación no necesita materializar las $m$ cargas cuando la mayoría de las máquinas está vacía. Una hoja es una asignación completa. Se mantiene una **incumbente** $U$, makespan de la mejor asignación factible encontrada. Inicialmente se usa $U=T$, junto con la asignación que coloca todos los trabajos en una máquina.

Sea $L_{\max}=\max_i L_i$. Para todo estado parcial es válida la cota inferior

$$
LB=\max\left\{L_{\max},\left\lceil\frac{T}{m}\right\rceil,\max_{t>k}p_{j_t}\right\},
$$

omitiendo el último término cuando no quedan trabajos. La primera cantidad no puede reducirse; la segunda se deduce de distribuir el trabajo total entre $m$ máquinas; la tercera, de que todo trabajo pendiente debe procesarse completo en alguna máquina. El máximo de cotas inferiores sigue siendo cota inferior. La cota superior inicial $T$ es simple, pero cualquier solución factible puede mejorarla sin afectar la corrección.

### 5.2. Pseudocódigo

```text
DFS(k):
    LB ← max(máximo de cargas almacenadas, ceil(T/m), máximo p[j] entre trabajos pendientes)
    si LB ≥ U:
        retornar

    si k = n:
        U ← máximo de cargas almacenadas
        guardar la asignación actual como incumbente
        retornar

    j ← j[k+1]
    vistos ← conjunto vacío
    para cada máquina usada i:
        si L[i] pertenece a vistos:
            continuar
        añadir L[i] a vistos
        L[i] ← L[i] + p[j]
        asignar j a i
        DFS(k+1)
        L[i] ← L[i] - p[j]
    si hay menos de m máquinas usadas:
        crear la única máquina vacía canónica i ← (número de usadas)+1
        L[i] ← p[j]
        asignar j a i
        DFS(k+1)
        eliminar la máquina i
```

Se inicializa con una asignación factible de valor $T$ como incumbente y se llama `DFS(0)`. Los máximos pendientes pueden mantenerse mediante sufijos precalculados. Las máquinas de carga igual se prueban una sola vez; cuando queda alguna máquina vacía, se añade una única rama para la máquina nueva canónica. Así no se itera sobre todas las $m$ máquinas vacías si $m$ es mucho mayor que $n$.

### 5.3. Pruebas de las podas y correctitud

**Poda por cota.** Si $LB\geq U$, toda compleción tiene valor al menos $U$. Como ya existe una solución factible de valor $U$, esa rama no puede mejorar la salida. Puede contener otra solución óptima, pero solo se requiere devolver una.

**Poda de cargas iguales.** Intercambiar máquinas con cargas iguales define una biyección entre las continuaciones de cada rama, preservando makespan. Explorar una sola conserva una representante.

**Poda de máquinas vacías.** Todas las máquinas vacías son indistinguibles, así que renombrarlas transforma cualquier elección en la primera máquina vacía disponible.

**Factibilidad y optimalidad.** Cada nivel asigna exactamente el siguiente trabajo una sola vez; toda hoja es factible. La incumbente inicial y cada actualización corresponden a asignaciones factibles. Las reglas de simetría conservan un representante de cada clase. Si existiera una solución de valor menor que la incumbente, su rama canónica no podría ser descartada por cota: cada cota inferior de sus prefijos sería como máximo el valor de esa solución, menor que $U$. Por consiguiente, al terminar no existe solución mejor que la incumbente y esta es óptima.

**Terminación.** El árbol tiene profundidad $n$, ramificación finita a lo sumo $m$, y cada llamada avanza de nivel o retorna. La búsqueda termina.

### 5.4. Complejidad y limitaciones

Sin podas, hay $m^n$ hojas. La simetría puede reducirlas hasta representantes de clases de partición, pero sigue siendo exponencial. Una cota temporal conservadora es $O(nm^n)$; el árbol completo etiquetado acota el número de nodos y el coste por nodo puede implementarse en $O(n)$ como cota simple. La memoria de una búsqueda en profundidad es $O(n)$ registros de cargas usadas y asignación parcial, con etiquetas de $O(\log m)$ bits, además de la incumbente; no se reserva memoria para las máquinas vacías.

B&B no tiene garantía polinomial de nodos explorados. En instancias particulares las cotas pueden reducir sustancialmente la búsqueda; esto es comportamiento dependiente de la instancia, no un análisis de peor caso. La fuerte NP-dureza para $m$ variable establecida en análisis de complejidad impide que este B&B genérico sea polinomial para todas las entradas salvo que $P=NP$.

Los algoritmos publicados usan cotas más fuertes y reglas especializadas. Dell’Amico y Martello (1995) proponen un B&B exacto con cotas; Haouari y Jemmali (2008) fortalecen cotas y usan una representación con ruptura de simetría; Mokotoff (2004) emplea desigualdades válidas y relajaciones lineales en un algoritmo exacto. Sus resultados computacionales pertenecen a esos algoritmos y conjuntos de instancias; no implican tiempo polinomial en peor caso para B&B.

## 6. Programación dinámica

### 6.1. Decisión con umbral $B$

Siguiendo la programación dinámica del análisis de complejidad, después de procesar los primeros $k$ trabajos se almacena el vector de cargas $(\ell_1,\ldots,\ell_{m-1})$, con cada coordenada entre 0 y $B$. La carga de la máquina $m$ está determinada por $s_k-\sum_{i=1}^{m-1}\ell_i$, donde $s_k=\sum_{t=1}^k p_t$. Un vector es alcanzable si alguna asignación de los primeros $k$ trabajos lo produce y mantiene todas las cargas a lo sumo $B$.

Estado inicial: solo $(0,\ldots,0)$. Para cada trabajo $p_{k+1}$, hay $m$ transiciones: incrementar una de las primeras $m-1$ coordenadas, o dejar el vector igual para asignar el trabajo a la máquina $m$. Se descartan estados donde una carga explícita o la implícita supere $B$. La instancia es factible si al final queda algún estado.

Por inducción en $k$, toda transición corresponde a un destino posible del nuevo trabajo, y toda asignación factible induce una secuencia de estados. Descartar cargas mayores que $B$ es seguro porque las cargas solo crecen. Por tanto, el algoritmo acepta exactamente las instancias factibles para el umbral.

Hay como máximo $(B+1)^{m-1}$ estados por capa y $m$ transiciones por estado y trabajo. El tiempo es $O(nm(B+1)^{m-1})$ y el espacio de dos capas $O((B+1)^{m-1})$. Para $m$ fijo es pseudopolinomial en $B$, no necesariamente polinomial en $\log B$. Se asume representación de estados sin duplicados; la aritmética usa enteros de longitud polinomial en los datos.

### 6.2. Optimización y reconstrucción

La solución satisface

$$
LB_0=\max\left\{\max_jp_j,\left\lceil T/m\right\rceil\right\}\leq OPT\leq T.
$$

Como la factibilidad es monótona en $B$, una búsqueda binaria entre $LB_0$ y $T$ encuentra $OPT$ con $O(\log(T+1))$ ejecuciones de la PD. Una cota temporal conservadora es $O(nm(T+1)^{m-1}\log(T+1))$. Para recuperar asignación, se almacenan por estado y capa un predecesor y el destino del trabajo, con hasta $O(n(B+1)^{m-1})$ registros; también se puede recomputar capas a cambio de tiempo. La respuesta de decisión por sí sola no entrega la asignación.

Alternativamente, se pueden propagar estados alcanzables acotados por $T$ y, al final, minimizar
$\max(\ell_1,\ldots,\ell_{m-1},T-\sum_i\ell_i)$. Esto obtiene directamente $OPT$ en $O(nm(T+1)^{m-1})$ tiempo y $O((T+1)^{m-1})$ espacio con dos capas; almacenar padres requiere hasta $O(n(T+1)^{m-1})$ memoria. Esta es una alternativa a la búsqueda binaria, no un coste que se multiplica por ella.

Para $m=1$, $OPT=T$. Para cada $m\geq2$ fijo, la dependencia polinómica en $T$ y exponente dependiente de la constante $m$ es pseudopolinomial: $T$ puede ser exponencial en la longitud binaria de los datos, lo que concuerda con la NP-dureza débil establecida en el análisis de complejidad. Si $m$ forma parte de la entrada, la dimensión y exponente varían con $m$; no se obtiene un algoritmo polinomial general, coherente con la fuerte NP-dureza demostrada en el análisis de complejidad.

## 7. Comparación

| Criterio | Enumeración exhaustiva | Branch and Bound genérico | Programación dinámica |
|---|---|---|---|
| Garantía de optimalidad | Sí, examina todas las asignaciones | Sí, con podas válidas | Sí, explora estados alcanzables |
| Espacio de búsqueda/estados | $m^n$ funciones etiquetadas | Árbol de hasta $m^n$, reducible por simetría | Hasta $(B+1)^{m-1}$ estados por capa |
| Uso de cotas | No requiere | Incumbente y cotas inferiores | Umbral $B$ descarta estados inviables |
| Simetrías | Puede enumerar particiones canónicas | Evita máquinas con cargas iguales y vacías no canónicas | Fusiona asignaciones con el mismo vector de cargas |
| Dependencia de $m$ | $m^n$ | Ramificación hasta $m$; no garantiza polinomio | Exponente $m-1$, favorable al fijar $m$ |
| Dependencia de $p_j$ | Solo aritmética de cargas | Cotas y nodos dependen de valores/instancia | Pseudopolinomial en $B$ o $T$ |
| Peor caso | Exponencial | Exponencial | Pseudopolinomial para $m$ fijo; no polinomial binaria en general |
| Reconstrucción | Guardar mejor hoja | Guardar camino de incumbente | Guardar padres o recomputar |
| Limitaciones | Escala mal y repite simetrías si etiqueta todo | Sensible a cotas y estructura; peor caso exponencial | Coste crece con $T$ y dimensión de máquinas |

## 8. Implicaciones para el prototipo

Para $m$ variable, **Branch and Bound con ruptura de simetría** ofrece una base exacta, mientras que la enumeración sirve como oráculo para instancias pequeñas. La PD es una alternativa cuando $m$ es pequeño y los tiempos numéricos son moderados. Esta comparación es teórica; no afirma superioridad experimental. B&B permite incorporar cotas demostrables y una incumbente, pero conserva peor caso exponencial.

La PD es especialmente pertinente para $m$ fijo por su coste pseudopolinomial, aunque duraciones grandes en binario pueden volverla impráctica. El uso de métodos exactos independientes permite cubrir ambos regímenes, con las limitaciones de recursos indicadas.

## 9. Relación con STORM y límites

Los resultados corresponden exclusivamente a $P||C_{\max}$ con máquinas idénticas, trabajos independientes, duraciones conocidas y asignación estática. No se concluye que estos algoritmos resuelvan el scheduler completo de STORM. Heterogeneidad, estimación de tiempos, llegadas dinámicas, comunicación y fallos requieren modelos distintos.

## 10. Referencias

1. Mauro Dell’Amico y Silvano Martello. “Optimal Scheduling of Tasks on Identical Parallel Processors”. *ORSA Journal on Computing*, 7(2), 191–200, 1995. DOI: [10.1287/ijoc.7.2.191](https://doi.org/10.1287/ijoc.7.2.191). Artículo original: cotas y Branch and Bound exacto.
2. Mohamed Haouari y Mahdi Jemmali. “Tight bounds for the identical parallel machine-scheduling problem: Part II”. *International Transactions in Operational Research*, 15(1), 19–34, 2008. DOI: [10.1111/j.1475-3995.2007.00605.x](https://doi.org/10.1111/j.1475-3995.2007.00605.x). Artículo original: cotas reforzadas, B&B y ruptura de simetría; evaluaciones experimentales.
3. Ethel Mokotoff. “An exact algorithm for the identical parallel machine scheduling problem”. *European Journal of Operational Research*, 152(3), 758–769, 2004. DOI: [10.1016/S0377-2217(02)00726-9](https://doi.org/10.1016/S0377-2217(02)00726-9). Artículo original: formulación poliédrica, desigualdades válidas y relajaciones lineales para un algoritmo exacto.
4. `conferencias.txt`, capítulo 21 §5 (“Balanceo de carga: la regla de Graham”) y capítulo 19 §8 (“3-partición y el makespan”). Material docente: exposición de aproximación y complejidad; no desarrolla B&B ni la PD exacta.

### Trazabilidad

- Los conteos $m^n$, la suma de Stirling, las podas elementales, sus pruebas, y la PD de umbral con sus complejidades son deducciones desarrolladas aquí, consistentes con el análisis de complejidad.
- La existencia y rasgos de los algoritmos especializados se verificaron en registros editoriales de INFORMS/Wiley y del artículo de Mokotoff.
- El texto completo de [1] y [3] no estuvo disponible durante esta consulta; las afirmaciones sobre ellos se limitan a metadatos y resúmenes editoriales accesibles. El artículo [2] sí pudo consultarse en su página con texto completo.
- No se transfieren al B&B genérico las cotas fuertes ni los resultados experimentales de los autores.
- La PD exacta se deriva de la recurrencia de decisión de `docs/complexity.md`; no se atribuye una recurrencia de makespan a Rothkopf sin comprobar directamente su correspondencia con este modelo.

---
