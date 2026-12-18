# ESPECIFICACIONES TÉCNICAS: SUBSISTEMA DE RECUPERACIÓN (DESPLIEGUE DE PARACAÍDAS)
**Proyecto:** Trinity / Misión Meteorum (Vehículo T-03)
**Documento de Referencia:** Diseño y cinemática del mecanismo de pistón pirotécnico lineal.

---

## 1. DESCRIPCIÓN GENERAL DEL SUBSISTEMA
Esta sección detalla el mecanismo responsable de la expulsión de las cargas de recuperación (paracaídas) del vehículo T-03. Es imperativo destacar que el alcance funcional de este sistema se limita única y exclusivamente al despliegue de los paracaídas; la separación de las etapas del cohete es gestionada por un mecanismo electromecánico independiente.

* **Arquitectura del sistema:** Actuador lineal basado en un pistón pirotécnico guiado.
* **Distribución en el vehículo:** El diseño contempla la integración de dos (2) módulos idénticos e independientes: uno alojado en la primera etapa y otro en la segunda etapa.
* **Método de retención de la ojiva/cubierta:** Acoplamiento mecánico por fricción (sin sujetadores rígidos).

---

## 2. ANÁLISIS ESTRUCTURAL Y COMPONENTES (SECCIÓN TRANSVERSAL Y CAD)
Con base en los modelos tridimensionales, el ensamblaje del mecanismo de eyección se compone de los siguientes elementos críticos:

1. **Cilindro de Presión Central:** Un tubo central (de cobre) que funge como la cámara de expansión de gases y guía primaria del émbolo.
2. **Cámara Pirotécnica:** Un inserto interno con o-rings alojado en la base del cilindro central, diseñado para contener la carga de pólvora negra o el compuesto generador de gas.
3. **Guías Lineales Paralelas:** Dos varillas o ejes cilíndricos paralelos flanquean el tubo de presión central.
4. **Sistema de Rodamientos Lineales:** El cabezal móvil del pistón está acoplado a las varillas guía mediante rodamientos lineales.
5. **Placas Estructurales (Bulkheads):** Discos de retención estructural que mantienen la alineación concéntrica y paralela de las guías y el tubo central, fijados al fuselaje interno del cohete.

[NOTA DE CONTEXTO PARA REDACCIÓN]: La inclusión de dos varillas guía con rodamientos lineales es una decisión de diseño crítica. En los sistemas de expulsión tradicionales, un pistón central único puede sufrir de acuñamiento (binding) o atasco por fricción asimétrica cuando los gases de la carga pirotécnica se expanden violentamente. Las guías lineales absorben cualquier momento flector o carga asimétrica, garantizando un recorrido puramente axial y reduciendo el riesgo de un fallo de despliegue a cero.

---

## 3. CINEMÁTICA Y SECUENCIA DE OPERACIÓN
El despliegue del paracaídas sigue una cadena de eventos determinista, iniciada por la computadora de vuelo (Caronte V1) al detectar el apogeo o la altitud de despliegue designada.

1. **Ignición:** La electrónica envía una corriente al iniciador, detonando la carga pirotécnica en la cámara interna.
2. **Expansión y Actuación:** La rápida generación de gases presuriza el tubo central, empujando el cabezal del pistón violentamente hacia la parte superior del cohete. El movimiento se mantiene perfectamente ortogonal gracias a los rodamientos lineales en los ejes paralelos.
3. **Compresión de la Carga Útil:** El cabezal del pistón en ascenso impacta la base del paracaídas (que se encuentra empacado en el volumen superior del fuselaje) y lo empuja como un bloque sólido.
4. **Eyección por Fricción:** El paracaídas es forzado contra la base de la ojiva (Nose Cone). Dado que la ojiva está acoplada al fuselaje únicamente mediante tolerancias de fricción, la fuerza neumática transmitida a través del pistón y el paracaídas supera fácilmente la fricción estática, expulsando la ojiva y liberando el paracaídas en la corriente de aire.

[NOTA DE CONTEXTO PARA REDACCIÓN]: Este método de "pistón cerrado" evita que los gases calientes y corrosivos de la carga pirotécnica entren en contacto directo con el nylon o kevlar del paracaídas. Esto elimina la necesidad de utilizar grandes cantidades de guata protectora ignífuga (recovery wadding), ahorrando masa, volumen interno y simplificando la logística de preparación en la plataforma de lanzamiento.