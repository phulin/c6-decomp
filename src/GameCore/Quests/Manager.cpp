#include "GameCore/WorldBuilder/Manager.hpp"
#include "c6elems.hpp"
#include "GameCore/Game/GrievanceLogItem.hpp"
#include "GameCore/Player/GovernmentSlot.hpp"
#include "GameCore/Player/GovernmentSlotReplacement.hpp"
#include "GameCore/Player/GovernmentTypeSlotModifier.hpp"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Game/Functions.hpp"
#include "FAutoVariableAccess.inl"
#include "FAutoArchiveClassContainer.inl"
#include "FAutoVariableConstructor.inl"
#include "FAutoVariableDestructor.inl"
#include "GameCore/IndexList.inl"
#include "GameCore/Utilities/WeightedVector.inl"
#include "GameCore/Quests/ManagerAccess.inl"
#include "GameCore/City/Instance.hpp"
#include "AutoVariable/Functions.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Quest.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/IInstance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/IndexList.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Message/Functions.inl"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Quests/Logic/BaseQuest.hpp"
#include "GameCore/Quests/Logic/ClearBarbarianCamp.inl"
#include "GameCore/Quests/Logic/ConvertCapitalToReligion.inl"
#include "GameCore/Quests/Logic/RecruitGreatPersonClass.inl"
#include "GameCore/Quests/Logic/SendTradeRoute.inl"
#include "GameCore/Quests/Logic/TrainUnitType.inl"
#include "GameCore/Quests/Logic/TriggerCivicBoost.inl"
#include "GameCore/Quests/Logic/TriggerTechBoost.inl"
#include "GameCore/Quests/Logic/ZoneDistrictType.inl"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Reporting/Notification/PoolType.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"
#include "Platform/Functions.hpp"
#include "Platform/Memory.hpp"
#include "Platform/AllocationSites.hpp"
#include "fastdelegate/MakeDelegate.inl"
#include "GameCore/Definition/AiScoutUse.hpp"
#include "au/GameCore/Quests/Manager.cpp.h"

namespace GameCore {
QuestTypes QUEST_CONVERT_CAPITAL_TO_RELIGION;
QuestTypes QUEST_SEND_TRADE_ROUTE;
QuestTypes QUEST_CLEAR_BARBARIAN_CAMP;
QuestTypes QUEST_TRAIN_UNIT_TYPE;
QuestTypes QUEST_ZONE_DISTRICT_TYPE;
QuestTypes QUEST_TRIGGER_TECH_BOOST;
QuestTypes QUEST_TRIGGER_CIVIC_BOOST;
QuestTypes QUEST_RECRUIT_GREAT_PERSON_CLASS;
}

namespace GameCore::Quests {

// Linux XP2 RVA 0x26a6f10
Manager* Manager::CreateComponent() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE("Quests_Manager.cpp"),
        107, 51, 0) Manager();
}

// Linux XP2 RVA 0x26a6f80
Manager::Manager()
    : m_syncArchive(*this, AutoVariableString("Quests::Manager"), AutoVariable::GetSyncManager()),
      m_iNumQuestsEverAssigned(AutoVariableString("m_iNumQuestsEverAssigned"), m_syncArchive, 0, false),
      m_vCurrentQuestData(AutoVariableString("m_vCurrentQuestData"), m_syncArchive),
      m_vCompletedQuestData(AutoVariableString("m_vCompletedQuestData"), m_syncArchive) {
    GameCore::Player::ComponentID kComponentID(
        GameCore::PlayerTypes(-1), 0,
        GameCore::Player::ComponentID::GAME_QUESTMANAGER);
    m_syncArchive.SetID(kComponentID.GetBits());
}


// Linux XP2 RVA 0x26a7280
void Manager::Initialize(GameCore::Game::IInstance* pkParent) {
    m_pkParent = pkParent;
    Manager::Reset();

    GameCore::QUEST_CONVERT_CAPITAL_TO_RELIGION = GameCore::Types::GetIndex(
        GameCore::QuestTypes(GameCore::Utilities::MakeHash("QUEST_CONVERT_CAPITAL_TO_RELIGION")));
    GameCore::QUEST_SEND_TRADE_ROUTE = GameCore::Types::GetIndex(
        GameCore::QuestTypes(GameCore::Utilities::MakeHash("QUEST_SEND_TRADE_ROUTE")));
    GameCore::QUEST_CLEAR_BARBARIAN_CAMP = GameCore::Types::GetIndex(
        GameCore::QuestTypes(GameCore::Utilities::MakeHash("QUEST_CLEAR_BARBARIAN_CAMP")));
    GameCore::QUEST_TRAIN_UNIT_TYPE = GameCore::Types::GetIndex(
        GameCore::QuestTypes(GameCore::Utilities::MakeHash("QUEST_TRAIN_UNIT_TYPE")));
    GameCore::QUEST_ZONE_DISTRICT_TYPE = GameCore::Types::GetIndex(
        GameCore::QuestTypes(GameCore::Utilities::MakeHash("QUEST_ZONE_DISTRICT_TYPE")));
    GameCore::QUEST_TRIGGER_TECH_BOOST = GameCore::Types::GetIndex(
        GameCore::QuestTypes(GameCore::Utilities::MakeHash("QUEST_TRIGGER_TECH_BOOST")));
    GameCore::QUEST_TRIGGER_CIVIC_BOOST = GameCore::Types::GetIndex(
        GameCore::QuestTypes(GameCore::Utilities::MakeHash("QUEST_TRIGGER_CIVIC_BOOST")));
    GameCore::QUEST_RECRUIT_GREAT_PERSON_CLASS = GameCore::Types::GetIndex(
        GameCore::QuestTypes(GameCore::Utilities::MakeHash("QUEST_RECRUIT_GREAT_PERSON_CLASS")));

    AllocateAndRegisterQuest<Logic::ConvertCapitalToReligion>(GameCore::QUEST_CONVERT_CAPITAL_TO_RELIGION);
    AllocateAndRegisterQuest<Logic::SendTradeRoute>(GameCore::QUEST_SEND_TRADE_ROUTE);
    AllocateAndRegisterQuest<Logic::ClearBarbarianCamp>(GameCore::QUEST_CLEAR_BARBARIAN_CAMP);
    AllocateAndRegisterQuest<Logic::TrainUnitType>(GameCore::QUEST_TRAIN_UNIT_TYPE);
    AllocateAndRegisterQuest<Logic::ZoneDistrictType>(GameCore::QUEST_ZONE_DISTRICT_TYPE);
    AllocateAndRegisterQuest<Logic::TriggerTechBoost>(GameCore::QUEST_TRIGGER_TECH_BOOST);
    AllocateAndRegisterQuest<Logic::TriggerCivicBoost>(GameCore::QUEST_TRIGGER_CIVIC_BOOST);
    AllocateAndRegisterQuest<Logic::RecruitGreatPersonClass>(GameCore::QUEST_RECRUIT_GREAT_PERSON_CLASS);
    SubscribeToSignals();
}

template<class MethodT0>
void Manager::AllocateAndRegisterQuest(GameCore::QuestTypes q) {
    if (static_cast<int>(q) < 0) return;
    if (static_cast<int>(q) > static_cast<int>(m_vpQuestLogic.get().size())) return;

    m_vpQuestLogic[static_cast<int>(q)].reset(new (Platform::GetMemBlockType(),
        Platform::AllocationSites::QuestsManager,
        119, 51, 0) MethodT0);
    m_vpQuestLogic[static_cast<int>(q)]->SubscribeToSignals();
}

// Linux XP2 RVA 0x26a8510
template void Manager::AllocateAndRegisterQuest<Logic::ConvertCapitalToReligion>(GameCore::QuestTypes);

// Linux XP2 RVA 0x26a85e0
template void Manager::AllocateAndRegisterQuest<Logic::SendTradeRoute>(GameCore::QuestTypes);

// Linux XP2 RVA 0x26a86b0
template void Manager::AllocateAndRegisterQuest<Logic::ClearBarbarianCamp>(GameCore::QuestTypes);

// Linux XP2 RVA 0x26a8780
template void Manager::AllocateAndRegisterQuest<Logic::TrainUnitType>(GameCore::QuestTypes);

// Linux XP2 RVA 0x26a8850
template void Manager::AllocateAndRegisterQuest<Logic::ZoneDistrictType>(GameCore::QuestTypes);

// Linux XP2 RVA 0x26a8920
template void Manager::AllocateAndRegisterQuest<Logic::TriggerTechBoost>(GameCore::QuestTypes);

// Linux XP2 RVA 0x26a89f0
template void Manager::AllocateAndRegisterQuest<Logic::TriggerCivicBoost>(GameCore::QuestTypes);

// Linux XP2 RVA 0x26a8ac0
template void Manager::AllocateAndRegisterQuest<Logic::RecruitGreatPersonClass>(GameCore::QuestTypes);

// Linux XP2 RVA 0x26a7460
void Manager::SubscribeToSignals() {
    if (Context::Globals::GetContext()->GetWorldBuilder().IsActive()) return;
    auto* pGame = Context::Globals::EditGame();
    if (!pGame) return;

    m_onPlayersMet = pGame->GetSignals().OnPlayersMet.Subscribe(
        Message::Slot(this, &Manager::OnPlayersMet));
    if (pGame->GetComponentByName("GameEras")) {
        m_onGameEraChanged = pGame->GetSignals().OnGameEraChanged.Subscribe(
            Message::Slot(this, &Manager::OnGameEraChanged));
    } else {
        m_onPlayerChangeEra = pGame->GetSignals().OnPlayerChangeEra.Subscribe(
            Message::Slot(this, &Manager::OnPlayerChangeEra));
    }
}

// Linux XP2 RVA 0x26a78c0
void Manager::GetActiveQuestName(PlayerTypes eActor, PlayerTypes eFromPlayer,
                                 QuestTypes eQuest, String::Basic& sText) const {
    sText = "";
    auto itData = m_vCurrentQuestData.get().begin();
    auto endData = m_vCurrentQuestData.get().end();
    while (itData != endData) {
        if (itData->m_eState == QuestStates::ACTIVE && itData->m_eActor == eActor &&
            itData->m_eClient == eFromPlayer && itData->m_eType == eQuest) break;
        ++itData;
    }
    if (itData == endData) return;

    auto itQuest = eastl::find_if(m_vpQuestLogic.get().begin(), m_vpQuestLogic.get().end(),
        [eQuest](const std::unique_ptr<Logic::BaseQuest>& quest) {
            return quest && quest->GetType() == eQuest;
        });
    if (itQuest == m_vpQuestLogic.get().end() || !*itQuest) return;
    (*itQuest)->GetName(*itData, sText);
}

// Linux XP2 RVA 0x26a7b60
void Manager::GetActiveQuestReward(PlayerTypes eActor, PlayerTypes eFromPlayer,
                                   QuestTypes eQuest, String::Basic& sText) const {
    sText = "";
    auto itData = m_vCurrentQuestData.get().begin();
    auto endData = m_vCurrentQuestData.get().end();
    while (itData != endData) {
        if (itData->m_eState == QuestStates::ACTIVE && itData->m_eActor == eActor &&
            itData->m_eClient == eFromPlayer && itData->m_eType == eQuest) break;
        ++itData;
    }
    if (itData == endData) return;

    auto itQuest = eastl::find_if(m_vpQuestLogic.get().begin(), m_vpQuestLogic.get().end(),
        [eQuest](const std::unique_ptr<Logic::BaseQuest>& quest) {
            return quest && quest->GetType() == eQuest;
        });
    if (itQuest == m_vpQuestLogic.get().end() || !*itQuest) return;
    (*itQuest)->GetReward(*itData, sText);
}

// Linux XP2 RVA 0x26a7cb0
void Manager::AttemptNewQuests(PlayerTypes eClient, PlayerTypes eActor) {
    int iActiveQuests = CountActiveQuestsFromPlayer(eActor, eClient);
    const int iAllowedQuests = 1;
    int iMissingQuests = iAllowedQuests - iActiveQuests;
    if (iMissingQuests > 0) {
        QuestTypes eMostRecentCompleted = QuestTypes::NO_QUEST;
        int iMostRecentCompletedTurn = static_cast<int>(0x80000000u);
        for (const QuestData& kCompletedQuestData : m_vCompletedQuestData.get()) {
            if (kCompletedQuestData.m_eClient == eClient && kCompletedQuestData.m_eActor == eActor &&
                kCompletedQuestData.m_iTurnCompleted > iMostRecentCompletedTurn) {
                iMostRecentCompletedTurn = kCompletedQuestData.m_iTurnCompleted;
                eMostRecentCompleted = kCompletedQuestData.m_eType;
            }
        }

        GameCore::Utilities::WeightedVector<QuestTypes, 1> vCandidates;
        for (const auto& pQuestLogic : m_vpQuestLogic.get()) {
            if (pQuestLogic->GetType() != eMostRecentCompleted &&
                pQuestLogic->IsValidToStartQuest(eClient, eActor))
                vCandidates.push_back(pQuestLogic->GetType(), 1);
        }

        if (vCandidates.size() <= 0) return;
        GameCore::Random::RandomNumberDelegate fcn = fastdelegate::MakeDelegate(
            &EditParent(), &GameCore::Game::Instance::GetRandNum);
        for (int i = 0; i < iMissingQuests && vCandidates.size() > 0; ++i) {
            const QuestTypes eNewQuest = vCandidates.RemoveAtRandom(
                &fcn, "Selecting a random new quest");
            auto pQuestLogic = eastl::find_if(m_vpQuestLogic.get().begin(), m_vpQuestLogic.get().end(),
                [eNewQuest](const std::unique_ptr<Logic::BaseQuest>& quest) {
                    return quest && quest->GetType() == eNewQuest;
                });
            if (pQuestLogic == m_vpQuestLogic.get().end() || !*pQuestLogic) break;
            QuestData kData;
            (*pQuestLogic)->StartQuest(kData, eClient, eActor, m_iNumQuestsEverAssigned++);
            m_vCurrentQuestData.edit().push_back(kData);
        }
    }
}

// Linux XP2 RVA 0x26a7710
void Manager::DoTurn() {
    CleanupFinishedQuests();
}

// Linux XP2 RVA 0x26a7400
void Manager::Reset() {
    m_iNumQuestsEverAssigned = 0;
    m_vCurrentQuestData.edit().clear();
    m_vCompletedQuestData.edit().clear();
    m_vpQuestLogic.Reset();
}

// Linux XP2 RVA 0x26a7640
void Manager::Uninitialize() {
    m_syncArchive.SetID(0xffffffffu);
    UnsubscribeFromSignals();
    m_iNumQuestsEverAssigned = 0;
    m_vCurrentQuestData.edit().clear();
    m_vCompletedQuestData.edit().clear();
    m_vpQuestLogic.edit().clear();
}



// Linux XP2 RVA 0x26a7720
void Manager::CleanupFinishedQuests() {
    auto it = m_vCurrentQuestData.edit().begin();
    while (it != m_vCurrentQuestData.edit().end()) {
        if (it->m_eState != QuestStates::COMPLETED) {
            if (it->m_eState != QuestStates::CANCELLED) {
                ++it;
                continue;
            }
        } else {
            m_vCompletedQuestData.edit().push_back(*it);
        }
        it = m_vCurrentQuestData.edit().erase(it);
    }
}

// Linux XP2 RVA 0x26a77d0
bool Manager::HasActiveQuestFromPlayer(PlayerTypes eActor, PlayerTypes eFromPlayer, QuestTypes eQuest) const {
    for (const auto& q : m_vCurrentQuestData.get())
        if (q.m_eState == QuestStates::ACTIVE && q.m_eActor == eActor &&
            q.m_eClient == eFromPlayer && q.m_eType == eQuest) return true;
    return false;
}



// Linux XP2 RVA 0x26a7fc0
void Manager::OnPlayersMet(Player::Instance * pFirstPlayer, Player::Instance * pSecondPlayer) {
    if (!pFirstPlayer || !pSecondPlayer) return;
    AttemptNewQuests(pFirstPlayer->GetID(), pSecondPlayer->GetID());
    AttemptNewQuests(pSecondPlayer->GetID(), pFirstPlayer->GetID());
}

// Linux XP2 RVA 0x26a80e0
void Manager::OnPlayerChangeEra(PlayerTypes ePlayer, EraTypes eOldEra, EraTypes eNewEra) {
    for (auto client : Player::Manager::Get().GetWasEverAliveIDs())
        AttemptNewQuests(client, ePlayer);
}

// Linux XP2 RVA 0x26a8030
void Manager::OnGameEraChanged(EraTypes eOldEra, EraTypes eNewEra) {
    const auto& players = Player::Manager::Get();
    for (auto client : players.GetWasEverAliveIDs())
        for (auto actor : players.GetWasEverAliveIDs())
            AttemptNewQuests(client, actor);
}

} // namespace GameCore::Quests

#include "AutoVariableBodies.hpp"

namespace GameCore::Quests {
Manager::~Manager() = default;
}

#ifdef _MSC_VER

namespace GameCore::Quests {

// Linux XP2 RVA 0x26a7a10
void Manager::GetActiveQuestDescription(PlayerTypes eActor, PlayerTypes eFromPlayer,
                                 QuestTypes eQuest, String::Basic& sText) const {
    sText = "";
    auto itData = m_vCurrentQuestData.get().begin();
    auto endData = m_vCurrentQuestData.get().end();
    while (itData != endData) {
        if (itData->m_eState == QuestStates::ACTIVE && itData->m_eActor == eActor &&
            itData->m_eClient == eFromPlayer && itData->m_eType == eQuest) break;
        ++itData;
    }
    if (itData == endData) return;

    auto itQuest = eastl::find_if(m_vpQuestLogic.get().begin(), m_vpQuestLogic.get().end(),
        [eQuest](const std::unique_ptr<Logic::BaseQuest>& quest) {
            return quest && quest->GetType() == eQuest;
        });
    if (itQuest == m_vpQuestLogic.get().end() || !*itQuest) return;
    (*itQuest)->GetDescription(*itData, sText);
}

} // namespace GameCore::Quests
#endif
