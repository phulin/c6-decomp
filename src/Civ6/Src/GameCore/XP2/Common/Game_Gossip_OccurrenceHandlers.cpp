#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Gossip.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/ArtifactExtracted/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/CampDestroyed/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/GreatPersonCreated/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/LandUnitPromoted/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.h"
#include "Reconstruction/inc/GameCore/Game/Gossip/NavalUnitPromoted/Functions.hpp"
#include "Reconstruction/src/GameCore/Game/Gossip/OccurrenceInstance.inl"
#include "Reconstruction/inc/GameCore/Game/Gossip/Pillage/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/SettlerCreated/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/UnitCreated/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/WMDBuilt/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/WMDCityStrike/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/WMDStrike/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Stats.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Reconstruction/inc/GameCore/Rules/Era/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Game/Gossip/Units.cpp.h"

// Each kind of gossip listens for one signal and tells the gossip manager.
namespace GameCore::Game::Gossip {

namespace ArtifactExtracted {

using Item = OccurrenceInstance<ArtifactData, GossipTypes::GOSSIP_ARTIFACT_EXTRACTED>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29b7a50
void Handler(Unit::Instance* unit, Map::Plot::Instance*, GreatWorkTypes work) {
    if (!Context::Globals::GetPlayer(unit->GetOwner()).IsMajor()) return;
    auto* gossip = Item::Create(unit->GetOwner());
    gossip->data.eGreatWork = work;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29b7bb0
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnArtifactExtracted.Subscribe(&Handler); }

// Linux XP2 RVA 0x29b7c40
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnArtifactExtracted.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29b7ce0
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace ArtifactExtracted

namespace CampDestroyed {

using Item = OccurrenceInstance<UnitImprovementData, GossipTypes::GOSSIP_CLEAR_CAMP>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29b89a0
void Handler(ImprovementTypes improvement, const Unit::Instance* unit) {
    if (!Context::Globals::GetPlayer(unit->GetOwner()).IsMajor()) return;
    if (!Definitions::GetImprovementDefinitions().At(static_cast<uint>(improvement))->IsBarbarianCamp()) return;
    auto* gossip = Item::Create(unit->GetOwner());
    gossip->data.eUnit = unit->GetType();
    gossip->data.eImprovement = improvement;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29b8b40
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnImprovementDestroyedByUnit.Subscribe(&Handler); }

// Linux XP2 RVA 0x29b8bd0
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnImprovementDestroyedByUnit.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29b8c70
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace CampDestroyed

namespace GreatPersonCreated {

using Item = OccurrenceInstance<GreatPersonData, GossipTypes::GOSSIP_GREATPERSON_CREATED>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29bb8a0
void Handler(Unit::Instance* unit, GreatPersonIndividualTypes greatPerson, YieldTypes, int) {
    auto* gossip = Item::Create(unit->GetOwner());
    gossip->data.eUnitType = unit->GetType();
    gossip->data.eGreatPersonIndividualType = greatPerson;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29bba00
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnGreatPersonCreated.Subscribe(&Handler); }

// Linux XP2 RVA 0x29bba90
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnGreatPersonCreated.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29bbb30
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace GreatPersonCreated

namespace LandUnitPromoted {

using Item = OccurrenceInstance<UnitPromotionData, GossipTypes::GOSSIP_LAND_UNIT_LEVEL>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29bbe00
void Handler(const Unit::Instance* unit, UnitPromotionTypes promotion) {
    if (unit->GetDomain() != DomainTypes::DOMAIN_LAND) return;
    const uint type = Utilities::MakeHash("GOSSIP_LAND_UNIT_LEVEL");
    const auto* definition = Definitions::GetGossipDefinitions().Find(type);
    if (definition) {
        const int required = definition->GetLevelRequired();
        if (unit->GetExperience().GetLevel() < required) return;
    }
    auto* gossip = Item::Create(unit->GetOwner());
    gossip->data.eUnit = unit->GetType();
    gossip->data.ePromotion = promotion;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29bbfb0
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnUnitPromotionEarned.Subscribe(&Handler); }

// Linux XP2 RVA 0x29bc040
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnUnitPromotionEarned.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29bc0e0
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace LandUnitPromoted

namespace NavalUnitPromoted {

using Item = OccurrenceInstance<UnitPromotionData, GossipTypes::GOSSIP_NAVAL_UNIT_LEVEL>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29bcc60
void Handler(const Unit::Instance* unit, UnitPromotionTypes promotion) {
    if (unit->GetDomain() != DomainTypes::DOMAIN_SEA) return;
    const uint type = Utilities::MakeHash("GOSSIP_NAVAL_UNIT_LEVEL");
    const auto* definition = Definitions::GetGossipDefinitions().Find(type);
    if (definition) {
        const int required = definition->GetLevelRequired();
        if (unit->GetExperience().GetLevel() < required) return;
    }
    auto* gossip = Item::Create(unit->GetOwner());
    gossip->data.eUnit = unit->GetType();
    gossip->data.ePromotion = promotion;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29bce10
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnUnitPromotionEarned.Subscribe(&Handler); }

// Linux XP2 RVA 0x29bcea0
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnUnitPromotionEarned.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29bcf40
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace NavalUnitPromoted

namespace Pillage {

using Item = OccurrenceInstance<UnitImprovementBuildingData, GossipTypes::GOSSIP_PILLAGE>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29bd570
void Handler(const Unit::Instance* unit, ImprovementTypes improvement, BuildingTypes building, DistrictTypes district, int) {
    auto* gossip = Item::Create(unit->GetOwner());
    gossip->data.eUnit = unit->GetType();
    gossip->data.eImprovement = improvement;
    gossip->data.eBuilding = building;
    gossip->data.eDistrict = district;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29bd7c0
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnPillage.Subscribe(&Handler); }

// Linux XP2 RVA 0x29bd850
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnPillage.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29bd8f0
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace Pillage

namespace SettlerCreated {

using Item = OccurrenceInstance<UnitData, GossipTypes::GOSSIP_TRAIN_SETTLER>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29c2140
void Handler(const Unit::Instance* unit, const City::Instance*) {
    if (!Context::Globals::GetPlayer(unit->GetOwner()).IsMajor()) return;
    if (!Definitions::GetUnitDefinitions().At(static_cast<uint>(unit->GetType()))->IsFoundCity()) return;
    auto* gossip = Item::Create(unit->GetOwner());
    gossip->data.eUnit = unit->GetType();
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29c22c0
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnUnitCreated.Subscribe(&Handler); }

// Linux XP2 RVA 0x29c2350
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnUnitCreated.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29c23f0
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace SettlerCreated

namespace UnitCreated {

using Item = OccurrenceInstance<UnitData, GossipTypes::GOSSIP_TRAIN_UNIT>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29c2420
void Handler(const Unit::Instance* unit, const City::Instance*) {
    if (!Context::Globals::GetPlayer(unit->GetOwner()).IsMajor()) return;
    const uint type = Utilities::MakeHash("GOSSIP_TRAIN_UNIT");
    const auto* definition = Definitions::GetGossipDefinitions().Find(type);
    if (static_cast<int>(Rules::Era::Get().GetEraOfPrereqs(unit->GetType())) <= static_cast<int>(Context::Globals::GetPlayer(unit->GetOwner()).GetEra()) - definition->GetErasUntilObsolete()) return;
    // Only the world's first unit of its kind is news.
    if (Stats::Get().GetNumUnitsConstructed(unit->GetType()) != 1) return;
    auto* gossip = Item::Create(unit->GetOwner());
    gossip->data.eUnit = unit->GetType();
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29c2680
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnUnitCreated.Subscribe(&Handler); }

// Linux XP2 RVA 0x29c2710
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnUnitCreated.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29c27b0
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace UnitCreated

namespace WMDBuilt {

using Item = OccurrenceInstance<WMDData, GossipTypes::GOSSIP_WMD_BUILT>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29c2b70
void Handler(Player::Instance* builder, int count) {
    if (!builder->IsMajor()) return;
    auto* gossip = Item::Create(builder->GetID());
    gossip->data.count = count;
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29c2ce0
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnWMDBuilt.Subscribe(&Handler); }

// Linux XP2 RVA 0x29c2d70
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnWMDBuilt.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29c2e10
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace WMDBuilt

namespace WMDCityStrike {

using Item = OccurrenceInstance<WMDStrikeData, GossipTypes::GOSSIP_WMD_CITY_STRIKE>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29c2e40
void Handler(City::Instance* city, const Map::Plot::Instance*, WMDTypes wMD) {
    if (!Context::Globals::GetPlayer(city->GetOwner()).IsMajor()) return;
    auto* gossip = Item::Create(city->GetOwner());
    gossip->data.eWMD = static_cast<int>(wMD);
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29c2fb0
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnCityWMDStrike.Subscribe(&Handler); }

// Linux XP2 RVA 0x29c3040
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnCityWMDStrike.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29c30e0
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace WMDCityStrike

namespace WMDStrike {

using Item = OccurrenceInstance<UnitData, GossipTypes::GOSSIP_WMD_STRIKE>;
Message::Handle ms_hMessage;

// Linux XP2 RVA 0x29c3110
void Handler(Unit::Instance* unit, const Map::Plot::Instance*, WMDTypes wMD) {
    if (!Context::Globals::GetPlayer(unit->GetOwner()).IsMajor()) return;
    auto* gossip = Item::Create(unit->GetOwner());
    gossip->data.eUnit = static_cast<UnitTypes>(wMD);
    Manager::Edit().AddGossipItem(OccurrenceRef(gossip));
}

// Linux XP2 RVA 0x29c3280
void SubscribeToSignals() { ms_hMessage = GetInstance().GetSignals().OnUnitWMDStrike.Subscribe(&Handler); }

// Linux XP2 RVA 0x29c3310
void UnsubscribeFromSignals() {
    if (IsInstanced()) GetInstance().GetSignals().OnUnitWMDStrike.Unsubscribe(ms_hMessage);
    ms_hMessage.clear();
}

// Linux XP2 RVA 0x29c33b0
void Register(Manager& manager) {
    manager.RegisterType(Item::GetInstanceType(), &Item::CreateBase, &SubscribeToSignals, &UnsubscribeFromSignals);
}

} // namespace WMDStrike

} // namespace GameCore::Game::Gossip

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/BarbarianInvasionStarted/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/BarbarianRaidStarted/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/BuildingConstructed/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/CityBesieged/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/CityFounded/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/CityLiberated/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/CityRazed/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/ConquerCity/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/DistrictConstructed/Functions.hpp"
#include "Reconstruction/src/GameCore/Game/Gossip/OccurrenceInstance.inl"
#include "Reconstruction/inc/GameCore/Game/Gossip/PoweredCity/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/ProjectStarted/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/SpaceRaceProjectCompleted/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Gossip/WonderStarted/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Reconstruction/inc/GameCore/Rules/Era/Functions.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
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
        if (static_cast<int>(Rules::Era::Get().GetEraOfPrereqs(building)) <= static_cast<int>(Context::Globals::GetPlayer(city->GetOwner()).GetEra()) - limit) return;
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
    if (static_cast<int>(Rules::Era::Get().GetEraOfPrereqs(district->GetType())) <= static_cast<int>(Context::Globals::GetPlayer(district->GetCity()->GetOwner()).GetEra()) - definition->GetErasUntilObsolete()) return;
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
