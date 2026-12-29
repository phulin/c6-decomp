#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Strategy.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/LaunchingAttack/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.h"
#include "Reconstruction/src/GameCore/Game/Gossip/OccurrenceInstance.inl"
#include "Reconstruction/inc/GameCore/Game/Gossip/VictoryStrategyChanged/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/WarPreparation/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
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
