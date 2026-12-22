//---------------------------------------------------------------------------
#ifndef Unit1H
#define Unit1H
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.Imaging.pngimage.hpp>
#include <Vcl.Samples.Spin.hpp>
#include <Vcl.ComCtrls.hpp>
#include <VCLTee.Chart.hpp>
#include <VCLTee.Series.hpp>
#include <VCLTee.TeEngine.hpp>
#include <VCLTee.TeeProcs.hpp>
#include <Vcl.Imaging.jpeg.hpp>
//---------------------------------------------------------------------------
class TForm1 : public TForm
{
__published:	// IDE-managed Components
	TLabel *Label1;
	TLabel *Label2;
	TLabel *Label3;
	TShape *Shape1;
	TShape *Shape2;
	TShape *Shape3;
	TShape *Shape4;
	TLabel *Label4;
	TPanel *Panel1;
	TShape *Shape5;
	TShape *Shape6;
	TPanel *Panel2;
	TShape *Shape7;
	TButton *Button1;
	TLabel *Label5;
	TShape *Shape8;
	TPanel *Panel3;
	TButton *Button2;
	TPanel *Panel4;
	TButton *Button3;
	TShape *LedVentON;
	TShape *LedVentOFF;
	TShape *LedResON;
	TShape *LedResOFF;
	TLabel *Label6;
	TImage *Image1;
	TLabel *LabelEstadoPuerta;
	TComboBox *SelectorModo;
	TLabel *Label8;
	TLabel *Label9;
	TShape *LedEstadoSistema;
	TLabel *LabelEstadoSistema;
	TLabel *Label10;
	TLabel *Label11;
	TLabel *LabelTempActual;
	TLabel *LabelDisplayConsigna;
	TShape *Shape9;
	TLabel *Label7;
	TLabel *Label14;
	TEdit *EditValorConsigna;
	TLabel *Label13;
	TLabel *Label15;
	TLabel *Label16;
	TEdit *EditValorHisteresis;
	TProgressBar *ProgressBarVoltaje;
	TLabel *Label17;
	TLabel *Label18;
	TLabel *Label19;
	TLabel *Label20;
	TLabel *Label21;
	TShape *LedVentilador;
	TShape *LedResistencia;
	TLabel *LabelVentilador;
	TLabel *LabelResistencia;
	TLabel *LabelVoltajeActual;
	TLabel *Label25;
	TChart *Chart1;
	TLineSeries *Series1;
	TLineSeries *Series2;
	TShape *Shape10;
	TLabel *Label22;
	TLabel *Label23;
	TLabel *Label26;
	TLabel *LabelTiempo;
	TLabel *LabelFecha;
	TTimer *TimerInfo;
	TTimer *TimerSecuenciador;
	TImage *Image2;
	TLabel *Label12;
	TLabel *LabelCiclos;
	void __fastcall Button3Click(TObject *Sender);
	void __fastcall Button1Click(TObject *Sender);
	void __fastcall Panel1MouseEnter(TObject *Sender);
	void __fastcall Panel1MouseLeave(TObject *Sender);
	void __fastcall Panel1MouseDown(TObject *Sender, TMouseButton Button, TShiftState Shift,
          int X, int Y);
	void __fastcall Panel1MouseUp(TObject *Sender, TMouseButton Button, TShiftState Shift,
          int X, int Y);
	void __fastcall Panel2MouseDown(TObject *Sender, TMouseButton Button, TShiftState Shift,
          int X, int Y);
	void __fastcall Panel2MouseUp(TObject *Sender, TMouseButton Button, TShiftState Shift,
          int X, int Y);
	void __fastcall Panel2MouseEnter(TObject *Sender);
	void __fastcall Panel2MouseLeave(TObject *Sender);
	void __fastcall Panel3MouseLeave(TObject *Sender);
	void __fastcall Panel3MouseEnter(TObject *Sender);
	void __fastcall Panel3MouseDown(TObject *Sender, TMouseButton Button, TShiftState Shift,
          int X, int Y);
	void __fastcall Panel3MouseUp(TObject *Sender, TMouseButton Button, TShiftState Shift,
          int X, int Y);
	void __fastcall Panel4MouseDown(TObject *Sender, TMouseButton Button, TShiftState Shift,
          int X, int Y);
	void __fastcall Panel4MouseUp(TObject *Sender, TMouseButton Button, TShiftState Shift,
          int X, int Y);
	void __fastcall Panel4MouseEnter(TObject *Sender);
	void __fastcall Panel4MouseLeave(TObject *Sender);
	void __fastcall Panel3Click(TObject *Sender);
	void __fastcall Button2Click(TObject *Sender);
	void __fastcall Panel4Click(TObject *Sender);
	void __fastcall Panel1Click(TObject *Sender);
	void __fastcall Panel2Click(TObject *Sender);
	void __fastcall EditValorConsignaKeyPress(TObject *Sender, System::WideChar &Key);
	void __fastcall FormCreate(TObject *Sender);
	void __fastcall TimerInfoTimer(TObject *Sender);
	void __fastcall TimerSecuenciadorTimer(TObject *Sender);
	void __fastcall EditValorHisteresisKeyPress(TObject *Sender, System::WideChar &Key);
	void __fastcall EditValorHisteresisExit(TObject *Sender);
	void __fastcall SelectorModoChange(TObject *Sender);
	void __fastcall EditValorConsignaExit(TObject *Sender);

private:	// User declarations
    int segundosFuncionamiento;
public:		// User declarations
	__fastcall TForm1(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TForm1 *Form1;
//---------------------------------------------------------------------------
#endif
