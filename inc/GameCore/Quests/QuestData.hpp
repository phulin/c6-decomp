#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/PlayerTypes.hpp"
#include "GameCore/QuestTypes.hpp"
#include "GameCore/Quests/QuestStates.hpp"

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
