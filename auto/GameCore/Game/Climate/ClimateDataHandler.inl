#pragma once
#include "GameCore/Game/Climate/ClimateDataHandler.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Game/Climate/ClimateDataModel.inl"
#include "FAutoArchive.hpp"
#include "GameCore/Game/Climate/ClimateData.hpp"
#include "GameCore/Game/Climate/Storm.hpp"
#include "GameCore/StormID.hpp"
#include "GameCore/DroughtID.hpp"
#include "GameCore/Game/Climate/Drought.hpp"
#include "GameCore/Game/Climate/OneOff.hpp"
#include "GameCore/OneOffID.hpp"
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
    m_iTilesFlooded = m_iTilesFlooded.get() + iDelta;
}
}
namespace GameCore::Game::Climate {
inline void ClimateDataHandler::ChangeTilesSubmerged(int iDelta) {
    m_iTilesSubmerged = m_iTilesSubmerged.get() + iDelta;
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
