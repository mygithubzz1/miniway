#include "kiway_player.h"
#include "kiway.h"

KIWAY_PLAYER::KIWAY_PLAYER(wxWindow* aParent, KIWAY* aKiway, const wxString& aTitle)
    : wxFrame(aParent, wxID_ANY, aTitle), m_kiway(aKiway) {}

KIWAY_PLAYER::~KIWAY_PLAYER() {}