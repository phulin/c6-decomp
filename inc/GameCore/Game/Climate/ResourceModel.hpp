#pragma once

#include "Libraries.hpp"

class FAutoArchive;

#include "GameCore/Game/Climate/CO2ByUsageTypeList.hpp"
#include "GameCore/Game/Climate/CarbonSequesteredList.hpp"
#include "GameCore/Game/Climate/ClimateData.hpp"
#include "GameCore/Game/Climate/ResourceConsumedList.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/ResourceTypes.hpp"

namespace GameCore::Game::Climate {

class ResourceModel : protected virtual GameCore::Game::Climate::ClimateData {
public:
    // XP2 declaration 0x2c87c30
    int GetPlayerResourceConsumption(GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource, bool bLastTurn) const;
    // XP2 declaration 0x2cb7330
    int GetPlayerRawResourceConsumption(GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource, bool bLastTurn) const;
    // XP2 declaration 0x2c87c50
    int GetPlayerResourceCO2Footprint(GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource, bool bLastTurn) const;
    const GameCore::Game::Climate::ResourceConsumedList & GetResourceConsumedList() const;
    // XP2 declaration 0x2a13540
    const GameCore::Game::Climate::CO2ByUsageTypeList & GetCO2ByUsageTypeList() const;
    // XP2 declaration 0x2c87c60
    int GetPlayerCarbonSequestered(GameCore::PlayerTypes ePlayer) const;
    const GameCore::Game::Climate::CarbonSequesteredList & GetCarbonSequesteredList() const;
protected:
    // XP2 declaration 0x2730cf0
    ResourceModel();
    ResourceModel(FAutoArchive &);
};

} // namespace GameCore::Game::Climate
