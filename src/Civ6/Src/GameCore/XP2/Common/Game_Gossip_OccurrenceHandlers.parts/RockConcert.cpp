#include "Reconstruction/inc/GameCore/Game/Gossip/RockConcert/Functions.hpp"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.h"
#include "Reconstruction/src/GameCore/Game/Gossip/OccurrenceInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Gossip_OccurrenceHandlers.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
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
