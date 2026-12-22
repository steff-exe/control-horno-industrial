#pragma hdrstop
#include "Data.h"

//------------------------------------------------------------------------------
//--------------- Variables privadas: módulo de datos --------------------------
//------------------------------------------------------------------------------
static double temperatura_real_grados = 0.0;
static double temperatura_deseada = 0.0;
static double histeresis_grados = 2.0;
static TEstadoPuerta puerta_abierta = PUERTA_ABIERTA;
static TEstadoVentilador estado_ventilador = VENTILADOR_OFF;
static TEstadoCalefactor estado_calefactor = CALEFACTOR_OFF;
static double potencia_calefactor = 0.0;
static bool modo_automatico = false;
static int ciclos_completados = 0;

//------------------------------------------------------------------------------
//-------- Implementación de funciones de acceso: lectura & escritura ----------
//------------------------------------------------------------------------------
double Data_Read_TempReal(void) {return temperatura_real_grados;}
void Data_Write_TempReal(double temp) {temperatura_real_grados = temp;}

double Data_Read_TempDeseada(void) {return temperatura_deseada;}
void Data_Write_TempDeseada(double temp) {temperatura_deseada = temp;}

double Data_Read_Histeresis(void) {return histeresis_grados;}
void Data_Write_Histeresis(double hist) {histeresis_grados = hist;}

TEstadoPuerta Data_Read_EstadoPuerta(void) {return puerta_abierta;}
void Data_Write_EstadoPuerta(TEstadoPuerta estado) {puerta_abierta = estado;}

TEstadoVentilador Data_Read_EstadoVentilador(void) {return estado_ventilador;}
void Data_Write_EstadoVentilador(TEstadoVentilador estado) {estado_ventilador = estado;}

TEstadoCalefactor Data_Read_EstadoCalefactor(void) {return estado_calefactor;}
void Data_Write_EstadoCalefactor(TEstadoCalefactor estado) {estado_calefactor = estado;}

double Data_Read_PotenciaCalefactor(void) {return potencia_calefactor;}
void Data_Write_PotenciaCalefactor(double potencia) {potencia_calefactor = potencia;}

bool Data_Read_ModoAutomatico(void) {return modo_automatico;}
void Data_Write_ModoAutomatico(bool modo) {modo_automatico = modo;}

int Data_Read_Ciclos(void) {return ciclos_completados;}
void Data_Write_Ciclos(int ciclos) {ciclos_completados = ciclos;}
void Data_Incrementar_Ciclos(void) {ciclos_completados = ciclos_completados + 1;}

#pragma package(smart_init)
