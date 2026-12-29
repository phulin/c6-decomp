#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.h"
#include "Reconstruction/src/GameCore/Game/Gossip/OccurrenceInstance.inl"
#include "Reconstruction/inc/GameCore/Game/Gossip/SpyBreachDam/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/SpyCaptured/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/SpyDisruptRocketry/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/SpyFomentUnrest/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/SpyGreatWorkHeist/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/SpyNeutralizeGovernor/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/SpyRecruitPartisans/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/SpySabotageProduction/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/SpySiphonFunds/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/SpyStealTechBoost/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "au/GameCore/Game/Gossip/Spies.cpp.h"

// Each kind of gossip listens for one signal and tells the gossip manager.
namespace GameCore::Game::Gossip {

namespace SpyBreachDam {

using Item = OccurrenceInstance<SpyData, GossipTypes::GOSSIP_SPY_BREACH_DAM>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29bf6f0
void Handler(PlayerTypes spyPlayer, City::Instance* city, bool detected) {
    if (!Context::Globals::GetPlayer(city->GetOwner()).IsMajor()) return;
    auto* gossip = Item::Create(city->GetOwner());
    gossip->data.eSpyPlayer = spyPlayer;
    gossip->data.cityID = city->GetID();
    gossip->data.bDetected = detected;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29bf930
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnSpyBreachDam.Subscribe(&Handler); }

// Linux XP2 RVA 0x29bf9c0
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnSpyBreachDam.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29bfa60
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace SpyBreachDam

namespace SpyCaptured {

using Item = OccurrenceInstance<SpyData, GossipTypes::GOSSIP_SPY_CAPTURED>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29bfa90
void Handler(PlayerTypes spyPlayer, City::Instance* city, bool detected) {
    if (!Context::Globals::GetPlayer(city->GetOwner()).IsMajor()) return;
    auto* gossip = Item::Create(city->GetOwner());
    gossip->data.eSpyPlayer = spyPlayer;
    gossip->data.cityID = city->GetID();
    gossip->data.bDetected = detected;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29bfc60
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnSpyCaptured.Subscribe(&Handler); }

// Linux XP2 RVA 0x29bfcf0
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnSpyCaptured.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29bfd90
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace SpyCaptured

namespace SpyDisruptRocketry {

using Item = OccurrenceInstance<SpyData, GossipTypes::GOSSIP_SPY_DISRUPT_ROCKETRY>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29bfdc0
void Handler(PlayerTypes spyPlayer, City::Instance* city, bool detected) {
    if (!Context::Globals::GetPlayer(city->GetOwner()).IsMajor()) return;
    auto* gossip = Item::Create(city->GetOwner());
    gossip->data.eSpyPlayer = spyPlayer;
    gossip->data.cityID = city->GetID();
    gossip->data.bDetected = detected;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29c0000
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnSpyDisruptRocketry.Subscribe(&Handler); }

// Linux XP2 RVA 0x29c0090
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnSpyDisruptRocketry.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29c0130
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace SpyDisruptRocketry

namespace SpyFomentUnrest {

using Item = OccurrenceInstance<SpyData, GossipTypes::GOSSIP_SPY_FOMENT_UNREST>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29c0160
void Handler(PlayerTypes spyPlayer, City::Instance* city, bool detected) {
    if (!Context::Globals::GetPlayer(city->GetOwner()).IsMajor()) return;
    auto* gossip = Item::Create(city->GetOwner());
    gossip->data.eSpyPlayer = spyPlayer;
    gossip->data.cityID = city->GetID();
    gossip->data.bDetected = detected;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29c03a0
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnSpyFomentUnrest.Subscribe(&Handler); }

// Linux XP2 RVA 0x29c0430
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnSpyFomentUnrest.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29c04d0
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace SpyFomentUnrest

namespace SpyGreatWorkHeist {

using Item = OccurrenceInstance<SpyData, GossipTypes::GOSSIP_SPY_GREAT_WORK_HEIST>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29c0500
void Handler(PlayerTypes spyPlayer, City::Instance* city, bool detected) {
    if (!Context::Globals::GetPlayer(city->GetOwner()).IsMajor()) return;
    auto* gossip = Item::Create(city->GetOwner());
    gossip->data.eSpyPlayer = spyPlayer;
    gossip->data.cityID = city->GetID();
    gossip->data.bDetected = detected;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29c0740
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnSpyGreatWorkHeist.Subscribe(&Handler); }

// Linux XP2 RVA 0x29c07d0
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnSpyGreatWorkHeist.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29c0870
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace SpyGreatWorkHeist

namespace SpyNeutralizeGovernor {

using Item = OccurrenceInstance<SpyData, GossipTypes::GOSSIP_SPY_NEUTRALIZE_GOVERNOR>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29c08a0
void Handler(PlayerTypes spyPlayer, City::Instance* city, bool detected) {
    if (!Context::Globals::GetPlayer(city->GetOwner()).IsMajor()) return;
    auto* gossip = Item::Create(city->GetOwner());
    gossip->data.eSpyPlayer = spyPlayer;
    gossip->data.cityID = city->GetID();
    gossip->data.bDetected = detected;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29c0ae0
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnSpyNeutralizeGovernor.Subscribe(&Handler); }

// Linux XP2 RVA 0x29c0b70
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnSpyNeutralizeGovernor.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29c0c10
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace SpyNeutralizeGovernor

namespace SpyRecruitPartisans {

using Item = OccurrenceInstance<SpyData, GossipTypes::GOSSIP_SPY_RECRUIT_PARTISANS>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29c0c40
void Handler(PlayerTypes spyPlayer, City::Instance* city, bool detected) {
    if (!Context::Globals::GetPlayer(city->GetOwner()).IsMajor()) return;
    auto* gossip = Item::Create(city->GetOwner());
    gossip->data.eSpyPlayer = spyPlayer;
    gossip->data.cityID = city->GetID();
    gossip->data.bDetected = detected;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29c0e80
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnSpyRecruitPartisans.Subscribe(&Handler); }

// Linux XP2 RVA 0x29c0f10
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnSpyRecruitPartisans.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29c0fb0
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace SpyRecruitPartisans

namespace SpySabotageProduction {

using Item = OccurrenceInstance<SpyData, GossipTypes::GOSSIP_SPY_SABOTAGE_PRODUCTION>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29c0fe0
void Handler(PlayerTypes spyPlayer, City::Instance* city, bool detected) {
    if (!Context::Globals::GetPlayer(city->GetOwner()).IsMajor()) return;
    auto* gossip = Item::Create(city->GetOwner());
    gossip->data.eSpyPlayer = spyPlayer;
    gossip->data.cityID = city->GetID();
    gossip->data.bDetected = detected;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29c1220
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnSpySabotageProduction.Subscribe(&Handler); }

// Linux XP2 RVA 0x29c12b0
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnSpySabotageProduction.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29c1350
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace SpySabotageProduction

namespace SpySiphonFunds {

using Item = OccurrenceInstance<SpyData, GossipTypes::GOSSIP_SPY_SIPHON_FUNDS>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29c1380
void Handler(PlayerTypes spyPlayer, City::Instance* city, bool detected) {
    if (!Context::Globals::GetPlayer(city->GetOwner()).IsMajor()) return;
    auto* gossip = Item::Create(city->GetOwner());
    gossip->data.eSpyPlayer = spyPlayer;
    gossip->data.cityID = city->GetID();
    gossip->data.bDetected = detected;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29c15c0
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnSpySiphonFunds.Subscribe(&Handler); }

// Linux XP2 RVA 0x29c1650
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnSpySiphonFunds.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29c16f0
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace SpySiphonFunds

namespace SpyStealTechBoost {

using Item = OccurrenceInstance<SpyData, GossipTypes::GOSSIP_SPY_STEAL_TECH_BOOST>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29c1720
void Handler(PlayerTypes spyPlayer, City::Instance* city, bool detected) {
    if (!Context::Globals::GetPlayer(city->GetOwner()).IsMajor()) return;
    auto* gossip = Item::Create(city->GetOwner());
    gossip->data.eSpyPlayer = spyPlayer;
    gossip->data.cityID = city->GetID();
    gossip->data.bDetected = detected;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29c1960
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnSpyStealTechBoost.Subscribe(&Handler); }

// Linux XP2 RVA 0x29c19f0
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnSpyStealTechBoost.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29c1a90
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace SpyStealTechBoost

} // namespace GameCore::Game::Gossip
