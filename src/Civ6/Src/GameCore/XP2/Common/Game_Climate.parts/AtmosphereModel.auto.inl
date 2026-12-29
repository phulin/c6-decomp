#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
namespace GameCore::Game::Climate {
inline float AtmosphereModel::GetTemperatureChange() const { return ClimateData::GetTemperatureChange(); }
}
namespace GameCore::Game::Climate {
inline bool AtmosphereModel::HaltStormFertility() const { return ClimateData::HaltStormFertility(); }
}
namespace GameCore::Game::Climate {
inline bool AtmosphereModel::HaltFloodFertility() const { return ClimateData::HaltFloodFertility(); }
}
namespace GameCore::Game::Climate {
inline GameCore::FixedPoint AtmosphereModel::GetCurrentAverageTemperature() const {
    return ClimateData::GetCurrentAverageTemperature();
}
}
namespace GameCore::Game::Climate {
inline int AtmosphereModel::GetTotalCO2Footprint() const {
    return ClimateData::GetTotalCO2Footprint();
}
}
namespace GameCore::Game::Climate {
inline int AtmosphereModel::GetPlayerCO2Footprint(GameCore::PlayerTypes ePlayer, bool bLastTurn) const {
    return ClimateData::GetPlayerCO2Footprint(ePlayer, bLastTurn);
}
}
namespace GameCore::Game::Climate {
inline int AtmosphereModel::GetPlayerThisTurnCO2(GameCore::PlayerTypes ePlayer) const {
    return ClimateData::GetPlayerThisTurnCO2(ePlayer);
}
}
namespace GameCore::Game::Climate {
inline int AtmosphereModel::GetPlayerLastTurnCO2(GameCore::PlayerTypes ePlayer) const {
    return ClimateData::GetPlayerLastTurnCO2(ePlayer);
}
}
namespace GameCore::Game::Climate {
inline int AtmosphereModel::GetLastTurnWorstCO2() const {
    return ClimateData::GetLastTurnWorstCO2();
}
}
namespace GameCore::Game::Climate {
inline int AtmosphereModel::GetLastTurnAverageCO2() const {
    return ClimateData::GetLastTurnAverageCO2();
}
}
namespace GameCore::Game::Climate {
inline int AtmosphereModel::GetTotalForestedTiles() const {
    return ClimateData::GetTotalForestedTiles();
}
}
namespace GameCore::Game::Climate {
inline int AtmosphereModel::GetTurnFirstResourceConsumed() const {
    return ClimateData::GetTurnFirstResourceConsumed();
}
}
namespace GameCore::Game::Climate {
inline int AtmosphereModel::GetCumulativeDeforestationPoints() const {
    return ClimateData::GetCumulativeDeforestationPoints();
}
}
namespace GameCore::Game::Climate {
inline int AtmosphereModel::GetCO2FootprintModifier() const {
    return ClimateData::GetCO2FootprintModifier();
}
}
namespace GameCore::Game::Climate {
inline GameCore::DeforestationTypes AtmosphereModel::GetDeforestationType() const {
    return ClimateData::GetDeforestationType();
}
}
namespace GameCore::Game::Climate {
inline int AtmosphereModel::GetNextIceLossTurns() const {
    return ClimateData::GetNextIceLossTurns();
}
}
namespace GameCore::Game::Climate {
inline int AtmosphereModel::GetNextSeaLevelRiseTurns() const {
    return ClimateData::GetNextSeaLevelRiseTurns();
}
}
namespace GameCore::Game::Climate {
inline int AtmosphereModel::GetFertilityRemovalChance() const {
    return ClimateData::GetFertilityRemovalChance();
}
}
