#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Player {

class MissionHistoryRecord {
public:
    // XP2 declaration 0x2af5460
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    int m_iNameIndex;  // 0x0
    GameCore::UnitOperationTypes m_eOperation;  // 0x4
    unsigned int m_uiTargetCityID;  // 0x8
    GameCore::PlayerTypes m_eTargetPlayer;  // 0xc
    int m_iTargetPlotIndex;  // 0x10
    int m_iCompletionTurn;  // 0x14
    GameCore::Rules::EspionageResultTypes m_eInitialResult;  // 0x18
    GameCore::Rules::EspionageResultTypes m_eEscapeResult;  // 0x1c
    int m_iLevelAfterMission;  // 0x20
    int m_iLootInfo;  // 0x24
};

} // namespace xp2::GameCore::Player
