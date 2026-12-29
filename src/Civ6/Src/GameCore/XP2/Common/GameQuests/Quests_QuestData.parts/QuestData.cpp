#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_QuestData.h"
#include "au/GameCore/Quests/QuestData.cpp.h"

namespace GameCore::Quests {

// Linux XP2 RVA 0x2c9aa60
QuestData::QuestData()
    : m_eState(QuestStates::INACTIVE), m_eClient(PlayerTypes::NO_PLAYER),
      m_eActor(PlayerTypes::NO_PLAYER), m_eType(QuestTypes::NO_QUEST), m_iID(-1),
      m_iTurnStarted(-1), m_iTurnCompleted(-1), m_iPrimaryParameter(-1), m_iSecondaryParameter(-1) {}

} // namespace GameCore::Quests

// Linux XP2 RVA 0x2c9ab10
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Quests::QuestData & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
