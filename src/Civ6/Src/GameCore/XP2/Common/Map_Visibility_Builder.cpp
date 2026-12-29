#include "Civ6/Src/GameCore/XP2/Common/Map_Visibility_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "au/GameCore/Map/Player/Visibility/Builder.cpp.h"

namespace GameCore::Map::Player::Visibility {

// Linux XP2 RVA 0x2a4fdb0
void Builder::SetRevealed(PlayerTypes ePlayer, int iPlot, bool bRevealed) {
    auto& manager = Map::EditInstance().GetPlayerVisibility();
    if (!manager.IsValid(ePlayer)) return;
    auto& visibility = manager.EditVisibility(ePlayer);
    visibility.SetGroupRevealed(EXPLICIT, iPlot, bRevealed);
    visibility.SetGroupRevealed(COMBINED, iPlot, bRevealed);
}

} // namespace GameCore::Map::Player::Visibility
