# Scheduling de máquinas idénticas — $P||C_{\max}$

Proyecto de investigación sobre asignación estática de trabajos independientes, no preemptivos y de duración entera positiva a máquinas idénticas. El objetivo es minimizar el makespan. Este prototipo estudia exclusivamente ese modelo matemático; no es el scheduler completo de STORM.

## STORM

[STORM](https://github.com/John31415/storm) (**S**calable **T**raining, **O**rchestration, **R**eplication and **M**achine Learning Model Deployment) es una plataforma distribuida para entrenar y servir modelos de aprendizaje automático.

## Implementación C++

Para compilar se requiere GCC 13 o compatible con C++17 y GNU Make. El ejecutable no tiene dependencias externas; `make test` también requiere Python 3.

```sh
make
make test
```

La instancia es texto plano: primera línea `m n`, seguida por exactamente `n` duraciones positivas, separadas por espacios o saltos de línea. Este ejemplo es ilustrativo; no es un archivo de corpus ni una observación experimental:

```text
3 5
8 7 6 5 4
```

Ejecutar un algoritmo:

```sh
build/storm-sched solve --algorithm ls --input instancia.txt
build/storm-sched solve --algorithm lpt --input instancia.txt > resultado.txt
build/storm-sched solve --algorithm bnb --input instancia.txt
build/storm-sched solve --algorithm dp --input instancia.txt
build/storm-sched solve --algorithm fptas --epsilon 1/10 --input instancia.txt
```

Los algoritmos disponibles son List Scheduling (`ls`), LPT (`lpt`), Branch and Bound (`bnb`), programación dinámica exacta (`dp`) y FPTAS por redondeo para el régimen de $m$ fijo (`fptas`). El valor predeterminado de epsilon es `1/10`; se expresa como una fracción `a/b`, con $0<a\leq b$.

La salida incluye makespan y una lista de máquinas, indexadas desde 1, en el orden de los trabajos. El comando verifica la asignación antes de imprimirla. También puede verificar una salida previamente guardada:

```sh
build/storm-sched verify --input instancia.txt --solution resultado.txt
```

La suma total de duraciones debe caber en `uint64_t`; se detecta y reporta cualquier overflow. La PD y el FPTAS tienen crecimiento pseudopolinomial/exponencial en sus parámetros de estado y pueden requerir mucha memoria; la PD exacta y el FPTAS están destinados al régimen de $m$ fijo. B&B puede tardar exponencialmente en el peor caso. No se impone un límite de estados que pudiera hacer pasar una ejecución incompleta por una solución exacta.

El PTAS dual de Hochbaum–Shmoys para $m$ variable se omite en este prototipo. La especificación disponible deja la reinserción de trabajos pequeños y su prueba de dominancia descritas a nivel de esquema, sin una recurrencia de implementación autocontenida; no se reemplazó esa pieza con una heurística sin la garantía demostrada. Su resultado teórico en `docs/ptas-fptas.md` permanece intacto.

Consulte [docs/implementation-cpp.md](docs/implementation-cpp.md) para interfaces, formato, límites y distinción entre garantías teóricas y comportamiento de esta implementación.

## Artículo académico

Consulta el [artículo sobre complejidad, algoritmos y prototipo para $P||C_{\max}$](paper/main.pdf).

## Pruebas y alcance

`make test` ejecuta verificaciones de correctitud pequeñas. El PTAS dual para $m$ variable es teórico y no está implementado.
