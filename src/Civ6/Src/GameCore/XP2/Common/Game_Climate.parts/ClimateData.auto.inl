#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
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
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/OneOffID.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Drought.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/DroughtID.inl"
namespace GameCore::Game::Climate {
inline bool ClimateData::IsOneOffRevealed(const GameCore::OneOffID kID, GameCore::PlayerTypes ePlayer) const {
    const GameCore::Game::Climate::OneOff * kOneOff = GetOneOffByID(kID);
    return kOneOff && IsOneOffRevealed(*kOneOff, ePlayer);
}
}
namespace GameCore::Game::Climate {
inline bool ClimateData::IsOneOffRevealed(const GameCore::Game::Climate::OneOff & kOneOff, GameCore::PlayerTypes ePlayer) const {
    const GameCore::Player::Instance & kPlayer = GameCore::Context::Globals::GetPlayer(ePlayer);
    GameCore::Game::Climate::PlotIndexVector kPlots;
    GetOneOffPlots(kOneOff, kPlots);
    for (int iPlotIndex : kPlots)
        if (kPlayer.GetVisibility().IsRevealed(static_cast<uint>(iPlotIndex))) return true;
    return false;
}
}
namespace GameCore::Game::Climate {
inline const GameCore::Game::Climate::Drought * ClimateData::GetDroughtByIndex(int iDroughtIndex) const {
    if (iDroughtIndex < 0 || iDroughtIndex >= static_cast<int>(m_aDroughts.get().size())) return nullptr;
    return &m_aDroughts.get()[iDroughtIndex];
}
}
namespace GameCore::Game::Climate {
inline GameCore::DroughtID ClimateData::GetFirstActiveDrought() const {
    return HaveActiveDrought() ? m_aActiveDroughts[0] : DroughtID();
}
}
namespace GameCore::Game::Climate {
inline GameCore::DroughtID ClimateData::GetNextActiveDrought(const GameCore::DroughtID kID) const {
    for (auto it = m_aActiveDroughts.begin(); it != m_aActiveDroughts.end(); ++it) {
        if (*it == kID) {
            if (++it != m_aActiveDroughts.end()) return *it;
            break;
        }
    }
    return DroughtID();
}
}
namespace GameCore::Game::Climate {
inline bool ClimateData::IsDroughtActive(const GameCore::DroughtID kID) const {
    const auto* drought = GetDroughtByID(kID);
    return drought && drought->IsActive();
}
}
namespace GameCore::Game::Climate {
inline const GameCore::Game::Climate::OneOff * ClimateData::GetOneOffByIndex(int iOneOffIndex) const {
    if (iOneOffIndex < 0 || iOneOffIndex >= static_cast<int>(m_aOneOffs.get().size())) return nullptr;
    return &m_aOneOffs.get()[iOneOffIndex];
}
}
namespace GameCore::Game::Climate {
inline bool ClimateData::IsDroughtRevealed(const GameCore::DroughtID kID, GameCore::PlayerTypes ePlayer) const {
    if (!IsDroughtActive(kID)) return false;
    const GameCore::Player::Instance & kPlayer = GameCore::Context::Globals::GetPlayer(ePlayer);
    GameCore::Game::Climate::PlotIndexVector kPlots;
    GetDroughtPlots(kID, kPlots);
    for (int iPlotIndex : kPlots)
        if (kPlayer.GetVisibility().IsRevealed(static_cast<uint>(iPlotIndex))) return true;
    return false;
}
}
