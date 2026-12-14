#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Game::Climate {

// Native base: protected virtual GameCore::Game::Climate::ClimateData
class AtmosphereModel {
protected:
    // XP2 declaration 0x2730ce0
    AtmosphereModel();
public:
    // XP2 declaration 0x2730dd0
    ~AtmosphereModel();
    // XP2 declaration 0x2c87bc0
    GameCore::FixedPoint GetCurrentAverageTemperature() const;
    // XP2 declaration 0x2c87be0
    int GetTotalForestedTiles() const;
    // XP2 declaration 0x2c87bf0
    int GetCumulativeDeforestationPoints() const;
    // XP2 declaration 0x2c87c00
    GameCore::DeforestationTypes GetDeforestationType() const;
    // XP2 declaration 0x2c87c10
    int GetNextIceLossTurns() const;
    // XP2 declaration 0x2c87c20
    int GetNextSeaLevelRiseTurns() const;
};

} // namespace xp2::GameCore::Game::Climate
