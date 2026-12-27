// Dialogs on Android: a header bar, a resize corner, and sizes that follow
// the screen.
//
// Android draws no title bar, so there is nothing to drag and no X to tap,
// and its wxWidgets does not scale fixed fonts and pixel sizes. Everything
// here is sized from OpenCPN's own dialog font, which OpenCPN sets for the
// screen and the user's font settings.
//
// For a test on a desktop, compile with OWN_TITLE_ROW defined.

#ifndef ANDROID_DIALOG_H_
#define ANDROID_DIALOG_H_

#if defined(__OCPN__ANDROID__) && !defined(OWN_TITLE_ROW)
#define OWN_TITLE_ROW
#endif

#ifdef OWN_TITLE_ROW

#include <functional>
#include <map>
#include <vector>

#include <wx/wx.h>

namespace android_dialog {

// The part of the screen for windows: inside OpenCPN's window, so not under
// the status bar or the navigation bar.
wxRect UsableScreen();

// Puts the window at this place and size, or as near as fits on the screen.
void PlaceOnScreen(wxWindow* window, wxRect rect);

// How the header bar and the resize corner act on what they belong to: a
// dialog, or a pane of OpenCPN's wxAuiManager.
struct Frame {
  std::function<wxRect()> rect;                 // on the screen
  std::function<void(const wxPoint&)> move;     // top left corner to here
  std::function<void(const wxSize&)> resize;    // the user asks for this size
  std::function<void()> close;                  // the X
  std::function<void()> changed;                // moving or resizing has ended
};

// The header bar: drag it to move the window, tap the X to close it.
class TitleRow : public wxPanel {
public:
  TitleRow(wxWindow* parent, const wxString& caption, const Frame& frame);
  void SetCaption(const wxString& caption) { m_text->SetLabel(caption); }
  void SetColours();

private:
  void DragTo(wxPoint pos);

  Frame m_frame;
  wxStaticText* m_text;
  wxButton* m_button;
  wxPoint m_start;
};

// The corner to drag for resizing
wxWindow* NewResizeGrip(wxWindow* parent, const Frame& frame);

// Puts a header bar above the dialog's contents and a resize corner below
// them. changed: the user has finished moving or resizing the dialog.
TitleRow* AddTitleRow(wxDialog* dialog,
                      std::function<void()> changed = std::function<void()>());

// Point size of OpenCPN's dialog font.
int DialogFontSize();

// Gives the window and its controls OpenCPN's dialog font at this size, but
// not the header bar, which stays easy to tap. design: the point size that
// the layout uses for normal text. Controls with a larger or smaller font
// keep that order, closer together; 0 makes all text the same size.
void SetTextSize(wxWindow* window, int points, int design = 0);

// The largest text, from smallest to largest points, with which the dialog's
// contents fit in this client size. apply(points) sets the text size and the
// sizes that depend on it. The size found is applied and returned.
int FitText(wxDialog* dialog, const wxSize& room, int smallest, int largest,
            int current, std::function<void(int)> apply);

// A page of settings that scrolls when it does not fit
wxPanel* NewScrolledPage(wxWindow* parent);

// Call at the end of a dialog's constructor: header bar, resize corner, text,
// controls and colours, as large as the contents need and the screen allows.
// pages: the pages made with NewScrolledPage, if any.
void SetUpDialog(wxDialog* dialog, const std::vector<wxPanel*>& pages =
                                       std::vector<wxPanel*>());

// How much larger than on a desktop screen things must be drawn here
double ScreenScale();

// Least size for a control with this text in it, for a finger to hit.
wxSize TouchSize(wxWindow* control, const wxString& text);

// OpenCPN's dialog colours for its current scheme: day, dusk or night
struct Colours {
  wxColour back;   // of the dialog
  wxColour field;  // of boxes and buttons
  wxColour text;
  double light;    // 1 by day, less at dusk and night
};
Colours OpenCPNColours();

// For a dialog without colours of its own: OpenCPN's colours, and check
// boxes, radio buttons, scroll bars, number boxes and buttons that are scaled
// with the text. Call again when the colour scheme changes.
void StyleControls(wxDialog* dialog);

// Style for a window with buttons or a slider on a background of this colour
void StylePane(wxWindow* window, const wxColour& back, const wxColour& text,
               int lineHeight);

// For a dialog that gives its buttons and boxes their own colours. Qt's
// Android style ignores the colours set through wxWidgets, so this passes
// them on, darker at dusk and night. done: what each control has now, so that
// only changes are sent.
void SyncColours(wxWindow* window, std::map<wxWindow*, wxString>& done);

}  // namespace android_dialog

#endif  // OWN_TITLE_ROW

#endif  // ANDROID_DIALOG_H_
