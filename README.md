# T-03 · Misión Meteorum

Diseño y simulación de un cohete experimental de dos etapas con control activo por aletas canard. Proyecto integrador del equipo **Orbital Dynamics**, Ingeniería Aeroespacial, Universidad Marista de Guadalajara (2026).

<p align="center">
  <img src="reporte/imagenes/render_t03_completo.png" alt="Render del cohete T-03 completo" width="620">
</p>

> **Estado:** diseño simulado. El vehículo no ha volado. La manufactura del motor se suspendió por restricciones de seguridad de la universidad; la electrónica se fabricó y se probó en tierra.

**English summary:** T-03 is a student-designed two-stage experimental rocket with active canard control. This repository gathers its design documents, CFD and flight simulation data, electronics schematics and report. The flight computer firmware, ground station, 6-DOF simulator and engineering tools were developed for the project and are linked as submodules. The vehicle has been simulated but not flown. Bogar Gallegos designed the vehicle, electronics, firmware and software, and ran the simulations. Manufacturing, visual detection and the propulsion report were the work of other team members.

## Mi participación

Soy Bogar Gallegos y desarrollé el proyecto, con excepción de la manufactura, la detección visual y el reporte de propulsión, que estuvieron a cargo de otros integrantes del equipo. Mi trabajo incluyó:

- Diseño del vehículo, del módulo de actuación y de los sistemas de separación y recuperación.
- Electrónica y firmware de la computadora de vuelo Caronte V1, y su estación terrena.
- Simulador de vuelo Trinity 6-DOF y herramientas SimSweep, Aero-analysis y PlyPlanner.
- Análisis aerodinámico con CFD y simulaciones de vuelo.

## El problema

Al separarse de la primera etapa, la segunda queda con un margen estático de solo **0.178 calibres**, muy por debajo del mínimo de 1 calibre que el proyecto toma como referencia. Aumentar el tamaño de las aletas la estabilizaría, pero añadiría resistencia y reduciría el apogeo. El T-03 propone otra solución: cuatro aletas canard móviles que corrigen la actitud durante el vuelo.

## Resultados de simulación

El vuelo se simuló con dos herramientas independientes: OpenRocket y Trinity 6-DOF, el simulador propio del proyecto.

| | OpenRocket | Trinity 6-DOF | Diferencia |
|---|---:|---:|---:|
| Apogeo sobre el terreno | 3,291 m | 3,423 m | +4.0 % |
| Velocidad máxima | 237 m/s | 245 m/s | +3.1 % |
| Mach máximo | 0.72 | 0.74 | +2.9 % |
| Tiempo al apogeo | 28.0 s | 27.9 s | −0.3 % |

<p align="center">
  <img src="reporte/imagenes/grafica_comparativa_openrocket.png" alt="Altitud contra tiempo en Trinity 6-DOF y OpenRocket" width="620">
</p>

Valores calculados a partir de [`openrocket.csv`](datos/simulacion/openrocket.csv) y [`trinity-6dof.csv`](datos/simulacion/trinity-6dof.csv).

**Sobre el arrastre:** esta corrida de Trinity usó un coeficiente de arrastre fijo de 0.45, no las tablas de CFD. Con las tablas, el apogeo baja a unos 2,480 m. La cercanía con OpenRocket, por lo tanto, no valida los datos de CFD.

### Control activo

El vuelo de la tabla anterior se simuló con el control deshabilitado. Después se calibró el PID y se simularon 40 vuelos con viento de hasta 8 m/s, ráfagas, perturbaciones en la separación, aletas desalineadas y ruido en los sensores. El objetivo era mantener la inclinación por debajo de 5° al final del quemado de la segunda etapa:

| | Vuelos por debajo de 5° | Peor caso |
|---|---:|---:|
| Sin control | 2 de 40 | 44.6° |
| Con el PID calibrado | 34 de 40 | 7.9° |

Ganancias: 14 / 0 / 4 en cabeceo y guiñada, y 200 / 200 / 30 en alabeo (Kp / Ki / Kd). Estas pruebas se hicieron en un banco de simulación basado en los modelos de Trinity 6-DOF, al que se le agregó viento.

**Límite de los canards:** a mayor velocidad, mayor es la carga sobre los servos. Según el análisis, la deflexión máxima debería bajar de 35° a unos 8° al llegar a 350 m/s. El cálculo está en el [análisis de autoridad aerodinámica](docs/vehiculo/autoridad-aerodinamica-canards.txt).

## El vehículo

| | Completo | Segunda etapa |
|---|---:|---:|
| Longitud | 280 cm | 180 cm |
| Diámetro externo | 11.5 cm | 11.5 cm |
| Masa inicial | 13.46 kg | 5.59 kg |
| Margen estático | 1.71 cal | 0.178 cal |
| Impulso total del motor | 3,470 N·s (etapa 1) | 726 N·s |

El fuselaje es de fibra de carbono y la nariz de fibra de vidrio, para no bloquear la telemetría ni el GPS.

### Secuencia de vuelo

| Tiempo | Evento |
|---:|---|
| 0 s | Despegue |
| 4 s | Fin de quemado de la primera etapa |
| 10 s | Separación, encendido de la segunda etapa e inicio del control activo |
| 12.6 s | Fin de quemado de la segunda etapa |
| 20 s | Paracaídas de la primera etapa |
| 28 s | Apogeo y paracaídas de la segunda etapa |

Tiempos nominales del [perfil de vuelo](docs/vehiculo/conops-perfil-de-vuelo.md).

## Subsistemas

| Computadora de vuelo | Secuenciador de separación | Módulo de actuación |
|:---:|:---:|:---:|
| <img src="reporte/imagenes/foto_caronte_v1_pcb.png" alt="Tarjeta Caronte V1 en una mano" width="250"> | <img src="reporte/imagenes/foto_circuito_ne555.png" alt="Tarjeta circular del secuenciador NE555" width="250"> | <img src="reporte/imagenes/render_modulo_actuacion.png" alt="Render del módulo que mueve los canards" width="250"> |

- **Computadora de vuelo Caronte V1:** STM32F405 con dos sensores inerciales, barómetro, GPS y telemetría LoRa. Estima la actitud con un filtro de Kalman extendido de 9 estados y controla los canards con un PID a 100 Hz.
- **Separación de etapas:** un circuito analógico con temporizadores NE555 recupera la primera etapa sin depender de la computadora de vuelo.
- **Módulo de actuación:** cuatro servos de 25 kg·cm, uno por canard.
- **Motor:** el revestimiento interno se fabricó en fibra de carbono con infusión al vacío (VARTM).
- **Seguimiento por visión:** módulo complementario, probado en PC con video pregrabado, que detecta y sigue aeronaves con YOLOv8n y ByteTrack.

## Software del proyecto

| Repositorio | Función |
|---|---|
| [Caronte-V1](https://github.com/HowUDoingB21/Caronte-V1) | Firmware de la computadora de vuelo |
| [Caronte-GS](https://github.com/HowUDoingB21/Caronte-GS) | Estación terrena |
| [trinity-6dof-simulator](https://github.com/HowUDoingB21/trinity-6dof-simulator) | Simulador de vuelo de seis grados de libertad |
| [SimSweep](https://github.com/HowUDoingB21/SimSweep) | Barridos CFD automáticos en SimScale |
| [Aero-analysis](https://github.com/HowUDoingB21/Aero-analysis) | Ajuste de coeficientes aerodinámicos a partir de CFD |
| [PlyPlanner](https://github.com/HowUDoingB21/PlyPlanner) | Planes de corte de fibra de carbono |

```mermaid
flowchart LR
    SS[SimSweep] -->|datos CFD| AA[Aero-analysis]
    SS -->|datos CFD| T6
    AA -->|coeficientes| T6[Trinity 6-DOF]
    AA -->|coeficientes| CV[Caronte V1]
    CV -->|telemetría LoRa| GS[Caronte GS]
```

## Estructura del repositorio

```
docs/
  vehiculo/       Especificaciones, perfil de vuelo y análisis de los canards
  subsistemas/    Actuación, separación, recuperación, propulsión y manufactura
  software/       Arquitectura de cada herramienta y seguimiento por visión
  gestion/        Planteamiento, marco normativo y estrategia de validación
datos/
  simulacion/     Vuelos en OpenRocket y Trinity 6-DOF
  aerodinamica/   Barridos CFD y coeficientes
  motores/        Curvas de empuje (.eng)
  manufactura/    Plan de corte de fibra
hardware/         Esquemáticos de las tarjetas
reporte/          Reporte completo en LaTeX
software/         Repositorios enlazados como submódulos
```

## Uso

Clonar el proyecto junto con su software:

```bash
git clone --recurse-submodules https://github.com/HowUDoingB21/Ruta-T-03.git
```

Compilar el reporte:

```bash
cd reporte
latexmk -pdf -interaction=nonstopmode main.tex
```

## Limitaciones

- No hay datos de vuelo. Todos los resultados de desempeño provienen de simulación.
- En ambas simulaciones el vehículo se queda cerca de Mach 0.7, por lo que el comportamiento transónico y supersónico no está validado en vuelo simulado.
- El arrastre está por revisar. A 0° de ángulo de ataque, el CFD da un coeficiente de 1.23 para el cohete completo, contra cerca de 0.62 estimado a partir del vuelo en OpenRocket.
- El control activo solo se ha probado en simulación, no en hardware ni en vuelo. En 6 de los 40 vuelos simulados con perturbaciones, la inclinación superó el objetivo de 5°.
- La inercia de la segunda etapa está por verificar en CAD: el valor usado (11.38 kg·m²) parece alto para sus dimensiones. Los 6 vuelos que superaron los 5° son casos con una inercia real de 1.5 kg·m².
- El bloqueo que debe impedir el encendido de la segunda etapa si el cohete se inclina más de 20° está previsto, pero aún no implementado en el firmware.
- Las ganancias calibradas y la tabla aerodinámica del T-03 están en la rama [`fix/pid-axis-mapping`](https://github.com/HowUDoingB21/Caronte-V1/tree/fix/pid-axis-mapping) de Caronte V1, aún sin integrar en la versión principal del firmware.
- El reporte se corrigió después de su entrega. Los cambios y los puntos pendientes están en [CORRECCIONES.md](reporte/CORRECCIONES.md).

## Trabajo futuro

- Implementar y probar el bloqueo de encendido por inclinación.
- Verificar en banco la dirección de las aletas y el recorrido de los servos con el PID calibrado.
- Incorporar un modelo de viento a Trinity 6-DOF.
- Ajustar las ganancias del PID según la velocidad.
- Cambiar los ángulos de Euler del filtro de Kalman por cuaterniones.
- Realizar la prueba estática de separación descrita en la [estrategia de validación](docs/gestion/estrategia-de-validacion.txt).

---

**Seguridad:** este repositorio documenta un proyecto académico. La cohetería experimental exige permisos, supervisión y personal capacitado. Consulta el [marco normativo](docs/gestion/marco-normativo.txt).
