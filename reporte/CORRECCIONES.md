# Correcciones al reporte

Cambios hechos después de la entrega del 17 de mayo de 2026, al comparar el reporte con los datos del repositorio. La versión anterior se conserva en la etiqueta `reporte-original`.

## Corregido

| Dato | Antes | Ahora | Fuente |
|---|---|---|---|
| Apogeo, Trinity 6-DOF | 3,291 m | 3,423 m | `datos/simulacion/trinity-6dof.csv` |
| Apogeo, OpenRocket | 3,318 m | 3,291 m | `datos/simulacion/openrocket.csv` |
| Comparación de apogeos | "98.6 %" y −0.81 % | +4.0 % | Ambos archivos |
| Mach máximo, Trinity 6-DOF | 1.124 | 0.736 | `datos/simulacion/trinity-6dof.csv` |
| Mach máximo, OpenRocket | 1.108 | 0.715 | `datos/simulacion/openrocket.csv` |
| Inclinación máxima | 2.14° | 0.27° | `datos/simulacion/trinity-6dof.csv` |

- Las tablas de telemetría y de comparación del capítulo 4 se generaron de nuevo a partir de los archivos.
- Se retiró la explicación de un pico de cabeceo en t = 1.5 s y de su convergencia, porque ese evento no aparece en los datos.
- Las conclusiones ya no afirman que la simulación valida el control activo. En la corrida disponible, el control estaba deshabilitado durante el quemado de la segunda etapa porque el PID aún no se había calibrado.
- Se agregaron los resultados de 40 vuelos simulados con perturbaciones y con el PID calibrado después de la entrega (capítulos 4 y 5). Las ganancias iniciales se conservan en el capítulo 3.
- El bloqueo de encendido a 20° se describe ahora como previsto, no como implementado. El capítulo 5 lo atribuía a una función `checkArm()` que no existe en el firmware publicado.
- Se corrigieron 19 errores de compilación en LaTeX.

## Pendiente de revisar

- **Deflexión de 7.85°:** el análisis la obtiene a 350 m/s, donde termina. La tabla de atenuación y la respuesta a la pregunta específica a la asignan a Mach 1.2 (403.7 m/s).
- **Límite de deflexión:** el reporte describe una tabla que varía con la velocidad. El firmware usa un límite fijo de 15°. La tabla aerodinámica del T-03 está en la rama `fix/pid-axis-mapping`, aún sin integrar.
- **Coeficientes aerodinámicos:** la tabla del capítulo 4 llega a Mach 1.5 y el capítulo 3 menciona Mach 2.0. Los datos de CFD de la segunda etapa llegan a 340 m/s, cerca de Mach 1.
- **Curva de empuje:** la figura atribuida a la segunda etapa, con 4.00 s de quemado, corresponde al motor de la primera. El archivo de la segunda etapa indica 2.7 s.
- **Fuerza con 10° de deflexión:** el reporte asigna 68.2 N a 217.5 m/s y el análisis de los canards la asigna a 236.6 m/s.
- **Curva de atenuación:** la gráfica mantiene 35° hasta unos 150 m/s, pero el texto indica que la reducción empieza a 68.4 m/s.
- **Altitud del sitio de lanzamiento:** el reporte usa 1,350 m y la simulación de Trinity usa 1,580 m.
- **Temporizador NE555:** el reporte indica un segundo retardo de 9.24 s. Una nota de trabajo anterior indicaba 9.02 s.
