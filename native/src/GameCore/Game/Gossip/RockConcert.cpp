#include "GameCore/Game/Gossip/RockConcert/Functions.hpp"

#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Gossip/Manager.hpp"
#include "GameCore/Game/Gossip/OccurrenceInstance.hpp"
#include "GameCore/Game/Gossip/RockConcertData.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "String/BasicT.inl"

namespace GameCore::Game::Gossip::RockConcert {

// Linux XP2 RVA 0x29bf0c0
void Handler(Unit::Instance* band, PlotCoord location, int, RockBandResultTypes result) {
    const auto owner = Context::Globals::GetMap()->GetPlot(location)->GetOwner();
    if (owner == PlayerTypes::NO_PLAYER) return;

    using Concert = OccurrenceInstance<RockConcertData, GossipTypes::GOSSIP_ROCK_CONCERT>;
    auto* item = Concert::Create(owner);
    item->data.eBandPlayer = band->GetOwner();
    item->data.szBandName = band->GetExperience().GetVeteranName().c_str();
    item->data.eResult = result;
    item->data.cityID = Context::Globals::GetMap()->GetPlot(location)
                            ->GetCityAttributes().GetOwningCity().GetID();
    Manager::Edit().AddGossipItem(OccurrenceRef(item));
}

} // namespace GameCore::Game::Gossip::RockConcert
