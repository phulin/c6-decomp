#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Manager.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
namespace GameCore::Game::Climate {
inline float Manager::GetTemperatureChange() const {
    return m_kValues.GetTemperatureChange();
}
}
namespace GameCore::Game::Climate {
inline const GameCore::Game::Climate::AtmosphereModel & Manager::GetAtmosphereModel() const { return m_kValues; }
}
namespace GameCore::Game::Climate {
inline int Manager::GetClimateChangeLevel() const {
    return m_kValues.GetClimateChangeLevel();
}
}
namespace GameCore::Game::Climate {
inline int Manager::GetClimateChangeForLastSeaLevelEvent() const {
    return m_kValues.GetClimateChangeForLastSeaLevelEvent();
}
}
namespace GameCore::Game::Climate {
inline int Manager::GetTotalCO2Footprint() const {
    return m_kValues.GetTotalCO2Footprint();
}
}
namespace GameCore::Game::Climate {
inline int Manager::GetPlayerCO2Footprint(GameCore::PlayerTypes ePlayer, bool bLastTurn) const {
    return m_kValues.GetPlayerCO2Footprint(ePlayer, bLastTurn);
}
}
namespace GameCore::Game::Climate {
inline int Manager::GetPlayerThisTurnCO2(GameCore::PlayerTypes ePlayer) const {
    return m_kValues.GetPlayerThisTurnCO2(ePlayer);
}
}
namespace GameCore::Game::Climate {
inline int Manager::GetPlayerLastTurnCO2(GameCore::PlayerTypes ePlayer) const {
    return m_kValues.GetPlayerLastTurnCO2(ePlayer);
}
}
namespace GameCore::Game::Climate {
inline int Manager::GetLastTurnAverageCO2() const {
    return m_kValues.GetLastTurnAverageCO2();
}
}
namespace GameCore::Game::Climate {
inline int Manager::GetLastTurnWorstCO2() const {
    return m_kValues.GetLastTurnWorstCO2();
}
}
namespace GameCore::Game::Climate {
inline void Manager::ChangeTilesFlooded(int iDelta) {
    m_kValues.ChangeTilesFlooded(iDelta);
}
}
namespace GameCore::Game::Climate {
inline void Manager::ChangeTilesSubmerged(int iDelta) {
    m_kValues.ChangeTilesSubmerged(iDelta);
}
}
namespace GameCore::Game::Climate {
inline int Manager::GetCO2FootprintModifier() const {
    return m_kValues.GetCO2FootprintModifier();
}
}
namespace GameCore::Game::Climate {
inline void Manager::PostUnserialize() {
    InitializeLists();
}
}
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
inline void GameCore::Game::Climate::Manager::Uninitialize() {
}
namespace GameCore::Game::Climate {
inline void Manager::InitializeLists() {
    m_kValues.EditValues().InitializeLists();
}
}
namespace GameCore::Game::Climate {
inline ::String::Basic Manager::GetOneOffName(int iPlotIndex) {
    return GetDroughtName(iPlotIndex);
}
}
namespace GameCore::Game::Climate {
inline bool Manager::HaltStormFertility() const {
    return m_kValues.HaltStormFertility();
}
}
namespace GameCore::Game::Climate {
inline const GameCore::Game::Climate::SeaLevelModel & Manager::GetSeaLevelModel() const { return m_kValues; }
}
namespace GameCore::Game::Climate {
inline int Manager::GetClimateChangeFromRealism() const {
    return m_kValues.GetClimateChangeFromRealism();
}
}
namespace GameCore::Game::Climate {
inline void Manager::SetClimateChangeForLastSeaLevelEvent(int iLevel) {
    m_kValues.SetClimateChangeForLastSeaLevelEvent(iLevel);
}
}
namespace GameCore::Game::Climate {
inline int Manager::GetSeverityForLastSeaLevelEvent() const {
    return m_kValues.GetSeverityForLastSeaLevelEvent();
}
}
namespace GameCore::Game::Climate {
inline void Manager::SetSeverityForLastSeaLevelEvent(int iLevel) {
    m_kValues.SetSeverityForLastSeaLevelEvent(iLevel);
}
}
namespace GameCore::Game::Climate {
inline int Manager::GetFertilityRemovalChance() const {
    return m_kValues.GetFertilityRemovalChance();
}
}
namespace GameCore::Game::Climate {
inline Manager::~Manager() {}
}
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.parts/PossibleEvent.inl"
namespace GameCore::Game::Climate {
inline bool Manager::IsTerrainValid(GameCore::Game::PossibleEvent & kEvent, GameCore::TerrainTypes eTerrain) const {
    return IsTerrainValid(kEvent.m_eRandomEvent, eTerrain);
}
}
namespace GameCore::Game::Climate {
inline bool Manager::IsFeatureValid(GameCore::Game::PossibleEvent & kEvent, GameCore::FeatureTypes eFeature) const {
    return IsFeatureValid(kEvent.m_eRandomEvent, eFeature);
}
}
