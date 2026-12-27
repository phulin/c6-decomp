#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Gossip.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Gossip/ArtifactExtracted/Functions.hpp"
#include "GameCore/Game/Gossip/CampDestroyed/Functions.hpp"
#include "GameCore/Game/Gossip/GreatPersonCreated/Functions.hpp"
#include "GameCore/Game/Gossip/LandUnitPromoted/Functions.hpp"
#include "GameCore/Game/Gossip/Manager.hpp"
#include "GameCore/Game/Gossip/NavalUnitPromoted/Functions.hpp"
#include "GameCore/Game/Gossip/OccurrenceInstance.inl"
#include "GameCore/Game/Gossip/Pillage/Functions.hpp"
#include "GameCore/Game/Gossip/SettlerCreated/Functions.hpp"
#include "GameCore/Game/Gossip/UnitCreated/Functions.hpp"
#include "GameCore/Game/Gossip/WMDBuilt/Functions.hpp"
#include "GameCore/Game/Gossip/WMDCityStrike/Functions.hpp"
#include "GameCore/Game/Gossip/WMDStrike/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Game/Stats.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Rules/Era/Functions.hpp"
#include "GameCore/Rules/Era/Instance.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Utilities/Functions.hpp"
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
    const int limit = definition->GetErasUntilObsolete();
    const auto age = Rules::Era::Get().GetEraOfPrereqs(unit->GetType());
    if (static_cast<int>(age) <= static_cast<int>(Context::Globals::GetPlayer(unit->GetOwner()).GetEra()) - limit) return;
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
