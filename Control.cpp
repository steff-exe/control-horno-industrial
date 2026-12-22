#pragma hdrstop
#include "Control.h"
#include "Data.h"

void Control_EjecutarLogica(void) {
	//SEGURIDAD: si la puerta está abierta, se apaga todo
    if (Data_Read_EstadoPuerta() == PUERTA_ABIERTA) {
		Data_Write_EstadoCalefactor(CALEFACTOR_OFF);
        Data_Write_PotenciaCalefactor(0.0);
        Data_Write_EstadoVentilador(VENTILADOR_OFF);
        return;
    }

	//MODO MANUAL: la salida analógica AO0 siempre permanece a 0V
    if (Data_Read_ModoAutomatico() == false) {
		Data_Write_PotenciaCalefactor(0.0);
        return;
	}

	//MODO AUTOMÁTICO: histéresis + control proporcional en AO0
    double temp_actual = Data_Read_TempReal();
    double consigna = Data_Read_TempDeseada();
    double histeresis = Data_Read_Histeresis();

	//si la temp actual < (consigna - histéresis) -> calentar
	if (consigna > (temp_actual + histeresis)) {
		Data_Write_EstadoCalefactor(CALEFACTOR_ON);
		Data_Write_EstadoVentilador(VENTILADOR_OFF);
	}

	//si la temp actual >= (consigna + histéresis) -> enfriar
    else if (consigna <= (temp_actual - histeresis)) {
		//si estaba calentando -> completa un ciclo térmico
        if (Data_Read_EstadoCalefactor() == CALEFACTOR_ON) {
			Data_Incrementar_Ciclos();
		}
        Data_Write_EstadoCalefactor(CALEFACTOR_OFF);
		Data_Write_PotenciaCalefactor(0.0);
        Data_Write_EstadoVentilador(VENTILADOR_ON);
	}

	//cálculo proporcional de potencia (0V a 5V) -> calefactor ON
	if (Data_Read_EstadoCalefactor() == CALEFACTOR_ON) {
        double error = consigna - temp_actual;
		double Kp = 0.05;  //100°C de diferencia = 5.0V (100% potencia)
        double potencia = error * Kp;

		//saturación de seguridad entre 0.0V y 5.0V
		if (potencia > 5.0) potencia = 5.0;
		if (potencia < 0.0) potencia = 0.0;

        Data_Write_PotenciaCalefactor(potencia);
    }
}
