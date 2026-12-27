#pragma once
#include "GameCore/Game/Climate/ClimateDataHandler.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Game/Climate/ClimateDataModel.inl"
#include "FAutoArchive.hpp"
#include "GameCore/Game/Climate/ClimateData.hpp"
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
