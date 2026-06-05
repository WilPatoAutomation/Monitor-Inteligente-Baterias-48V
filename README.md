\# Sistema IoT de Monitoreo Predictivo - Banco de Baterías 48V 🔋



\## Descripción del Proyecto



Sistema IoT basado en ESP32 para el monitoreo predictivo de un banco de baterías de respaldo de 48V utilizado en nodos de telecomunicaciones.



El sistema permite medir variables críticas como voltaje, temperatura y estado de carga (SOC), enviando datos mediante MQTT para su visualización en tiempo real.



\## Tecnologías Utilizadas



\- ESP32 DevKit

\- Wokwi Simulator

\- Sensor DS18B20

\- MQTT HiveMQ

\- Node-RED

\- SQLite

\- Grafana



\## Arquitectura del Sistema



ESP32 → MQTT → Node-RED → SQLite → Grafana



\## Funciones Principales



✔ Monitoreo de voltaje del banco de baterías  

✔ Medición de temperatura  

✔ Cálculo del SOC  

✔ Alarmas predictivas  

✔ Registro histórico SQLite  

✔ Dashboard industrial en Grafana  



\## Rangos de Operación



Voltaje:



\- Óptimo: >= 48V

\- Alerta: 42V - 47.9V

\- Crítico: < 42V



Temperatura:



\- Normal: 15°C - 28°C

\- Precaución: 29°C - 39°C

\- Crítico: >= 40°C





\## Estructura del Proyecto



ESP32\_Wokwi:

Código fuente ESP32 y simulación



Node\_RED:

Flujos del dashboard y comunicación MQTT



Grafana:

Dashboard de monitoreo industrial





\## Autor



Proyecto desarrollado como implementación de Industria 4.0 aplicando IoT, análisis de datos y mantenimiento predictivo.

