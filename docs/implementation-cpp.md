# Prototipo C++ para $P||C_{\max}$

## Alcance

Implementa cinco algoritmos para $P||C_{\max}$: LS y LPT, B&B exacto con ruptura de simetría, PD exacta para $m$ fijo y FPTAS por redondeo para $m$ fijo. El PTAS dual para $m$ variable queda fuera del prototipo por la razón documentada más adelante. Nada de este código modela el scheduler completo de STORM.

## Decisiones de implementación

- **Lenguaje:** C++17.
- **Compilador de referencia:** GCC 13 o compatible con C++17.
- **Construcción:** GNU Make y un `Makefile`.
- **Dependencias:** biblioteca estándar solamente. El cálculo exacto del redondeo del FPTAS usa el tipo extendido `unsigned __int128` de GCC para productos intermedios, con detección de overflow; esa parte requiere un compilador compatible con dicha extensión.

## Estructura e interfaces

- `include/sched/scheduling.hpp`: `Instance`, `Solution`, `Verification` y las interfaces comunes; los campos de instancia se nombran `m`, `p` y `sum`, y los de solución `assignment` y `cmax`.
- `src/scheduling.cpp`: lectura y validación de instancias, algoritmos, serialización y verificador independiente.
- `src/main.cpp`: CLI `solve` y `verify`.
- `Makefile`: compilación del ejecutable `build/storm-sched`.

`Instance` conserva $m$, el vector de duraciones positivas y su suma comprobada. `Solution` asigna cada trabajo a un identificador de máquina en base cero y contiene un makespan declarado. `verify` vuelve a sumar las duraciones por identificador en un mapa disperso, comprueba que cada trabajo tenga exactamente una máquina dentro de $[0,m)$ y compara el makespan recalculado con el declarado. No reserva un arreglo de tamaño $m$; por ello, la validación tolera $m\gg n$.

## Algoritmos y reproducibilidad

- **LS:** procesa en orden de entrada. Usa una cola de prioridad por carga y luego por identificador de máquina.
- **LPT:** orden descendente de duración, con índice original ascendente para empates; usa el mismo desempate de máquinas que LS.
- **B&B:** orden descendente por duración e índice; usa como incumbente LPT, la cota inferior `max(carga actual, ceil(total/m), mayor trabajo pendiente)`, omite máquinas de igual carga y crea solo una máquina vacía canónica. Se conservan los trabajos originales en la salida.
- **PD exacta:** estados de las cargas de las primeras $m-1$ máquinas, con la última carga implícita; conserva predecesores para reconstruir. Si $m=1$ o $m\geq n$, devuelve directamente una solución óptima.
- **FPTAS:** usa $q_j=\lfloor p_j n b/(p_{\max}a)\rfloor$ para epsilon `a/b`, optimiza los trabajos redondeados por la misma PD y devuelve esa asignación sobre duraciones originales. La garantía matemática es la demostrada para cada $m$ fijo; este código no implica una cota de recursos práctica uniforme.

Todos los órdenes y desempates son deterministas. La salida de `solve` incluye `algorithm=`, `makespan=`, `assignment=` y `valid=true`. Los identificadores impresos empiezan en 1. `verify` acepta el formato `makespan`/`assignment` emitido por el programa.

## Entrada y límites numéricos

Formato de instancia: dos enteros positivos `m n`, seguidos de exactamente `n` enteros positivos $p_j$. Se rechazan valores faltantes, sobrantes, cero y sumas que excedan `uint64_t`. Las cargas parciales nunca pueden exceder la suma total, de modo que permanecen dentro del mismo rango. El FPTAS comprueba además sus productos intermedios de 128 bits y rechaza explícitamente los casos que exceden ese rango interno.

El modelo usa $m,n>0$. Los casos $m>n$ no crean estructuras de tamaño $m$: LS/LPT usan como máximo $n$ máquinas; B&B y PD resuelven directamente cuando corresponde; el verificador almacena solo máquinas usadas.

PD y FPTAS guardan las capas de estados necesarias para reconstrucción. Sus recursos pueden crecer rápidamente, como predice el análisis teórico. B&B conserva su peor caso exponencial. No se declara un tamaño máximo práctico.

## Build y uso

Desde la raíz del repositorio:

```sh
make
make test
build/storm-sched solve --algorithm lpt --input instancia.txt > resultado.txt
build/storm-sched solve --algorithm fptas --epsilon 1/10 --input instancia.txt
build/storm-sched verify --input instancia.txt --solution resultado.txt
```

Se usa `-` como ruta para leer de stdin. Para `verify`, la instancia y la solución deben estar en flujos distintos.

## Exclusión del PTAS variable

El PTAS de aproximación dual de Hochbaum–Shmoys tiene garantía teórica para $m$ variable, pero la descripción disponible no proporciona una recurrencia implementable y autocontenida para insertar trabajos pequeños y demostrar que el número de bins no supera el óptimo. El prototipo no implementa ese esquema; añadir solo el redondeo de trabajos grandes y completar los pequeños con una regla arbitraria no preservaría automáticamente la garantía dual.

## Pruebas incluidas

`make test` ejecuta comprobaciones deterministas sobre instancias pequeñas: factibilidad de LS/LPT, comparación de B&B y PD con un oráculo exhaustivo, garantía del FPTAS para epsilon `1/10` y verificación de una solución serializada.

## Separación de afirmaciones

Las garantías de LS, LPT, B&B, PD y FPTAS proceden de sus respectivos documentos teóricos y se refieren a $P||C_{\max}$. El código define desempates, formatos y manejo de límites. No se midió tiempo, uso de memoria ni calidad comparativa. Por tanto, no hay conclusiones experimentales ni extrapolaciones al scheduler de STORM.
