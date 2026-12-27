#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/PlayerTypes.hpp"
#include "GameCore/Rules/EspionageResultTypes.hpp"
#include "GameCore/UnitOperationTypes.hpp"
#include "uint.hpp"

namespace GameCore::Player {

struct MissionHistoryRecord {
    int m_iNameIndex;
    GameCore::UnitOperationTypes m_eOperation;
    uint m_uiTargetCityID;
    GameCore::PlayerTypes m_eTargetPlayer;
    int m_iTargetPlotIndex;
    int m_iCompletionTurn;
    GameCore::Rules::EspionageResultTypes m_eInitialResult;
    GameCore::Rules::EspionageResultTypes m_eEscapeResult;
    int m_iLevelAfterMission;
    int m_iLootInfo;
    // XP2 declaration 0x2af5120
    MissionHistoryRecord();
    // XP2 declaration 0x2af5460
    AutoVariableString toString() const;
};

} // namespace GameCore::Player
