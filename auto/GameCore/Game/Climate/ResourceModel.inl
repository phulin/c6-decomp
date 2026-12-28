#pragma once
#include "GameCore/Game/Climate/ResourceModel.hpp"
#include "GameCore/Game/Climate/ClimateData.hpp"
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
