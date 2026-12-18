# ANÁLISIS GEOMÉTRICO Y CONFIGURACIÓN MECÁNICA DEL MÓDULO DE ACTUACIÓN
**Proyecto:** Trinity / Misión Meteorum (Vehículo T-03)
**Documento de Referencia:** Especificaciones de diseño del subsistema de control aerodinámico activo.

---

## 1. GEOMETRÍA DE LA BASE ESTRUCTURAL
Esta sección define las dimensiones del cuerpo central que aloja los componentes mecánicos, el cual debe montarse de forma concéntrica en la sección de control de la segunda etapa.

* **Diámetro exterior de la base:** 111 mm
* **Altura total del módulo:** 50 mm
* **Diámetro del agujero central:** 61 mm

[NOTA DE CONTEXTO PARA REDACCIÓN]: El diseño con un vacío cilíndrico central de 61 mm está dictado por la arquitectura coaxial del vehículo. Este espacio libre permite el paso e integración del motor de la segunda etapa a través del centro del módulo de control, optimizando el empaquetado del volumen interno y manteniendo la simetría de masa del cohete sin interferir con el sistema de propulsión.

---

## 2. ALOJAMIENTO DE RODAMIENTOS Y CONFIGURACIÓN DE CARGA
Para garantizar la rotación suave de los ejes de las aletas bajo cargas aerodinámicas complejas, la base cuenta con cuatro cavidades impresas con geometrías de precisión.

* **Configuración de cavidades:** 4 alojamientos independientes orientados radialmente.
* **Geometría interna:** Cada cavidad dispone de dos agujeros concéntricos escalonados (diferente diámetro a diferente profundidad) para el asiento concéntrico de los rodamientos.
* **Rodamiento exterior (principal):** Balero radial de bolas de 32 mm (Diámetro Exterior) × 20 mm (Diámetro Interior) × 7 mm (Espesor).
* **Rodamiento interior (soporte):** Balero radial de bolas de 22 mm (Diámetro Exterior) × 8 mm (Diámetro Interior) × 7 mm (Espesor).

[NOTA DE CONTEXTO PARA REDACCIÓN]: El uso de dos rodamientos concéntricos de diámetros escalonados por cada aleta crea un sistema de soporte doble que mitiga el momento flector inducido por las fuerzas de sustentación y arrastre (cantilever loads) sobre la superficie de la aleta. Esta disposición distribuye las cargas radiales y axiales, eliminando el juego mecánico u holgura angular en el eje de rotación, lo cual es crítico para evitar el fenómeno de *flutter* (vibración aeroelástica destructiva) durante el ascenso.

---

## 3. ESPECIFICACIONES DE FABRICACIÓN Y ENSAMBLE ESTRUCTURAL
* **Arquitectura de la carcasa:** Dividida en dos partes principales, apiladas axialmente una sobre la otra para encapsular los componentes internos.
* **Método de fabricación:** Impresión 3D por deposición de filamento fundido (FFF).
* **Material:** PETG (Polietileno Tereftalato de Glicol).
* **Método de unión mecánica:** Insertos roscados metálicos M3, fijados por calor en la estructura plástica.

[NOTA DE CONTEXTO PARA REDACCIÓN]: La selección de PETG proporciona un equilibrio óptimo entre resistencia al impacto, tenacidad y resistencia térmica frente a los esfuerzos generados durante el vuelo, superando las limitaciones de fragilidad del PLA. Debido a la naturaleza anisotrópica de la impresión 3D, la unión de las caras apiladas mediante insertos roscados M3 garantiza que las fuerzas de tensión no deslaminen las capas del componente, distribuyendo la carga de apriete de los tornillos sobre el polímero de manera uniforme.

---

## 4. CADENA DE TRANSMISIÓN CINEMÁTICA Y DINÁMICA DE ACTUACIÓN
Detalles del hardware responsable de transferir la potencia mecánica desde los actuadores hasta las superficies de control aerodinámico.

* **Brazo de palanca (Manivela del eje):** 25 mm (distancia desde el centro del eje de la aleta hasta el punto de articulación de la varilla).
* **Varillas de empuje (Pushrods):** Varillas roscadas de acero M3 con una longitud axial de 30 cm (300 mm).
* **Terminales de articulación:** Cojinetes de rótula (Rod-end bearings) con rosca interna M3 en ambos extremos de cada varilla.
* **Actuadores principales:** 4 servomotores independientes de alta gama con un torque estático de 25 kg·cm.

[NOTA DE CONTEXTO PARA REDACCIÓN]: Un brazo de palanca de 25 mm determina la relación de transmisión cinemática entre el desplazamiento de la varilla y la deflexión angular de la aleta. Al emplear servomotores dedicados de 25 kg·cm para cada canal, el sistema posee la fuerza necesaria para vencer el momento de charnela (hinge moment) generado por el flujo de aire transónico a alta velocidad. Las rótulas M3 eliminan el juego muerto (backlash) en las uniones, permitiendo que las correcciones milimétricas calculadas por la computadora de vuelo se traduzcan instantáneamente en cambios del ángulo de ataque de las aletas.

## 5. FUNCIONAMIENTO MECÁNICO DEL ENSAMBLE
Esta sección detalla el flujo de transferencia de energía mecánica, desde la señal de control electrónica hasta la alteración del perfil aerodinámico del vehículo.

### 5.1. Secuencia de Actuación
El mecanismo opera bajo un principio de conversión de movimiento rotatorio a lineal y viceversa, estructurado en las siguientes fases:

1. **Generación de Torque Inicial:** La computadora de vuelo envía una señal de corrección a los servomotores independientes. El servo aplica su torque nominal (hasta 25 kg·cm) para rotar su brazo o polea acoplada.
2. **Transmisión Lineal (Push/Pull):** Este movimiento rotatorio inicial se transforma en un desplazamiento lineal ascendente o descendente a través de la varilla roscada M3 de 30 cm. Las rótulas (*rod-end bearings*) en ambos extremos son cruciales aquí: permiten que la varilla empuje o jale sin someterse a esfuerzos de flexión lateral, adaptándose a los sutiles cambios de ángulo durante el recorrido.
3. **Conversión a Rotación del Eje:** El extremo superior de la varilla, conectado mediante la rótula superior, ejerce fuerza sobre el brazo de palanca de 25 mm. Al ser empujado o jalado, este brazo de palanca obliga al eje principal de la aleta a rotar.
4. **Soporte de Cargas Aerodinámicas:** A medida que la aleta gira para cambiar su Ángulo de Ataque (AoA), el flujo de aire transónico genera severas fuerzas de resistencia y sustentación que intentan doblar o arrancar la aleta. Es aquí donde intervienen los rodamientos concéntricos: el balero principal (exterior) de 32 mm y el balero de soporte (interior) de 22 mm encapsulan el eje, absorbiendo todo el momento flector. 

[NOTA DE CONTEXTO PARA REDACCIÓN - CRÍTICO]: El éxito de este funcionamiento mecánico radica en el aislamiento de las fuerzas. Los servomotores y las frágiles varillas de 30 cm solo se encargan de manejar el esfuerzo de rotación (vencer el momento de charnela). Por otro lado, la robusta base de PETG junto con el sistema de rodamientos dobles se encargan de soportar el 100% de las destructivas cargas estructurales (cantilever) impuestas por la aerodinámica. Sin esta división de trabajo mecánico, los servos o las varillas colapsarían instantáneamente bajo la presión aerodinámica a Mach > 0.5.