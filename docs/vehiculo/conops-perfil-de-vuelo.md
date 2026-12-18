# ESPECIFICACIONES TÉCNICAS: CONCEPTO DE OPERACIONES (CONOPS) Y PERFIL DE VUELO
**Proyecto:** Trinity / Misión Meteorum (Vehículo T-03)
**Documento de Referencia:** Secuencia de eventos de vuelo, cinemática y cronograma de recuperación.

---

## 1. PARÁMETROS DE LANZAMIENTO (T-0)
* **Altitud de la plataforma de lanzamiento:** 1350 m ASL (Above Sea Level / Sobre el nivel del mar).
* **Referencia Altimétrica:** Todos los datos de vuelo subsecuentes se miden en AGL (Above Ground Level / Sobre el nivel del suelo) tomando la plataforma como cota cero (0 m AGL).

---

## 2. LÍNEA DE TIEMPO DEL VUELO (TIMELINE)

### Fase 1: Ascenso Propulsado (Primera Etapa)
* **T+ 0.00 s | Ignición y Despegue**
  Ignición del motor de la primera etapa. El vehículo abandona la plataforma estabilizado pasivamente por las aletas traseras.
* **T+ 4.00 s | Burnout de la Primera Etapa (MECO)**
  Agotamiento del propelente del primer motor. 
  * *Altitud:* 516 m AGL.
  * *Velocidad:* 237 m/s.

### Fase 2: Vuelo Inercial (Coasting) en Configuración Acoplada
* **T+ 4.00 s a T+ 10.00 s | Coasting**
  El vehículo continúa su ascenso impulsado únicamente por la inercia, perdiendo velocidad debido a la gravedad y el arrastre aerodinámico. Esta fase tiene una duración exacta de 6 segundos.
  * *Condiciones al final de la fase (T+ 10.00 s):* Altitud de 1512 m AGL, con una velocidad degradada a 117.52 m/s.

### Fase 3: Evento de Separación Crítica (Hot-Staging)
* **T+ 10.00 s | Secuencia de Separación**
  Este es el momento de mayor carga computacional y secuencial de la misión. Ocurren tres eventos simultáneos dictados por la computadora Caronte V1:
  1. **Ignición de la Segunda Etapa:** El motor superior se enciende ("Hot-Staging"), presurizando el cople inter-etapas y expulsando mecánicamente la primera etapa hacia atrás.
  2. **Activación del Control Activo:** La computadora de vuelo inicia el bucle de control PID sobre los 4 servomotores, ajustando las aletas centrales para contrarrestar la inestabilidad de la segunda etapa (margen de 0.178 cal).
  3. **Inicio del Temporizador de Recuperación (Etapa 1):** El pulso de ignición activa el circuito analógico *Off-Delay/On-Delay* en la placa de separación alojada en la primera etapa, iniciando una cuenta regresiva autónoma de 10 segundos.

### Fase 4: Ascenso Propulsado (Segunda Etapa) y Apogeo de la Primera Etapa
* **T+ 12.56 s | Burnout de la Segunda Etapa (SECO)**
  Agotamiento del propelente del segundo motor tras 2.56 segundos de quema.
  * *Altitud:* 1916 m AGL.
  * *Velocidad:* 217.5 m/s.
* **T+ 1X.XX s | Apogeo de la Primera Etapa**
  La primera etapa, ahora en caída libre e independiente, alcanza su altitud máxima (apogeo) de 1907 m AGL gracias a su inercia remanente, comenzando su descenso balístico.
* **T+ 20.00 s | Despliegue de Recuperación (Primera Etapa)**
  El circuito de temporizadores 555 finaliza su cuenta regresiva de 10 segundos y activa el pistón pirotécnico, desplegando exitosamente el paracaídas de la primera etapa.

### Fase 5: Apogeo y Recuperación (Segunda Etapa)
* **T+ 28.08 s | Apogeo de la Segunda Etapa**
  Tras el *burnout*, la segunda etapa guiada activamente continúa su ascenso inercial hasta alcanzar su altitud máxima.
  * *Apogeo Final (Target):* 3291 m AGL.
* **Despliegue Principal:** Al detectar el cambio de presión/altitud (apogeo) mediante sus sensores inerciales y barométricos, la computadora Caronte V1 detona el mecanismo de pistón de la segunda etapa, liberando la ojiva y el paracaídas principal.

### Fase 6: Descenso y Operaciones en Tierra
* **Modo de Baliza de Recuperación:** Inmediatamente después del despliegue del paracaídas, el software de la Caronte V1 suspende el control de actuación y entra en modo de bajo consumo/baliza.
* **Transmisión:** Comienza a enviar exclusivamente paquetes de telemetría de alta prioridad con sus coordenadas GPS a través del enlace RF (LoRa).
* **Señal Acústica:** Se activa el *buzzer* integrado en la PCB, emitiendo pulsos sonoros de alta intensidad para facilitar la localización visual y auditiva por parte del equipo de recuperación una vez que el vehículo toca tierra.

[NOTA DE CONTEXTO PARA REDACCIÓN]: Esta secuencia de vuelo ilustra el grado de automatización del proyecto. El periodo transcurrido entre el T+ 10s y el T+ 13s requiere sincronización perfecta entre la electrónica analógica (555), la computadora digital (Caronte V1), la aerodinámica activa y la propulsión de estado sólido, validando la solidez de la arquitectura del sistema embebido y la mecánica de "hot-staging".