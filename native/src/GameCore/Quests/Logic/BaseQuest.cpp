#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Quests.hpp"
#include "GameCore/Quests/Logic/BaseQuest.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Quest.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Quests/Manager.hpp"
#include "GameCore/Quests/QuestData.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

namespace GameCore::Quests::Logic {

// Linux XP2 RVA 0x2c94c30
BaseQuest::BaseQuest() = default;


// Linux XP2 RVA 0x2c94c80
// Linux XP2 RVA 0x2c94cf0
BaseQuest::~BaseQuest() {
    m_OnWarDeclaredHandle.Unsubscribe();
    m_OnPlayerDestroyedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2c94d00
QuestTypes BaseQuest::GetType() const {
    const auto& definitions = Definitions::GetQuestDefinitions();
    const auto* info = definitions.Find(Utilities::MakeHash(GetTypeName()));
    return info ? QuestTypes(info->GetCollectionIndex()) : QuestTypes::NO_QUEST;
}

// Linux XP2 RVA 0x2c95230
bool BaseQuest::IsValidToStartQuest(PlayerTypes eClient, PlayerTypes eActor) const {
    if (GetType() == QuestTypes::NO_QUEST || eClient == eActor ||
        eClient == PlayerTypes::NO_PLAYER || eActor == PlayerTypes::NO_PLAYER) return false;
    const auto& client = Context::Globals::GetPlayer(eClient);
    const auto& actor = Context::Globals::GetPlayer(eActor);
    return client.IsAlive() && actor.IsAlive() && client.GetQuests().CanProposeQuests() &&
           actor.GetQuests().CanCompleteQuests() && client.GetDiplomacy().HasMet(eActor) &&
           !client.GetDiplomacy().IsAtWarWith(eActor) && IsValidToStartQuest_Impl(eClient, eActor);
}

// Linux XP2 RVA 0x2c95710
void BaseQuest::CancelQuest(Quests::QuestData & kQuestData) {
    if (kQuestData.m_eState != QuestStates::ACTIVE) return;
    kQuestData.m_eState = QuestStates::CANCELLED;
    CancelQuest_Impl(kQuestData);
    Reporting::Event::Send(Reporting::Event::Type(0xd7111ffdu), int(kQuestData.m_eClient), int(kQuestData.m_eActor));
}

// Linux XP2 RVA 0x2c950f0
void BaseQuest::OnWarDeclared(const Player::Instance * pAttacker, const Player::Instance * pDefender, WarTypes eWarType, bool bIsJointWar) {
    for (auto& q : Manager::Edit().GetCurrentQuestData()) {
        if (q.m_eType == GetType() &&
            ((pAttacker->GetID() == q.m_eActor && pDefender->GetID() == q.m_eClient) ||
             (pAttacker->GetID() == q.m_eClient && pDefender->GetID() == q.m_eActor)))
            CancelQuest(q);
    }
}

// Linux XP2 RVA 0x2c951a0
void BaseQuest::OnPlayerDestroyed(const Player::Instance * pPlayer) {
    for (auto& q : Manager::Edit().GetCurrentQuestData()) {
        if (q.m_eType == GetType() && (pPlayer->GetID() == q.m_eActor || pPlayer->GetID() == q.m_eClient))
            CancelQuest(q);
    }
}

} // namespace GameCore::Quests::Logic
