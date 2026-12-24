#include "GameCore/Quests/QuestData.hpp"

namespace GameCore::Quests {

// Linux XP2 RVA 0x2c9aa60
QuestData::QuestData()
    : m_eState(QuestStates::INACTIVE), m_eClient(PlayerTypes::NO_PLAYER),
      m_eActor(PlayerTypes::NO_PLAYER), m_eType(QuestTypes::NO_QUEST), m_iID(-1),
      m_iTurnStarted(-1), m_iTurnCompleted(-1), m_iPrimaryParameter(-1), m_iSecondaryParameter(-1) {}

} // namespace GameCore::Quests
