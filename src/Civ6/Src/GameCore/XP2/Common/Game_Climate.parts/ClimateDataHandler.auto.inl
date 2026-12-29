#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ClimateDataModel.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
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
