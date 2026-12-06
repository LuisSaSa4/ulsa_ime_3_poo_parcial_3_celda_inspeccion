# Documentación de la clase: CamaraVision

> Copia este archivo como `docs/<matrícula>/<Clase>.md` (por ejemplo, `docs/0123456/Bascula.md`) y llena tu copia. No modifiques la plantilla.

**Documentación elaborada por:** Yurik David Alarcon Gtz.
**Matrícula:** 25292
**Integrante:** yurik david alarcon gtz.
## 1. Propósito

**¿Qué representa tu clase y qué revisa o registra de cada pieza?**

Representa una cámara de visión (`calidad::CamaraVision`) dentro del sistema de control de calidad. Evalúa cada `Pieza` recibida delegando la regla de revisión a su criterio de inspección asignado (`CriterioInspeccion`, por defecto `CriterioDefectos`), determinando si la pieza supera la inspección (`true`) o no (`false`).

**¿Quién usa tu clase y para qué?**

La utiliza la celda de inspección y los componentes del turno/reporte que trabajan con `Dispositivo` (incluyendo clonación con un nuevo identificador), para inspeccionar piezas de forma polimórfica y obtener copias con un ID distinto sin duplicar la lógica de evaluación dentro de la clase.

## 2. Decisiones de diseño

**¿De qué clase o clases hereda tu clase y por qué?** (Si es `ReporteTurno`, explica por qué no hereda de `Dispositivo`.)

Hereda públicamente de `Dispositivo` dentro del `namespace calidad` y se marca como `final`. Hereda de `Dispositivo` para comportarse polimórficamente como un equipo de inspección más, y se marca `final` para evitar que se derive otra subclase por debajo de `CamaraVision`.

**Atributos propios de tu clase y para qué sirve cada uno:**

- `std::unique_ptr<CriterioInspeccion> criterio_`: Almacena de forma exclusiva el criterio de inspección encargado de evaluar cada pieza (se inicializa con `std::make_unique<CriterioDefectos>()` en el constructor principal y se clona con `otra.criterio_->clonar()` al construir una copia con nuevo ID).

**Métodos que sobrescribes con `override` y cómo implementaste la regla de inspección:**

- `bool inspeccionar(const Pieza& pieza) const override`: Implementa la inspección delegando directamente en `criterio_->evaluar(pieza)` y retornando el resultado booleano del criterio.
- `const std::string& descripcion() const override`: Devuelve la etiqueta estática `"Camara de vision"`.
- `std::unique_ptr<Dispositivo> clonar(const std::string& nuevoId) const override`: Crea y devuelve un `std::unique_ptr<Dispositivo>` mediante `std::make_unique<CamaraVision>(*this, nuevoId)`.

**¿Qué métodos de tu clase son `const` y por qué?**

`inspeccionar`, `descripcion` y `clonar` están marcados como `const` porque solo consultan el estado de la cámara y su criterio o generan una copia nueva (`clonar`) sin modificar los datos del objeto actual. Asimismo, el constructor `CamaraVision(const CamaraVision& otra, const std::string& nuevoId)` recibe `otra` como `const` para leerla y clonar su criterio de forma segura.

**Lo particular de tu clase.** Responde solo lo que corresponda a tu clase:
- `Bascula` o `CalibradorLaser`: ¿cómo modelaste el desfase y qué hace `calibrar()`?
- `SensorTemperatura`: ¿qué significa `final` y por qué tiene sentido en esta clase?
- `ReporteTurno`: ¿qué sobrecargas implementaste (constructores y operadores) y cómo decide `operator==` que dos reportes son iguales?
- `CamaraVision` o `Durometro`: ¿qué tuviste que hacer para que la celda pudiera usar tu clase sin modificarla?

Para que la celda pudiera usar `CamaraVision` sin modificarla, se implementó la interfaz heredada de `Dispositivo` (`inspeccionar`, `descripcion` y `clonar`) y se encapsuló la evaluación de la pieza dentro de `CriterioInspeccion` (`criterio_`). En cuanto a clonación, prototipos, modelos y delegación: `clonar(nuevoId)` clona la cámara con un nuevo ID usando `std::unique_ptr<Dispositivo>`, y el constructor con `nuevoId` delega la copia del criterio a `otra.criterio_->clonar()`, mientras que `inspeccionar` delega la evaluación de la pieza (`Pieza`) a `criterio_->evaluar(pieza)`.

## 3. Pruebas

**¿Cómo comprobaste que tu clase funciona? ¿Qué piezas del turno te sirvieron para verificarla?**

Se comprobó el funcionamiento de `CamaraVision` probando `inspeccionar` con piezas del turno que cumplen los requisitos y piezas con defectos para verificar el resultado de `CriterioDefectos`, revisando `descripcion()` y probando `clonar(nuevoId)` para confirmar que se genera un nuevo `Dispositivo` con el identificador indicado y su propia copia clonada del criterio.

## 4. Bitácora

**Dudas que tuviste y cómo las resolviste:**

- Cómo copiar el criterio al crear una cámara con un nuevo ID usando `std::unique_ptr`: se resolvió llamando a `otra.criterio_->clonar()` en el constructor `CamaraVision(const CamaraVision& otra, const std::string& nuevoId)`.
- Cómo separar la regla de inspección de la clase de dispositivo: se resolvió delegando la evaluación a `CriterioInspeccion` mediante `criterio_->evaluar(pieza)`.

**Errores que encontraste y cómo los corregiste:**

- Mantener la compatibilidad de firmas y propiedad de memoria en la jerarquía (`Dispositivo` y `CriterioInspeccion`): se alinearon las firmas `const override` con la clase base y se gestionó la memoria dinámica con `std::unique_ptr` para evitar copias inválidas o fugas.

## 5. Modificaciones del proyecto semestral:

**¿Cómo se clona la nueva versión?**

En la versión semestral agregué el método `clonar()`, que permite crear una copia de un objeto `CamaraVision` utilizando un nuevo identificador (`nuevoId`).

Para realizarlo implementé un constructor de copia que recibe otra cámara y el nuevo identificador (`CamaraVision(const CamaraVision& otra, const std::string& nuevoId)`). Después, el método `clonar()` utiliza `std::make_unique<CamaraVision>(*this, nuevoId)` para crear y devolver una nueva instancia como `std::unique_ptr<Dispositivo>`.

Esto permite que el catálogo o flujo de prototipos pueda utilizar una cámara previamente configurada para crear nuevos dispositivos con un nuevo ID sin tener que construirlos manualmente desde cero.

En el constructor de copia con nuevo identificador utilicé el método `clonar()` del criterio original (`otra.criterio_->clonar()`) para crear una copia independiente.

Esto es importante porque cada cámara clonada debe tener su propio objeto de criterio gestionado por `std::unique_ptr`, evitando que distintas instancias compartan o transfieran por error el mismo criterio. Así, tanto `CamaraVision` (con su nuevo ID) como su criterio se copian correctamente al crear una nueva instancia.

**¿Qué delega?**

La clase `CamaraVision` delega la evaluación visual de la pieza al objeto de criterio asociado (`CriterioInspeccion`, inicializado por defecto como `CriterioDefectos`), mediante un atributo llamado `criterio_`, declarado como `std::unique_ptr<CriterioInspeccion>`.

El método `inspeccionar()` ya no contiene directamente la regla de revisión de la pieza, sino que llama al método `evaluar(pieza)` del criterio asociado.

De esta manera, la cámara se encarga de exponer la interfaz de inspección como `Dispositivo` y delegar la revisión, mientras que el criterio contiene la lógica que determina si la pieza cumple con los estándares.

**¿Por qué?**

Utilicé la delegación para separar la responsabilidad del dispositivo (`CamaraVision`) de la regla que determina si una pieza pasa la inspección.

Esto permite mantener el código más organizado y desacoplado, facilita el mantenimiento y evita que la lógica de evaluación quede fija o mezclada directamente dentro de la clase de la cámara.

