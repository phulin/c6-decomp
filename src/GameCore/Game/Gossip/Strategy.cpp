#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Strategy.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Gossip/LaunchingAttack/Functions.hpp"
#include "GameCore/Game/Gossip/Manager.hpp"
#include "GameCore/Game/Gossip/OccurrenceInstance.inl"
#include "GameCore/Game/Gossip/VictoryStrategyChanged/Functions.hpp"
#include "GameCore/Game/Gossip/WarPreparation/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Game/Gossip/Strategy.cpp.h"

// Each kind of gossip listens for one signal and tells the gossip manager.
namespace GameCore::Game::Gossip {

namespace LaunchingAttack {

using Item = OccurrenceInstance<OtherPlayerData, GossipTypes::GOSSIP_ATTACK_LAUNCHED>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29bc110
void Handler(const Player::Instance& player, PlayerTypes opponent, const char*) {
    if (!player.IsMajor()) return;
    auto* gossip = Item::Create(player.GetID());
    gossip->data.eOtherPlayer = opponent;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29bc2a0
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnAiBeginMilitaryOperation.Subscribe(&Handler); }

// Linux XP2 RVA 0x29bc330
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnAiBeginMilitaryOperation.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29bc3d0
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace LaunchingAttack

namespace VictoryStrategyChanged {

using Item = OccurrenceInstance<StrategyData, GossipTypes::GOSSIP_VICTORY_STRATEGY_CHANGED>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29c27e0
void Handler(const Player::Instance& player, int strategy, bool started) {
    if (!player.IsMajor()) return;
    Utilities::MakeHash("GOSSIP_WAR_PREPARATION");
    Utilities::MakeHash("GOSSIP_ATTACK_LAUNCHED");
    const auto* definition = Definitions::GetStrategyDefinitions().At(static_cast<uint>(strategy));
    if (!definition || !definition->GetVictoryReference()) return;
    auto* gossip = Item::Create(player.GetID());
    gossip->data.iStrategy = definition->GetCollectionIndex();
    gossip->data.bStarted = started;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29c2a10
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnAiStrategyChange.Subscribe(&Handler); }

// Linux XP2 RVA 0x29c2aa0
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnAiStrategyChange.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29c2b40
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace VictoryStrategyChanged

namespace WarPreparation {

using Item = OccurrenceInstance<OtherPlayerData, GossipTypes::GOSSIP_WAR_PREPARATION>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29c33e0
void Handler(const Player::Instance& player, PlayerTypes opponent) {
    if (!player.IsMajor()) return;
    auto* gossip = Item::Create(player.GetID());
    gossip->data.eOtherPlayer = opponent;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29c3570
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnAiBeginWarPreparation.Subscribe(&Handler); }

// Linux XP2 RVA 0x29c3600
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnAiBeginWarPreparation.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29c36a0
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace WarPreparation

} // namespace GameCore::Game::Gossip
