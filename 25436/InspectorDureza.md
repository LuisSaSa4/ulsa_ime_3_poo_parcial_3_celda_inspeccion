# Documentación de la clase: InspectorDureza

> Copia este archivo como `docs/<matrícula>/<Clase>.md` (por ejemplo, `docs/0123456/Bascula.md`) y llena tu copia. No modifiques la plantilla.

**Documentación elaborada por:** Fernando caleb roman zamarripa
**Matrícula:** 25436
**Integrante:** 5

## 1. Propósito

**¿Qué representa tu clase y qué revisa o registra de cada pieza?**
InspectorDureza representa un dispositivo de control de calidad industrial (durómetro) encargado de evaluar la dureza mecánica de las piezas manufacturadas en la línea de producción. Para cada Pieza que recibe, delega la evaluación a su objeto de criterio interno (criterio_) para verificar si la dureza de la pieza cumple con los parámetros de tolerancia establecidos, devolviendo un resultado booleano (true si aprueba, false si presenta defecto de dureza) que la celda registra en las estadísticas del turno.

**¿Quién usa tu clase y para qué?**

La utiliza principalmente la clase CeldaInspeccion (y el programa principal main.cpp durante la configuración de la línea):

En main.cpp, se registra un prototipo ("PROTOTIPO-Z") en CeldaInspeccion y luego se instancian dispositivos operativos (como "Z-01") mediante el patrón Prototipo (clonar()).

Durante el turno (celda.procesar(pieza)), CeldaInspeccion invoca polimórficamente a inspeccionar() sobre todos los dispositivos registrados —incluido InspectorDureza— para determinar si cada pieza aprueba la estación de dureza y contabilizar los fallos por dispositivo en el ReporteTurno.

## 2. Decisiones de diseño

**¿De qué clase o clases hereda tu clase y por qué?** (Si es `ReporteTurno`, explica por qué no hereda de `Dispositivo`.)

Hereda públicamente de Dispositivo (class InspectorDureza final : public Dispositivo). Hereda de Dispositivo porque representa una estación más dentro de la línea de inspección y debe cumplir con su interfaz polimórfica (inspeccionar(), descripcion() y clonar()), permitiendo que CeldaInspeccion la almacene, clone desde prototipos y ejecute sus inspecciones de manera uniforme junto con el resto de sensores, sin saber que tipo es en concreto.

**Atributos propios de tu clase y para qué sirve cada uno:**
std::unique_ptr<CriterioInspeccion> criterio_: Puntero inteligente que encapsula y gestiona la memoria de la estrategia o regla de evaluación de dureza (CriterioDureza). Permite separar la lógica de evaluación de la estructura del dispositivo (principio de responsabilidad única y composición) y facilita duplicar el criterio de forma segura al clonar el dispositivo (otro.criterio_->clonar()).
[Inserta aquí tu respuesta]

**Métodos que sobrescribes con `override` y cómo implementaste la regla de inspección:**

bool inspeccionar(const Pieza& pieza) const override: Implementa la regla delegando la evaluación al criterio polimórfico mediante return criterio_->evaluar(pieza);, desacoplando la validación numérica de la clase InspectorDureza.

const std::string& descripcion() const override: Devuelve una referencia constante a una cadena estática ("Inspector de dureza") para identificar el tipo de dispositivo en reportes o bitácoras sin crear copias innecesarias en memoria.

std::unique_ptr<Dispositivo> clonar(const std::string& nuevoId) const override: Implementa el patrón Prototipo retornando std::make_unique<InspectorDureza>(*this, nuevoId), lo que invoca al constructor de copia con nuevo ID y clona profundamente tanto al dispositivo como a su criterio_.

**¿Qué métodos de tu clase son `const` y por qué?**

Los tres métodos sobrescritos (inspeccionar, descripcion y clonar) son const:

inspeccionar(...) const: Evaluar si una pieza cumple con la dureza es una operación de solo lectura; no debe alterar el estado interno ni la configuración del instrumento de medición. Además, permite inspeccionar piezas desde referencias constantes a Dispositivo.

descripcion() const: Solo consulta y retorna el nombre descriptivo del dispositivo sin modificar atributos.

clonar(...) const: Crear una copia de un prototipo registrado en CeldaInspeccion no debe modificar al prototipo original (PROTOTIPO-Z), garantizando que pueda reutilizarse intacto para fabricar múltiples instancias.

**Lo particular de tu clase.** Responde solo lo que corresponda a tu clase:
- `Bascula` o `CalibradorLaser`: ¿cómo modelaste el desfase y qué hace `calibrar()`?
- `SensorTemperatura`: ¿qué significa `final` y por qué tiene sentido en esta clase?
- `ReporteTurno`: ¿qué sobrecargas implementaste (constructores y operadores) y cómo decide `operator==` que dos reportes son iguales?
- `CamaraVision` o `Durometro`: ¿qué tuviste que hacer para que la celda pudiera usar tu clase sin modificarla?

CamaraVision o Durometro: ¿qué tuviste que hacer para que la celda pudiera usar tu clase sin modificarla?

Para que CeldaInspeccion pudiera integrar InspectorDureza (el durómetro) sin modificar una sola línea de su código interno (cumpliendo el principio Abierto/Cerrado):

Se heredó de Dispositivo e implementó toda su interfaz polimórfica (inspeccionar, descripcion y clonar).

Se implementó un constructor de copia con nuevoId que realiza una copia profunda del std::unique_ptr<CriterioInspeccion> mediante otro.criterio_->clonar(), permitiendo que celda.crearDispositivo("InspectorDureza", "Z-01") funcionara de forma transparente con el mecanismo de prototipos existente en la celda.

En main.cpp, únicamente fue necesario incluir "InspectorDureza.h", registrar el prototipo con celda.registrarPrototipo("InspectorDureza", ...) y crear/agregar la instancia "Z-01" a la celda.

## 3. Pruebas

**¿Cómo comprobaste que tu clase funciona? ¿Qué piezas del turno te sirvieron para verificarla?**

Se comprobó integrando InspectorDureza en el flujo completo de main.cpp mediante el registro de "PROTOTIPO-Z" y la creación de la instancia operativa "Z-01", ejecutando celda.procesar(pieza) sobre todo el lote devuelto por piezasDelTurno().

La verificación se realizó comparando el ReporteTurno generado automáticamente por la celda (celda.reporte()) contra el objeto ReporteTurno esperado mediante operator==. Específicamente, del total de 11 piezas del turno, se verificó que el dispositivo "Z-01" detectara y registrara exactamente 8 piezas rechazadas por dureza

## 4. Bitácora

**Dudas que tuviste y cómo las resolviste:**

Gestión de copia profunda con std::unique_ptr: Al implementar el método clonar(nuevoId), surgió la duda de cómo copiar InspectorDureza si su atributo criterio_ es un std::unique_ptr<CriterioInspeccion> (que no permite copia directa). Se resolvió creando un constructor especializado InspectorDureza(const InspectorDureza& otro, const std::string& nuevoId) que invoca otro.criterio_->clonar() en su lista de inicialización.

Integración sin modificar CeldaInspeccion: Se revisó cómo CeldaInspeccion gestionaba el ciclo de vida de los dispositivos, confirmando que al registrar un prototipo con registrarPrototipo y delegar la creación a crearDispositivo, la celda únicamente dependía de la interfaz base Dispositivo.

**Errores que encontraste y cómo los corregiste:**

Error de compilación por puntero único eliminado (deleted copy constructor): Inicialmente, intentar clonar usando el constructor de copia por defecto fallaba porque std::unique_ptr no es copiable. Se corrigió definiendo explícitamente el constructor con nuevoId que clona polimórficamente el CriterioInspeccion.
