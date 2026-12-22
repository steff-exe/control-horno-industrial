#ifndef ProcessH
#define ProcessH

//------------------------------------------------------------------------------
//------------- Tipo de datos enumerados: estados lógicos ----------------------
//------------------------------------------------------------------------------
enum TEstadoPuerta {PUERTA_CERRADA, PUERTA_ABIERTA};
enum TEstadoCalefactor {CALEFACTOR_ON, CALEFACTOR_OFF};
enum TEstadoVentilador {VENTILADOR_ON, VENTILADOR_OFF};

//------------------------------------------------------------------------------
//----------------------- Funciones NI USB-6008 --------------------------------
//------------------------------------------------------------------------------
void process_init(void);                       //inicializa tarjeta
TEstadoPuerta process_LeerEstadoPuerta(void);  //estado de la puerta
double process_LeerTemperatura(void);          //temp del horno
void process_EscribirVentilador(TEstadoVentilador estado);  //ON OFF ventilador
void process_EscribirCalefactor(TEstadoCalefactor estado);  //ON OFF resistencia
void process_EscribirPotenciaCalefactor(double voltaje);    //Generar potencia resistencia calefactor

#endif
