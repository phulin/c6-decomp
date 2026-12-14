#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Game::Climate {

// Native base: public virtual GameCore::Game::Climate::SeaLevelModel
// Native base: public virtual GameCore::Game::Climate::AtmosphereModel
// Native base: public virtual GameCore::Game::Climate::ResourceModel
// Native base: public virtual GameCore::Game::Climate::StormModel
// Native base: public virtual GameCore::Game::Climate::DroughtModel
// Native base: public virtual GameCore::Game::Climate::OneOffModel
class ClimateDataModel {
public:
    // XP2 declaration 0x2730d30
    ClimateDataModel();
    // XP2 declaration 0x273a880
    ~ClimateDataModel();
    // XP2 declaration 0x2c87e20
    int GetClimateChangeFromTemperature() const;
};

} // namespace xp2::GameCore::Game::Climate
