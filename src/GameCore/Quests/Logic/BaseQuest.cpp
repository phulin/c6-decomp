#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Quest.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "Simulation/QuestText.hpp"
#include "GameCore/Quests/Logic/BaseQuest.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "Simulation/Components/Game.hpp"
#include "GameCore/Quests/Manager.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

#include <stdexcept>

namespace Simulation::Quests {

thread_local QuestText questText;

void QuestText::Clear(String::Basic& output) {
    output = "";
    message.reset();
}

void QuestText::Assign(String::Basic& output, Localization::String label) {
    message.emplace(std::move(label));
    output = render ? render(*message).c_str() : message->base.buffer.get();
}

} // namespace Simulation::Quests

namespace GameCore::Quests::Logic {

// Linux XP2 RVA 0x2c94c30
BaseQuest::BaseQuest() = default;

// Linux XP2 RVA 0x2c94c80
// Linux XP2 RVA 0x2c94cf0
BaseQuest::~BaseQuest() {
    m_OnWarDeclaredHandle.Unsubscribe();
    m_OnPlayerDestroyedHandle.Unsubscribe();
}

Manager& BaseQuest::GetManager() const {
    auto* game = Context::Globals::GetGame();
    auto* manager = game && game->components ? Manager::Edit(*game->components) : nullptr;
    if (!manager) throw std::logic_error("no active quest manager");
    return *manager;
}

// Linux XP2 RVA 0x2c94d00
QuestTypes BaseQuest::GetType() const {
    if (Context::Globals::GetContext() && Context::Globals::GetDefinitions()) {
        const auto& quests = Definitions::GetQuestDefinitions();
        const auto* quest = quests.Find(Utilities::MakeHash(GetTypeName()));
        return quest ? QuestTypes(quest->GetCollectionIndex()) : QuestTypes(-1);
    }
    // Detached scenarios supply only the manager's type hashes.
    const auto& manager = GetManager();
    const auto* definition = manager.Find(Utilities::MakeHash(GetTypeName()));
    return definition ? QuestTypes(definition - manager.definitions.data()) : QuestTypes(-1);
}

// Linux XP2 RVA 0x2c95230
bool BaseQuest::IsValidToStartQuest(PlayerTypes client, PlayerTypes actor) const {
    if (GetType() == QuestTypes(-1) || client == actor ||
        client == PlayerTypes(-1) || actor == PlayerTypes(-1)) return false;
    const auto& proposer = Context::Globals::GetPlayer(client);
    const auto& participant = Context::Globals::GetPlayer(actor);
    const auto& players = GetManager().players;
    const auto& giver = players.at(int(client));
    const auto& receiver = players.at(int(actor));
    const auto* proposals = proposer.GetQuests();
    const auto* completions = participant.GetQuests();
    if (!proposals) proposals = &giver.quests;
    if (!completions) completions = &receiver.quests;
    if (!proposals->InfluenceRole().alive || !completions->InfluenceRole().alive ||
        !proposals->CanProposeQuests() || !completions->CanCompleteQuests() ||
        !giver.met.test(int(actor)) || giver.at_war.test(int(actor))) return false;
    return IsValidToStartQuest_Impl(client, actor);
}

// Linux XP2 RVA 0x2c95310
void BaseQuest::StartQuest(QuestData& q, PlayerTypes client, PlayerTypes actor, int id) {
    if (q.m_eState != QuestStates::INACTIVE || !IsValidToStartQuest(client, actor)) return;
    q.m_eState = QuestStates::ACTIVE;
    q.m_eClient = client;
    q.m_eActor = actor;
    q.m_eType = GetType();
    q.m_iID = id;
    auto& manager = GetManager();
    q.m_iTurnStarted = manager.CurrentTurn();
    StartQuest_Impl(q, client, actor);
    if (manager.report) manager.report(q);
    if (manager.notify) manager.notify(q);
}

// Linux XP2 RVA 0x2c95530
bool BaseQuest::CompleteQuest(QuestData& q) {
    if (q.m_eState != QuestStates::ACTIVE) return false;
    q.m_eState = QuestStates::COMPLETED;
    auto& manager = GetManager();
    q.m_iTurnCompleted = manager.CurrentTurn();
    if (manager.report) manager.report(q);
    if (manager.notify) manager.notify(q);
    CompleteQuest_Impl(q);
    return true;
}

// Linux XP2 RVA 0x2c95710
void BaseQuest::CancelQuest(QuestData& q) {
    if (q.m_eState != QuestStates::ACTIVE) return;
    q.m_eState = QuestStates::CANCELLED;
    CancelQuest_Impl(q);
    auto& manager = GetManager();
    if (manager.report) manager.report(q);
}

void BaseQuest::GiveFreeToken(Player::Instance& actor, PlayerTypes client) {
    auto* influence = actor.EditInfluence();
    auto& manager = GetManager();
    const auto& sender = manager.players.at(actor.GetID());
    if (!influence) influence = sender.influence;
    if (!influence) throw std::logic_error("missing quest actor influence");
    const auto& target = manager.players.at(int(client));
    const Simulation::Influence::Recipient recipient{
        target.quests.InfluenceRole(), target.blocked_from, sender.met.test(int(client))};
    (void)influence->GiveFreeTokenToPlayer(sender.quests.InfluenceRole(), recipient, manager.envoys);
}

// Linux XP2 RVA 0x2c94d50
void BaseQuest::GetName(const QuestData&, String::Basic& output) const {
    auto& text = Simulation::Quests::questText;
    text.Clear(output);
    const auto& quests = Definitions::GetQuestDefinitions();
    const auto* quest = quests.Find(Utilities::MakeHash(GetTypeName()));
    if (quest) text.Assign(output, Localization::Lookup(quest->GetName()));
}

// Linux XP2 RVA 0x2c94df0
void BaseQuest::GetDescription(const QuestData&, String::Basic& output) const {
    auto& text = Simulation::Quests::questText;
    text.Clear(output);
    const auto& quests = Definitions::GetQuestDefinitions();
    const auto* quest = quests.Find(Utilities::MakeHash(GetTypeName()));
    if (quest) text.Assign(output, Localization::Lookup(quest->GetDescription()));
}

// Linux XP2 RVA 0x2c94e90
void BaseQuest::GetReward(const QuestData&, String::Basic& output) const {
    auto& text = Simulation::Quests::questText;
    text.Clear(output);
    const auto& quests = Definitions::GetQuestDefinitions();
    const auto* quest = quests.Find(Utilities::MakeHash(GetTypeName()));
    if (!quest) return;
    if (quest->GetInstanceReward()) {
        auto label = Localization::Lookup(quest->GetInstanceReward());
        label << 1;
        text.Assign(output, std::move(label));
    } else {
        text.Assign(output, Localization::Lookup(quest->GetReward()));
    }
}

} // namespace GameCore::Quests::Logic
