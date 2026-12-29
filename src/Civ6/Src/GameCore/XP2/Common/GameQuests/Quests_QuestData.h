#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Quests {

enum class QuestStates : int { INACTIVE = 0, ACTIVE = 1, COMPLETED = 2, CANCELLED = 3, };

} // namespace GameCore::Quests

class AutoVariableString;

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Quests {

class QuestData {
public:
    GameCore::Quests::QuestStates m_eState;
    GameCore::PlayerTypes m_eClient;
    GameCore::PlayerTypes m_eActor;
    GameCore::QuestTypes m_eType;
    int m_iID;
    int m_iTurnStarted;
    int m_iTurnCompleted;
    int m_iPrimaryParameter;
    int m_iSecondaryParameter;
    // XP2 declaration 0x2c9aa60
    QuestData();
    // XP2 declaration 0x2c9aa80
    AutoVariableString toString() const;
};

} // namespace GameCore::Quests
