#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ClimateDataModel.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.h"
namespace GameCore::Game::Climate {
inline ClimateDataHandler::ClimateDataHandler(FAutoArchive & kParentArchive)
    : ClimateData(),
      SeaLevelModel(),
      AtmosphereModel(),
      ResourceModel(),
      StormModel(),
      DroughtModel(),
      OneOffModel(),
      ClimateDataModel(kParentArchive) {}
}
namespace GameCore::Game::Climate {
inline GameCore::Game::Climate::ClimateData & ClimateDataHandler::EditValues() { return *this; }
}
namespace GameCore::Game::Climate {
inline void ClimateDataHandler::SetClimateChangeForLastSeaLevelEvent(int iLevel) {
    m_iClimateChangeForLastSeaLevelEvent = iLevel;
}
}
namespace GameCore::Game::Climate {
inline void ClimateDataHandler::SetSeverityForLastSeaLevelEvent(int iLevel) {
    m_iSeverityForLastSeaLevelEvent = iLevel;
}
}
namespace GameCore::Game::Climate {
inline void ClimateDataHandler::ChangeTilesFlooded(int iDelta) {
    m_iTilesFlooded += iDelta;
}
}
namespace GameCore::Game::Climate {
inline void ClimateDataHandler::ChangeTilesSubmerged(int iDelta) {
    m_iTilesSubmerged += iDelta;
}
}
namespace GameCore::Game::Climate {
inline GameCore::Game::Climate::Storm * ClimateDataHandler::EditStormByID(const GameCore::StormID kID) {
    if (kID.GetID() < 0 || kID.GetID() >= m_aStorms.get().size()) return nullptr;
    return &m_aStorms.edit()[kID.GetID()];
}
}
namespace GameCore::Game::Climate {
inline GameCore::Game::Climate::Drought * ClimateDataHandler::EditDroughtByID(const GameCore::DroughtID kID) {
    if (kID.GetID() < 0 || kID.GetID() >= m_aDroughts.get().size()) return nullptr;
    return &m_aDroughts.edit()[kID.GetID()];
}
}
namespace GameCore::Game::Climate {
inline GameCore::Game::Climate::OneOff * ClimateDataHandler::EditOneOffByID(const GameCore::OneOffID kID) {
    if (kID.GetID() < 0 || kID.GetID() >= m_aOneOffs.get().size()) return nullptr;
    return &m_aOneOffs.edit()[kID.GetID()];
}
}
namespace GameCore::Game::Climate {
inline GameCore::Game::Climate::Storm * ClimateDataHandler::EditStormByIndex(int iStormIndex) {
    if (iStormIndex < 0 || iStormIndex >= static_cast<int>(m_aStorms.get().size())) return nullptr;
    return &m_aStorms.edit()[iStormIndex];
}
}
namespace GameCore::Game::Climate {
inline GameCore::Game::Climate::Storm * ClimateDataHandler::EditActiveStormByIndex(int iStormIndex) {
    if (static_cast<uint>(iStormIndex) >= m_aActiveStorms.size()) return nullptr;
    return EditStormByID(m_aActiveStorms[iStormIndex]);
}
}
namespace GameCore::Game::Climate {
inline GameCore::Game::Climate::Drought * ClimateDataHandler::EditDroughtByIndex(int iDroughtIndex) {
    if (iDroughtIndex < 0 || iDroughtIndex >= static_cast<int>(m_aDroughts.get().size())) return nullptr;
    return &m_aDroughts.edit()[iDroughtIndex];
}
}
namespace GameCore::Game::Climate {
inline GameCore::Game::Climate::Drought * ClimateDataHandler::EditActiveDroughtByIndex(int iDroughtIndex) {
    if (static_cast<uint>(iDroughtIndex) >= m_aActiveDroughts.size()) return nullptr;
    return EditDroughtByID(m_aActiveDroughts[iDroughtIndex]);
}
}
