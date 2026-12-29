#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Map_Visibility_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
namespace GameCore::Map::Player::Visibility {
inline int Builder::ChangeVisibilityCount(PlayerTypes ePlayer, int iPlot, int iDelta) {
    auto& manager = Map::EditInstance().GetPlayerVisibility();
    if (!manager.IsValid(ePlayer)) return 0;
    auto& visibility = manager.EditVisibility(ePlayer);
    visibility.ChangeGroupVisibilityCount(EXPLICIT, iPlot, iDelta);
    return visibility.ChangeGroupVisibilityCount(COMBINED, iPlot, iDelta);
}
}
