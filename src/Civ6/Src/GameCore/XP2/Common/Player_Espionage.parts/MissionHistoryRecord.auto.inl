#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"
namespace GameCore::Player {
inline MissionHistoryRecord::MissionHistoryRecord()
    : m_iNameIndex(-1), m_eOperation(UnitOperationTypes::NO_OPERATION), m_uiTargetCityID(0),
      m_eTargetPlayer(PlayerTypes::NO_PLAYER), m_iTargetPlotIndex(-1), m_iCompletionTurn(-1),
      m_eInitialResult(Rules::EspionageResultTypes::NO_ESPIONAGE_RESULT),
      m_eEscapeResult(Rules::EspionageResultTypes::NO_ESPIONAGE_RESULT),
      m_iLevelAfterMission(1), m_iLootInfo(-1) {}
}
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::Player {
inline AutoVariableString MissionHistoryRecord::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_iNameIndex=%i, m_eOperation=%i, m_uiTargetCityID=%i, m_eTargetPlayer=%i, m_iTargetPlotIndex=%i, m_iCompletionTurn=%i, m_eInitialResult=%i, m_eEscapeResult=%i, m_iLevelAfterMission=%i, m_iLootInfo=%i",
        m_iNameIndex, m_eOperation, m_uiTargetCityID, m_eTargetPlayer, m_iTargetPlotIndex,
        m_iCompletionTurn, m_eInitialResult, m_eEscapeResult, m_iLevelAfterMission, m_iLootInfo);
    return text;
}
}
