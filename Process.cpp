#pragma hdrstop
#include "Process.h"
#include <vcl.h>

//------------------------------------------------------------------------------
#define SS_FALSE_DAQ //simulador SIMSENY
#include "SimSeny/ss_nidaqmx.h"
//------------------------------------------------------------------------------

#pragma package(smart_init)

//------------------------------------------------------------------------------
//--------------------------- VARIABLES GLOBALES -------------------------------
//------------------------------------------------------------------------------
TaskHandle ai_task;
TaskHandle ao_task;
TaskHandle di_task;
TaskHandle do_task;

unsigned short int ultima_salida_digital = 0xFF;
static bool tarjeta_inicializada = false;  //evita reinicializar tareas si se pulsa COMENZAR varias veces

//Ayuda errores de librería
void process_error(int32 code, const char *suffix) {
	char buff[200];
	AnsiString msg = "Error NI-DAQmx: ";
	msg += suffix;
	msg += "\nIn: ";
	DAQmxGetErrorString(code, buff, 200);
	msg += buff;
	ShowMessage(msg);
	exit(1);
}

void process_init(void) {
	if (tarjeta_inicializada) return; //si ya está inicializada, no vuelve a crear las tareas

	int32 err;

	//inicializa sensor de temp (AI0) de 0V a 5V
	err = DAQmxCreateTask("ai_temp_task", &ai_task);
	if (err != 0) process_error(err, "process_init() - AI Task");
	err = DAQmxCreateAIVoltageChan(ai_task, "Dev1/ai0", "", DAQmx_Val_Cfg_Default, 0.0, 5.0, DAQmx_Val_Volts, NULL);
	if (err != 0) process_error(err, "process_init() - AI Channel");
	DAQmxStartTask(ai_task);

	//inicializa la salida analógica de potencia del calefactor (AO0)
	err = DAQmxCreateTask("ao_power_task", &ao_task);
	if (err != 0) process_error(err, "process_init() - AO Task");
	err = DAQmxCreateAOVoltageChan(ao_task, "Dev1/ao0", "", 0.0, 5.0, DAQmx_Val_Volts, NULL);
	if (err != 0) process_error(err, "process_init() - AO Channel");
	DAQmxStartTask(ao_task);

	//inicializa el sensor de la puerta (P0.0) -> PUERTO COMPLETO
	err = DAQmxCreateTask("di_door_task", &di_task);
	if (err != 0) process_error(err, "process_init() - DI Task");
	err = DAQmxCreateDIChan(di_task, "Dev1/port0", "", DAQmx_Val_ChanForAllLines);
	if (err != 0) process_error(err, "process_init() - DI Channel");
	DAQmxStartTask(di_task);

	//inicializa TODO el puerto 1 como salida (P1.0 ventilador ; P1.1 resistencia)
	err = DAQmxCreateTask("do_actuators_task", &do_task);
	if (err != 0) process_error(err, "process_init() - DO Task");
	err = DAQmxCreateDOChan(do_task, "Dev1/port1", "", DAQmx_Val_ChanForAllLines);
	if (err != 0) process_error(err, "process_init() - DO Channel");
    DAQmxStartTask(do_task);

	//SEGURIDAD ARRANQUE: se fuerza que todos los actuadores estén apagados (1 en lógica negativa):
    ultima_salida_digital = 0xFF;
	DAQmxWriteDigitalScalarU32(do_task, true, -1.0, ultima_salida_digital, NULL);
	DAQmxWriteAnalogScalarF64(ao_task, true, -1.0, 0.0, NULL);  //pone AO0 a 0V al arrancar

	tarjeta_inicializada = true;  //marca la tarjeta como inicializada
}

TEstadoPuerta process_LeerEstadoPuerta(void) {
    uInt32 valor_puerta = 0;
	int32 err;

	//lectura sensor -> HIGH = puerta ABIERTA (peligro)
    err = DAQmxReadDigitalScalarU32(di_task, -1.0, &valor_puerta, NULL);
	if (err != 0) process_error(err, "process_LeerEstadoPuerta()");

	//filtrado bit 0 (P0.0)
	if ((valor_puerta & 0x01) != 0) {
		return PUERTA_ABIERTA;
    } else {
        return PUERTA_CERRADA;
	}
}

double process_LeerTemperatura(void) {
	float64 voltaje_medido = 0.0;
	int32 err;

	//LECTURA VOLTAJE
	err = DAQmxReadAnalogScalarF64(ai_task, -1.0, &voltaje_medido, NULL);
    if (err != 0) process_error(err, "process_LeerTemperatura()");

	//5V = 500ºC ; 1V = 100ºC
    double temperatura_real = voltaje_medido * 100.0;

	return temperatura_real;
}

void process_EscribirVentilador(TEstadoVentilador estado) {
    int32 err;

	//LED = ON, enviar un 0
	if (estado == VENTILADOR_ON) {
		ultima_salida_digital = ultima_salida_digital & ~0x01;
	} else {
		ultima_salida_digital = ultima_salida_digital | 0x01;
	}

    err = DAQmxWriteDigitalScalarU32(do_task, true, -1.0, ultima_salida_digital, NULL);
	if (err != 0) process_error(err, "process_EscribirVentilador()");
}

void process_EscribirCalefactor(TEstadoCalefactor estado) {
    int32 err;

    if (estado == CALEFACTOR_ON) {
		ultima_salida_digital = ultima_salida_digital & ~0x02; //ON (0)
	} else {
		ultima_salida_digital = ultima_salida_digital | 0x02;  //OFF (1)
    }

    err = DAQmxWriteDigitalScalarU32(do_task, true, -1.0, ultima_salida_digital, NULL);
    if (err != 0) process_error(err, "process_EscribirCalefactor()");
}

void process_EscribirPotenciaCalefactor(double voltaje) {
    int32 err;

	if (voltaje < 0.0) voltaje = 0.0;
    if (voltaje > 5.0) voltaje = 5.0;

	//VOLTAJE ANALOG (AO0)
	err = DAQmxWriteAnalogScalarF64(ao_task, true, -1.0, voltaje, NULL);
    if (err != 0) process_error(err, "process_EscribirPotenciaCalefactor()");
}
