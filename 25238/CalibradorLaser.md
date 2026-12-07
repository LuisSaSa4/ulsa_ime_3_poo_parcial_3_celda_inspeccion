# Documentación de la clase: [Inserta aquí el nombre de tu clase]

> Copia este archivo como `docs/<matrícula>/<Clase>.md` (por ejemplo, `docs/0123456/Bascula.md`) y llena tu copia. No modifiques la plantilla.

**Documentación elaborada por:** Daniel Gerardo Guerra Rodriguez
**Matrícula:** 25238
**Integrante:** 4

## 1. Propósito

**¿Qué representa tu clase y qué revisa o registra de cada pieza?**

Un aparato que simula un calibrador laser en un sistema de control. en el que evalua la pieza dependiendo de lo que criteri

**¿Quién usa tu clase y para qué?**

la clase celda de inspeccion porqe que esta utiliza todos los dispositivos para asi verificar que la pieza contenga las especificaciones definidas junto con las clases de datosTurno y reporteTurno y en su clonacion para obtener copias de la maquina que tengan una identificacion distinta a la original

## 2. Decisiones de diseño

**¿De qué clase o clases hereda tu clase y por qué?** (Si es `ReporteTurno`, explica por qué no hereda de `Dispositivo`.)

dispositivo: por que es un tipo derivado de dispositivo de inspeccion que necesita usar muchas de sus funciones ya especificadas

Calibrable: el dispositivo preenta un desfase que necesita ser corregido

**Atributos propios de tu clase y para qué sirve cada uno:**

std::unique_ptr<CriterioInspeccion> criterio_; almacena el criterio que debe utilizar para identificar defectois

**Métodos que sobrescribes con `override` y cómo implementaste la regla de inspección:**

bool inspeccionar(const Pieza& pieza) const override;revisa que el largo de la pieza se encuenttre dentro de un limite aceptable

const std::string& descripcion() const override; devuelve el nombre de la maquina

bool calibrar() override; elimina el desfase presente en la maquina

std::unique_ptr<Dispositivo> clonar(const std::string& nuevoId) const override; genera un clon de la maquina


**¿Qué métodos de tu clase son `const` y por qué?**

bool inspeccionar(const Pieza& pieza) const override;  el verdadero o falso que devuelve no se debe modificar

const std::string& descripcion() const override; no se puede cambiar el nombre de la maquina

std::unique_ptr<Dispositivo> clonar(const std::string& nuevoId) const override; los clones siempre deben, en si, tener las mismas funciones que el prototipo

**Lo particular de tu clase.** Responde solo lo que corresponda a tu clase:
- `Bascula` o `CalibradorLaser`: ¿cómo modelaste el desfase y qué hace `calibrar()`?
- `SensorTemperatura`: ¿qué significa `final` y por qué tiene sentido en esta clase?
- `ReporteTurno`: ¿qué sobrecargas implementaste (constructores y operadores) y cómo decide `operator==` que dos reportes son iguales?
- `CamaraVision` o `Durometro`: ¿qué tuviste que hacer para que la celda pudiera usar tu clase sin modificarla?

el desfase es una variable privada que no se puede modificar al menos que lo haga la funcion, calibrar() arregla el desfase y devuelve true cuando lo haga, luego a traves del uo de delegacion de Criterios de inspeccion obtiene std::make_unique<CriterioLongitud>() almacenado en una mariable criterio_, la cual utiliza para asi realizar la inspeccion 

## 3. Pruebas

**¿Cómo comprobaste que tu clase funciona? ¿Qué piezas del turno te sirvieron para verificarla?**

al compilar y verificar los resultados de la terminal por ejemplo:

Pieza P-05::Dispositivo L-01 (Calibrador Laser): Rechazada (largo de 50.7)
Pieza P-03::Dispositivo L-01 (Calibrador Laser): Aceptada  (largo de 50.1)

## 4. Bitácora

**Dudas que tuviste y cómo las resolviste:**

EN donde implementar la delegacion?
crear un nuevo archivo que se encargue de eso

**Errores que encontraste y cómo los corregiste:**

[Inserta aquí tu respuesta]

## 5. Modificaciones del proyecto semestral:

**¿Cómo se implementasto el patrón de Prototipo en la clase?**

a traves del std::unique_ptr<Dispositivo> clonar(const std::string& nuevoId) const override, el cual crea una copia del dispositivo con un ID distinto al original (esta funcion puede devolver la nueva instancia), todo esto utilizando un constructor nuevo para almacenar la copia

**¿Qué responsabilidad delega la clase y a qué objeto?**

delega la evaluacion de longitud, de la clase CriterioInspeccion a traves de std::make_unique<CriterioLongitud>(), cambiando la forma en que inspeccion realiza la deteccion, ya no lo realiza de forma directa, sino, se realiza a traves de criterioInspeccion

**¿Por qué decidiste utilizar la delegación?**
para "deslindar" a la propia maquina de hacer el trabajo, ademas de mantener un mejor orden

**¿Por que?**
facilitar el encapsulamiento, mantener un mayor orden en el codigo y declarar funciones antes de implementar para facilitar verificarlas