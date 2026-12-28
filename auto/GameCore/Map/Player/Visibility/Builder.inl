#pragma once
#include "GameCore/Map/Player/Visibility/Builder.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Manager.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Functions.hpp"
namespace GameCore::Map::Player::Visibility {
inline int Builder::ChangeVisibilityCount(PlayerTypes ePlayer, int iPlot, int iDelta) {
    auto& manager = Map::EditInstance().GetPlayerVisibility();
    if (!manager.IsValid(ePlayer)) return 0;
    auto& visibility = manager.EditVisibility(ePlayer);
    visibility.ChangeGroupVisibilityCount(EXPLICIT, iPlot, iDelta);
    return visibility.ChangeGroupVisibilityCount(COMBINED, iPlot, iDelta);
}
}
