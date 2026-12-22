#ifndef DataH
#define DataH
#include "Process.h"

//------------------------------------------------------------------------------
//------------------ Funciones: lectura & escritura ----------------------------
//------------------------------------------------------------------------------
double Data_Read_TempReal(void);
void Data_Write_TempReal(double temp);

double Data_Read_TempDeseada(void);
void Data_Write_TempDeseada(double temp);

double Data_Read_Histeresis(void);
void Data_Write_Histeresis(double hist);

TEstadoPuerta Data_Read_EstadoPuerta(void);
void Data_Write_EstadoPuerta(TEstadoPuerta estado);

TEstadoVentilador Data_Read_EstadoVentilador(void);
void Data_Write_EstadoVentilador(TEstadoVentilador estado);

TEstadoCalefactor Data_Read_EstadoCalefactor(void);
void Data_Write_EstadoCalefactor(TEstadoCalefactor estado);

double Data_Read_PotenciaCalefactor(void);
void Data_Write_PotenciaCalefactor(double potencia);

bool Data_Read_ModoAutomatico(void);
void Data_Write_ModoAutomatico(bool modo);

int Data_Read_Ciclos(void);
void Data_Write_Ciclos(int ciclos);
void Data_Incrementar_Ciclos(void);

#endif

