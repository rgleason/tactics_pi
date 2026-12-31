/***************************************************************************
 * $Id: instrument.h, v1.0 2010/08/30 SethDart Exp $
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

#ifndef _INSTRUMENT_H_
#define _INSTRUMENT_H_

#include "wx/wxprec.h"

#ifndef  WX_PRECOMP
  #include "wx/wx.h"
#endif //precompiled headers

#if !wxUSE_GRAPHICS_CONTEXT
#define wxGCDC wxDC
#endif

// Required GetGlobalColor
#include "ocpn_plugin.h"
#include <wx/dcbuffer.h>
#include <wx/dcgraph.h>         // supplemental, for Mac

const wxString DEGREE_SIGN = wxString::Format(_T("%c"), 0x00B0); // This is the degree sign in UTF8. It should be correctly handled on both Win & Unix
// Sizes are for a desktop screen with 96 dots per inch. While an instrument is
// measured or drawn, this is how much larger it must be. See UseLook.
extern double g_dInstrumentScale;
inline int Px(int size) { return size <= 0 ? size : wxMax(1, wxRound(size * g_dInstrumentScale)); }
#define DefaultWidth Px(150)

// Charts. On a desktop the user makes the window wide enough for the texts above
// a chart. On Android a window keeps its shape, so the chart has that width from
// the start, and above it a button that a finger can hit.
#if defined(__OCPN__ANDROID__) || defined(OWN_TITLE_ROW)
#define TOUCH_CHARTS
#define CHART_TOP_LINE 52
#define CHART_WIDTH Px(320)
#define CHART_HEIGHT Px(170)
#else
#define CHART_TOP_LINE 35
#define CHART_WIDTH DefaultWidth
#define CHART_HEIGHT Px(140)
#endif

// Where the text with the highest values goes: beside the present value, at this
// point, or on Android beside the button
inline wxPoint ChartNote(int x, int y)
{
#ifdef TOUCH_CHARTS
      return wxPoint(Px(46), Px(6));
#else
      return wxPoint(x, y);
#endif
}

extern wxFont *g_pFontTitle;
extern wxFont *g_pFontData;
extern wxFont *g_pFontLabel;
extern wxFont *g_pFontSmall;

// For the size of texts, outside of a paint event
#if wxCHECK_VERSION(3, 3, 0)
typedef wxInfoDC MeasureDC;
#else
typedef wxClientDC MeasureDC;
#endif

// The fonts and the scale for the instruments of one window (Android)
struct InstrumentLook {
      wxFont title, data, label, small_;
      double scale;
};

// Uses a look instead of the fonts of the preferences until it goes out of scope
class UseLook {
public:
      // Without a look the fonts stay, and the scale is that of the window's screen
      UseLook(InstrumentLook *look, const wxWindow *window);
      ~UseLook();
private:
      bool m_used;
      wxFont *m_title, *m_data, *m_label, *m_small;
      double m_scale;
};

// A bitmap to draw a text in, for this window. On Windows a plain bitmap counts as
// one for a screen without scaling, and fonts would get too small in it.
wxBitmap TextBitmap(const wxWindow *window, int width, int height);

// A circle with the pen and the brush of the DC. Android's wxWidgets fills a circle
// that has a border with the text background colour, whatever the brush is, and so
// hides the numbers of a dial.
void DrawDisc(wxDC *dc, int x, int y, int radius);

// Colour of the texts and lines: black by day, and a light grey at dusk and night,
// as OpenCPN's colours are hard to read
void GetInkColour(wxColour *colour);

// For colours that are not OpenCPN's: the same by day. At dusk and night nearer
// to the colour of the instrument text, as far as needed to be seen.
wxColour OnDash(const wxColour& colour);

wxString toSDMM ( int NEflag, double a );

class TacticsInstrument;
class TacticsInstrument_Single;
class TacticsInstrument_Position;
class TacticsInstrument_Sun;
class TacticsInstrument_PerformanceSingle;
enum
{
    OCPN_DBP_STC_LAT = 1 << 0,
    OCPN_DBP_STC_LON = 1 << 1,
    OCPN_DBP_STC_SOG = 1 << 2,
    OCPN_DBP_STC_COG = 1 << 3,
    OCPN_DBP_STC_STW = 1 << 4,
    OCPN_DBP_STC_HDM = 1 << 5,
    OCPN_DBP_STC_HDT = 1 << 6,
    OCPN_DBP_STC_HMV = 1 << 7, // Magnetic variation
    OCPN_DBP_STC_BRG = 1 << 8,
    OCPN_DBP_STC_AWA = 1 << 9,
    OCPN_DBP_STC_AWS = 1 << 10,
    OCPN_DBP_STC_TWA = 1 << 11,
    OCPN_DBP_STC_TWS = 1 << 12,
    OCPN_DBP_STC_DPT = 1 << 13,
    OCPN_DBP_STC_TMP = 1 << 14,
    OCPN_DBP_STC_VMG = 1 << 15,
    //OCPN_DBP_STC_RSA = 1 << 16,
    //OCPN_DBP_STC_SAT = 1 << 17,
    //OCPN_DBP_STC_GPS = 1 << 18,
	OCPN_DBP_STC_LEEWAY = 1 << 16,
	OCPN_DBP_STC_CURRDIR = 1 << 17,
	OCPN_DBP_STC_CURRSPD = 1 << 18,
	OCPN_DBP_STC_DTW = 1 << 19,
	OCPN_DBP_STC_RMBLON = 1 << 20, //free not needed
	//OCPN_DBP_STC_PLA = 1 << 19, // Cursor latitude
    //OCPN_DBP_STC_PLO = 1 << 20, // Cursor longitude
    OCPN_DBP_STC_CLK = 1 << 21, //Clock
    OCPN_DBP_STC_POLPERF = 1 << 22, // Polar Performance
    //OCPN_DBP_STC_MON = 1 << 22,
    OCPN_DBP_STC_ATMP = 1 << 23, //AirTemp
    OCPN_DBP_STC_TWD = 1 << 24,
//    OCPN_DBP_STC_TWS2 = 1 << 25,
    OCPN_DBP_STC_RMBLAT = 1 << 25,//free not needed
    OCPN_DBP_STC_BC = 1 << 26,
    //OCPN_DBP_STC_VLW1 = 1 << 26, // Trip Log
    //OCPN_DBP_STC_VLW2 = 1 << 27,  // Sum Log
    OCPN_DBP_STC_TWAMARK = 1 << 27,  // TWA to a Waypoint
    OCPN_DBP_STC_MDA = 1 << 28,  // Barometic pressure
    OCPN_DBP_STC_MCOG = 1 << 29,  // Magnetic Course over Ground
	OCPN_DBP_STC_PITCH = 1 << 30, //Pitch
	OCPN_DBP_STC_HEEL = 1 << 31//Heel
};

class TacticsInstrument : public wxControl
{
public:
      TacticsInstrument(wxWindow *pparent, wxWindowID id, wxString title, int cap_flag);
      ~TacticsInstrument(){}

      int GetCapacity();
      void OnEraseBackground(wxEraseEvent& WXUNUSED(evt));
      virtual wxSize GetSize( int orient, wxSize hint ) = 0;
      void OnPaint(wxPaintEvent& WXUNUSED(event));
      virtual void SetData(int st, double data, wxString unit) = 0;
      void SetDrawSoloInPane(bool value);
      void MouseEvent( wxMouseEvent &event );
      void SetLook(InstrumentLook *look) { m_look = look; }
      // Shows a menu button at the top right. It opens the same menu as a right
      // click.
      void ShowMenuButton();
      // The width that the title and this button need; 0 without the button
      int MenuTitleWidth();
      bool DrawsSoloInPane() const { return m_drawSoloInPane; }
      
      int               instrumentTypeId;

protected:
      int               m_cap_flag;
      int               m_TitleHeight;
      wxString          m_title;

      virtual void Draw(wxGCDC* dc) = 0;
private:
    int MenuButtonWidth() const { return 3 * m_TitleHeight / 2; }
    bool m_drawSoloInPane;
    bool m_menuButton;
    InstrumentLook *m_look;
};

class TacticsInstrument_Single : public TacticsInstrument
{
public:
      TacticsInstrument_Single(wxWindow *pparent, wxWindowID id, wxString title, int cap, wxString format);
      ~TacticsInstrument_Single(){}

      wxSize GetSize( int orient, wxSize hint );
      void SetData(int st, double data, wxString unit);

protected:
      wxString          m_data;
      wxString          m_format;
      int               m_DataHeight;

      void Draw(wxGCDC* dc);
};

class TacticsInstrument_Position : public TacticsInstrument
{
public:
      TacticsInstrument_Position(wxWindow *pparent, wxWindowID id, wxString title, int cap_flag1=OCPN_DBP_STC_LAT, int cap_flag2=OCPN_DBP_STC_LON);
      ~TacticsInstrument_Position(){}

      wxSize GetSize( int orient, wxSize hint );
      void SetData(int st, double data, wxString unit);

protected:
      wxString          m_data1;
      wxString          m_data2;
      int               m_cap_flag1;
      int               m_cap_flag2;
      int               m_DataHeight;

      void Draw(wxGCDC* dc);
};

#endif
