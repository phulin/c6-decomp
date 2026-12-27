#pragma once

#include "Libraries.hpp"

class FAutoArchive;

#include "GameCore/DeforestationTypes.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/Game/Climate/ClimateData.hpp"
#include "GameCore/PlayerTypes.hpp"

namespace GameCore::Game::Climate {

class AtmosphereModel : protected virtual GameCore::Game::Climate::ClimateData {
public:
    // XP2 declaration 0x29744a0
    float GetTemperatureChange() const;
    // XP2 declaration 0x2c87bc0
    GameCore::FixedPoint GetCurrentAverageTemperature() const;
    // XP2 declaration 0x2a13b60
    int GetTotalCO2Footprint() const;
    // XP2 declaration 0x243d090
    int GetPlayerCO2Footprint(GameCore::PlayerTypes ePlayer, bool bLastTurn) const;
    // XP2 declaration 0x2939640
    int GetPlayerThisTurnCO2(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2939670
    int GetPlayerLastTurnCO2(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x29396a0
    int GetLastTurnWorstCO2() const;
    // XP2 declaration 0x29396c0
    int GetLastTurnAverageCO2() const;
    // XP2 declaration 0x2c87be0
    int GetTotalForestedTiles() const;
    // XP2 declaration 0x29743a0
    int GetTurnFirstResourceConsumed() const;
    // XP2 declaration 0x2c87bf0
    int GetCumulativeDeforestationPoints() const;
    // XP2 declaration 0x29752d0
    int GetCO2FootprintModifier() const;
    // XP2 declaration 0x2c87c00
    GameCore::DeforestationTypes GetDeforestationType() const;
    // XP2 declaration 0x2c87c10
    int GetNextIceLossTurns() const;
    // XP2 declaration 0x2c87c20
    int GetNextSeaLevelRiseTurns() const;
    // XP2 declaration 0x2dea090
    bool HaltFloodFertility() const;
    // XP2 declaration 0x2975390
    bool HaltStormFertility() const;
    // XP2 declaration 0x29753b0
    int GetFertilityRemovalChance() const;
protected:
    // XP2 declaration 0x2730ce0
    AtmosphereModel();
    AtmosphereModel(FAutoArchive &);
};

} // namespace GameCore::Game::Climate
