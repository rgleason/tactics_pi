/******************************************************************************
 * $Id: tactics_pi.h, v1.0 2016/06/27 tom_BigSpeedy Exp $
 *
 * Project:  OpenCPN
 * Purpose:  Tactics Plugin
 * Author:   Thomas Rauch
 *   (Inspired by original work from Jean-Eudes Onfray)
 ***************************************************************************
 *   Copyright (C) 2010 by David S. Register                               *
 *                                                                         *
 *   This program is free software; you can redistribute it and/or modify  *
 *   it under the terms of the GNU General Public License as published by  *
 *   the Free Software Foundation; either version 2 of the License, or     *
 *   (at your option) any later version.                                   *
 *                                                                         *
 *   This program is distributed in the hope that it will be useful,       *
 *   but WITHOUT ANY WARRANTY; without even the implied warranty of        *
 *   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the         *
 *   GNU General Public License for more details.                          *
 *                                                                         *
 *   You should have received a copy of the GNU General Public License     *
 *   along with this program; if not, write to the                         *
 *   Free Software Foundation, Inc.,                                       *
 *   51 Franklin Street, Fifth Floor, Boston, MA 02110-1301,  USA.         *
 ***************************************************************************
 */

#ifndef _TACTICSPI_H_
#define _TACTICSPI_H_

#include "wx/wxprec.h"

#ifndef  WX_PRECOMP
  #include "wx/wx.h"
#endif //precompiled headers


#include "version.h"

#include <functional>
#include <wx/notebook.h>
#include <wx/fileconf.h>
#include <wx/listctrl.h>
#include <wx/imaglist.h>
#include <wx/aui/aui.h>
#include <wx/fontpicker.h>
#include <wx/glcanvas.h>
//wx2.9 #include <wx/wrapsizer.h>

#include "ocpn_plugin.h"
//#include "nmea0183/nmea0183.h"
#include "nmea0183.h"
#include "instrument.h"
#include "speedometer.h"
#include "compass.h"
#include "wind.h"
#include "rudder_angle.h"
#include "gps.h"
#include "depth.h"
#include "clock.h"
#include "wind_history.h"
#include "baro_history.h"
#include "from_ownship.h"
#include "iirfilter.h"
#include "performance.h"
#include "bearingcompass.h"
#include "avg_wind.h"
#include "polarcompass.h"
#include "android_dialog.h"
#include "number_field.h"

// Android's own controls for these cannot be used well with a finger
#ifdef OWN_TITLE_ROW
typedef android_dialog::FontChoice FontPicker;
typedef android_dialog::TouchList NameList;
typedef android_dialog::RadioChoice RadioButton;
#else
typedef wxFontPickerCtrl FontPicker;
typedef wxListCtrl NameList;
typedef wxRadioButton RadioButton;
#endif

class TacticsWindow;
class TacticsWindowContainer;
class TacticsInstrumentContainer;
class Polar;

#define TACTICS_TOOL_POSITION -1          // Request default positioning of toolbar tool

#define gps_watchdog_timeout_ticks  10
#define MS2KNOTS(r) ((r) * (1.9438444924406))
#define KELVIN2C(r) ((r) - (273.15))
#define CURR_RECORD_COUNT 20
#define COGRANGE 60
class TacticsWindowContainer
{
      public:
            TacticsWindowContainer(TacticsWindow *tactics_window, wxString name, wxString caption, wxString orientation, wxArrayInt inst) {
                  m_pTacticsWindow = tactics_window; m_sName = name; m_sCaption = caption; m_sOrientation = orientation; m_aInstrumentList = inst; m_bIsVisible = false; m_bIsDeleted = false; m_dZoom = 1.0; m_nAlong = m_nAcross = 0; }

            ~TacticsWindowContainer(){}
            TacticsWindow              *m_pTacticsWindow;
            bool                          m_bIsVisible;
            bool                          m_bIsDeleted;
            bool                          m_bPersVisible;  // Persists visibility, even when Dashboard tool is toggled off.
            wxString                      m_sName;
            wxString                      m_sCaption;
            wxString                      m_sOrientation;
            wxArrayInt                    m_aInstrumentList;
            double                        m_dZoom;  // Android: size of the instruments, set by dragging the corner
            // Android: how much of the instruments is shown, in the direction in which
            // they follow each other and across it. The rest scrolls. 0: all
            int                           m_nAlong;
            int                           m_nAcross;
};

class TacticsInstrumentContainer
{
      public:
            TacticsInstrumentContainer(int id, TacticsInstrument *instrument, int capa){
                  m_ID = id; m_pInstrument = instrument; m_cap_flag = capa; }
            ~TacticsInstrumentContainer(){ delete m_pInstrument; }

            TacticsInstrument    *m_pInstrument;
            int                     m_ID;
            int                     m_cap_flag;
};

WX_DEFINE_ARRAY_PTR(TacticsWindowContainer *, wxArrayOfTactics);
WX_DEFINE_ARRAY_PTR(TacticsInstrumentContainer *, wxArrayOfInstrument);

//----------------------------------------------------------------------------------------------------------
//    The PlugIn Class Definition
//----------------------------------------------------------------------------------------------------------


class tactics_pi : public wxTimer, opencpn_plugin_118
{
public:
      tactics_pi(void *ppimgr);
      ~tactics_pi(void);

//    The required PlugIn Methods
      int Init(void);
      bool DeInit(void);

      void Notify();

      int GetAPIVersionMajor();
      int GetAPIVersionMinor();
      int GetPlugInVersionMajor();
      int GetPlugInVersionMinor();
      int GetPlugInVersionPatch();
      int GetPlugInVersionPost();
	  
      wxBitmap *GetPlugInBitmap();
      wxString GetCommonName();
      wxString GetShortDescription();
      wxString GetLongDescription();
	  // from shipdriver to read listing panel bitmap png
	  wxBitmap m_panelBitmap; 

//    The optional method overrides
      void LateInit(void);      // Called after all core resource preparation is complete.

      void SetNMEASentence(wxString &sentence);
      void SetPositionFix(PlugIn_Position_Fix &pfix);
      void SetCursorLatLon(double lat, double lon);
      int GetToolbarToolCount(void);
      void OnToolbarToolCallback(int id);
      void ShowPreferencesDialog( wxWindow* parent );
      void SetColorScheme(PI_ColorScheme cs);
      void OnPaneClose( wxAuiManagerEvent& event );
      void UpdateAuiStatus(void);
      bool SaveConfig(void);
      void PopulateContextMenu( wxMenu* menu );
      void ShowTactics( size_t id, bool visible );
      void CloseTactics( TacticsWindow *window );
      int GetToolbarItemId(){ return m_toolbar_item_id; }
      int GetTacticsWindowShownCount();
      void SetPluginMessage(wxString &message_id, wxString &message_body);
	  //TR
	  void CalculateCurrent(int st, double value, wxString unit);
	  void CalculateLeeway(int st, double value, wxString unit);
	  void CalculateTrueWind(int st, double value, wxString unit);
	  void CalculateLaylineDegreeRange(void);
      void CalculatePerformanceData(void);
      void CalculatePredictedCourse(void);
      void ExportPerformanceData(void);
      wxString ComputeChecksum(wxString sentence);
      void SendNMEASentence(wxString sentence);
      void createPNKEP_NMEA(int sentence, double data1, double data2, double data3, double data4);
	  void SetCalcVariables(int st, double value, wxString unit);
	  bool RenderOverlay(wxDC &dc, PlugIn_ViewPort *vp);
	  bool RenderGLOverlay(wxGLContext *pcontext, PlugIn_ViewPort *vp);
	  void DoRenderLaylineGLOverlay(wxGLContext *pcontext, PlugIn_ViewPort *vp);
	  void DoRenderCurrentGLOverlay(wxGLContext *pcontext, PlugIn_ViewPort *vp);
      void DrawWindBarb(wxPoint pp, PlugIn_ViewPort *vp);
      void DrawPolar(PlugIn_ViewPort *vp, wxPoint pp, double PolarAngle );
      //void DrawTargetAngle(PlugIn_ViewPort *vp, wxPoint pp, double PolarAngle, double TargetAngle, wxString color, double rad);
      void DrawTargetAngle(PlugIn_ViewPort *vp, wxPoint pp, double Angle, wxString color, int size, double rad);
      void ToggleLaylineRender(wxWindow* parent);
      void ToggleCurrentRender(wxWindow* parent);
      void TogglePolarRender(wxWindow* parent);
      void ToggleWindbarbRender(wxWindow* parent);
      bool GetLaylineVisibility(wxWindow* parent);
      bool GetWindbarbVisibility(wxWindow* parent);
      bool GetCurrentVisibility(wxWindow* parent);
      bool GetPolarVisibility(wxWindow* parent);
      void OnContextMenuItemCallback(int id);

private:
      bool LoadConfig(void);
      void ApplyConfig(void);
      wxString GetCommonNameVersion(void);
      wxString GetNameVersion(void);
      void SendSentenceToAllInstruments(int st, double value, wxString unit);
      void SendSatInfoToAllInstruments(int cnt, int seq, SAT_INFO sats[4]);
      void SendUtcTimeToAllInstruments( wxDateTime value );
      void OnAvgWindUpdTimer(wxTimerEvent & event);
      wxTimer m_avgWindUpdTimer;
      wxTimer m_lateInitTimer;      // Android: does LateInit() if OpenCPN does not
      void LogOverlay();
      int m_loggedOverlay = -1, m_overlayLogs = 0;
      double m_overlayScale = 1.0;  // screen pixels for one of the desktop
      static const char    *s_common_name;
      wxFileConfig         *m_pconfig;
      wxAuiManager         *m_pauimgr;
      int                  m_toolbar_item_id;

      wxArrayOfTactics     m_ArrayOfTacticsWindow;
      int                  m_show_id;
      int                  m_hide_id;

      NMEA0183             m_NMEA0183;                 // Used to parse NMEA Sentences
      // 0 = NMEA 2000, preferred over NMEA 0183
      short                mPriPosition, mPriCOGSOG, mPriHeadingM, mPriHeadingT, mPriVar, mPriDateTime, mPriAWA, mPriTWA, mPriDepth;
      short                mPriTWD, mPriSTW, mPriHeel, mPriWTP, mPriATMP, mPriMDA;

      void HandleN2K_127250(ObservedEvt &ev);
      void HandleN2K_127257(ObservedEvt &ev);
      void HandleN2K_128259(ObservedEvt &ev);
      void HandleN2K_128267(ObservedEvt &ev);
      void HandleN2K_130306(ObservedEvt &ev);
      void HandleN2K_130310(ObservedEvt &ev);
      std::shared_ptr<ObservableListener> mN2KListener127250;
      std::shared_ptr<ObservableListener> mN2KListener127257;
      std::shared_ptr<ObservableListener> mN2KListener128259;
      std::shared_ptr<ObservableListener> mN2KListener128267;
      std::shared_ptr<ObservableListener> mN2KListener130306;
      std::shared_ptr<ObservableListener> mN2KListener130310;
      std::string          mN2KHDMSource, mN2KHDTSource, mN2KHeelSource, mN2KSTWSource, mN2KDepthSource, mN2KAWASource, mN2KTWASource;
      std::string          mN2KTWDSource, mN2KWTPSource, mN2KATMPSource, mN2KMDASource;
      int                  mN2KHDMWatchdog, mN2KHDTWatchdog, mN2KHeelWatchdog, mN2KSTWWatchdog;
      int                  mN2KDepthWatchdog, mN2KAWAWatchdog, mN2KTWAWatchdog, mN2KTWAWaterWatchdog;
      int                  mN2KTWDWatchdog, mN2KWTPWatchdog, mN2KATMPWatchdog, mN2KMDAWatchdog;
      double               mVar;
      // FFU
      double               mSatsInView;
	  double               mHdm;
      wxDateTime           mUTCDateTime;
      int                  m_config_version;
      wxString             m_VDO_accumulator;
      int                  mHDx_Watchdog;
      int                  mHDT_Watchdog;
      int                  mGPS_Watchdog;
      int                  mVar_Watchdog;
      int                  mBRG_Watchdog;
      int                  mTWD_Watchdog;
      int                  mTWS_Watchdog;
      int                  mAWS_Watchdog;

	  // TR : bearing compass + TWA/TWD calculation
	  wxMenu               *m_pmenu;
	  double               mHdt, mStW, mSOG, mCOG, mlat, mlon, mheel,msensorheel, mLeeway;
      double               m_calcTWS, m_calcTWA, m_calcTWD; //temp testing for Windbarb display
	  wxString             mHeelUnit, mAWAUnit, mAWSUnit;
	  double               mAWA, mAWS, mTWA, mTWD, mTWS;
      bool                 m_bTrueWind_available, m_bLaylinesIsVisible, m_bDisplayCurrentOnChart, m_bShowWindbarbOnChart, m_bShowPolarOnChart;
	  bool                 m_LeewayOK;
      bool                 m_bNKE_TrueWindTableBug;
      bool                 m_bLateInitDone;
      double               m_VWR_AWA;
	  double               alpha_currspd, alpha_CogHdt;
	  double               m_ExpSmoothCurrSpd, m_ExpSmoothCurrDir,m_ExpSmoothSog;
	  double               m_ExpSmoothSinCurrDir, m_ExpSmoothCosCurrDir;
	  double               m_tempSmoothedLaylineCOG;
	  double			   m_ExpSmoothDiffCogHdt;
	  double               m_LaylineDegRange, m_COGRange[COGRANGE], m_ExpSmoothDegRange, m_alphaDeltaCog;
      //double exp.smoothing of predicted Cog for boat laylines
      double               m_LaylineSmoothedCog, m_ExpSmoothSinCog, m_ExpSmoothCosCog; //foreward boat layline
      double               m_SmoothedpredCog, m_ExpSmoothSinpredCog, m_ExpSmoothCospredCog; //other tack boat layline
      //double exp.smoothing of predicted Cog for Tactics WP laylines
      double               m_ExpSmcur_tacklinedir, m_ExpSmtarget_tacklinedir,m_ExpSmoothSincur_tacklinedir, m_ExpSmoothCoscur_tacklinedir, m_ExpSmoothSintarget_tacklinedir, m_ExpSmoothCostarget_tacklinedir; //TR20190623
      //Performance Variables
      double               mPolarTargetSpeed, mPredictedHdG, mPredictedCoG, mPredictedSoG, mPercentTargetVMGupwind, mPercentTargetVMGdownwind, mPercentUserTargetSpeed;
      TargetxMG tvmg,tcmg;
      double               mVMGGain, mCMGGain, mVMGoptAngle, mCMGoptAngle,mBRG;
	  wxDC            *m_pdc;
	  wxPoint         vpoints[3],tackpoints[3];
	  double          m_CurrentDirection;

	  DoubleExpSmooth *mSinCurrDir;
	  DoubleExpSmooth *mCosCurrDir;
	  ExpSmooth       *mExpSmoothCurrSpd;
	  DoubleExpSmooth *mExpSmoothSog;
      DoubleExpSmooth       *mExpSmSinCog;
      DoubleExpSmooth       *mExpSmCosCog;
      //double exp.smoothing of predicted Cog for boat laylines
      DoubleExpSmooth       *mExpSmSinpredCog;
      DoubleExpSmooth       *mExpSmCospredCog;
      //double exp.smoothing of predicted Cog for Tactics WP laylines
      DoubleExpSmooth       *mExpSmSincur_tacklinedir;
      DoubleExpSmooth       *mExpSmCoscur_tacklinedir;
      DoubleExpSmooth       *mExpSmSintarget_tacklinedir;
      DoubleExpSmooth       *mExpSmCostarget_tacklinedir;

	  ExpSmooth       *mExpSmDegRange;
	  ExpSmooth       *mExpSmDiffCogHdt;

      iirfilter            mSOGFilter;
      iirfilter            mCOGFilter;

//protected:
//      DECLARE_EVENT_TABLE();
};

class TacticsPreferencesDialog : public wxDialog
{
public:
      TacticsPreferencesDialog( wxWindow *pparent, wxWindowID id, wxArrayOfTactics config
        , wxString commonName, wxString nameVersion
      );
      ~TacticsPreferencesDialog() {}

      void OnCloseDialog(wxCloseEvent& event);
      void OnTacticsSelected(wxListEvent& event);
      void OnTacticsAdd(wxCommandEvent& event);
      void OnTacticsDelete(wxCommandEvent& event);
      void OnInstrumentSelected(wxListEvent& event);
      void OnInstrumentAdd(wxCommandEvent& event);
      void OnInstrumentEdit(wxCommandEvent& event);
      void OnInstrumentDelete(wxCommandEvent& event);
      void OnInstrumentUp(wxCommandEvent& event);
      void OnInstrumentDown(wxCommandEvent& event);
      void OnPrefScroll(wxCommandEvent& event);
	  void SelectPolarFile(wxCommandEvent& event);
      void OnAWSAWACorrectionUpdated(wxCommandEvent& event);
      void OnManualHeelUpdate(wxCommandEvent& event);
      void OnAlphaCurrDirSliderUpdated(wxCommandEvent& event);
      void ApplyPrefs(wxCommandEvent& event);
	  void SaveTacticsConfig();

      std::function<void()>       m_OnApply;   // shows the changes in the windows
      wxArrayOfTactics            m_Config;
      FontPicker                   *m_pFontPickerTitle;
      FontPicker                   *m_pFontPickerData;
      FontPicker                   *m_pFontPickerLabel;
      FontPicker                   *m_pFontPickerSmall;
      NumberField                   *m_pSpinSpeedMax;
      NumberField                   *m_pSpinCOGDamp;
      NumberField                   *m_pSpinSOGDamp;
      wxChoice                     *m_pChoiceSpeedUnit;
      wxChoice                     *m_pChoiceDepthUnit;
      wxChoice                     *m_pChoiceDistanceUnit;
      wxChoice                     *m_pChoiceWindSpeedUnit;

      NumberField             *m_alphaDeltCoG; //TR
      NumberField             *m_alphaLaylineDampFactor;//TR
      NumberField                   *m_minLayLineWidth;//TR
	  NumberField                   *m_maxLayLineWidth;//TR
      NumberField             *m_LeewayFactor;//TR
      NumberField           *m_AlphaCurrDir; //TR
      NumberField             *m_fixedLeeway;//TR
      //wxSlider                     *m_AlphaCurrDir; //TR
	  wxButton                     *m_buttonLoadPolar;//TR
      wxButton                     *m_buttonPrefsApply;//TR
       //wxButton                     *m_buttonPrefOK;//TR
	  wxTextCtrl                   *m_pTextCtrlPolar; //TR
      NumberField             *m_pLaylineLength; //TR
      NumberField             *m_heel5_45;
      NumberField             *m_heel5_90;
      NumberField             *m_heel5_135;
      NumberField             *m_heel10_45;
      NumberField             *m_heel10_90;
      NumberField             *m_heel10_135;
      NumberField             *m_heel15_45;
      NumberField             *m_heel15_90;
      NumberField             *m_heel15_135;
      NumberField             *m_heel20_45;
      NumberField             *m_heel20_90;
      NumberField             *m_heel20_135;
      NumberField             *m_heel25_45;
      NumberField             *m_heel25_90;
      NumberField             *m_heel25_135;
	  wxTextCtrl                   *m_UseHeelSensor;
	  wxCheckBox                   *m_CurrentOnChart;
	  RadioButton                *m_ButtonLeewayFactor;
	  RadioButton                *m_ButtonFixedLeeway;
	  RadioButton                *m_ButtonHeelInput;
	  RadioButton                *m_ButtonUseHeelSensor;
      wxCheckBox                   *m_CorrectSTWwithLeeway;
      wxCheckBox                   *m_CorrectAWwithHeel;
      wxCheckBox                   *m_ForceTrueWindCalculation;
      wxCheckBox                   *m_UseSOGforTWCalc;
      wxCheckBox                   *m_ShowWindbarbOnChart;
      wxCheckBox                   *m_ShowPolarOnChart;
      RadioButton                *m_ButtonExpNKE;
      wxCheckBox                   *m_ExpPerfData01;
      wxCheckBox                   *m_ExpPerfData02;
      wxCheckBox                   *m_ExpPerfData03;
      wxCheckBox                   *m_ExpPerfData04;
      wxCheckBox                   *m_ExpPerfData05;
      wxCheckBox                   *m_ExpFileData01;
      wxCheckBox                   *m_ExpFileData02;
      wxTextCtrl                   *m_pDataExportSeparator;
private:
      void UpdateTacticsButtonsState(void);
      void UpdateButtonsState(void);
      wxFileConfig     *m_pconfig;

      int                           curSel;
      NameList                     *m_pListCtrlTacticss;
      wxBitmapButton               *m_pButtonAddTactics;
      wxBitmapButton               *m_pButtonDeleteTactics;
      wxPanel                      *m_pPanelTactics;
      wxTextCtrl                   *m_pTextCtrlCaption;
      wxCheckBox                   *m_pCheckBoxIsVisible;
      wxChoice                     *m_pChoiceOrientation;
      NameList                     *m_pListCtrlInstruments;
      wxButton                     *m_pButtonAdd;
      wxButton                     *m_pButtonEdit;
      wxButton                     *m_pButtonDelete;
      wxButton                     *m_pButtonUp;
      wxButton                     *m_pButtonDown;
};

class AddInstrumentDlg : public wxDialog
{
public:
      AddInstrumentDlg(wxWindow *pparent, wxWindowID id);
      ~AddInstrumentDlg() {}

      unsigned int GetInstrumentAdded();

private:
      NameList*                     m_pListCtrlInstruments;
};

enum
{
      ID_DASHBOARD_WINDOW
};

enum
{
      ID_DASH_PREFS = 999,
      ID_DASH_VERTICAL,
      ID_DASH_HORIZONTAL,
	  ID_DASH_LAYLINE,
      ID_DASH_CURRENT,
      ID_DASH_POLAR,
      ID_DASH_WINDBARB,
      ID_DASH_UNDOCK
};

class TacticsWindow : public wxWindow
{
public:
    TacticsWindow( wxWindow *pparent, wxWindowID id, wxAuiManager *auimgr, tactics_pi* plugin,
             int orient, TacticsWindowContainer* mycont );
    ~TacticsWindow();

    void SetColorScheme( PI_ColorScheme cs );
    void SetSizerOrientation( int orient );
    int GetSizerOrientation();
    void OnSize( wxSizeEvent& evt );
    void OnContextMenu( wxContextMenuEvent& evt );
    void ShowMenu();
    void RefreshInstruments();
    void FontsChanged();
#ifndef OWN_TITLE_ROW
    void FitPane(const wxSize& least = wxSize(0, 0));
#endif
    void OnContextMenuSelect( wxCommandEvent& evt );
    bool isInstrumentListEqual( const wxArrayInt& list );
    void SetInstrumentList( wxArrayInt list );
    void SendSentenceToAllInstruments( int st, double value, wxString unit );
    void SendSatInfoToAllInstruments( int cnt, int seq, SAT_INFO sats[4] );
    void SendUtcTimeToAllInstruments( wxDateTime value );
    void ChangePaneOrientation( int orient, bool updateAUImgr );

/*TODO: OnKeyPress pass event to main window or disable focus*/

    TacticsWindowContainer* m_Container;
#ifdef OWN_TITLE_ROW
    // Sizes the window and its instruments to its zoom, or less if the screen
    // is too small for that.
    void ApplyZoom( bool again = false );
#endif

private:
      void SizeInstruments();
#ifndef OWN_TITLE_ROW
      void FitInstruments();
#endif
#ifdef OWN_TITLE_ROW
      void AddFrame();
      void MakeLook( double zoom );
      double TextZoom( double zoom ) const;
      double SmallestZoom() const;
      void CountDials( int *dials, int *others ) const;
      wxSize MeasureInstruments( bool apply );
      wxSize GetFrameSize() const;
      wxRect GetScreenRect() const;
      void ResizeTo( const wxSize& size );
      void MoveTo( const wxPoint& pos );

      android_dialog::TitleRow* m_titleRow;
      wxWindow*                 m_grip;
      android_dialog::ScrolledPage* m_page;   // has the instruments
      InstrumentLook            m_look;
      double                    m_shownZoom;
#endif

      wxAuiManager         *m_pauimgr;
      tactics_pi*         m_plugin;

//wx2.9      wxWrapSizer*          itemBoxSizer;
      wxBoxSizer*          itemBoxSizer;
      wxArrayOfInstrument  m_ArrayOfInstrument;
};

#endif

