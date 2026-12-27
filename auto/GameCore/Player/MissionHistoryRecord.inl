#pragma once
#include "GameCore/Player/MissionHistoryRecord.hpp"
namespace GameCore::Player {
inline MissionHistoryRecord::MissionHistoryRecord()
    : m_iNameIndex(-1), m_eOperation(UnitOperationTypes::NO_OPERATION), m_uiTargetCityID(0),
      m_eTargetPlayer(PlayerTypes::NO_PLAYER), m_iTargetPlotIndex(-1), m_iCompletionTurn(-1),
      m_eInitialResult(Rules::EspionageResultTypes::NO_ESPIONAGE_RESULT),
      m_eEscapeResult(Rules::EspionageResultTypes::NO_ESPIONAGE_RESULT),
      m_iLevelAfterMission(1), m_iLootInfo(-1) {}
}
