#pragma once
#include "GameCore/Game/Climate/ClimateData.hpp"
#include "FAutoVariableAccess.inl"
namespace GameCore::Game::Climate {
inline int ClimateData::GetClimateChangeForLastSeaLevelEvent() const {
    return m_iClimateChangeForLastSeaLevelEvent.get();
}
}
namespace GameCore::Game::Climate {
inline int ClimateData::GetSeverityForLastSeaLevelEvent() const {
    return m_iSeverityForLastSeaLevelEvent.get();
}
}
namespace GameCore::Game::Climate {
inline int ClimateData::GetPlayerThisTurnCO2(GameCore::PlayerTypes ePlayer) const {
    return m_aThisTurnCO2Footprint.get()[static_cast<uint>(ePlayer)];
}
}
namespace GameCore::Game::Climate {
inline int ClimateData::GetPlayerLastTurnCO2(GameCore::PlayerTypes ePlayer) const {
    return m_aLastTurnCO2Footprint.get()[static_cast<uint>(ePlayer)];
}
}
namespace GameCore::Game::Climate {
inline int ClimateData::GetLastTurnWorstCO2() const {
    return m_iLastTurnWorstCO2Footprint.get();
}
}
namespace GameCore::Game::Climate {
inline int ClimateData::GetLastTurnAverageCO2() const {
    return m_iLastTurnAverageCO2Footprint.get();
}
}
namespace GameCore::Game::Climate {
inline int ClimateData::GetTilesFlooded() const {
    return m_iTilesFlooded.get();
}
}
namespace GameCore::Game::Climate {
inline int ClimateData::GetTilesSubmerged() const {
    return m_iTilesSubmerged.get();
}
}
namespace GameCore::Game::Climate {
inline int ClimateData::GetTotalForestedTiles() const {
    return m_iTotalForestedTiles.get();
}
}
namespace GameCore::Game::Climate {
inline int ClimateData::GetTurnFirstResourceConsumed() const {
    return m_iTurnFirstResourceConsumed.get();
}
}
namespace GameCore::Game::Climate {
inline int ClimateData::GetCumulativeDeforestationPoints() const {
    return m_iCumulativeDeforestationPoints.get();
}
}
namespace GameCore::Game::Climate {
inline int ClimateData::GetCO2FootprintModifier() const {
    return m_iCO2FootprintModifier.get();
}
}
namespace GameCore::Game::Climate {
inline GameCore::DeforestationTypes ClimateData::GetDeforestationType() const {
    return m_eDeforestationType.get();
}
}
namespace GameCore::Game::Climate {
inline int ClimateData::GetNextIceLossTurns() const {
    return m_iNextIceLossTurns.get();
}
}
namespace GameCore::Game::Climate {
inline int ClimateData::GetNextSeaLevelRiseTurns() const {
    return m_iNextSeaLevelRiseTurns.get();
}
}
namespace GameCore::Game::Climate {
inline bool ClimateData::HaltFloodFertility() const {
    return m_bHaltFloodFertility.get();
}
}
namespace GameCore::Game::Climate {
inline bool ClimateData::HaltStormFertility() const {
    return m_bHaltStormFertility.get();
}
}
namespace GameCore::Game::Climate {
inline int ClimateData::GetFertilityRemovalChance() const {
    return m_iFertilityRemovalChance.get();
}
}
namespace GameCore::Game::Climate {
inline const GameCore::Game::Climate::CO2ByUsageTypeList & ClimateData::GetCO2ByUsageTypeList() const {
    return m_aCO2ByUsageType.get();
}
}
namespace GameCore::Game::Climate {
inline bool ClimateData::HaveActiveDrought() const {
    return m_aActiveDroughts.size() != 0;
}
}
