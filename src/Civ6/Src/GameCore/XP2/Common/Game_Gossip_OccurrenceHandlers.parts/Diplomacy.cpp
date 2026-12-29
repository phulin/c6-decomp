#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Gossip.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/AgendaKudos/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/AgendaWarning/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/Allied/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/AnarchyBegins/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/CityStateInfluence/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/DOWMade/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/DOWReceived/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/DeclaredFriendship/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/Delegation/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/Denounced/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/Embassy/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/GovernmentChanged/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.h"
#include "Reconstruction/src/GameCore/Game/Gossip/OccurrenceInstance.inl"
#include "Reconstruction/inc/GameCore/Game/Gossip/PolicyEnacted/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/ResearchAgreement/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/TradeDeal/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/TradeRenege/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Reconstruction/inc/GameCore/Rules/Era/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Era.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Game/Gossip/Diplomacy.cpp.h"

// Each kind of gossip listens for one signal and tells the gossip manager.
namespace GameCore::Game::Gossip {

namespace AgendaKudos {

using Item = OccurrenceInstance<AgendaData, GossipTypes::GOSSIP_AGENDA_KUDOS>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29b6e70
void Handler(const Player::Instance* playerA, const Player::Instance* playerB, uint modifierHash) {
    const auto& configuration = Context::Globals::GetContext()->GetConfiguration();
    auto* gossip = Item::Create(playerA->GetID());
    gossip->data.eAgendaLeader = configuration.GetPlayerConfiguration(static_cast<uint>(playerA->GetID())).GetLeaderTypeID();
    gossip->data.eOtherLeader = configuration.GetPlayerConfiguration(static_cast<uint>(playerB->GetID())).GetLeaderTypeID();
    gossip->data.eOtherPlayer = playerB->GetID();
    gossip->data.uiModifierHash = modifierHash;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29b7050
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnKudoSent.Subscribe(&Handler); }

// Linux XP2 RVA 0x29b70e0
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnKudoSent.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29b7180
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace AgendaKudos

namespace AgendaWarning {

using Item = OccurrenceInstance<AgendaData, GossipTypes::GOSSIP_AGENDA_WARNING>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29b71b0
void Handler(const Player::Instance* playerA, const Player::Instance* playerB, uint modifierHash) {
    const auto& configuration = Context::Globals::GetContext()->GetConfiguration();
    auto* gossip = Item::Create(playerA->GetID());
    gossip->data.eAgendaLeader = configuration.GetPlayerConfiguration(static_cast<uint>(playerA->GetID())).GetLeaderTypeID();
    gossip->data.eOtherLeader = configuration.GetPlayerConfiguration(static_cast<uint>(playerB->GetID())).GetLeaderTypeID();
    gossip->data.eOtherPlayer = playerB->GetID();
    gossip->data.uiModifierHash = modifierHash;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29b7390
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnWarningSent.Subscribe(&Handler); }

// Linux XP2 RVA 0x29b7420
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnWarningSent.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29b74c0
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace AgendaWarning

namespace Allied {

using Item = OccurrenceInstance<OtherPlayerData, GossipTypes::GOSSIP_ALLIED>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29b74f0
void Handler(const Player::Instance* playerA, const Player::Instance* playerB, uint) {
    auto* gossip = Item::Create(playerA->GetID());
    gossip->data.eOtherPlayer = playerB->GetID();
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29b7650
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnAllianceDeclared.Subscribe(&Handler); }

// Linux XP2 RVA 0x29b76e0
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnAllianceDeclared.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29b7780
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace Allied

namespace AnarchyBegins {

using Item = OccurrenceInstance<AnarchyData, GossipTypes::GOSSIP_ANARCHY_BEGINS>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29b77b0
void Handler(const Player::Instance* player, GovernmentTypes newGov, GovernmentTypes, int) {
    auto* gossip = Item::Create(player->GetID());
    gossip->data.eNewGov = newGov;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29b78f0
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnAnarchyBegins.Subscribe(&Handler); }

// Linux XP2 RVA 0x29b7980
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnAnarchyBegins.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29b7a20
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace AnarchyBegins

namespace CityStateInfluence {

using Item = OccurrenceInstance<CityStateData, GossipTypes::GOSSIP_CITY_STATE_INFLUENCE>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29b97a0
void Handler(Player::Instance* player1, Player::Instance* player2, int, PlayerTypes, bool) {
    if (!player1->IsMajor()) return;
    const auto& tokens = player2->GetInfluence();
    if (tokens.GetTokensReceived(player1->GetID()) < tokens.GetMostTokensReceived()) return;
    auto* gossip = Item::Create(player1->GetID());
    gossip->data.eCityState = player2->GetID();
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29b9930
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnPlayerGaveInfluenceToken.Subscribe(&Handler); }

// Linux XP2 RVA 0x29b99c0
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnPlayerGaveInfluenceToken.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29b9a60
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace CityStateInfluence

namespace DeclaredFriendship {

using Item = OccurrenceInstance<OtherPlayerData, GossipTypes::GOSSIP_DECLARED_FRIENDSHIP>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29ba170
void Handler(const Player::Instance* playerA, const Player::Instance* playerB) {
    auto* gossip = Item::Create(playerA->GetID());
    gossip->data.eOtherPlayer = playerB->GetID();
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29ba2d0
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnFriendshipDeclared.Subscribe(&Handler); }

// Linux XP2 RVA 0x29ba360
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnFriendshipDeclared.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29ba400
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace DeclaredFriendship

namespace Delegation {

using Item = OccurrenceInstance<OtherPlayerData, GossipTypes::GOSSIP_DELEGATION>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29ba430
void Handler(const Player::Instance* playerA, const Player::Instance* playerB) {
    auto* gossip = Item::Create(playerB->GetID());
    gossip->data.eOtherPlayer = playerA->GetID();
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29ba5a0
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnDelegationEstablished.Subscribe(&Handler); }

// Linux XP2 RVA 0x29ba630
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnDelegationEstablished.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29ba6d0
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace Delegation

namespace Denounced {

using Item = OccurrenceInstance<OtherPlayerData, GossipTypes::GOSSIP_DENOUNCED>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29ba700
void Handler(const Player::Instance* playerA, const Player::Instance* playerB) {
    auto* gossip = Item::Create(playerA->GetID());
    gossip->data.eOtherPlayer = playerB->GetID();
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29ba860
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnPlayerDenounced.Subscribe(&Handler); }

// Linux XP2 RVA 0x29ba8f0
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnPlayerDenounced.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29ba990
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace Denounced

namespace DOWMade {

using Item = OccurrenceInstance<OtherPlayerData, GossipTypes::GOSSIP_MAKE_DOW>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29bad90
void Handler(const Player::Instance* playerA, const Player::Instance* playerB, WarTypes, bool) {
    auto* gossip = Item::Create(playerA->GetID());
    gossip->data.eOtherPlayer = playerB->GetID();
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29baef0
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnWarDeclared.Subscribe(&Handler); }

// Linux XP2 RVA 0x29baf80
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnWarDeclared.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29bb020
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace DOWMade

namespace DOWReceived {

using Item = OccurrenceInstance<OtherPlayerData, GossipTypes::GOSSIP_RECEIVE_DOW>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29bb050
void Handler(const Player::Instance* playerA, const Player::Instance* playerB, WarTypes, bool) {
    auto* gossip = Item::Create(playerB->GetID());
    gossip->data.eOtherPlayer = playerA->GetID();
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29bb1c0
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnWarDeclared.Subscribe(&Handler); }

// Linux XP2 RVA 0x29bb250
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnWarDeclared.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29bb2f0
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace DOWReceived

namespace Embassy {

using Item = OccurrenceInstance<OtherPlayerData, GossipTypes::GOSSIP_EMBASSY>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29bb320
void Handler(const Player::Instance* playerA, const Player::Instance* playerB) {
    auto* gossip = Item::Create(playerB->GetID());
    gossip->data.eOtherPlayer = playerA->GetID();
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29bb490
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnEmbassyEstablished.Subscribe(&Handler); }

// Linux XP2 RVA 0x29bb520
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnEmbassyEstablished.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29bb5c0
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace Embassy

namespace GovernmentChanged {

using Item = OccurrenceInstance<GovernmentData, GossipTypes::GOSSIP_CHANGE_GOVERNMENT>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29bbb60
void Handler(const Player::Instance* player, GovernmentTypes government) {
    auto* gossip = Item::Create(player->GetID());
    gossip->data.eGovernment = government;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29bbca0
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnGovernmentEnacted.Subscribe(&Handler); }

// Linux XP2 RVA 0x29bbd30
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnGovernmentEnacted.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29bbdd0
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace GovernmentChanged

namespace PolicyEnacted {

using Item = OccurrenceInstance<PolicyData, GossipTypes::GOSSIP_POLICY_ENACTED>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29bd920
void Handler(Player::Instance* player, PolicyTypes policy) {
    const uint type = Utilities::MakeHash("GOSSIP_POLICY_ENACTED");
    const auto* definition = Definitions::GetGossipDefinitions().Find(type);
    if (definition) {
        const int limit = definition->GetErasUntilObsolete();
        const auto age = Rules::Era::Get().GetEraOfPrereqs(policy);
        if (static_cast<int>(age) <= static_cast<int>(player->GetEra()) - limit) return;
    }
    Definitions::GetPolicyDefinitions();
    auto* gossip = Item::Create(player->GetID());
    gossip->data.ePolicy = policy;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29bdb10
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnPolicyEnacted.Subscribe(&Handler); }

// Linux XP2 RVA 0x29bdba0
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnPolicyEnacted.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29bdc40
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace PolicyEnacted

namespace ResearchAgreement {

using Item = OccurrenceInstance<OtherPlayerData, GossipTypes::GOSSIP_RESEARCH_AGREEMENT>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29be7c0
void Handler(const Player::Instance* playerA, const Player::Instance* playerB) {
    auto* gossip = Item::Create(playerA->GetID());
    gossip->data.eOtherPlayer = playerB->GetID();
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29be920
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnResearchAgreementDeclared.Subscribe(&Handler); }

// Linux XP2 RVA 0x29be9b0
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnResearchAgreementDeclared.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29bea50
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace ResearchAgreement

namespace TradeDeal {

using Item = OccurrenceInstance<OtherPlayerData, GossipTypes::GOSSIP_TRADE_DEAL>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29c1ac0
void Handler(PlayerTypes playerA, PlayerTypes playerB, const Diplomacy::Deal::Instance&) {
    if (!Player::Manager::GetInstance().GetPlayer(playerA).IsMajor()) return;
    auto* gossip = Item::Create(playerA);
    gossip->data.eOtherPlayer = playerB;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29c1cc0
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnDealEnacted.Subscribe(&Handler); }

// Linux XP2 RVA 0x29c1d50
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnDealEnacted.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29c1df0
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace TradeDeal

namespace TradeRenege {

using Item = OccurrenceInstance<OtherPlayerData, GossipTypes::GOSSIP_TRADE_RENEGE>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29c1e20
void Handler(PlayerTypes playerA, PlayerTypes playerB, const Diplomacy::Deal::Item::Instance&) {
    if (!Player::Manager::GetInstance().GetPlayer(playerA).IsMajor()) return;
    auto* gossip = Item::Create(playerA);
    gossip->data.eOtherPlayer = playerB;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29c1fe0
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnDealItemReneged.Subscribe(&Handler); }

// Linux XP2 RVA 0x29c2070
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnDealItemReneged.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29c2110
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace TradeRenege

} // namespace GameCore::Game::Gossip
