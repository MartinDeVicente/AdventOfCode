Grupo 7 (Mejillones):

Martín de Vicente Monteserín
Iván López Ponce
Hugo Baixauli Gómez


Hemos elegido 3 problemas que abordan principalmente las 3 estructuras que hemos aprendido para el
segundo parcial. Consideramos que no habí aningún problema donde se pudiera aplicar bien divide y
vencerás y programación dinámica. Los dias elegidos son estos:

Dia 1 parte 1: Tabla Hash, usando la clase creada en prácticas y también la de ListLinked para
solucionar las colisiones. También la técnica de rehash.

Dia 5 parte 1: Árbol binario de búsqueda, usando la clase creada en prácticas.

Dia 6 parte 1: Grafo no dirigido y no pesado, además se usa la clase creada en prácticas de
ListLinked para mayor organización. Técnica de recorrido BFS.


Ejecución:

La ejecución es idéntica para todos los dias. Para ejecutarlo hay que asegurarse que el 'input.txt'
está en la misma carpeta que el '.cpp' y tiene de nombre 'input.txt'. Después en la terminal hay que
compilarlo con 'g++ dia1.cpp -o dia1' y después './dia1' para ejecutar el programa. Para los dias 5
y 6 es igual pero reemplazando el 1 por 5 o 6. Estos comandos son para hacerlo en Linux.


Motivación personal:

Dia 1:
Ha sido seleccionado el primer día del calendario de adviento para implementar una tabla hash debido
a que el problema presentado se entendía a la perfección y para que el uso temporal de la
implementación fuese de O(n) en lugar de O(n^2) si lo hubiesemos hecho con dos bucles anidados,
además si lo hubiésemos hecho con dos bucles anidados los números se hubiesen contado más de una
vez. Además era un problema sencillo para poder aplicar todas las estructuras de clases que ya
habíamos ehcho en las clases de prácticas, por lo que podíamos reusar nuestro código.

Dia 5:
Elegir un problema de árboles ha sido más díficil ya que ninguno de los problemas que se han
investigado tenian una clara resolución por árboles ni su eficiencia mejoraba directamente si
usábamos árboles. El problema 5 también se podía resolver de manera eficiente con grafos, sin
embargo, queriamos poner en uso nuestro conocimiento sobre los arboles por lo que elegimos este dia
ya que también se podía usar esta estuctura aunque no tuviese la misma eficiencia, pero comparado
con otros dias, este problema era el mejor para aplicarlo y que fuese más eficiente que usando otros
métodos, excepto grafos. También era un problema sencillo para poder aplicar las clases que teníamos
hechas de BSNode y BSTree de las prácticas. Por lo que solo había que pensar como resolver el
problema.

Dia 6:
Con respecto al día 6, se ha optado por la implementación de grafos debido a que el propio enunciado
del ejercicio plantea una red de diferentes luces, identificadas mediante números, interconectadas
entre sí según las conexiones indicadas en el input. Estas características permiten representar el
problema mediante un grafo, en el que cada luz representa un vértice y cada conexión entre dos luces
representa una arista. Además, a través de la aplicación de el BFS, se pueden realizar el cálculo de
las distancias desde los bordes de la red hasta cualquier luz de esta, y, a través de ello, calcular
el elemento central, que es lo que el enunciado nos indicaba hacer. Por otra parte, el algoritmo
presenta un coste temporal de O(V + E), siendo V el número de luces y E el número de aristas,
permitiendo una resolución mas eficiente del problema.

