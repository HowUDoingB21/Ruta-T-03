# ESPECIFICACIONES TÉCNICAS: SUBSISTEMA DE SEPARACIÓN DE ETAPAS Y SECUENCIADOR ELECTRÓNICO
**Proyecto:** Trinity / Misión Meteorum (Vehículo T-03)
**Documento de Referencia:** Arquitectura de "Hot-Staging" y placa secuenciadora analógica basada en temporizadores 555.

---

## 1. CONCEPTO DE OPERACIONES (CONOPS) DE SEPARACIÓN
El vehículo T-03 utiliza un método de separación dinámico impulsado por los propios gases de escape del motor de la segunda etapa. 

* **Interfaz Mecánica:** La primera y segunda etapa están unidas mediante un cople inter-etapas (interstage) acoplado rígidamente a una de las etapas, pero acoplado únicamente por **fricción estática** a la otra. No existen pernos explosivos ni abrazaderas de retención mecánica en esta unión.
* **Mecánica de Separación:** Al recibir la señal de separación, se realiza la ignición del motor de la segunda etapa. La violenta expansión de los gases de escape dentro del cople presuriza la cavidad y empuja físicamente la primera etapa hacia atrás. Una vez vencida la fricción, ambas etapas se separan rápidamente.

[NOTA DE CONTEXTO PARA REDACCIÓN]: Este enfoque simplifica enormemente la mecánica estructural al eliminar mecanismos de liberación complejos, pero introduce un desafío electrónico crítico: en el momento exacto en que el motor se enciende y las etapas se separan, la primera etapa pierde todo contacto físico y eléctrico con la computadora de vuelo principal (Caronte V1), la cual viaja alojada en la segunda etapa.

---

## 2. ARQUITECTURA DE LA COMPUTADORA DE SEPARACIÓN (PRIMERA ETAPA)
Para resolver la pérdida de conexión y garantizar que la primera etapa despliegue su paracaídas de forma autónoma tras caer sin propulsión, se desarrolló una PCB dedicada alimentada por una fuente independiente de 9V.

### 2.1. Gestión de Potencia e Ignición
La señal inicial ("Trigger") proveniente de la computadora principal (Caronte V1) llega a la placa de separación e interactúa inmediatamente con la etapa de potencia:
* **Conmutación de Ignición:** La señal activa un MOSFET de canal N (modelo **IRLB8721PBF**, elegido por su baja resistencia RDS(on) y capacidad de manejo de corriente lógica).
* **Ejecución:** Este MOSFET cierra el circuito de un cerillo eléctrico (e-match) que detona la ignición del motor de la segunda etapa, provocando la separación física instantánea.

### 2.2. Lógica Analógica de Temporización (Red de Temporizadores 555)
Para lograr el despliegue del paracaídas de la primera etapa (mediante el pistón pirotécnico) en el momento adecuado tras la separación, la placa utiliza una cascada lógica de dos circuitos integrados 555.

* **Fase 1: El pulso de memoria (Circuito Off-Delay / U2)**
  Dado que un temporizador de retardo de encendido (On-Delay) requiere una señal continua que ya no existe (porque los cables se rompieron en la separación), la señal inicial de la Caronte V1 se usa como un pulso disparador para un temporizador 555 configurado como *Off-Delay* (Monoestable).
  * *Componentes:* Emplea un capacitor principal de 1000uF (C2_1).
  * *Función:* Al recibir el pulso de milisegundos, este circuito "recuerda" la señal y mantiene su salida en estado ALTO (HIGH) de manera autónoma durante un tiempo $x$ predeterminado, alimentado por la batería local de 9V.

* **Fase 2: La cuenta regresiva de recuperación (Circuito On-Delay / U4)**
  La salida ALTA constante generada por el circuito *Off-Delay* alimenta la entrada de activación del segundo temporizador 555, configurado como *On-Delay*.
  * *Componentes:* Utiliza un capacitor de 1500uF (C2_2).
  * *Función:* Este circuito recibe la señal continua requerida e inicia su cuenta regresiva. Una vez que el temporizador llega a cero (tiempo optimizado para que la primera etapa alcance una velocidad de caída segura), su salida pasa a estado ALTO.

* **Fase 3: Ejecución de Recuperación**
  La salida del temporizador On-Delay activa un segundo MOSFET IRLB8721PBF. Este transistor permite el paso de la corriente desde la batería de 9V hacia la carga pirotécnica del mecanismo de pistón, desplegando exitosamente el paracaídas de la primera etapa de forma 100% autónoma.

[NOTA DE CONTEXTO PARA REDACCIÓN - CRÍTICO]: El uso de temporizadores analógicos 555 en cascada (Off-Delay alimentando a un On-Delay) es una solución de ingeniería de hardware altamente resiliente. Reemplaza la necesidad de colocar un microcontrolador secundario complejo y susceptible a reinicios por caídas de tensión (brownouts) inducidas por el disparo de cargas pirotécnicas. Esta arquitectura garantiza que un simple pulso de la computadora principal se traduzca infaliblemente en la ignición del motor y la posterior recuperación autónoma de la etapa descartada.