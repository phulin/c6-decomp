#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Game::Climate {

// Native base: protected virtual GameCore::Game::Climate::ClimateData
class ResourceModel {
protected:
    // XP2 declaration 0x2730cf0
    ResourceModel();
public:
    // XP2 declaration 0x2730dc0
    ~ResourceModel();
    // XP2 declaration 0x2c87c30
    int GetPlayerResourceConsumption(GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource, bool bLastTurn) const;
    // XP2 declaration 0x2c87c50
    int GetPlayerResourceCO2Footprint(GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource, bool bLastTurn) const;
    // XP2 declaration 0x2c87c60
    int GetPlayerCarbonSequestered(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2cb7330
    int GetPlayerRawResourceConsumption(GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource, bool bLastTurn) const;
};

} // namespace xp2::GameCore::Game::Climate
