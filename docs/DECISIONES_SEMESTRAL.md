## Preguntas guía: prototipos

**1.¿Por qué no pueden copiar un dispositivo usando el constructor de copia a través de un `Dispositivo*`? (Recuerden su experimento de slicing y el ejemplo 06.)**

Porque el puntero solo conoce la interfaz Dispositivo, no el tipo concreto del objeto. Copiarlo como Dispositivo provocaría object slicing y se perdería la parte específica de Bascula, CamaraVision o cualquie rotra maquina.

<br>

**2. ¿Qué debe regresar `clonar()`? ¿Quién es el dueño de la copia y quién la libera? ¿Puntero crudo o `std::unique_ptr`?**

clonar() regresará un std::unique_ptr<Dispositivo>. Elegimos esta opción porque permite administrar automáticamente la memoria y evita fugas. El catálogo será dueño de los prototipos y los almacenará mediante std::unique_ptr<Dispositivo>. Los clones serán propiedad de main, que los almacenará en un vector de std::unique_ptr<Dispositivo> y mantendrá su existencia mientras la celda los utilice. La memoria se liberará automáticamente cuando se destruyan sus respectivos propietarios.


<br>

**3. ¿Un clon debe tener la misma identidad (`id`) que su prototipo, o una nueva? ¿Qué pasaría en el reporte si dos dispositivos de la celda tuvieran el mismo `id`?**
   > Antes de decidir, revisen cómo el reporte identifica a cada dispositivo y cómo `main` verifica que el reporte es correcto. Con base en esto, decidan si `clonar()` recibe o no un parámetro.

El clon recibirá un identificador mediante el parámetro nuevoId. Para los dispositivos de la celda principal conservaremos los IDs actuales, como B-01 y L-01, para que el reporte esperado siga funcionando. Si se agrega otro dispositivo del mismo tipo, tendrá un ID diferente. Si dos dispositivos tienen el mismo ID, sus rechazos podrían acumularse bajo una sola clave del reporte y la comparación con el reporte esperado podría fallar.

   <br>

**4. Si clonan una báscula ya calibrada, ¿el clon sale calibrado? ¿Eso es lo que quieren?**

Sí. El clon conservará el estado de calibración que tenía la báscula al momento de copiarse. Sin embargo, ambos objetos tendrán estados independientes: calibrar el clon no modificará el prototipo ni otros clones.

<br>

**5. Con herencia múltiple: ¿`clonar()` se declara en `Dispositivo`, en `Calibrable` o en ambas? ¿Qué tipo regresa en cada caso?**

clonar() se declarará únicamente en Dispositivo, porque la clonación corresponde a todos los dispositivos, independientemente de que también sean calibrables. Regresará std::unique_ptr<Dispositivo>. Calibrable conservará únicamente las funciones relacionadas con la calibración.

<br>

**6. ¿Quién es el dueño de los prototipos del catálogo? ¿Qué debe pasar si se pide una clave que no existe?**

El catálogo será dueño de los prototipos y los almacenará mediante std::unique_ptr<Dispositivo>. Si se solicita una clave inexistente, devolverá nullptr para que el programa pueda detectar el error y evitar utilizar un objeto que no existe.

<br>

**7. ¿Quién es el dueño de los clones que entrega el catálogo? ¿Cuánto tiempo vive cada clon y cuánto tiempo los necesita la celda? Recuerden que en el tercer parcial la celda usa dispositivos que no le pertenecen (agregación). ¿Mantienen esa decisión o la celda pasa a ser dueña de sus dispositivos?**

La propiedad de los clones estará en main, que los almacenará mediante un std::vector<std::unique_ptr<Dispositivo>>. La celda recibirá punteros a esos dispositivos para utilizarlos durante la inspección, pero no será su dueña. Los clones permanecerán vivos mientras exista el vector que los administra y la celda los necesite. De esta manera, mantenemos la relación de agregación del tercer parcial y evitamos problemas de memoria, ya que los objetos se liberan automáticamente cuando termina su propietario.

<br>


**8. Si mañana llega un dispositivo nuevo, ¿hay que modificar el catálogo?**

No. El catálogo trabajará con la interfaz general Dispositivo, por lo que no será necesario modificar su código para cada nuevo tipo. El nuevo dispositivo deberá implementar clonar() y registrarse en el catálogo.

<br>

## Preguntas guía: Delegacion
**1.Revisen las inspecciones de todos sus dispositivos. ¿Qué parte **cambia** de un dispositivo a otro y qué parte **se repite**?**

La parte que cambia es el criterio de aceptación de cada dispositivo: la báscula revisa el peso, el calibrador láser revisa la longitud, la cámara revisa los defectos, el sensor revisa la temperatura y el inspector revisa la dureza. La parte que se repite es el proceso de inspeccionar una pieza y determinar si cumple o no con el criterio correspondiente.

<br>

**2.¿Esa parte podría ser responsabilidad de otro objeto? ¿Qué le preguntaría el dispositivo a ese objeto?**


Sí. La evaluación del criterio puede ser responsabilidad de otro objeto, al que llamaremos CriterioInspeccion. El dispositivo le preguntaría si la pieza cumple con el criterio correspondiente, por ejemplo: “¿Esta pieza está dentro del rango de peso permitido?”. El dispositivo se encargaría de coordinar la inspección y el criterio de decidir si la pieza es aceptada.

<br>

**3.¿Les sirve poder **cambiar** al colaborador mientras el programa corre? Si es así, ¿cómo evitan que alguien les pase un colaborador nulo? (Ejemplo `17`.)**
En nuestra implementación actual, cada dispositivo recibe su criterio de inspección al construirse y lo almacena mediante std::unique_ptr<CriterioInspeccion>. No implementamos el cambio del colaborador durante la ejecución, por lo que cada dispositivo conserva su criterio asignado. Esto permite mantener separadas las responsabilidades del dispositivo y del criterio, sin necesidad de crear clases adicionales para cada regla de inspección.

<br>

**4.Cuando se clona un dispositivo que tiene un colaborador, ¿el clon **comparte** al colaborador o tiene **su propia copia**? ¿Qué problema aparece en cada caso? (Ejemplos `10` y `23`.)**

El clon debe tener su propia copia del colaborador. Si ambos comparten el mismo objeto, un cambio en el criterio de un dispositivo podría afectar al otro y al prototipo. Si cada uno tiene su propia copia, pueden cambiar sus criterios de manera independiente. Por eso, al clonar un dispositivo también se debe clonar su CriterioInspeccion.

<br>

**5.¿Qué tendrían que hacer para lograr lo mismo **solo con herencia**? ¿Cuántas clases saldrían? Esta respuesta es su análisis de ventajas y desventajas.**

Usando solamente herencia, tendríamos que crear clases para cada combinación de dispositivo y criterio de inspección. Por ejemplo, si un dispositivo pudiera trabajar con varios criterios, necesitaríamos una clase distinta para cada combinación. Esto aumentaría la cantidad de clases y repetiría código. La delegación permite separar el dispositivo del criterio, reutilizar los criterios y facilitar su mantenimiento o sustitución mediante modificaciones en la implementación.