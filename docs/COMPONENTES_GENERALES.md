# Documentación de Componentes Generales



## 1. Dispositivo

Se agregó la clase CatalogoPrototipos para administrar los prototipos de los dispositivos.

Sus responsabilidades son:

- Registrar prototipos mediante un identificador.

- Almacenar los prototipos utilizando std::unique_ptr.

- Buscar prototipos registrados.

- Crear nuevos dispositivos mediante el método clonar().

- Devolver nullptr cuando no existe el prototipo solicitado.

Esta clase permite aplicar el patrón Prototipo y centralizar la creación de dispositivos.


**Relación con otros componentes:** Las clases `Bascula`, `CalibradorLaser`, `CamaraVision`, `SensorTemperatura` e `InspectorDureza` heredan de `Dispositivo`.


## 2. CatalogoPrototipos

La clase `CatalogoPrototipos` administra los prototipos disponibles para crear nuevos dispositivos.

Sus principales responsabilidades son:

- Registrar prototipos mediante un identificador.
- Conservar los prototipos registrados.
- Buscar un prototipo por su identificador.
- Crear nuevos dispositivos mediante el método `clonar()`.
- Devolver `nullptr` cuando se solicita un prototipo que no está registrado.

El catálogo utiliza `std::unique_ptr<Dispositivo>` para administrar la propiedad y el ciclo de vida de los prototipos.

Esta clase implementa la parte central del patrón Prototipo, porque permite crear nuevos objetos a partir de ejemplares previamente registrados.

**Relación con otros componentes:** Recibe objetos derivados de `Dispositivo` y utiliza su método `clonar()` para generar nuevas instancias.



## 3. CeldaInspeccion

La clase `CeldaInspeccion` representa el sistema encargado de coordinar el proceso de inspección de calidad.

Entre sus responsabilidades estan:

- Administrar la lista de dispositivos que participan en la inspección.
- Registrar prototipos en el catálogo.
- Solicitar la creación de dispositivos a partir de prototipos.
- Iniciar el turno y realizar las calibraciones correspondientes.
- Procesar las piezas utilizando los dispositivos registrados.
- Actualizar el reporte de resultados.

La clase utiliza un objeto llamado `CatalogoPrototipos` para administrar los prototipos y un objeto `ReporteTurno` para almacenar los resultados de las inspecciones.

La lista de dispositivos utiliza punteros que no son propietarios (`Dispositivo*`), por lo que la administración de la memoria de los dispositivos creados corresponde al objeto que conserva sus `std::unique_ptr`.

**Relación con otros componentes:** Coordina el trabajo de `CatalogoPrototipos`, `Dispositivo`, `Calibrable` y `ReporteTurno`.



## 4. CriterioInspeccion

La clase `CriterioInspeccion` es una interfaz que define cómo se evalúa una pieza de acuerdo con una condición específica.

Establece dos métodos principales:

- `evaluar()`: determina si una pieza cumple con el criterio de inspección.
- `clonar()`: permite crear una copia del criterio.

Este componente forma parte del patrón de Delegación, porque los dispositivos no necesitan implementar directamente toda la lógica de evaluación. En su lugar, delegan esa responsabilidad a un objeto que contiene el criterio correspondiente.

**Relación con otros componentes:** Los criterios concretos heredan de `CriterioInspeccion` y son utilizados por los dispositivos para evaluar las piezas.

---

## 5. Criterios concretos de inspección

El proyecto cuenta con diferentes clases que implementan la interfaz `CriterioInspeccion`. Cada una contiene una condición específica para evaluar una característica de la pieza.

| Criterio | Responsabilidad |
|---|---|
| `CriterioPeso` | Verifica que el peso de la pieza esté dentro del rango permitido. |
| `CriterioLongitud` | Comprueba que la longitud cumpla con las medidas establecidas. |
| `CriterioDefectos` | Verifica que la pieza no presente defectos. |
| `CriterioTemperatura` | Comprueba que la temperatura esté dentro del rango permitido. |
| `CriterioDureza` | Verifica que la dureza cumpla con el valor mínimo establecido. |

Cada criterio se encarga únicamente de su propia condición de evaluación, lo que facilita la organización y el mantenimiento del código.



## 6. Flujo general de funcionamiento

El funcionamiento general de la versión semestral sigue este proceso:

1. Se crean los prototipos de los dispositivos.
2. Los prototipos se registran en `CatalogoPrototipos`.
3. Se solicitan nuevos dispositivos al catálogo utilizando sus identificadores.
4. El catálogo crea las instancias mediante `clonar()`.
5. Los dispositivos creados se agregan a `CeldaInspeccion`.
6. Se inicia el turno y se calibran los dispositivos que implementan `Calibrable`.
7. Se procesan las piezas mediante los dispositivos registrados.
8. Cada dispositivo delega la evaluación al criterio que tiene asociado.
9. Los resultados se almacenan en `ReporteTurno`.
10. Se muestra el reporte final de inspección.

