// launcher.h -- the launcher window: the game files, then Play. The pages of Game settings (Version, Options,
// Graphics, Amiga features, Key bindings) are shown in the window in its place.
#pragma once

#include <wx/frame.h>

#include <utility>
#include <vector>

#include "keys.h"

class wxButton;
class wxCheckBox;
class wxChoice;
class wxPanel;
class wxRadioButton;
class wxSimplebook;
class wxSizer;
class wxSpinCtrl;
class wxStaticBitmap;
class wxStaticText;
class wxTextCtrl;

extern const char* const APP_TITLE;

// The values of the check boxes, radio buttons, choices and spin controls on a page, to put back on Cancel.
class PageValues {
public:
    void Take(wxWindow* page);
    // Puts the values back without events; the caller updates what depends on them.
    void Restore() const;
    void Clear() { values_.clear(); }

private:
    std::vector<std::pair<wxWindow*, int>> values_;
};

// Game settings > Graphics.
struct Look {
    int resScale = 4;        // --res-scale
    bool spriteMax = true;   // --sprite-detail max / auto
    int frameRate = 60;      // --frame-rate
};

class LauncherFrame : public wxFrame {
public:
    LauncherFrame();

private:
    wxWindow* CreateMainPage(wxWindow* parent);
    wxWindow* CreateVersionPage(wxWindow* parent);
    wxWindow* CreateOptionsPage(wxWindow* parent);
    wxWindow* CreateGraphicsPage(wxWindow* parent);
    wxWindow* CreateAmigaPage(wxWindow* parent);
    wxSizer* CreateFeatureGrid(wxWindow* parent, bool look);
    wxWindow* CreateKeysPage(wxWindow* parent);
    wxSizer* CreatePageButtons(wxWindow* page, wxButton* defaults, const wxString& what);
    void CreateMenus();
#ifdef __WXMSW__
    WXLRESULT MSWWindowProc(WXUINT msg, WXWPARAM wParam, WXLPARAM lParam) override;
#endif

    bool AmigaChosen() const;
    // Shows the Amiga disk row and enables Game settings > Amiga features for the Amiga version.
    void ShowVersion();
    // Checks the folders and the program and enables Play to match.
    void UpdateState();
    // The "All Amiga features" box from the features on its page: on, off or some.
    void UpdateAllBox();
    void Browse(wxTextCtrl* text, bool folder, const wxString& title);
    void Play();
    void About();
    void Preferences();
    void SetTopmost(bool on);
    void Save();

    // The pages shown in place of the main one: Version, Options, Graphics, Amiga features and Key bindings.
    void OpenPage(int page);
    void ApplyPage();
    void CancelPage();
    void ClosePage();
    int FitWidth(wxWindow* page, bool wide) const;
    void FitPage();
    void ShowLook(const Look& look);
    Look EditedLook() const;
    void ChangeKey(int action);
    void ShowEditedKeys();

    wxSimplebook* book_ = nullptr;
    wxRadioButton* pc_ = nullptr;
    wxRadioButton* amigaVersion_ = nullptr;
    wxTextCtrl* folder_ = nullptr;
    wxStaticText* diskLabel_ = nullptr;
    wxTextCtrl* disk_ = nullptr;
    wxButton* diskBrowse_ = nullptr;
    wxTextCtrl* program_ = nullptr;
    wxStaticBitmap* statusIcon_ = nullptr;
    wxStaticText* statusNote_ = nullptr;
    wxCheckBox* biosKeys_ = nullptr;
    wxCheckBox* allAmiga_ = nullptr;
    // In the order of AMIGA_FEATURES: on the Amiga features page, or on the Graphics page if they only change the
    // picture.
    std::vector<wxCheckBox*> features_;
    wxButton* play_ = nullptr;

    // The values on the page when it was opened (all but Key bindings), for Cancel.
    PageValues opened_;

    // The Graphics page.
    wxChoice* scale_ = nullptr;
    wxCheckBox* fullscreen_ = nullptr;
    wxWindow* amigaLookBox_ = nullptr;  // the Amiga features that only change the picture
    wxChoice* resolution_ = nullptr;
    wxChoice* detail_ = nullptr;
    wxSpinCtrl* frameRate_ = nullptr;
    Look look_;  // saved

    // The Key bindings page: one button per action.
    std::vector<wxButton*> keyButtons_;
    keys::Bindings bindings_;  // saved
    keys::Bindings edited_;    // on the Key bindings page

    bool topmost_ = false;
    bool loading_ = true;  // no edits are recorded while the window is built
};
