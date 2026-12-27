#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Gossip.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Gossip/BarbarianInvasionStarted/Functions.hpp"
#include "GameCore/Game/Gossip/BarbarianRaidStarted/Functions.hpp"
#include "GameCore/Game/Gossip/BuildingConstructed/Functions.hpp"
#include "GameCore/Game/Gossip/CityBesieged/Functions.hpp"
#include "GameCore/Game/Gossip/CityFounded/Functions.hpp"
#include "GameCore/Game/Gossip/CityLiberated/Functions.hpp"
#include "GameCore/Game/Gossip/CityRazed/Functions.hpp"
#include "GameCore/Game/Gossip/ConquerCity/Functions.hpp"
#include "GameCore/Game/Gossip/DistrictConstructed/Functions.hpp"
#include "GameCore/Game/Gossip/Manager.hpp"
#include "GameCore/Game/Gossip/OccurrenceInstance.inl"
#include "GameCore/Game/Gossip/PoweredCity/Functions.hpp"
#include "GameCore/Game/Gossip/ProjectStarted/Functions.hpp"
#include "GameCore/Game/Gossip/SpaceRaceProjectCompleted/Functions.hpp"
#include "GameCore/Game/Gossip/WonderStarted/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Rules/Era/Functions.hpp"
#include "GameCore/Rules/Era/Instance.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Game/Gossip/Cities.cpp.h"

// Each kind of gossip listens for one signal and tells the gossip manager.
namespace GameCore::Game::Gossip {

namespace BarbarianInvasionStarted {

using Item = OccurrenceInstance<CityData, GossipTypes::GOSSIP_BARBARIAN_INVASION_STARTED>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29b7d10
void Handler(BarbarianNameTypes, const City::Instance* target) {
    if (!Context::Globals::GetPlayer(target->GetOwner()).IsMajor()) return;
    auto* gossip = Item::Create(target->GetOwner());
    gossip->data.cityID = target->GetID();
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29b7e90
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnBarbarianInvasionStarted.Subscribe(&Handler); }

// Linux XP2 RVA 0x29b7f20
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnBarbarianInvasionStarted.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29b7fc0
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace BarbarianInvasionStarted

namespace BarbarianRaidStarted {

using Item = OccurrenceInstance<CityData, GossipTypes::GOSSIP_BARBARIAN_RAID_STARTED>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29b7ff0
void Handler(BarbarianNameTypes, const City::Instance* target) {
    if (!Context::Globals::GetPlayer(target->GetOwner()).IsMajor()) return;
    auto* gossip = Item::Create(target->GetOwner());
    gossip->data.cityID = target->GetID();
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29b8170
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnBarbarianRaidStarted.Subscribe(&Handler); }

// Linux XP2 RVA 0x29b8200
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnBarbarianRaidStarted.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29b82a0
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace BarbarianRaidStarted

namespace BuildingConstructed {

using Item = OccurrenceInstance<CityBuildingData, GossipTypes::GOSSIP_CONSTRUCT_BUILDING>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29b8610
void Handler(const City::Instance* city, BuildingTypes building, int, bool originalConstruction) {
    if (!originalConstruction || !Context::Globals::GetPlayer(city->GetOwner()).IsMajor()) return;
    const auto* row = Definitions::GetBuildingDefinitions().At(static_cast<uint>(building));
    if (!row || row->IsInternalOnly()) return;
    const uint type = Utilities::MakeHash("GOSSIP_CONSTRUCT_BUILDING");
    const auto* definition = Definitions::GetGossipDefinitions().Find(type);
    if (definition) {
        const int limit = definition->GetErasUntilObsolete();
        const auto age = Rules::Era::Get().GetEraOfPrereqs(building);
        if (static_cast<int>(age) <= static_cast<int>(Context::Globals::GetPlayer(city->GetOwner()).GetEra()) - limit) return;
    }
    auto* gossip = Item::Create(city->GetOwner());
    gossip->data.cityID = city->GetID();
    gossip->data.eBuilding = building;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29b8840
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnBuildingConstructed.Subscribe(&Handler); }

// Linux XP2 RVA 0x29b88d0
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnBuildingConstructed.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29b8970
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace BuildingConstructed

namespace CityBesieged {

using Item = OccurrenceInstance<CityData, GossipTypes::GOSSIP_CITY_BESIEGED>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29b8ca0
void Handler(const City::Instance* newCity) {
    auto* gossip = Item::Create(newCity->GetOwner());
    gossip->data.cityID = newCity->GetID();
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29b8dc0
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnCityBesieged.Subscribe(&Handler); }

// Linux XP2 RVA 0x29b8e50
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnCityBesieged.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29b8ef0
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace CityBesieged

namespace CityFounded {

using Item = OccurrenceInstance<CityData, GossipTypes::GOSSIP_FOUND_CITY>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29b8f20
void Handler(const City::Instance* newCity, bool copiedCity) {
    if (copiedCity) return;
    auto* gossip = Item::Create(newCity->GetOwner());
    gossip->data.cityID = newCity->GetID();
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29b9090
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnCityBuilt.Subscribe(&Handler); }

// Linux XP2 RVA 0x29b9120
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnCityBuilt.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29b91c0
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace CityFounded

namespace CityLiberated {

using Item = OccurrenceInstance<ConquerCityData, GossipTypes::GOSSIP_CITY_LIBERATED>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29b91f0
void Handler(PlayerTypes liberator, const City::Instance* liberatedCity) {
    auto* gossip = Item::Create(liberator);
    gossip->data.eOldOwner = liberatedCity->GetOwner();
    gossip->data.newCityID = liberatedCity->GetID();
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29b9380
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnCityLiberated.Subscribe(&Handler); }

// Linux XP2 RVA 0x29b9410
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnCityLiberated.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29b94b0
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace CityLiberated

namespace CityRazed {

using Item = OccurrenceInstance<OtherPlayerData, GossipTypes::GOSSIP_CITY_RAZED>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29b94e0
void Handler(PlayerTypes previousOwner, const City::Instance* razedCity) {
    auto* gossip = Item::Create(razedCity->GetOwner());
    gossip->data.eOtherPlayer = previousOwner;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29b9640
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnCityRazed.Subscribe(&Handler); }

// Linux XP2 RVA 0x29b96d0
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnCityRazed.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29b9770
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace CityRazed

namespace ConquerCity {

using Item = OccurrenceInstance<ConquerCityData, GossipTypes::GOSSIP_CONQUER_CITY>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29b9a90
void Handler(PlayerTypes oldOwner, const City::Instance* newCity) {
    auto* gossip = Item::Create(newCity->GetOwner());
    gossip->data.eOldOwner = oldOwner;
    gossip->data.newCityID = newCity->GetID();
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29b9cd0
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnCityConquered.Subscribe(&Handler); }

// Linux XP2 RVA 0x29b9d60
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnCityConquered.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29b9e00
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace ConquerCity

namespace DistrictConstructed {

using Item = OccurrenceInstance<CityDistrictData, GossipTypes::GOSSIP_CONSTRUCT_DISTRICT>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29ba9c0
void Handler(const District::Instance* district, bool originalConstruction) {
    if (!originalConstruction) return;
    const auto& districts = Definitions::GetDistrictDefinitions();
    if (!Context::Globals::GetPlayer(district->GetCity()->GetOwner()).IsMajor()) return;
    if (districts.At(static_cast<uint>(district->GetType()))->IsInternalOnly()) return;
    if (districts.At(static_cast<uint>(district->GetType()))->IsCityCenter()) return;
    const uint type = Utilities::MakeHash("GOSSIP_CONSTRUCT_DISTRICT");
    const auto* definition = Definitions::GetGossipDefinitions().Find(type);
    const int limit = definition->GetErasUntilObsolete();
    const auto age = Rules::Era::Get().GetEraOfPrereqs(district->GetType());
    if (static_cast<int>(age) <= static_cast<int>(Context::Globals::GetPlayer(district->GetCity()->GetOwner()).GetEra()) - limit) return;
    auto* gossip = Item::Create(district->GetCity()->GetOwner());
    gossip->data.cityID = district->GetCityID();
    gossip->data.eDistrict = district->GetType();
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29bac30
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnDistrictConstructed.Subscribe(&Handler); }

// Linux XP2 RVA 0x29bacc0
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnDistrictConstructed.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29bad60
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace DistrictConstructed

namespace PoweredCity {

using Item = OccurrenceInstance<CityData, GossipTypes::GOSSIP_POWERED_CITY>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29bdc70
void Handler(const City::Instance* city, bool firstTime) {
    if (!firstTime) return;
    auto* gossip = Item::Create(city->GetOwner());
    gossip->data.cityID = city->GetID();
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29bdde0
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnCityPowerChanged.Subscribe(&Handler); }

// Linux XP2 RVA 0x29bde70
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnCityPowerChanged.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29bdf10
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace PoweredCity

namespace ProjectStarted {

using Item = OccurrenceInstance<ProjectData, GossipTypes::GOSSIP_PROJECT_STARTED>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29bdf40
void Handler(const City::Instance* city, ProjectTypes project) {
    const auto& projects = Definitions::GetProjectDefinitions();
    if (!projects.At(static_cast<uint>(project))) return;
    if (!projects.At(static_cast<uint>(project))->GetMaxPlayerInstances().IsValid()) return;
    auto* gossip = Item::Create(city->GetOwner());
    gossip->data.eProject = project;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29be0d0
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnProjectStartedInCity.Subscribe(&Handler); }

// Linux XP2 RVA 0x29be160
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnProjectStartedInCity.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29be200
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace ProjectStarted

namespace SpaceRaceProjectCompleted {

using Item = OccurrenceInstance<ProjectData, GossipTypes::GOSSIP_SPACE_RACE_PROJECT_COMPLETED>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29bf410
void Handler(const City::Instance* city, ProjectTypes project) {
    const auto& projects = Definitions::GetProjectDefinitions();
    if (!projects.At(static_cast<uint>(project))) return;
    if (!projects.At(static_cast<uint>(project))->IsSpaceRace()) return;
    auto* gossip = Item::Create(city->GetOwner());
    gossip->data.eProject = project;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29bf590
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnProjectAdvancedInCity.Subscribe(&Handler); }

// Linux XP2 RVA 0x29bf620
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnProjectAdvancedInCity.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29bf6c0
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace SpaceRaceProjectCompleted

namespace WonderStarted {

using Item = OccurrenceInstance<CityBuildingData, GossipTypes::GOSSIP_WONDER_STARTED>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29c36d0
void Handler(const City::Instance* city, BuildingTypes building) {
    if (!Context::Globals::GetPlayer(city->GetOwner()).IsMajor()) return;
    auto* gossip = Item::Create(city->GetOwner());
    gossip->data.cityID = city->GetID();
    gossip->data.eBuilding = building;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29c3860
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnWonderStarted.Subscribe(&Handler); }

// Linux XP2 RVA 0x29c38f0
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnWonderStarted.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29c3990
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace WonderStarted

} // namespace GameCore::Game::Gossip
