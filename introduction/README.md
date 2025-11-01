g++ "i:/codigo/c++ practices/introduction/lasagna.cpp" -o "i:/codigo/c++ practices/introduction/lasagna.exe"
# Lasagna Helper — README (versión actualizada)

Este README describe el estado actual del archivo `lasagna.cpp` (ubicado en `introduction/`) y explica cada parte del código, sus funciones, variables, validaciones, ejemplos de ejecución y recomendaciones.

## Archivos

- `lasagna.cpp` — programa interactivo en C++ que calcula tiempos relacionados con la preparación y horneado de una lasaña.

## Librerías y dependencias usadas en el código

- `#include <iostream>` — entrada/salida por consola (`std::cin`, `std::cout`).
- `#include <unistd.h>` — usado actualmente para `sleep(2)`. Nota: esta cabecera es POSIX y puede no estar disponible en compiladores nativos de Windows (MSVC). Para mayor portabilidad conviene usar `<thread>` y `<chrono>`.
- `using namespace std;` — facilita el uso de nombres del espacio `std` (está presente en el código actual, aunque no es la mejor práctica en proyectos más grandes).

## Explicación de las funciones (firma, qué reciben y qué devuelven)

1. remainingOvenTime

   Firma actual en el archivo:

   ```cpp
   int remainingOvenTime(int neededBakeTime, int timeSpendInOven)
   ```

   - Parámetros (según la firma actual):
     - `neededBakeTime` — según el nombre, parece representar el tiempo total necesario.
     - `timeSpendInOven` — minutos que la lasaña ha pasado en el horno.
   - Implementación actual (comportamiento):
     - Devuelve `timeSpendInOven - neededBakeTime`.
     - Es decir, devuelve la diferencia (minutos pasados menos minutos requeridos). Dependiendo de los valores, esto puede dar números negativos (si aún faltan minutos) o positivos (si ya se excedió).
   - Observación: por los nombres y el uso en `main` hay confusión entre qué variable representa el tiempo total requerido y cuál el tiempo transcurrido. El comportamiento resultante funciona numéricamente si las llamadas coinciden con el orden de parámetros, pero la semántica es confusa.

2. preparationTime

   ```cpp
   int preparationTime(int numberOfLayers)
   ```

   - Calcula y devuelve el tiempo de preparación estimado: `numberOfLayers * 2` (se asume 2 minutos por capa).

3. elapsedTime

   ```cpp
   int elapsedTime(int numberOfLayers, int actualMinutesInOven)
   ```

   - Devuelve el tiempo total transcurrido: tiempo de preparación + minutos en horno.
   - Implementación: `preparationTime(numberOfLayers) + actualMinutesInOven`.

## Flujo del `main()` y uso de variables

- Variables principales declaradas al inicio de `main` (estado actual del archivo):
  - `int neededBakeTime = -1;`  // en el código actual, este identificador se usa para almacenar el valor que el prompt muestra como "time in oven"
  - `int layers = -1;`
  - `int timeInOven = 0;` // en el código actual este identificador se usa para almacenar lo que el prompt llama "needed bake time" cuando decision==1
  - `int decision;`

- Interacción principal:
  1. Se pide "insert time in oven:" y el valor recibido se almacena en `neededBakeTime`.
  2. Se pide "insert number of layers:" y se guarda en `layers`.
  3. Se pregunta "Do you want to insert needed bake time? (1=yes/0=no):" — si el usuario responde `1`, se pide "insert needed bake time:" y se guarda en `timeInOven`.
  4. Se muestran los cálculos llamando a:
     - `remainingOvenTime(neededBakeTime, timeInOven)`
     - `preparationTime(layers)`
     - `elapsedTime(layers, timeInOven)`

  Nota: el uso actual de nombres (por ejemplo pedir "time in oven" y guardar en `neededBakeTime`) es confuso pero consistente con las llamadas actuales. Es recomendable unificar nombres para que reflejen su significado real (ver sección de problemas y recomendaciones).

## Validaciones implementadas

- Validación de entradas numéricas: en cada lectura con `cin >> ...` se comprueba el estado; si hay error se limpia `cin` y se descartan caracteres hasta newline para solicitar la entrada nuevamente.
- Validaciones de rango:
  - `neededBakeTime` (valor leído en el primer prompt) no puede ser negativo; si es 0 el programa sale.
  - `layers` no puede ser 0 o negativo; `layers > 100` se considera demasiado y se solicita de nuevo.
  - Al introducir `timeInOven` en el `case 1`, el código actual impide que `timeInOven` sea menor que `neededBakeTime` (muestra "The required baking time is less than the time in the oven."). Esta validación puede ser indeseada porque un `requiredBakeTime` menor que el tiempo ya pasado simplemente indica que la lasaña ya excedió el tiempo requerido — en lugar de bloquear, se podría aceptar y mostrar una advertencia.

## Problemas principales detectados (explicados)

1. Nombres de variables invertidos / confusos
   - En el estado actual del archivo los prompts y los nombres no coinciden: el prompt "insert time in oven" guarda en `neededBakeTime`, y el prompt "insert needed bake time" guarda en `timeInOven`. Esto dificulta la lectura y mantenimiento.

2. Lógica de `remainingOvenTime` y orden de parámetros
   - La firma y el cálculo actuales pueden provocar confusión. Conviene definir claramente: `remainingOvenTime(actualMinutesInOven, requiredBakeTime)` y devolver `requiredBakeTime - actualMinutesInOven` (o `max(0, ...)` si prefieres no mostrar valores negativos).

3. Validación en `case 1` que bloquea entradas válidas
   - Bloquear `requiredBakeTime < actualMinutesInOven` impide que el usuario indique que la receta requiere menos tiempo del que ya pasó. Mejor mostrar un aviso pero permitir la entrada.

4. Uso de `sleep` y portabilidad
   - `#include <unistd.h>` y `sleep(2)` son POSIX; en Windows con MSVC no compilará. Reemplazar por `std::this_thread::sleep_for` y `<chrono>` para portabilidad.

## Recomendaciones concretas (patches mínimos sugeridos)

1. Normalizar nombres de variables (ejemplo):

   - `int actualMinutesInOven = -1;`  // lo que el usuario ya tiene en el horno
   - `int requiredBakeTime = 0;`      // tiempo total que la receta requiere

   Cambia los prompts para que el nombre y el texto coincidan.

2. Cambiar `remainingOvenTime` a una firma clara y sentido lógico:

   ```cpp
   int remainingOvenTime(int actualMinutesInOven, int requiredBakeTime) {
       int remaining = requiredBakeTime - actualMinutesInOven;
       return remaining > 0 ? remaining : 0; // 0 cuando ya pasó
   }
   ```

3. Permitir `requiredBakeTime` menor que `actualMinutesInOven` (mostrar advertencia en vez de bloquear).

4. Portabilidad para `sleep`:

   ```cpp
   #include <chrono>
   #include <thread>

   std::this_thread::sleep_for(std::chrono::seconds(2));
   ```

5. (Opcional) Evitar `using namespace std;` y usar `std::` explícito.

## Cómo compilar y ejecutar en Windows PowerShell (recomendado)

Requisitos:
- Tener `g++` (MinGW-w64/MSYS2) instalado o usar WSL con `g++`.

Comandos (PowerShell):

```powershell
# Compilar
g++ "i:/codigo/c++ practices/introduction/lasagna.cpp" -o "i:/codigo/c++ practices/introduction/lasagna.exe"

# Ejecutar
& "i:/codigo/c++ practices/introduction/lasagna.exe"
```

Si el compilador se queja de `unistd.h` en Windows, cambia `sleep` por `std::this_thread::sleep_for` y añade `#include <thread>` y `#include <chrono>`.

## Ejemplo de uso (según la semántica recomendada)

Supongamos las variables representen correctamente:

- `actualMinutesInOven = 10`
- `layers = 3`
- `requiredBakeTime = 20`

Salidas esperadas:

- Remaining oven time after 10 minutes: 10 minutes
- Preparation time for 3 layers: 6 minutes
- Elapsed time for 3 layers and 10 elapsed minutes so far: 16 minutes

Nota: en el código actual puede que los nombres de variables no coincidan con estos prompts; el ejemplo supone la semántica corregida.

## Próximos pasos que puedo aplicar (opcional)

- Aplicar automáticamente los cambios mínimos: renombrado de variables, arreglar `remainingOvenTime` y reemplazar `sleep` por `std::this_thread::sleep_for`, y compilar para validar.
- Crear una versión comentada del código con las variables renombradas para enseñanza.

Si quieres que aplique el parche automáticamente, dímelo y lo hago (haré el cambio en `lasagna.cpp`, compilaré con `g++` y te mostraré los resultados).

© Fin del README (actualizado)
