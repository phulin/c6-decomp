#include "GameCore/Game/Gossip/RockConcert/Functions.hpp"

#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Gossip/Manager.hpp"
#include "GameCore/Game/Gossip/OccurrenceInstance.inl"
#include "GameCore/Game/Gossip/RockConcertData.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "String/BasicT.inl"
#include "au/GameCore/Game/Gossip/RockConcert.cpp.h"

namespace GameCore::Game::Gossip::RockConcert {

using Concert = OccurrenceInstance<RockConcertData, GossipTypes::GOSSIP_ROCK_CONCERT>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29bf0c0
void Handler(Unit::Instance* band, PlotCoord location, int, RockBandResultTypes result) {
    const auto owner = Context::Globals::GetMap()->GetPlot(location)->GetOwner();
    if (owner == PlayerTypes::NO_PLAYER) return;

    auto* item = Concert::Create(owner);
    item->data.eBandPlayer = band->GetOwner();
    item->data.szBandName = band->GetExperience().GetVeteranName().c_str();
    item->data.eResult = result;
    item->data.cityID = Context::Globals::GetMap()->GetPlot(location)
                            ->GetCityAttributes().GetOwningCity().GetID();
    Manager::Edit().AddGossipItem(OccurrenceRef(item));
}

// Linux XP2 RVA 0x29bf2b0
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnUnitTourismBomb.Subscribe(&Handler); }

// Linux XP2 RVA 0x29bf340
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnUnitTourismBomb.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29bf3e0
void Register(Manager& manager) {
    manager.RegisterType(Concert::GetInstanceType(), &Concert::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace GameCore::Game::Gossip::RockConcert
