# Documentación de la clase: Bascula

**Documentación elaborada por:** Jesus Rene Pamanes Ferreira  
**Matrícula:** 22038  
**Integrante:** 2

## 1. Propósito

**¿Qué representa tu clase y qué revisa o registra de cada pieza?**

`Bascula` representa un dispositivo de inspección. Se encarga de consultar el peso medido de cada pieza fabricada y determinar si debe aceptarse o desecharse. La pieza se acepta cuando su peso medido está entre 10 y 15 kg, incluidos ambos límites.

**¿Quién usa tu clase y para qué?**

`CeldaInspeccion` utiliza la báscula como un dispositivo para inspeccionar cada pieza.

## 2. Decisiones de diseño

**¿De qué clase o clases hereda tu clase y por qué?**

`Dispositivo` y `Calibrable`. Hereda de `Dispositivo` porque es uno de los dispositivos que la celda puede utilizar para inspeccionar piezas y porque debe proporcionar un identificador, una descripción y un método de clonación. Hereda de `Calibrable` porque puede eliminar su desfase mediante el proceso de calibración.

**Atributos propios de tu clase y para qué sirve cada uno:**

- `desfase_`: se inicializa en `0.4`. Representa el desfase de fábrica en kilogramos y se suma al peso real para obtener el peso medido.
- `criterio`: es un `std::unique_ptr<CriterioInspeccion>` que delega la decisión de aceptación o rechazo a un criterio de peso. El puntero garantiza que el dispositivo sea el propietario de su criterio y libera automáticamente su memoria.

**Métodos que sobrescribes con `override` y cómo implementaste la regla de inspección:**

- `inspeccionar(const Pieza& pieza) const`: crea una copia de la pieza cuyo peso incluye el desfase de la báscula y después delega la evaluación a `criterio->evaluar(piezaMedida)`. De esta manera no modifica la pieza original.
- `descripcion() const`: devuelve la cadena `"Bascula"`.
- `clonar(const std::string& nuevoId) const`: crea una copia independiente de la báscula.
- `calibrar()`: asigna `desfase_ = 0.0` y devuelve `true`.

La decisión final ya no está escrita directamente en `Bascula`. Se delega a `CriterioPeso`, cuya regla es:

```cpp
return pieza.peso() >= 10.0 &&
       pieza.peso() <= 15.0;
```


**¿Qué métodos de tu clase son `const` y por qué?**

`inspeccionar()`, `descripcion()`, `clonar()` y `getDesfase()`.

Estos métodos no modifican el estado visible del objeto durante su ejecución, por lo que se declaran `const`. `inspeccionar()` sí modifica una copia local de `Pieza`, pero no la pieza recibida ni los atributos de la báscula.

**¿Cómo se clona la clase y por qué se utiliza un nuevo identificador?**

`clonar(nuevoId)` recibe un identificador nuevo y regresa `std::unique_ptr<Dispositivo>`. La implementación crea un objeto `Bascula` mediante su constructor de copia especial:

```cpp
std::make_unique<Bascula>(*this, nuevoId)
```

Ese constructor copia el desfase y crea una copia independiente del criterio con `criterio->clonar()`. También llama al constructor protegido de `Dispositivo` para asignar el nuevo identificador sin copiar el identificador del prototipo.

No se utiliza el constructor de copia normal a través de un `Dispositivo*`, porque solo se conocería la clase base y podría ocurrir *object slicing*: se perdería la parte específica de `Bascula`. Además, `clonar()` permite regresar el tipo real del objeto a través de la interfaz base y mantener la propiedad mediante `std::unique_ptr`.

El nuevo identificador evita que dos dispositivos tengan la misma clave en los resultados del reporte. Por ejemplo, el prototipo puede tener identificador `B-01` y un clon creado para la celda puede recibir `B-02`. Si ambos conservaran `B-01`, sus rechazos podrían acumularse bajo la misma entrada.

**¿Cómo se delega la inspección y por qué?**

`Bascula` prepara el peso medido aplicando `desfase_`, pero entrega la decisión de aceptación a `CriterioPeso`. Esto separa dos responsabilidades:

- `Bascula` representa el dispositivo y modela su desfase.
- `CriterioPeso` contiene y aplica la regla de aceptación de 10 a 15 kg.

La delegación permite cambiar o reutilizar criterios sin convertir a la báscula en una clase nueva. Si la báscula se clona, el nuevo criterio no se comparte con el prototipo ni con otros clones. Cada clon tiene su propia copia de `CriterioPeso`, evitando que una modificación futura de un colaborador afecte a todos los objetos.


**Lo particular de tu clase:**

El desfase de fábrica se representa con `desfase_ = 0.4` kg y se aplica sumándolo al peso real de la pieza. `calibrar()` elimina ese desfase asignándole `0.0` e informa que la calibración fue exitosa devolviendo `true`. Al clonarse una báscula ya calibrada, el clon conserva ese estado; al clonarse una báscula sin calibrar, conserva el desfase de `0.4`. Calibrar un clon no modifica al prototipo ni a los demás clones.

## 3. Pruebas

P-02 pesa 15.0 kg. Una vez calibrada, la báscula debe aceptarla porque el límite superior está incluido.

P-08 pesa 9.5 kg y debe rechazarse porque está debajo del mínimo.

P-09 pesa 14.8 kg. Sin calibrar se mediría como 15.2 kg y se rechazaría; calibrada debería aceptarse.

## 4. Bitácora

**Dudas que tuviste y cómo las resolviste:**

**¿Cómo aplicar la regla sin modificar el peso original?**

La regla debe aplicarse al peso medido, no directamente al peso real. Se decidió crear una copia de la pieza y modificar solamente el peso de esa copia sumando `desfase_`. Después, `CriterioPeso` compara el peso medido con los límites.

**¿Cómo evitar que un clon tenga el mismo identificador o comparta el criterio?**

Se resolvió agregando un parámetro `nuevoId` al constructor de copia y a `clonar()`. El constructor copia el desfase y llama a `criterio->clonar()` para crear una copia independiente del colaborador.

**Errores que encontraste y cómo los corregiste:**
Primero se tenía un atributo `std::string nombre`, pero sobraba porque la descripción se obtiene de un método constante y no necesita almacenarse como estado propio.

El método `calibrar()` estaba declarado como `const` en `Calibrable`, pero fue cambiado a un método modificable porque debe actualizar `desfase_` entre `0.4` y `0.0`.