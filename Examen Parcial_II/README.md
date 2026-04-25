## Descripción
El programa permite la clasificación automatica de los datos por medio
de diferentes estructuras dinámicas, segun el tipo de numero ingresado.

Números pares        =   Cola  
Números impares      =   Pila  
Números negativos    =   Lista enlazada  

Además se guarda un historial en una lista doble y se construye un árbol BST con los datos positivos.

## Funcionamiento 

El usuario debe ingresar números desde el menu y dependiendo del valor
del dato ingresado se clasifica automaticamente de la siguiente forma:

1. Si es par y positivo se guarda en una cola  
2. Si es impar y positivo se guarda en una pila  
3. Si es negativo se guarda en una lista  
4. Si es cero no se almacena  

Todos los datos validos se guardan en un historial (lista doble).

El árbol BST se construye únicamente cuando el usuario lo selecciona en el menú.

También se pueden eliminar negativos menores a 10, buscar valores y reorganizar estructuras.

## Opciones del programa

1. Ingresar numeros  
2. Mostrar pila  
3. Mostrar cola  
4. Mostrar lista  
5. Mostrar historial  
6. Construir BST  
7. Eliminar negativos  
8. Buscar en BST  
9. Estadisticas  
10. Reorganizar estructuras  
11. Salir  

Ejemplo:

Ingreso:
2, 5, -3, 8, 7  

Pila:
7 -> 5  

Cola:
2 -> 8  

Lista:
-3  

## Ejecutar el programa
g++ programa.cpp -o programa  
programa.exe  

## Autor
Josue Flores  
Carnet: 9941 24 7857  