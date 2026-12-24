#include "GameCore/Player/MissionHistoryRecord.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2af5120
MissionHistoryRecord::MissionHistoryRecord()
    : m_iNameIndex(-1), m_eOperation(UnitOperationTypes::NO_OPERATION), m_uiTargetCityID(0),
      m_eTargetPlayer(PlayerTypes::NO_PLAYER), m_iTargetPlotIndex(-1), m_iCompletionTurn(-1),
      m_eInitialResult(Rules::EspionageResultTypes::NO_ESPIONAGE_RESULT),
      m_eEscapeResult(Rules::EspionageResultTypes::NO_ESPIONAGE_RESULT),
      m_iLevelAfterMission(1), m_iLootInfo(-1) {}

} // namespace GameCore::Player
