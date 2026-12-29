#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
namespace GameCore::Game::Climate {
inline int ResourceModel::GetPlayerResourceConsumption(GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource, bool bLastTurn) const {
    return ClimateData::GetPlayerResourceConsumption(ePlayer, eResource, bLastTurn);
}
}
namespace GameCore::Game::Climate {
inline int ResourceModel::GetPlayerRawResourceConsumption(GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource, bool bLastTurn) const {
    return ClimateData::GetPlayerRawResourceConsumption(ePlayer, eResource, bLastTurn);
}
}
namespace GameCore::Game::Climate {
inline int ResourceModel::GetPlayerResourceCO2Footprint(GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource, bool bLastTurn) const {
    return ClimateData::GetPlayerResourceCO2Footprint(ePlayer, eResource, bLastTurn);
}
}
namespace GameCore::Game::Climate {
inline int ResourceModel::GetPlayerCarbonSequestered(GameCore::PlayerTypes ePlayer) const {
    return ClimateData::GetPlayerCarbonSequestered(ePlayer);
}
}
