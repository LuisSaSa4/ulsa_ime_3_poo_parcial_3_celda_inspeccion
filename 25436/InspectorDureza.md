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

[Inserta aquí tu respuesta]

**Atributos propios de tu clase y para qué sirve cada uno:**

[Inserta aquí tu respuesta]

**Métodos que sobrescribes con `override` y cómo implementaste la regla de inspección:**

[Inserta aquí tu respuesta]

**¿Qué métodos de tu clase son `const` y por qué?**

[Inserta aquí tu respuesta]

**Lo particular de tu clase.** Responde solo lo que corresponda a tu clase:
- `Bascula` o `CalibradorLaser`: ¿cómo modelaste el desfase y qué hace `calibrar()`?
- `SensorTemperatura`: ¿qué significa `final` y por qué tiene sentido en esta clase?
- `ReporteTurno`: ¿qué sobrecargas implementaste (constructores y operadores) y cómo decide `operator==` que dos reportes son iguales?
- `CamaraVision` o `Durometro`: ¿qué tuviste que hacer para que la celda pudiera usar tu clase sin modificarla?

[Inserta aquí tu respuesta]

## 3. Pruebas

**¿Cómo comprobaste que tu clase funciona? ¿Qué piezas del turno te sirvieron para verificarla?**

[Inserta aquí tu respuesta]

## 4. Bitácora

**Dudas que tuviste y cómo las resolviste:**

[Inserta aquí tu respuesta]

**Errores que encontraste y cómo los corregiste:**

[Inserta aquí tu respuesta]
