# Control de un horno industrial con NI USB-6008

Aplicación de escritorio en **C++ Builder (VCL)** que supervisa y controla la temperatura de un horno industrial a través de una tarjeta de adquisición de datos **National Instruments USB-6008**. Está configurada para funcionar sin la tarjeta física, con el simulador **SimSeny**.

Proyecto académico de la asignatura Informática Industrial.

![Horno industrial](Horno.jpg)

## Captura del programa

![Programa de control del horno en funcionamiento](captura.png)

## Funciones

- **Modo manual:** encendido y apagado del ventilador y de la resistencia desde la interfaz.
- **Modo automático:** control con histéresis y potencia proporcional al error de temperatura.
- **Seguridad:** con la puerta abierta se apagan la resistencia, la potencia y el ventilador. Al parar también se apagan todas las salidas.
- **Monitorización:** gráfica de temperatura actual y consigna, estado de las salidas, tiempo de funcionamiento y ciclos térmicos.
- **Validación:** consigna de 0 a 500 °C e histéresis de 0 a 5 °C.

## Señales de la tarjeta

| Señal | Canal | Tipo | Detalle |
|---|---|---|---|
| Temperatura | `Dev1/ai0` | Entrada analógica | 0–5 V equivalen a 0–500 °C |
| Potencia del calefactor | `Dev1/ao0` | Salida analógica | 0–5 V |
| Puerta | `Dev1/port0`, bit 0 | Entrada digital | 1 = abierta |
| Ventilador | `Dev1/port1`, bit 0 | Salida digital | Lógica negativa: 0 = encendido |
| Resistencia | `Dev1/port1`, bit 1 | Salida digital | Lógica negativa: 0 = encendida |

## Lógica de control

El secuenciador se ejecuta cada 500 ms: lee los sensores, aplica el control, escribe las salidas y actualiza la interfaz. En modo automático:

- Si `T < consigna − histéresis`, enciende la resistencia y apaga el ventilador.
- Si `T ≥ consigna + histéresis`, apaga la resistencia y enciende el ventilador.
- Entre ambos límites se mantiene el estado anterior.
- Con la resistencia encendida, `AO0 = 0,05 × (consigna − T)`, limitada entre 0 y 5 V.

## Estructura

| Archivos | Responsabilidad |
|---|---|
| `Unit1` | Interfaz gráfica y secuenciador |
| `Control` | Lógica de control y seguridad |
| `Data` | Estado compartido, con funciones de lectura y escritura |
| `Process` | Acceso a la tarjeta mediante NI-DAQmx |

## Compilación

Este repositorio **no incluye** SimSeny ni los archivos de National Instruments, porque son de terceros. Sin ellos el proyecto no compila.

1. Clona el repositorio con Git. No copies los archivos desde la web: se perdería la codificación de los acentos.
2. Crea la carpeta `SimSeny/` en la raíz y copia en ella los archivos `ss_*` del simulador (versión para NI USB-6008), junto con `NiDAQmx.h` y `NiDAQmx_bcb.lib`.
3. Abre `Project1.cbproj` en C++ Builder y selecciona la plataforma **Win32**.
4. Compila y ejecuta. Al pulsar **Comenzar**, elige simular la tarjeta.

La línea `#define SS_FALSE_DAQ` de `Process.cpp` permite ejecutar el programa sin los controladores NI-DAQmx instalados.

## Créditos

- Simulador [SimSeny](https://www.disca.upv.es/aperles/simseny/index_en.html), de Ángel Perles (Universitat Politècnica de València).
- NI-DAQmx y NI USB-6008 son productos de National Instruments.
