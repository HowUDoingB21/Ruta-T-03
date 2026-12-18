# ESPECIFICACIONES TÉCNICAS: MISIÓN METEORUM (VEHÍCULO T-03)
**Proyecto:** Trinity
**Documento de Referencia:** Diseño geométrico, másico y aerodinámico del cohete demostrador de doble etapa.

---

## 1. CONFIGURACIÓN COMPLETA (ETAPAS 1 Y 2 ENSAMBLADAS)
Esta sección describe los parámetros físicos y aerodinámicos del vehículo en la plataforma de lanzamiento y durante el ascenso inicial (antes de la separación).

* **Longitud total:** 280 cm
* **Diámetro externo del fuselaje:** 11.5 cm
* **Diámetro interno del fuselaje:** 11.1 cm
* **Masa total (al despegue):** 13,457 g
* **Centro de Gravedad (CG):** 193 cm (medido desde la punta de la nariz)
* **Centro de Presión (CP):** 212 cm (medido desde la punta de la nariz)
* **Margen de Estabilidad:** 1.71 calibres
* **Material del fuselaje:** Fibra de carbono Bi-Axial

[NOTA DE CONTEXTO PARA REDACCIÓN]: El margen de estabilidad de 1.71 calibres indica un vuelo inicial inherentemente estable y seguro durante el impulso de la primera etapa, permitiendo que el vehículo gane velocidad y altitud sin depender críticamente de correcciones activas agresivas en los primeros instantes del vuelo.

---

## 2. SISTEMA DE NARIZ (NOSE CONE)
* **Geometría:** Ojival
* **Longitud:** 46 cm (Nota: Esta dimensión ya está contemplada en la longitud total de las etapas).
* **Diámetro de la base:** 11.5 cm
* **Material:** Fibra de vidrio

[NOTA DE CONTEXTO PARA REDACCIÓN]: Se utiliza fibra de vidrio en la nariz en lugar de fibra de carbono para garantizar la permeabilidad a las ondas de radio (RF transparent), lo cual es crítico para los sistemas de telemetría, transmisión de datos del controlador Caronte V1 y recepción GPS.

---

## 3. CONJUNTO DE ALETAS TRASERAS (PRIMERA ETAPA)
Aletas fijas encargadas de la estabilización pasiva durante la quema de la primera etapa.

* **Posición:** El borde de salida de las aletas coincide con el borde de salida inferior del fuselaje de la primera etapa.
* **Cuerda de raíz:** 25 cm
* **Cuerda de punta:** 7 cm
* **Semienvergadura (Altura de la aleta):** 12.3 cm
* **Ángulo de flechado (Sweep angle):** 49.7°
* **Espesor:** 6 mm

---

## 4. CONFIGURACIÓN INDEPENDIENTE (SEGUNDA ETAPA)
Esta sección describe los parámetros de la segunda etapa una vez que el mecanismo de separación se ha activado y la primera etapa ha sido descartada.

* **Longitud:** 180 cm
* **Diámetro externo del fuselaje:** 11.5 cm
* **Diámetro interno del fuselaje:** 11.1 cm
* **Masa total:** 5,587 g
* **Centro de Gravedad (CG):** 121 cm (medido desde la punta de la nariz)
* **Centro de Presión (CP):** 123 cm (medido desde la punta de la nariz)
* **Margen de Estabilidad:** 0.178 calibres
* **Material del fuselaje:** Fibra de carbono Bi-Axial

[NOTA DE CONTEXTO PARA REDACCIÓN - CRÍTICO]: El margen de estabilidad pasiva de la segunda etapa cae drásticamente a 0.178 calibres. En cohetería tradicional, un margen menor a 1.0 calibre se considera marginalmente estable o inestable. Este parámetro es la justificación principal de la tesis: demuestra la necesidad absoluta e imperativa del **sistema de control aerodinámico activo** desarrollado internamente para mantener la orientación y alcanzar el apogeo proyectado de 3 km.

---

## 5. CONJUNTO DE ALETAS CENTRALES (SEGUNDA ETAPA / CONTROL ACTIVO)
Aletas acopladas a la segunda etapa. 

* **Posición:** El borde de salida coincide con el borde de salida del fuselaje de la segunda etapa.
* **Cuerda de raíz:** 15 cm
* **Cuerda de punta:** 6 cm
* **Semienvergadura (Altura de la aleta):** 7.4 cm
* **Ángulo de flechado:** 39°
* **Espesor:** 5 mm
* **Perfil Alar:** NACA 0008
* **Material:** Fibra de carbono Bi-Axial

[NOTA DE CONTEXTO PARA REDACCIÓN]: A diferencia de las aletas de la primera etapa, estas cuentan con un perfil aerodinámico simétrico (NACA 0008). Este perfil minimiza la resistencia de onda a altas velocidades y proporciona un flujo predecible para las superficies de control móviles, permitiendo que el software de estabilización calcule los coeficientes aerodinámicos de manera precisa.