#include <vcl.h>
#pragma hdrstop
#include "Unit1.h"
#include "Data.h"
#include "Process.h"
#include "Control.h"

#pragma package(smart_init)
#pragma resource "*.dfm"
TForm1 *Form1;

//------------------------------------------------------------------------------
__fastcall TForm1::TForm1(TComponent* Owner)
	: TForm(Owner)
{
}
//------------------------------------------------------------------------------

void __fastcall TForm1::Button3Click(TObject *Sender)
{
	if (Data_Read_EstadoPuerta() == PUERTA_ABIERTA) {
		Application->MessageBox(
			L"ADVERTENCIA: La puerta del horno está abierta.",
			L"Aviso de Seguridad",
			MB_OK | MB_ICONWARNING);
		return;
	}

	Data_Write_EstadoCalefactor(CALEFACTOR_OFF);
	Data_Write_PotenciaCalefactor(0.0);
	LedResOFF->Brush->Color = clRed;
	LedResON->Brush->Color = clSilver;
	LabelResistencia->Caption = "OFF";
	LabelResistencia->Font->Color = clRed;
	LedResistencia->Brush->Color = clRed;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Button1Click(TObject *Sender)
{
	Panel2Click(Sender); Close();
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Panel1MouseEnter(TObject *Sender)
{
	Panel1->Color = clLime;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Panel1MouseLeave(TObject *Sender)
{
	Panel1->Color = clWebGreenYellow;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Panel1MouseDown(TObject *Sender, TMouseButton Button, TShiftState Shift,
		  int X, int Y)
{
	Panel1->BevelOuter = bvLowered;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Panel1MouseUp(TObject *Sender, TMouseButton Button, TShiftState Shift,
		  int X, int Y)
{
	Panel1->BevelOuter = bvRaised;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Panel2MouseDown(TObject *Sender, TMouseButton Button, TShiftState Shift,
		  int X, int Y)
{
	Panel2->BevelOuter = bvLowered;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Panel2MouseUp(TObject *Sender, TMouseButton Button, TShiftState Shift,
		  int X, int Y)
{
	Panel2->BevelOuter = bvRaised;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Panel2MouseEnter(TObject *Sender)
{
	Panel2->Color = (TColor)RGB(255, 100, 100);
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Panel2MouseLeave(TObject *Sender)
{
	Panel2->Color = clRed;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Panel3MouseLeave(TObject *Sender)
{
	Panel3->Color = (TColor)0x00D1A818;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Panel3MouseEnter(TObject *Sender)
{
	Panel3->Color = (TColor)RGB(90, 220, 255);
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Panel3MouseDown(TObject *Sender, TMouseButton Button, TShiftState Shift,
		  int X, int Y)
{
	Panel3->BevelOuter = bvLowered;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Panel3MouseUp(TObject *Sender, TMouseButton Button, TShiftState Shift,
		  int X, int Y)
{
	Panel3->BevelOuter = bvRaised;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Panel4MouseDown(TObject *Sender, TMouseButton Button, TShiftState Shift,
		  int X, int Y)
{
	Panel4->BevelOuter = bvLowered;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Panel4MouseUp(TObject *Sender, TMouseButton Button, TShiftState Shift,
		  int X, int Y)
{
	Panel4->BevelOuter = bvRaised;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Panel4MouseEnter(TObject *Sender)
{
	Panel4->Color = (TColor)RGB(90, 220, 255);
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Panel4MouseLeave(TObject *Sender)
{
	Panel4->Color = (TColor)0x00D1A818;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Panel3Click(TObject *Sender)
{
	if (Data_Read_EstadoPuerta() == PUERTA_ABIERTA) {
		Application->MessageBox(
			L"ADVERTENCIA: La puerta del horno está abierta.",
			L"Aviso de Seguridad",
			MB_OK | MB_ICONWARNING);
		return;
	}

	Data_Write_EstadoVentilador(VENTILADOR_ON);
	LedVentON->Brush->Color = (TColor)RGB(85, 190, 240);
	LedVentOFF->Brush->Color = clSilver;
	LabelVentilador->Caption = "ON";
	LabelVentilador->Font->Color = clLime;
	LedVentilador->Brush->Color = clLime;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Button2Click(TObject *Sender)
{
	if (Data_Read_EstadoPuerta() == PUERTA_ABIERTA) {
		Application->MessageBox(
			L"ADVERTENCIA: La puerta del horno está abierta.",
			L"Aviso de Seguridad",
			MB_OK | MB_ICONWARNING);
		return;
	}

	Data_Write_EstadoVentilador(VENTILADOR_OFF);
	LedVentOFF->Brush->Color = clRed;
	LedVentON->Brush->Color = clSilver;
	LabelVentilador->Caption = "OFF";
	LabelVentilador->Font->Color = clRed;
	LedVentilador->Brush->Color = clRed;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Panel4Click(TObject *Sender)
{
	if (Data_Read_EstadoPuerta() == PUERTA_ABIERTA) {
		Application->MessageBox(
			L"ADVERTENCIA: La puerta del horno está abierta.",
			L"Aviso de Seguridad",
			MB_OK | MB_ICONWARNING);
		return;
	}

	Data_Write_EstadoCalefactor(CALEFACTOR_ON);
	Data_Write_PotenciaCalefactor(0.0);  //en modo manual AO0 siempre permanece a 0V
	LedResON->Brush->Color = (TColor)RGB(85, 190, 240);
	LedResOFF->Brush->Color = clSilver;
	LabelResistencia->Caption = "ON";
	LabelResistencia->Font->Color = clLime;
	LedResistencia->Brush->Color = clLime;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Panel1Click(TObject *Sender)
{
	LabelEstadoSistema->Caption = "EN MARCHA";
	LabelEstadoSistema->Font->Color = clLime;
	LedEstadoSistema->Brush->Color = clLime;
	segundosFuncionamiento = 0;
	LabelTiempo->Caption = "00:00:00";
	Data_Write_Ciclos(0);
	LabelCiclos->Caption = "0";
	TimerInfo->Enabled = true;
	process_init();
	TimerSecuenciador->Enabled = true;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Panel2Click(TObject *Sender)
{
	LabelEstadoSistema->Caption = "PARADO";
	LabelEstadoSistema->Font->Color = clRed;
	LedEstadoSistema->Brush->Color = clRed;
	TimerInfo->Enabled = false;
	TimerSecuenciador->Enabled = false;

	//apagar salidas físicas por seguridad al parar
	Data_Write_EstadoCalefactor(CALEFACTOR_OFF);
	Data_Write_PotenciaCalefactor(0.0);
	Data_Write_EstadoVentilador(VENTILADOR_OFF);
	process_EscribirVentilador(Data_Read_EstadoVentilador());
	process_EscribirCalefactor(Data_Read_EstadoCalefactor());
	process_EscribirPotenciaCalefactor(Data_Read_PotenciaCalefactor());

	//actualizar indicadores visuales de la interfaz
	LedResistencia->Brush->Color = clRed;
	LabelResistencia->Caption = "OFF";
	LabelResistencia->Font->Color = clRed;
	LedResON->Brush->Color = clSilver;
	LedResOFF->Brush->Color = clRed;

	LedVentilador->Brush->Color = clRed;
	LabelVentilador->Caption = "OFF";
	LabelVentilador->Font->Color = clRed;
	LedVentON->Brush->Color = clSilver;
	LedVentOFF->Brush->Color = clRed;

	ProgressBarVoltaje->Position = 0;
	LabelVoltajeActual->Caption = "0.00 V";
}
//---------------------------------------------------------------------------

void __fastcall TForm1::EditValorConsignaKeyPress(TObject *Sender, System::WideChar &Key)
{
	if (Data_Read_EstadoPuerta() == PUERTA_ABIERTA) {
		Key = 0;
		Application->MessageBox(
			L"ADVERTENCIA: La puerta del horno está abierta.",
			L"Aviso de Seguridad",
			MB_OK | MB_ICONWARNING);
		return;
	}

	if (Key == VK_RETURN) {
		Key = 0;

		String texto = EditValorConsigna->Text;

		int posPunto = texto.Pos(".");
		if (posPunto > 0) {
			int numDecimales = texto.Length() - posPunto;
			if (numDecimales > 1) {
				ShowMessage("Solo se admiten números con formato de un solo decimal.");
				return;
			}
		}

		try {
			TFormatSettings fs = TFormatSettings::Create();
			fs.DecimalSeparator = '.';

			double valor = StrToFloat(texto, fs);

			if (valor >= 0.0 && valor <= 500.0) {
				String textoFormateado = String().sprintf(L"%.1f", valor);

				EditValorConsigna->Text = textoFormateado;
				LabelDisplayConsigna->Caption = textoFormateado;
				Data_Write_TempDeseada(valor);
			} else {
				ShowMessage("El número ingresado no cumple con el rango de 0.0 - 500.0 °C");
				Data_Write_TempDeseada(0.0);
			}
		} catch (...) {
			ShowMessage("Por favor, ingrese un número válido.");
			Data_Write_TempDeseada(0.0);
		}
		return;
	}

	if ((Key < '0' || Key > '9') && Key != '\b' && Key != '.') {
		Key = 0;
	} else if (Key == '.') {
		if (EditValorConsigna->Text.Pos(".") > 0) {
			Key = 0;
		}
	}
}
//---------------------------------------------------------------------------

void __fastcall TForm1::FormCreate(TObject *Sender)
{
	LabelFecha->Caption = Date().DateString();
	Data_Write_EstadoPuerta(PUERTA_ABIERTA);
	LabelEstadoPuerta->Caption = "ABIERTA";
	LabelEstadoPuerta->Font->Color = clRed;
	segundosFuncionamiento = 0;
	SelectorModo->ItemIndex = 0;
	Data_Write_ModoAutomatico(false);
	Data_Write_Histeresis(2.0);
	Data_Write_TempDeseada(0.0);
	Data_Write_Ciclos(0);
	LabelCiclos->Caption = "0";
	EditValorHisteresis->Text = "2.0";

	ProgressBarVoltaje->Min = 0;
	ProgressBarVoltaje->Max = 100;
	ProgressBarVoltaje->Position = 0;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::TimerInfoTimer(TObject *Sender)
{
	segundosFuncionamiento++;

	int horas = segundosFuncionamiento / 3600;
	int minutos = (segundosFuncionamiento % 3600) / 60;
	int segundos = segundosFuncionamiento % 60;

	LabelTiempo->Caption = String().sprintf(L"%02d:%02d:%02d", horas, minutos, segundos);
}
//---------------------------------------------------------------------------

void __fastcall TForm1::TimerSecuenciadorTimer(TObject *Sender)
{
	//LECTURA DE SENSORES -> MÓDULO DE DATOS
	Data_Write_EstadoPuerta(process_LeerEstadoPuerta());
	double temp = process_LeerTemperatura();

	//LECTURA TEMP MIN - MÁX (0°C a 500°C)
	if (temp < 0.0) temp = 0.0;
	if (temp > 500.0) temp = 500.0;
	Data_Write_TempReal(temp);

	//MÓDULO DE CONTROL
	Control_EjecutarLogica();

	//MÓDULO DE DATOS -> ESCRITURA EN ACTUADORES
	process_EscribirVentilador(Data_Read_EstadoVentilador());
	process_EscribirCalefactor(Data_Read_EstadoCalefactor());
	process_EscribirPotenciaCalefactor(Data_Read_PotenciaCalefactor());

	//ACTUALIZACIÓN DE LA INTERFAZ GRÁFICA (GUI)
	double tempActual = Data_Read_TempReal();
	double tempDeseada = Data_Read_TempDeseada();
	double potencia = Data_Read_PotenciaCalefactor();

	LabelTempActual->Caption = FormatFloat("0.0", tempActual);
	LabelCiclos->Caption = IntToStr(Data_Read_Ciclos());

	if (Data_Read_EstadoPuerta() == PUERTA_ABIERTA) {
		LabelEstadoPuerta->Caption = "ABIERTA";
		LabelEstadoPuerta->Font->Color = clRed;
	} else {
		LabelEstadoPuerta->Caption = "CERRADA";
		LabelEstadoPuerta->Font->Color = clLime;
	}

	if (Data_Read_EstadoCalefactor() == CALEFACTOR_ON) {
		LedResistencia->Brush->Color = clLime;
		LabelResistencia->Caption = "ON";
		LabelResistencia->Font->Color = clLime;
	} else {
		LedResistencia->Brush->Color = clRed;
		LabelResistencia->Caption = "OFF";
		LabelResistencia->Font->Color = clRed;
	}

	if (Data_Read_EstadoVentilador() == VENTILADOR_ON) {
		LedVentilador->Brush->Color = clLime;
		LabelVentilador->Caption = "ON";
		LabelVentilador->Font->Color = clLime;
	} else {
		LedVentilador->Brush->Color = clRed;
		LabelVentilador->Caption = "OFF";
		LabelVentilador->Font->Color = clRed;
	}

	ProgressBarVoltaje->Position = (int)((potencia / 5.0) * 100.0);
	LabelVoltajeActual->Caption = FormatFloat("0.00", potencia) + " V";

	Chart1->Series[0]->AddY(tempActual);
	Chart1->Series[1]->AddY(tempDeseada);
}
//---------------------------------------------------------------------------

void __fastcall TForm1::EditValorHisteresisKeyPress(TObject *Sender, System::WideChar &Key)
{
	if (Key == VK_RETURN) {
		Key = 0;
		EditValorHisteresisExit(Sender);
		return;
	}

	if (!iswdigit(Key) && Key != '.' && Key != VK_BACK) {
		Key = 0;
	}

	if (Key == '.' && EditValorHisteresis->Text.Pos(".") > 0) {
		Key = 0;
	}
}
//---------------------------------------------------------------------------

void __fastcall TForm1::EditValorHisteresisExit(TObject *Sender)
{
	String texto = EditValorHisteresis->Text;

	if (texto.IsEmpty()) return;

	try {
		String textoPC = StringReplace(texto, ".", FormatSettings.DecimalSeparator, TReplaceFlags() << rfReplaceAll);
		double valor = textoPC.ToDouble();

		if (valor < 0.0 || valor > 5.0) {
			ShowMessage("El valor introducido no cumple con el rango óptimo (0°C - 5°C)");
			EditValorHisteresis->Text = "";
			Data_Write_Histeresis(0.0);
			return;
		}

		if (texto.Pos(".") == 0) {
			EditValorHisteresis->Text = texto + ".0";
		}

		Data_Write_Histeresis(valor);

	} catch (...) {
		ShowMessage("Formato numérico incorrecto.");
		EditValorHisteresis->Text = "";
	}
}
//---------------------------------------------------------------------------

void __fastcall TForm1::SelectorModoChange(TObject *Sender)
{
	if (SelectorModo->Text == "Automático") {
		int respuesta = Application->MessageBox(
			L"Usted va a iniciar el modo AUTOMÁTICO",
			L"Confirmación de Seguridad",
			MB_OKCANCEL | MB_ICONQUESTION);

		if (respuesta == IDOK) {
			Data_Write_ModoAutomatico(true);

			Panel3->Enabled = false;
			Button2->Enabled = false;
			Panel4->Enabled = false;
			Button3->Enabled = false;
		} else {
			SelectorModo->ItemIndex = 0;
			Data_Write_ModoAutomatico(false);
		}
	} else {
		Data_Write_ModoAutomatico(false);
		Data_Write_PotenciaCalefactor(0.0);

		Panel3->Enabled = true;
		Button2->Enabled = true;
		Panel4->Enabled = true;
		Button3->Enabled = true;
	}
}
//---------------------------------------------------------------------------

void __fastcall TForm1::EditValorConsignaExit(TObject *Sender)
{
	String texto = EditValorConsigna->Text;

	if (texto.IsEmpty()) return;

	try {
		String textoPC = StringReplace(texto, ".", FormatSettings.DecimalSeparator, TReplaceFlags() << rfReplaceAll);
		double valor = textoPC.ToDouble();

		if (valor < 0.0 || valor > 500.0) {
			ShowMessage("La consigna debe estar entre 0°C y 500°C.");
			EditValorConsigna->Text = "";
			Data_Write_TempDeseada(0.0);
			return;
		}

		if (texto.Pos(".") == 0) {
			EditValorConsigna->Text = texto + ".0";
		}

		Data_Write_TempDeseada(valor);
		LabelDisplayConsigna->Caption = EditValorConsigna->Text;

	} catch (...) {
		ShowMessage("Formato numérico incorrecto.");
		EditValorConsigna->Text = "";
		Data_Write_TempDeseada(0.0);
	}
}
