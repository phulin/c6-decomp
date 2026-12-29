#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Gossip.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Reconstruction/inc/GameCore/Game/Gossip/BeachResortCreated/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/CulturevateCivic/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/EraChanged/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.h"
#include "Reconstruction/inc/GameCore/Game/Gossip/NationalParkCreated/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/NaturalWonderFound/Functions.hpp"
#include "Reconstruction/src/GameCore/Game/Gossip/OccurrenceInstance.inl"
#include "Reconstruction/inc/GameCore/Game/Gossip/RandomEvent/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/RelicReceived/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/ResearchedTech/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Game/Gossip/World.cpp.h"

// Each kind of gossip listens for one signal and tells the gossip manager.
namespace GameCore::Game::Gossip {

namespace BeachResortCreated {

using Item = OccurrenceInstance<PlotData, GossipTypes::GOSSIP_BEACH_RESORT_CREATED>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29b82d0
void Handler(Map::Plot::Instance* plot, const ImprovementInitializationParameters& params) {
    const auto* resort = Definitions::GetImprovementDefinitions().Find(Utilities::MakeHash("IMPROVEMENT_BEACH_RESORT"));
    if (resort && static_cast<uint>(params.m_eType) != resort->GetCollectionIndex()) return;
    auto* gossip = Item::Create(plot->GetOwner());
    gossip->data.kCoord = plot->GetLocation();
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29b84b0
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnImprovementConstructed.Subscribe(&Handler); }

// Linux XP2 RVA 0x29b8540
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnImprovementConstructed.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29b85e0
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace BeachResortCreated

namespace CulturevateCivic {

using Item = OccurrenceInstance<PlayerCivicData, GossipTypes::GOSSIP_CULTUREVATE_CIVIC>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29b9e30
void Handler(const Player::Instance* player, CivicTypes civic) {
    if (!player->IsMajor()) return;
    const auto& eras = Definitions::GetEraDefinitions();
    const uint type = Utilities::MakeHash("GOSSIP_CULTUREVATE_CIVIC");
    const auto* definition = Definitions::GetGossipDefinitions().Find(type);
    const auto* row = Definitions::GetCivicDefinitions().At(static_cast<uint>(civic));
    if (definition && row) {
        const int age = eras.Find(Utilities::MakeHash(row->GetEraType()))->GetChronologyIndex();
        const int limit = definition->GetErasUntilObsolete();
        if (age <= static_cast<int>(player->GetEra()) - limit) return;
    }
    auto* gossip = Item::Create(player->GetID());
    gossip->data.eCivic = civic;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29ba010
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnCivicCulturevated.Subscribe(&Handler); }

// Linux XP2 RVA 0x29ba0a0
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnCivicCulturevated.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29ba140
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace CulturevateCivic

namespace EraChanged {

using Item = OccurrenceInstance<PlayerEraData, GossipTypes::GOSSIP_ERA_CHANGED>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29bb5f0
void Handler(PlayerTypes player, EraTypes oldEra, EraTypes newEra) {
    auto* gossip = Item::Create(player);
    gossip->data.eOldEra = oldEra;
    gossip->data.eNewEra = newEra;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29bb740
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnPlayerChangeEra.Subscribe(&Handler); }

// Linux XP2 RVA 0x29bb7d0
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnPlayerChangeEra.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29bb870
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace EraChanged

namespace NationalParkCreated {

using Item = OccurrenceInstance<PlotData, GossipTypes::GOSSIP_NATIONAL_PARK_CREATED>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29bc690
void Handler(PlayerTypes player, PlotCoord coord) {
    if (!Context::Globals::GetPlayer(player).IsMajor()) return;
    auto* gossip = Item::Create(player);
    gossip->data.kCoord = coord;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29bc850
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnNationalParkConstructed.Subscribe(&Handler); }

// Linux XP2 RVA 0x29bc8e0
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnNationalParkConstructed.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29bc980
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace NationalParkCreated

namespace NaturalWonderFound {

using Item = OccurrenceInstance<PlayerFeatureData, GossipTypes::GOSSIP_FIND_NATURAL_WONDER>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29bc9b0
void Handler(PlayerTypes player, FeatureTypes feature, PlotCoord) {
    if (!Context::Globals::GetPlayer(player).IsMajor()) return;
    auto* gossip = Item::Create(player);
    gossip->data.eFeature = feature;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29bcb00
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnFindWonder.Subscribe(&Handler); }

// Linux XP2 RVA 0x29bcb90
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnFindWonder.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29bcc30
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace NaturalWonderFound

namespace RandomEvent {

using Item = OccurrenceInstance<RandomEventData, GossipTypes::GOSSIP_RANDOM_EVENT>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29bedc0
void Handler(RandomEventTypes event, PlayerTypes player, uint tiles, uint population, uint units) {
    // Population counts double.
    const double damage = tiles * 0.5 + population + units;
    if (!(damage > Context::Globals::GetParameters()->WORLD_CONGRESS_REQUEST_FOR_AID_DAMAGE_MIN())) return;
    auto* gossip = Item::Create(player);
    gossip->data.eEvent = event;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29bef60
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnPlayerHitByRandomEvent.Subscribe(&Handler); }

// Linux XP2 RVA 0x29beff0
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnPlayerHitByRandomEvent.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29bf090
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace RandomEvent

namespace RelicReceived {

using Item = OccurrenceInstance<ArtifactData, GossipTypes::GOSSIP_RELIC_RECEIVED>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29be230
void Handler(PlayerTypes player, GreatWorkTypes work) {
    if (!Context::Globals::GetPlayer(player).IsMajor()) return;
    auto* gossip = Item::Create(player);
    gossip->data.eGreatWork = work;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29be380
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnRelicReceived.Subscribe(&Handler); }

// Linux XP2 RVA 0x29be410
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnRelicReceived.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29be4b0
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace RelicReceived

namespace ResearchedTech {

using Item = OccurrenceInstance<PlayerTechData, GossipTypes::GOSSIP_RESEARCH_TECH>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29bea80
void Handler(Player::Instance* player, TechTypes tech) {
    if (!player->IsMajor()) return;
    const auto& eras = Definitions::GetEraDefinitions();
    const uint type = Utilities::MakeHash("GOSSIP_RESEARCH_TECH");
    const auto* definition = Definitions::GetGossipDefinitions().Find(type);
    const auto* row = Definitions::GetTechnologyDefinitions().At(static_cast<uint>(tech));
    if (definition && row) {
        const int age = eras.Find(Utilities::MakeHash(row->GetEraType()))->GetChronologyIndex();
        const int limit = definition->GetErasUntilObsolete();
        if (age <= static_cast<int>(player->GetEra()) - limit) return;
    }
    auto* gossip = Item::Create(player->GetID());
    gossip->data.eTech = tech;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29bec60
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnTechnologyResearched.Subscribe(&Handler); }

// Linux XP2 RVA 0x29becf0
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnTechnologyResearched.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29bed90
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace ResearchedTech

} // namespace GameCore::Game::Gossip
