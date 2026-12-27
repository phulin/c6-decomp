#pragma once

#include "Libraries.hpp"

class FAutoArchive;

#include "GameCore/Game/Climate/ClimateData.hpp"

namespace GameCore::Game::Climate {

class SeaLevelModel : protected virtual GameCore::Game::Climate::ClimateData {
public:
    // XP2 declaration 0x29752e0
    int GetClimateChangeForLastSeaLevelEvent() const;
    // XP2 declaration 0x2975310
    int GetSeverityForLastSeaLevelEvent() const;
    // XP2 declaration 0x2c87b70
    int GetTilesFlooded() const;
    // XP2 declaration 0x2c87b80
    int GetTilesSubmerged() const;
protected:
    // XP2 declaration 0x2730cd0
    SeaLevelModel();
    SeaLevelModel(FAutoArchive &);
};

} // namespace GameCore::Game::Climate
