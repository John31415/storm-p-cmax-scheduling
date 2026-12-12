# Complejidad computacional de $P||C_{\max}$

## 1. Alcance y convenciones

Se estudia la versión de decisión del problema de scheduling de máquinas
paralelas idénticas:

$$ P\|\|C_{\max}. $$

Una instancia contiene $n$ trabajos, $m$ máquinas idénticas, tiempos de
procesamiento enteros positivos $p_1,\ldots,p_n$ y un umbral
entero no negativo $B$. Se pregunta si existe una asignación de cada
trabajo a exactamente una máquina tal que la carga de toda máquina sea a
lo sumo $B$.

Se usa el modelo de la formulación matemática: trabajos independientes,
disponibles desde $t=0$, no preemptivos; máquinas idénticas; tiempos
conocidos; asignación estática. No se introducen precedencias,
heterogeneidad, llegadas dinámicas ni fallos.

La complejidad se estudia en dos regímenes:

1.  **$m$ fijo:** se fija una constante $m_0$, independiente del tamaño
    de la entrada.
2.  **$m$ variable:** $m$ forma parte de la entrada y se codifica en
    binario.

La pertenencia a NP y las reducciones se formulan sobre la versión de
decisión. La versión de optimización se analiza por su relación con
esta, pero no se denomina NP-completa: NP-completitud es una propiedad
de lenguajes, es decir, de problemas de decisión.

## 2. Definición del lenguaje y codificación

Definimos el lenguaje

$$ \mathcal{L}_{P||C_{\max}} = \left\{
\langle p_1,\ldots,p_n,m,B\rangle :
\exists a:\{1,\ldots,n\}\to\{1,\ldots,m\},
 \max_{1\leq i\leq m}
\sum_{j:a(j)=i}p_j\leq B \right\}. $$

Los parámetros satisfacen

$$ n,m\in\mathbb{Z}_{>0},\qquad
p_j\in\mathbb{Z}_{>0},\qquad
B\in\mathbb{Z}_{\geq0}. $$

Todos los enteros se representan en binario. En el escenario de $m$
fijo, $m$ es una constante del problema y no un parámetro que crezca con
la entrada. En el escenario variable, la representación binaria de $m$
forma parte de la entrada.

Sea $L$ la longitud binaria total de la instancia. En particular, $L$
incluye la representación de los $n$ tiempos de procesamiento, de $m$ y
de $B$. No debe confundirse el valor numérico de $\sum_{j=1}^n p_j$
con su longitud de representación: la longitud binaria de esa suma es a
lo sumo

$$
O\left(\max_j\log(p_j+1)+\log(n+1)\right),
$$

y, por tanto, es polinomial en $L$.

## 3. Pertenencia a NP

### Teorema 1

La versión de decisión de $P||C_{\max}$, con $m$ fijo o
variable, pertenece a NP.

### Demostración

**Certificado.** Un certificado es un vector

$$ c=(a_1,\ldots,a_n),
\qquad a_j\in\{1,\ldots,m\}, $$

donde $a_j$ identifica la máquina asignada al trabajo $j$.

**Longitud del certificado.** Cada etiqueta requiere
$O(\log(m+1))$ bits. El certificado tiene longitud

$$ O(n\log(m+1)). $$

Como la instancia contiene explícitamente $n$ tiempos de procesamiento,
$n=O(L)$; además, $\log(m+1)=O(L)$. Por
consiguiente, la longitud del certificado es $O(L^2)$, y es polinomial
en la longitud de la entrada incluso cuando $m$ está codificado en
binario y su valor numérico puede ser mucho mayor que $n$.

**Verificador.** El verificador realiza las siguientes operaciones:

1.  Comprueba que el certificado contiene exactamente $n$ etiquetas.
2.  Comprueba que cada etiqueta satisface
    $1\leq a_j\leq m$.
3.  Agrupa los pares $(a_j,p_j)$ por etiqueta de máquina y suma los
    tiempos de cada grupo.
4.  Acepta si y solo si todas las cargas obtenidas son menores o iguales
    que $B$.

No es necesario inicializar ni recorrer un arreglo de tamaño $m$. Como
máximo aparecen $n$ etiquetas distintas en el certificado. Por ejemplo,
se pueden ordenar los $n$ pares por etiqueta y acumular las cargas en un
recorrido. Esto requiere $O(n\log n)$ comparaciones de etiquetas
y un número lineal de sumas y comparaciones aritméticas.

Cada carga parcial está acotada por

$$ P_{\mathrm{tot}}=\sum_{j=1}^{n}p_j. $$

La longitud binaria de $P_{\mathrm{tot}}$ es polinomial en $L$.
Por tanto, las sumas y comparaciones de enteros se realizan en tiempo
polinomial en el modelo de bits. El certificado tiene longitud
polinomial y el verificador se ejecuta en tiempo polinomial; luego el
lenguaje pertenece a NP. $\square$

**Observación.** El argumento evita una trampa frecuente: si $m$ está
codificado en binario, no sería correcto justificar el tiempo del
verificador mediante un recorrido de las $m$ máquinas. El certificado
solo necesita nombrar las máquinas utilizadas.

## 4. NP-completitud débil cuando $m$ es fijo

### 4.1. Problema de origen: PARTITION

Una instancia de **PARTITION** es una colección de enteros positivos

$$ A=(a_1,\ldots,a_n). $$

Se pregunta si existe un subconjunto
$S\subseteq\{1,\ldots,n\}$ tal que

$$ \sum_{j\in S}a_j =
\sum_{j\notin S}a_j =
\frac{1}{2}\sum_{j=1}^{n}a_j. $$

PARTITION es NP-completo con codificación binaria y admite un algoritmo
de programación dinámica pseudopolinomial. Es, por tanto, el problema
numérico clásico utilizado para establecer la dureza débil del balanceo
en dos máquinas.

Sea

$$ T=\sum_{j=1}^{n}a_j. $$

No se supone que $T$ sea par. Esta precisión es necesaria para que la
transformación esté definida para toda instancia de PARTITION.

### 4.2. Transformación para dos máquinas

Dada una instancia $A=(a_1,\ldots,a_n)$ de PARTITION,
construimos la instancia de decisión de $P2||C_{\max}$:

-   un trabajo por cada entero $a_j$;
-   dos máquinas idénticas;
-   tiempos de procesamiento $p_j=a_j$;
-   umbral

$$
B=\left\lfloor\frac{T}{2}\right\rfloor.
$$

La transformación copia los números de la instancia de origen y calcula
su suma y la división entera por dos.

### Teorema 2

La instancia $A$ de PARTITION es afirmativa si y solo si la instancia
construida de $P2||C_{\max}$ admite una asignación con
makespan a lo sumo $B$.

### Demostración

**$\Rightarrow$** Supongamos que $A$ tiene una partición en
dos subconjuntos de igual suma. Entonces $T$ es par y cada subconjunto
suma $T/2=B$. Asignamos los trabajos de un subconjunto a la primera
máquina y los del otro a la segunda. Ambas cargas son $B$, por lo que el
makespan es $B$.

**$\Leftarrow$** Supongamos que existe una asignación de los
trabajos a dos máquinas con carga a lo sumo $B$ en cada una. Las dos
cargas suman exactamente $T$, así que

$$ T=L_1+L_2\leq 2B
=2\left\lfloor\frac{T}{2}\right\rfloor
\leq T. $$

Por tanto, se cumple $T=2B$, lo que implica que $T$ es par. Además, como
$L_1,L_2\leq B$ y $L_1+L_2=2B$, necesariamente

$$ L_1=L_2=B=T/2. $$

Los trabajos asignados a la primera máquina forman entonces un
subconjunto de suma $T/2$, y los asignados a la segunda forman su
complemento. Es una partición válida.

La equivalencia queda demostrada. $\square$

**Caso de suma impar.** Si $T$ es impar, entonces $2B=T-1$. Dos máquinas
con cargas a lo sumo $B$ pueden procesar en total como máximo $T-1$,
aunque el trabajo total es $T$. La instancia construida es
necesariamente negativa. Esto coincide con PARTITION, que tampoco puede
tener dos subconjuntos de igual suma cuando $T$ es impar. La reducción
no presupone paridad.

### 4.3. Complejidad de la transformación

La transformación copia $n$ enteros y calcula $T$ y $B$. La suma de $n$
enteros binarios tiene longitud polinomial en la longitud de la entrada;
por tanto, la transformación se calcula en tiempo polinomial y la salida
tiene tamaño polinomial.

Como PARTITION es NP-completo, el teorema 2 demuestra que
$P2||C_{\max}$ es NP-duro. Por el teorema 1, también
pertenece a NP. Luego:

$$ \boxed{P2||C_{\max}\text{ es NP-completo.}} $$

### 4.4. Extensión a cualquier número fijo $m\geq2$

El resultado de dureza no depende de que la constante fijada sea
exactamente dos. Para una constante $m_0\geq2$, puede usarse la
misma instancia de PARTITION y añadir $m_0-2$ trabajos auxiliares, cada
uno de duración $B=\lfloor T/2\rfloor$, manteniendo el
umbral $B$.

En cualquier solución con makespan a lo sumo $B$, cada trabajo auxiliar
ocupa una máquina distinta y la llena por completo. Ningún trabajo
original puede compartir esas máquinas, pues todos tienen duración
positiva. Quedan exactamente dos máquinas para los trabajos originales.
La suma de estos trabajos es $T$, y la condición de que ambas cargas
sean a lo sumo $\lfloor T/2\rfloor$ es equivalente a una
partición de igual suma, como en el teorema 2.

Para las instancias triviales con $T<2$, se puede restringir PARTITION
a su subfamilia no trivial ---sin alterar su NP-completitud--- o
resolver esos casos antes de aplicar la transformación. Como $m_0$ es
constante, añadir $m_0-2$ trabajos conserva el tamaño polinomial.

Así, para cada constante fija $m_0\geq2$, la versión de decisión
correspondiente es NP-completa.

### 4.5. Algoritmo pseudopolinomial para $m$ fijo

La dureza anterior es débil, no fuerte. Para verlo, consideremos una
programación dinámica para decidir si los trabajos caben en $m$ máquinas
con capacidad $B$ cada una.

Procesamos los trabajos en orden. Un estado almacena las cargas

$$ (\ell_1,\ldots,\ell_{m-1}) $$

de las primeras $m-1$ máquinas, cada una entre $0$ y $B$. La carga de la
máquina $m$ queda determinada por la suma de los tiempos de los trabajos
ya procesados menos $\sum_{i=1}^{m-1}\ell_i$. Se
descartan los estados en los que alguna carga excede $B$.

Al procesar un trabajo de duración $p_j$, se consideran sus $m$ destinos
posibles: incrementar una de las primeras $m-1$ cargas o asignarlo a la
máquina $m$, manteniendo la factibilidad parcial.

Hay como máximo

$$ (B+1)^{m-1} $$

vectores de cargas. Con $m$ transiciones por estado y por trabajo, una
implementación directa requiere

$$ O\left(nm(B+1)^{m-1}\right) $$

operaciones aritméticas y

$$ O\left((B+1)^{m-1}\right) $$

espacio con capas sucesivas de estados. Las operaciones usan enteros de
longitud polinomial en la entrada.

Para cada $m$ fijo, este coste es polinomial en $n$ y en el valor
numérico de $B$, pero no necesariamente en $\log B$. Es
pseudopolinomial. Para $m=2$, se obtiene la conocida programación
dinámica de subconjuntos, con tiempo $O(nB)$ y espacio $O(B)$.

En consecuencia, para cada $m$ fijo con $m\geq2$, la versión de
decisión es NP-completa y admite un algoritmo pseudopolinomial. En la
terminología estándar, se clasifica como **débilmente NP-completa**. No
puede ser fuertemente NP-dura salvo que $P=NP$, pues la programación
dinámica sería polinomial cuando los números se restringen a valores
polinomialmente acotados o se codifican en unario.

El caso $m=1$ es distinto y trivial: la respuesta es afirmativa
exactamente cuando $\sum_{j=1}^n p_j\leq B$.

## 5. NP-completitud fuerte cuando $m$ es variable

### 5.1. Problema de origen: 3-PARTITION

Una instancia de **3-PARTITION** contiene $3q$ enteros positivos

$$ a_1,\ldots,a_{3q} $$

y un entero positivo $B$, que satisfacen

$$ \frac{B}{4}<a_j<\frac{B}{2}
\quad\text{para todo }j, \qquad
\sum_{j=1}^{3q}a_j=qB. $$

Se pregunta si los $3q$ enteros pueden dividirse en $q$ subconjuntos
disjuntos, cada uno con suma exactamente $B$.

Las desigualdades estrictas fuerzan que cada subconjunto de una solución
tenga exactamente tres elementos:

-   dos elementos suman estrictamente menos que $B$, porque cada uno es
    menor que $B/2$;
-   cuatro elementos suman estrictamente más que $B$, porque cada uno es
    mayor que $B/4$.

Garey y Johnson establecen que 3-PARTITION es NP-completo en el sentido
fuerte: continúa siendo NP-completo incluso cuando los valores numéricos
están acotados por un polinomio en el tamaño combinatorio de la
instancia; equivalentemente, la dureza persiste bajo la representación
unaria de los números.

### 5.2. Transformación a scheduling

Dada una instancia de 3-PARTITION con $3q$ números
$a_1,\ldots,a_{3q}$ y objetivo $B$, construimos una instancia
de $P||C_{\max}$ con:

-   $n=3q$ trabajos;
-   $m=q$ máquinas idénticas;
-   $p_j=a_j$, para $j=1,\ldots,3q$;
-   umbral de decisión $B$.

El número de máquinas forma parte de la instancia y crece con $q$.

### Teorema 3

La instancia de 3-PARTITION es afirmativa si y solo si la instancia
construida de $P||C_{\max}$ admite una asignación con
makespan a lo sumo $B$.

### Demostración

**$\Rightarrow$** Supongamos que existe una 3-partición en
subconjuntos $S_1,\ldots,S_q$, cada uno con suma $B$. Asignamos
a la máquina $i$ los tres trabajos cuyos índices pertenecen a $S_i$.
Cada máquina recibe carga exactamente $B$; por tanto, el makespan es
$B$.

**$\Leftarrow$** Supongamos que existe una asignación de los
$3q$ trabajos a las $q$ máquinas con makespan a lo sumo $B$. La suma de
todas las cargas es el trabajo total:

$$ \sum_{i=1}^{q}L_i = \sum_{j=1}^{3q}a_j = qB. $$

Como cada una de las $q$ cargas satisface $L_i\leq B$, la suma
de las cargas solo puede ser $qB$ si todas alcanzan exactamente el
umbral:

$$ L_i=B,\qquad i=1,\ldots,q. $$

Ahora consideremos el número de trabajos asignados a una máquina:

-   No puede recibir cuatro o más trabajos, porque cada duración es
    estrictamente mayor que $B/4$, y cuatro de ellas sumarían más que
    $B$.
-   No puede recibir uno o dos trabajos, porque cada duración es
    estrictamente menor que $B/2$, y la suma de dos trabajos sería menor
    que $B$; una sola duración también sería menor que $B$.

Como la carga de cada máquina es exactamente $B$, cada máquina recibe
exactamente tres trabajos. Los tres trabajos de cada máquina suman $B$,
y los conjuntos de trabajos asignados forman una partición de los $3q$
elementos en $q$ triples de suma $B$. Es una solución de 3-PARTITION.
$\square$

### 5.3. Complejidad y preservación de la dureza fuerte

La transformación copia los $3q$ valores de la instancia de origen,
establece $m=q$ y conserva el umbral $B$. Su tamaño es polinomial y
puede calcularse en tiempo polinomial.

Más importante aún, la transformación no incrementa los valores
numéricos: cada tiempo de procesamiento de la instancia destino es
exactamente un número de la instancia de 3-PARTITION. Por tanto, si la
instancia de origen está restringida a valores numéricos polinomialmente
acotados ---o está codificada en unario---, la instancia destino
conserva esa propiedad. La reducción transmite la NP-dureza incluso bajo
esa restricción.

Por el teorema 3, la versión de decisión de $P||C_{\max}$ con
$m$ variable es NP-dura en el sentido fuerte. Por el teorema 1 pertenece
a NP. En consecuencia,

$$ \boxed{
P||C_{\max}\text{ con }m\text{ variable es fuertemente NP-completo.}
} $$

## 6. Clasificación resultante

  -------------------------------------------------------------------------------------
  Régimen de máquinas     Resultado para la       Fundamento
                          versión de decisión
  ----------------------- ----------------------- -------------------------------------
  $m=1$                   En P                    Basta comprobar
                                                  $\sum_{j=1}^n p_j\leq B$.

  $m=m_0\geq2$    Débilmente NP-completo  Reducción desde PARTITION y DP
  fijo                                            pseudopolinomial para cada $m_0$
                                                  fijo.

  $m$ variable          Fuertemente NP-completo Reducción desde 3-PARTITION,
                                                  preservando los valores numéricos.
  -------------------------------------------------------------------------------------

La expresión «débilmente NP-completo» no significa que el problema deje
de ser NP-completo con codificación binaria. Significa que la dureza
depende de la magnitud numérica de los datos: existe un algoritmo
pseudopolinomial y la dificultad desaparece si los valores se acotan
polinomialmente (salvo que $P=NP$).

En cambio, la dureza fuerte del caso variable indica que la
NP-completitud persiste incluso cuando los números se restringen a
valores polinomialmente acotados o se escriben en unario. Por ello, no
puede existir un algoritmo pseudopolinomial para el caso general con $m$
variable, salvo que $P=NP$.

## 7. Versión de optimización y versión de decisión

La versión de optimización recibe $(p_1,\ldots,p_n,m)$ y
devuelve una asignación óptima y el valor

$$ OPT(I)=\min_{a\in\mathcal A(I)} C_{\max}(a). $$

La versión de decisión recibe además un umbral $B$ y pregunta si

$$ OPT(I)\leq B. $$

La relación entre ambas versiones es directa:

1.  Un algoritmo exacto polinomial para la optimización permitiría
    resolver la decisión calculando $OPT(I)$ y comparándolo con $B$.
2.  Un algoritmo para la decisión permitiría recuperar el valor óptimo
    mediante búsqueda binaria en el intervalo entero

$$ \max_{1\leq j\leq n}p_j\leq OPT(I)\leq\sum_{j=1}^n p_j.
$$

El número de consultas de la búsqueda binaria es
$O(\log(\sum_{j=1}^n p_j))$, que es polinomial en la longitud
binaria de la entrada.

Por tanto, la NP-dureza de la versión de decisión implica la NP-dureza
de la versión de optimización: un algoritmo exacto polinomial para esta
última resolvería un problema NP-completo en tiempo polinomial. Sin
embargo, no debe afirmarse que la versión de optimización es NP-completa
en el sentido formal de lenguajes de decisión.

## 8. Consecuencias para el análisis algorítmico

### 8.1. Codificación binaria y pseudopolinomialidad

Un algoritmo cuyo coste depende de $B$, $\sum_{j=1}^n p_j$ o de otra
magnitud numérica puede ser pseudopolinomial y no polinomial en el
tamaño binario de la entrada. Para $m$ fijo, la programación dinámica de
la sección 4.5 es un ejemplo.

La distinción entre $m$ fijo y variable también afecta a la dimensión de
la tabla: el exponente $m-1$ es constante solo en el primer régimen.

### 8.2. Consecuencia para FPTAS

La fuerte NP-dureza del caso con $m$ variable, junto con la integralidad
del objetivo y la cota superior

$$ OPT(I)\leq\sum_jp_j, $$

es consistente con el resultado clásico de que, bajo $P\neq NP$,
un problema fuertemente NP-duro con objetivo entero polinomialmente
acotado no admite un FPTAS.

Esta observación no demuestra que no exista un PTAS. La exclusión de un
FPTAS y la exclusión de un PTAS son afirmaciones distintas; la segunda
requiere un argumento adicional. El análisis constructivo de PTAS y
FPTAS se presenta en [ptas-fptas.md](ptas-fptas.md).

### 8.3. Alcance respecto a STORM

Los resultados se refieren exclusivamente al modelo
$P||C_{\max}$ definido en la formulación matemática. No demuestran la
complejidad del scheduler distribuido completo de STORM ni incorporan
heterogeneidad de workers, estimación de tiempos, comunicación,
precedencias, recursos múltiples, fallos o llegadas dinámicas.

Su utilidad para STORM es teórica y delimitada: caracterizan la
dificultad de la asignación estática de trabajos independientes a
máquinas idénticas bajo tiempos de procesamiento conocidos.

## 9. Relación con el material docente y trazabilidad

### 9.1. Contenido del material docente

En conferencias.txt se utilizaron:

-   **Capítulo 21, §5, «Balanceo de carga: la regla de Graham».**
    Presenta el problema con máquinas idénticas y duraciones enteras
    positivas, identifica el caso de dos máquinas con PARTITION y
    describe las cotas de carga.
-   **Capítulo 19, §8, «3-partición y el makespan».** Presenta
    3-PARTITION, su NP-completitud fuerte y la reducción al problema de
    makespan con número variable de máquinas.

Se conserva la organización y terminología del material. La demostración
de este análisis hace explícitos los pasos que el material resume:
certificado y verificador; construcción de cada transformación; prueba
de ambas direcciones; análisis de tamaño; y efecto de la codificación
numérica.

### 9.2. Verificación externa

La formulación de 3-PARTITION y su NP-completitud fuerte se contrastaron
con Garey y Johnson, *Computers and Intractability* (1979), sección
sobre NP-completitud fuerte. El mismo texto registra el problema de
multiprocessor scheduling, señala que permanece NP-completo para $m=2$,
que admite solución pseudopolinomial para cada $m$ fijo y que es
NP-completo en sentido fuerte cuando $m$ es arbitrario.

El marco general de NP-completitud fuerte y sus implicaciones se
contrastó con Garey y Johnson (1978), «"Strong" NP-Completeness Results:
Motivation, Examples, and Implications».

### 9.3. Deducciones desarrolladas en este análisis

Son demostraciones explícitas de este documento:

-   El certificado de asignación y el verificador que no recorre $m$
    máquinas.
-   La elección $B=\lfloor T/2\rfloor$ para que la
    reducción desde PARTITION trate correctamente la suma impar.
-   La extensión de la reducción a cualquier constante fija
    $m\geq2$, mediante trabajos auxiliares que llenan máquinas.
-   La programación dinámica sobre las cargas de $m-1$ máquinas.
-   La reducción desde 3-PARTITION y la demostración de que las
    restricciones de tamaño fuerzan exactamente tres trabajos por
    máquina.
-   La preservación de la restricción de valores numéricos necesaria
    para la dureza fuerte.

## 10. Conclusiones

Bajo la formulación matemática:

1.  La versión de decisión de $P||C_{\max}$ pertenece a NP,
    tanto con $m$ fijo como variable.
2.  Para cada $m\geq2$ fijo, la versión de decisión es
    NP-completa débilmente: PARTITION proporciona la reducción y existe
    una programación dinámica pseudopolinomial para cada valor fijo de
    $m$.
3.  Para $m=1$, el problema es trivialmente resoluble en tiempo
    polinomial.
4.  Cuando $m$ forma parte de la entrada, la versión de decisión es
    fuertemente NP-completa por reducción desde 3-PARTITION.
5.  La versión de optimización es NP-dura, pero no se clasifica como
    NP-completa en el sentido formal reservado a problemas de decisión.
6.  La fuerte NP-dureza del caso variable no excluye por sí sola un
    PTAS; el análisis de PTAS/FPTAS se presenta en un documento aparte.

## 11. Referencias

$$GJ78$$ Michael R. Garey y David S. Johnson. "Strong" NP-Completeness
Results: Motivation, Examples, and Implications. *Journal of the ACM*,
25(3):499--508, 1978. DOI:
[10.1145/322077.322090](https://doi.org/10.1145/322077.322090).

$$GJ79$$ Michael R. Garey y David S. Johnson. *Computers and
Intractability: A Guide to the Theory of NP-Completeness*. W. H.
Freeman, 1979. En particular, la sección 4.2.2 sobre demostraciones de
NP-completitud fuerte y el catálogo A5.2, "Multiprocessor Scheduling".

$$DOC$$ conferencias.txt, capítulo 19, §8, «3-partición y el
makespan»; capítulo 21, §5, «Balanceo de carga: la regla de Graham».
Material docente del proyecto.

------------------------------------------------------------------------
