#include "GameCore/Map/Player/Visibility/Builder.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Manager.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Functions.hpp"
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

// Linux XP2 RVA 0x2a4fe30
int Builder::ChangeVisibilityCount(PlayerTypes ePlayer, int iPlot, int iDelta) {
    auto& manager = Map::EditInstance().GetPlayerVisibility();
    if (!manager.IsValid(ePlayer)) return 0;
    auto& visibility = manager.EditVisibility(ePlayer);
    visibility.ChangeGroupVisibilityCount(EXPLICIT, iPlot, iDelta);
    return visibility.ChangeGroupVisibilityCount(COMBINED, iPlot, iDelta);
}

} // namespace GameCore::Map::Player::Visibility
