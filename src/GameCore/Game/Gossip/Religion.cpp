#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Gossip/InquisitionLaunched/Functions.hpp"
#include "GameCore/Game/Gossip/Manager.hpp"
#include "GameCore/Game/Gossip/NewReligiousMajority/Functions.hpp"
#include "GameCore/Game/Gossip/OccurrenceInstance.inl"
#include "GameCore/Game/Gossip/PantheonCreated/Functions.hpp"
#include "GameCore/Game/Gossip/ReligionFounded/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Stats.hpp"
#include "au/GameCore/Game/Gossip/Religion.cpp.h"

// Each kind of gossip listens for one signal and tells the gossip manager.
namespace GameCore::Game::Gossip {

namespace InquisitionLaunched {

using Item = OccurrenceInstance<PlayerReligionData, GossipTypes::GOSSIP_INQUISITION_LAUNCHED>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29bc400
void Handler(PlayerTypes player, ReligionTypes religion) {
    auto* gossip = Item::Create(player);
    gossip->data.eReligion = religion;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29bc530
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnInquisitionLaunched.Subscribe(&Handler); }

// Linux XP2 RVA 0x29bc5c0
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnInquisitionLaunched.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29bc660
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace InquisitionLaunched

namespace NewReligiousMajority {

using Item = OccurrenceInstance<PlayerReligionData, GossipTypes::GOSSIP_NEW_RELIGIOUS_MAJORITY>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29bcf70
void Handler(City::Instance* city, ReligionTypes, ReligionTypes newReligion) {
    if (newReligion == ReligionTypes::NO_RELIGION) return;
    const auto& owner = Context::Globals::GetPlayer(city->GetOwner());
    if (owner.GetReligion().GetReligionInMajorityOfCities() != newReligion) return;
    // Only report the city that made the majority.
    const int before = owner.GetStats().GetNumMyCitiesFollowingSpecificReligion(newReligion) - 1;
    if (before > owner.GetStats().GetNumCities() / 2) return;
    auto* gossip = Item::Create(city->GetOwner());
    gossip->data.eReligion = newReligion;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29bd180
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnCityChangesReligion.Subscribe(&Handler); }

// Linux XP2 RVA 0x29bd210
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnCityChangesReligion.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29bd2b0
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace NewReligiousMajority

namespace PantheonCreated {

using Item = OccurrenceInstance<PlayerBeliefData, GossipTypes::GOSSIP_CREATE_PANTHEON>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29bd2e0
void Handler(PlayerTypes player, BeliefTypes belief) {
    auto* gossip = Item::Create(player);
    gossip->data.eBelief = belief;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29bd410
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnPantheonFounded.Subscribe(&Handler); }

// Linux XP2 RVA 0x29bd4a0
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnPantheonFounded.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29bd540
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace PantheonCreated

namespace ReligionFounded {

using Item = OccurrenceInstance<PlayerReligionData, GossipTypes::GOSSIP_FOUND_RELIGION>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29be4e0
void Handler(PlayerTypes player, ReligionTypes religion) {
    auto* gossip = Item::Create(player);
    gossip->data.eReligion = religion;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29be660
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnReligionFounded.Subscribe(&Handler); }

// Linux XP2 RVA 0x29be6f0
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnReligionFounded.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29be790
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace ReligionFounded

} // namespace GameCore::Game::Gossip
