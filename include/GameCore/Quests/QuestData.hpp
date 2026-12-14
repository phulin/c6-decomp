#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"

namespace GameCore::Quests {

class QuestData {
public:
    // XP2 declaration 0x2c9aa80
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
private:
    GameCore::Quests::QuestStates m_eState;  // 0x0
    GameCore::PlayerTypes m_eClient;  // 0x4
    GameCore::PlayerTypes m_eActor;  // 0x8
    GameCore::QuestTypes m_eType;  // 0xc
    int m_iID;  // 0x10
    int m_iTurnStarted;  // 0x14
    int m_iTurnCompleted;  // 0x18
    int m_iPrimaryParameter;  // 0x1c
    int m_iSecondaryParameter;  // 0x20
};

} // namespace GameCore::Quests
