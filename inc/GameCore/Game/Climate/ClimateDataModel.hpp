#pragma once

#include "Libraries.hpp"

class FAutoArchive;
namespace GameCore::Game::Climate { class ClimateData; }

#include "GameCore/Game/Climate/AtmosphereModel.hpp"
#include "GameCore/Game/Climate/DroughtModel.hpp"
#include "GameCore/Game/Climate/OneOffModel.hpp"
#include "GameCore/Game/Climate/ResourceModel.hpp"
#include "GameCore/Game/Climate/SeaLevelModel.hpp"
#include "GameCore/Game/Climate/StormModel.hpp"

namespace GameCore::Game::Climate {

class ClimateDataModel : public virtual GameCore::Game::Climate::SeaLevelModel, public virtual GameCore::Game::Climate::AtmosphereModel, public virtual GameCore::Game::Climate::ResourceModel, public virtual GameCore::Game::Climate::StormModel, public virtual GameCore::Game::Climate::DroughtModel, public virtual GameCore::Game::Climate::OneOffModel {
public:
    // XP2 declaration 0x2730d30
    ClimateDataModel() = default;
    // XP2 declaration 0x243d5d0
    int GetClimateChangeLevel() const;
    // XP2 declaration 0x2975300
    int GetClimateChangeFromRealism() const;
    // XP2 declaration 0x2c87e20
    int GetClimateChangeFromTemperature() const;
    // XP2 declaration 0x2730910
    const GameCore::Game::Climate::ClimateData & GetValues() const;
protected:
    // XP2 declaration 0x2975250
    ClimateDataModel(FAutoArchive & kParentArchive);
};

} // namespace GameCore::Game::Climate
