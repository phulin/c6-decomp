#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Quests.hpp"
#include "GameCore/Quests/Logic/BaseQuest.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Quest.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Functions.inl"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Quests/Manager.inl"
#include "GameCore/Quests/QuestData.hpp"
#include "Localization/Functions.hpp"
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

// Linux XP2 RVA 0x2c94d50
void BaseQuest::GetName(const QuestData&, String::Basic& text) const {
    text = "";
    const auto* quest = Definitions::GetQuestDefinitions().Find(
        Utilities::MakeHash(GetTypeName()));
    if (quest) text = Localization::Lookup(quest->GetName()).toUTF8();
}

// Linux XP2 RVA 0x2c94df0
void BaseQuest::GetDescription(const QuestData&, String::Basic& text) const {
    text = "";
    const auto* quest = Definitions::GetQuestDefinitions().Find(
        Utilities::MakeHash(GetTypeName()));
    if (quest) text = Localization::Lookup(quest->GetDescription()).toUTF8();
}

// Linux XP2 RVA 0x2c94e90
void BaseQuest::GetReward(const QuestData&, String::Basic& text) const {
    text = "";
    const auto* quest = Definitions::GetQuestDefinitions().Find(
        Utilities::MakeHash(GetTypeName()));
    if (!quest) return;
    if (quest->GetInstanceReward()) {
        auto localized = Localization::Lookup(quest->GetInstanceReward());
        localized << 1;
        text = localized.toUTF8();
    } else {
        text = Localization::Lookup(quest->GetReward()).toUTF8();
    }
}

// Linux XP2 RVA 0x2c94f80
void BaseQuest::SubscribeToSignals() {
    auto* signals = &Context::Globals::GetGame()->GetSignals();
    m_OnWarDeclaredHandle = signals->OnWarDeclared.Subscribe(
        Message::Slot(this, &BaseQuest::OnWarDeclared));
    m_OnPlayerDestroyedHandle = signals->OnPlayerDestroyed.Subscribe(
        Message::Slot(this, &BaseQuest::OnPlayerDestroyed));
    SubscribeToSignals_Impl();
}

// Linux XP2 RVA 0x2c95230
bool BaseQuest::IsValidToStartQuest(PlayerTypes eClient, PlayerTypes eActor) const {
    if (GetType() == QuestTypes::NO_QUEST) return false;
    if (eClient == PlayerTypes::NO_PLAYER || eActor == PlayerTypes::NO_PLAYER) return false;
    if (eClient == eActor) return false;
    const auto& client = Context::Globals::GetPlayer(eClient);
    const auto& actor = Context::Globals::GetPlayer(eActor);
    return client.IsAlive() && actor.IsAlive() && client.GetQuests().CanProposeQuests() &&
           actor.GetQuests().CanCompleteQuests() && client.GetDiplomacy().HasMet(eActor) &&
           !client.GetDiplomacy().IsAtWarWith(eActor) && IsValidToStartQuest_Impl(eClient, eActor);
}

// Linux XP2 RVA 0x2c95310
void BaseQuest::StartQuest(QuestData& questData, PlayerTypes client, PlayerTypes actor, int id) {
    if (questData.m_eState != QuestStates::INACTIVE || !IsValidToStartQuest(client, actor)) return;
    questData.m_eState = QuestStates::ACTIVE;
    questData.m_eClient = client;
    questData.m_eActor = actor;
    questData.m_eType = GetType();
    questData.m_iID = id;
    questData.m_iTurnStarted = Context::Globals::GetGame()->GetCurrentGameTurn();
    StartQuest_Impl(questData, client, actor);
    Reporting::Event::Send(Reporting::Event::Type(0xd7111ffdu),
                           int(questData.m_eClient), int(questData.m_eActor));

    auto message = Localization::Lookup("LOC_NOTIFICATION_CITYSTATE_QUEST_GIVEN_MESSAGE");
    auto summary = Localization::Lookup("LOC_NOTIFICATION_CITYSTATE_QUEST_GIVEN_SUMMARY");
    auto& player = Context::Globals::GetPlayer(client);
    summary << player.GetCivilizationDescription();
    String::Basic questName;
    GetName(questData, questName);
    summary << questName.c_str();
    PlotCoord location;
    if (player.GetCities().GetCapitalCity())
        location = player.GetCities().GetCapitalCity()->GetLocation();
    Reporting::Notification::Type notificationType(0xf7f19007u);
    Player::ComponentID target(client, 0, Player::ComponentID::PLAYER);
    Reporting::Notification::Send(
        actor, notificationType, target, location, message, summary);
}

// Linux XP2 RVA 0x2c95530
bool BaseQuest::CompleteQuest(QuestData& questData) {
    if (questData.m_eState != QuestStates::ACTIVE) return false;
    questData.m_eState = QuestStates::COMPLETED;
    questData.m_iTurnCompleted = Context::Globals::GetGame()->GetCurrentGameTurn();
    Reporting::Event::Send(Reporting::Event::Type(0xd7111ffdu),
                           int(questData.m_eClient), int(questData.m_eActor));

    auto message = Localization::Lookup("LOC_NOTIFICATION_CITYSTATE_QUEST_COMPLETED_MESSAGE");
    auto summary = Localization::Lookup("LOC_NOTIFICATION_CITYSTATE_QUEST_COMPLETED_SUMMARY");
    auto& player = Context::Globals::GetPlayer(questData.m_eClient);
    summary << player.GetCivilizationDescription();
    String::Basic questReward;
    GetReward(questData, questReward);
    summary << questReward.c_str();
    PlotCoord location;
    if (player.GetCities().GetCapitalCity())
        location = player.GetCities().GetCapitalCity()->GetLocation();
    const PlayerTypes actor = questData.m_eActor;
    Reporting::Notification::Type notificationType(0xa2fb7757u);
    Player::ComponentID target(questData.m_eClient, 0, Player::ComponentID::PLAYER);
    Reporting::Notification::Send(
        actor, notificationType, target, location, message, summary);
    CompleteQuest_Impl(questData);
    return true;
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
