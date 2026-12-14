#include "GameEffects/Effects/Growth.hpp"

#include "GameCore/City/Transfer.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"

#include <cmath>
#include <stdexcept>
#include <utility>

namespace Simulation::GrowthEffects {
namespace {

GameCore::City::Instance& owner(DistrictWork& district, DistrictConstruction::World& world) {
    auto* record = district.EditCity(world);
    if (!record) throw std::logic_error("district effect requires an owning city");
    return *record;
}

Id fraction_q8(float value) {
    const auto whole = std::floor(value);
    const auto fraction = static_cast<Id>((value - whole) * 256);
    return (static_cast<Id>(whole) << 8) | (fraction & 255);
}

} // namespace

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2344850
bool AdjustAddAmenityPerAdjacentLuxury::Initialize(bool add_amenity) {
    add = add_amenity;
    return true;
}

// Linux XP2 RVA 0x23448b0
bool AdjustAddAmenityPerAdjacentLuxury::Apply(GameCore::City::Instance& city) const {
    city.growth.amenities.ChangeAddAmenityPerAdjacentLuxury(add ? 1 : -1);
    return true;
}

// Linux XP2 RVA 0x23448e0
bool AdjustAddAmenityPerAdjacentLuxury::Remove(GameCore::City::Instance& city) const {
    city.growth.amenities.ChangeAddAmenityPerAdjacentLuxury(add ? -1 : 1);
    return true;
}

// Linux XP2 RVA 0x2344ec0
bool AdjustBuildingHousing::Initialize(Simulation::GrowthEffects::Id amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2344f40
bool AdjustBuildingHousing::Apply(GameCore::City::Instance& city) const {
    city.growth.housing.ChangeHousingFromBuildingsModifier(amount);
    return true;
}

// Linux XP2 RVA 0x2344f60
bool AdjustBuildingHousing::Remove(GameCore::City::Instance& city) const {
    city.growth.housing.ChangeHousingFromBuildingsModifier(-amount);
    return true;
}

// Linux XP2 RVA 0x2345830
bool AdjustCitiesFreshWaterBonus::Initialize(bool has_bonus) {
    bonus = has_bonus;
    return true;
}

// Linux XP2 RVA 0x2345890
bool AdjustCitiesFreshWaterBonus::Apply(Simulation::FoundCity::Player& player) const {
    player.SetCitiesFreshWaterHousingBonus(bonus);
    return true;
}

// Linux XP2 RVA 0x23458b0
bool AdjustCitiesFreshWaterBonus::Remove(Simulation::FoundCity::Player& player) const {
    player.SetCitiesFreshWaterHousingBonus(!bonus);
    return true;
}

// Linux XP2 RVA 0x2346040
bool AdjustCityAmenitiesFromCityStates::Initialize(Simulation::GrowthEffects::Id amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23460c0
bool AdjustCityAmenitiesFromCityStates::Apply(GameCore::City::Instance& city) const {
    city.growth.amenities.ChangeAmenitiesFromCityStates(amount);
    return true;
}

// Linux XP2 RVA 0x23460e0
bool AdjustCityAmenitiesFromCityStates::Remove(GameCore::City::Instance& city) const {
    city.growth.amenities.ChangeAmenitiesFromCityStates(-amount);
    return true;
}

// Linux XP2 RVA 0x2346120
bool AdjustCityAmenitiesFromGreatPeople::Initialize(Simulation::GrowthEffects::Id amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23461a0
bool AdjustCityAmenitiesFromGreatPeople::Apply(GameCore::City::Instance& city) const {
    city.growth.amenities.ChangeAmenitiesFromGreatPeople(amount);
    return true;
}

// Linux XP2 RVA 0x23461c0
bool AdjustCityAmenitiesFromGreatPeople::Remove(GameCore::City::Instance& city) const {
    city.growth.amenities.ChangeAmenitiesFromGreatPeople(-amount);
    return true;
}

// Linux XP2 RVA 0x2346200
bool AdjustCityAmenitiesFromReligion::Initialize(Simulation::GrowthEffects::Id amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2346280
bool AdjustCityAmenitiesFromReligion::Apply(GameCore::City::Instance& city) const {
    city.growth.amenities.ChangeAmenitiesFromReligion(amount);
    return true;
}

// Linux XP2 RVA 0x23462a0
bool AdjustCityAmenitiesFromReligion::Remove(GameCore::City::Instance& city) const {
    city.growth.amenities.ChangeAmenitiesFromReligion(-amount);
    return true;
}

// Linux XP2 RVA 0x2346720
bool AdjustCityEntertainmentFromWonderAdjacentNextToLake::Initialize(Simulation::GrowthEffects::Id building_type) {
    building = building_type;
    return building != -1;
}

// Linux XP2 RVA 0x23467b0
bool AdjustCityEntertainmentFromWonderAdjacentNextToLake::Apply(GameCore::City::Instance& city, const Simulation::Wonders::World& world) const {
    const auto& map = world.builder.yields.map;
    const auto* site = map.GetPlot(city.GetBuildings().GetBuildingLocation(building));
    if (!site) return false;
    Simulation::GrowthEffects::Id count = world.IsLake(*site);
    for (Simulation::GrowthEffects::Id direction = 0; direction < 6; ++direction) {
        const auto* plot = map.GetAdjacentPlot(site->location, direction);
        if (plot && world.IsLake(*plot)) ++count;
    }
    city.growth.amenities.ChangeAmenitiesFromEntertainmentModified(count);
    return true;
}

// Linux XP2 RVA 0x2346880
bool AdjustCityEntertainmentFromWonderAdjacentNextToLake::Remove(GameCore::City::Instance&) const {
    return false;
}

// Linux XP2 RVA 0x2346890
bool AdjustCityEntertainmentFromWonderAdjacentNextToLake::SupportsRemove() const {
    return false;
}

// Linux XP2 RVA 0x2346bd0
bool AdjustCityGrowth::Initialize(Simulation::GrowthEffects::Id amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2346c50
bool AdjustCityGrowth::Apply(GameCore::City::Instance& city) const {
    city.city.growth.ChangeOtherGrowthModifier(Simulation::GrowthEffects::fraction_q8(static_cast<float>(amount) * 0.01f));
    return true;
}

// Convert the negative percentage independently. Rounding can leave a Q8 remainder.
// Linux XP2 RVA 0x2346c90
bool AdjustCityGrowth::Remove(GameCore::City::Instance& city) const {
    city.city.growth.ChangeOtherGrowthModifier(Simulation::GrowthEffects::fraction_q8(static_cast<float>(amount) * -0.01f));
    return true;
}

// Linux XP2 RVA 0x2346e60
bool AdjustCityHappinessYield::Initialize(Simulation::Happiness level, Simulation::GrowthEffects::Id yield_type, Simulation::GrowthEffects::Id amount_q8) {
    happiness = level;
    yield = yield_type;
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2346f50
bool AdjustCityHappinessYield::Apply(GameCore::City::Instance& city) const {
    city.yields.value().AddCityHappinessModifier(happiness, yield, -1, amount, 0);
    return true;
}

// Linux XP2 RVA 0x2346f80
bool AdjustCityHappinessYield::Remove(GameCore::City::Instance& city) const {
    city.yields.value().RemoveCityHappinessModifier(happiness, yield, -1, amount, 0);
    return true;
}

// Linux XP2 RVA 0x2346fd0
bool AdjustCityHousingFromGreatPeople::Initialize(Simulation::GrowthEffects::Id amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2347050
bool AdjustCityHousingFromGreatPeople::Apply(GameCore::City::Instance& city) const {
    city.growth.housing.ChangeHousingFromGreatPeopleModifier(amount);
    return true;
}

// Linux XP2 RVA 0x2347070
bool AdjustCityHousingFromGreatPeople::Remove(GameCore::City::Instance& city) const {
    city.growth.housing.ChangeHousingFromGreatPeopleModifier(-amount);
    return true;
}

// Linux XP2 RVA 0x23470b0
bool AdjustCityHousingFromGreatWorks::Initialize(Simulation::GrowthEffects::Id amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2347130
bool AdjustCityHousingFromGreatWorks::Apply(GameCore::City::Instance& city) const {
    city.growth.housing.ChangeHousingFromGreatWorksModifier(amount);
    return true;
}

// Linux XP2 RVA 0x2347150
bool AdjustCityHousingFromGreatWorks::Remove(GameCore::City::Instance& city) const {
    city.growth.housing.ChangeHousingFromGreatWorksModifier(-amount);
    return true;
}

// Linux XP2 RVA 0x234a1c0
bool AdjustDistrictAmenity::Initialize(Simulation::GrowthEffects::Id amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x234a240
bool AdjustDistrictAmenity::Apply(Simulation::DistrictWork& district, Simulation::DistrictConstruction::World& world) const {
    Simulation::GrowthEffects::owner(district, world).growth.amenities.ChangeAmenitiesFromDistricts(amount);
    return true;
}

// Linux XP2 RVA 0x234a270
bool AdjustDistrictAmenity::Remove(Simulation::DistrictWork& district, Simulation::DistrictConstruction::World& world) const {
    Simulation::GrowthEffects::owner(district, world).growth.amenities.ChangeAmenitiesFromDistricts(-amount);
    return true;
}

// Linux XP2 RVA 0x234a3e0
bool AdjustDistrictExtraEntertainment::Initialize(Simulation::GrowthEffects::Id amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x234a460
bool AdjustDistrictExtraEntertainment::Apply(Simulation::DistrictWork& district) const {
    district.ChangeExtraEntertainment(amount);
    return true;
}

// Linux XP2 RVA 0x234a480
bool AdjustDistrictExtraEntertainment::Remove(Simulation::DistrictWork& district) const {
    district.ChangeExtraEntertainment(-amount);
    return true;
}

// Linux XP2 RVA 0x234a4c0
bool AdjustDistrictExtraRegionalEntertainment::Initialize(Simulation::GrowthEffects::Id amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x234a540
bool AdjustDistrictExtraRegionalEntertainment::Apply(Simulation::DistrictWork& district) const {
    district.ChangeExtraRegionalEntertainment(amount);
    return true;
}

// Linux XP2 RVA 0x234a560
bool AdjustDistrictExtraRegionalEntertainment::Remove(Simulation::DistrictWork& district) const {
    district.ChangeExtraRegionalEntertainment(-amount);
    return true;
}

// Linux XP2 RVA 0x234a5a0
bool AdjustDistrictExtraRegionalRange::Initialize(Simulation::GrowthEffects::Id amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x234a620
bool AdjustDistrictExtraRegionalRange::Apply(Simulation::DistrictWork& district) const {
    district.ChangeExtraRegionalRange(amount);
    return true;
}

// Linux XP2 RVA 0x234a640
bool AdjustDistrictExtraRegionalRange::Remove(Simulation::DistrictWork& district) const {
    district.ChangeExtraRegionalRange(-amount);
    return true;
}

// Linux XP2 RVA 0x234a7a0
bool AdjustDistrictHousing::Initialize(Simulation::GrowthEffects::Id amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x234a820
bool AdjustDistrictHousing::Apply(Simulation::DistrictWork& district, Simulation::DistrictConstruction::World& world) const {
    Simulation::GrowthEffects::owner(district, world).growth.housing.ChangeHousingFromDistrictsModifier(amount);
    return true;
}

// Linux XP2 RVA 0x234a850
bool AdjustDistrictHousing::Remove(Simulation::DistrictWork& district, Simulation::DistrictConstruction::World& world) const {
    Simulation::GrowthEffects::owner(district, world).growth.housing.ChangeHousingFromDistrictsModifier(-amount);
    return true;
}

// Linux XP2 RVA 0x234d750
bool AdjustImprovementHousing::Initialize(Simulation::GrowthEffects::Id amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x234d7d0
bool AdjustImprovementHousing::Apply(GameCore::City::Instance& city) const {
    city.growth.housing.ChangeHousingFromImprovementsModifier(amount);
    return true;
}

// Linux XP2 RVA 0x234d7f0
bool AdjustImprovementHousing::Remove(GameCore::City::Instance& city) const {
    city.growth.housing.ChangeHousingFromImprovementsModifier(-amount);
    return true;
}

// Linux XP2 RVA 0x234dd50
bool AdjustNoFreshWaterHousing::Initialize(bool value) {
    no_housing = value;
    return true;
}

// Linux XP2 RVA 0x234ddb0
bool AdjustNoFreshWaterHousing::Apply(GameCore::City::Instance& city) const {
    city.growth.housing.ChangeNoFreshWaterHousing(no_housing ? 1 : -1);
    return true;
}

// Linux XP2 RVA 0x234dde0
bool AdjustNoFreshWaterHousing::Remove(GameCore::City::Instance& city) const {
    city.growth.housing.ChangeNoFreshWaterHousing(no_housing ? -1 : 1);
    return true;
}

// Linux XP2 RVA 0x2353340
bool AdjustPolicyAmenity::Initialize(Simulation::GrowthEffects::Id amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23533c0
bool AdjustPolicyAmenity::Apply(GameCore::City::Instance& city) const {
    city.growth.amenities.ChangeAmenitiesFromCivics(amount);
    return true;
}

// Linux XP2 RVA 0x23533e0
bool AdjustPolicyAmenity::Remove(GameCore::City::Instance& city) const {
    city.growth.amenities.ChangeAmenitiesFromCivics(-amount);
    return true;
}

// Linux XP2 RVA 0x2353420
bool AdjustPolicyHousing::Initialize(Simulation::GrowthEffects::Id amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23534a0
bool AdjustPolicyHousing::Apply(GameCore::City::Instance& city) const {
    city.growth.housing.ChangeHousingFromCivicsModifier(amount);
    return true;
}

// Linux XP2 RVA 0x23534c0
bool AdjustPolicyHousing::Remove(GameCore::City::Instance& city) const {
    city.growth.housing.ChangeHousingFromCivicsModifier(-amount);
    return true;
}

} // namespace GameEffects::Effects

namespace Simulation::GrowthEffects {

// Linux XP2 RVA 0x286df40
GameCore::City::Instance* EditCity(const GameCore::Map::Improvement::Builder& world, Id player, std::uint32_t id) {
    if (!world.yields.players.GetValidPlayer(player)) return nullptr;
    const auto it = world.game.players.find(player);
    if (it == world.game.players.end()) return nullptr;
    // FindCity returns a read-only view, even when the owning roster is mutable.
    return const_cast<GameCore::City::Instance*>(TeleportOperations::FindCity(it->second, id));
}

// Linux XP2 RVA 0x286df80
GameCore::City::Instance* EditCity(const GameCore::Map::Improvement::Builder& world, GameCore::Player::ComponentID city) {
    if (!city.IsValid()) return nullptr;
    return EditCity(world, city.GetOwner(), city.GetID());
}

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2353500
bool AdjustPopulationFromPlot::Initialize(Simulation::GrowthEffects::Id amount_q8, std::shared_ptr<GameEffects::Objects::ModifierObject> object) {
    amount = amount_q8 >> 8;
    owner = std::move(object);
    return true;
}

// Linux XP2 RVA 0x23535d0
bool AdjustPopulationFromPlot::Apply(const GameCore::Map::Improvement::Builder& world, std::optional<Simulation::PlotCoord> location,
    const std::function<const Simulation::PopulationEffects*(GameCore::City::Instance&)>& effects) const {
    if (!location) return false;
    if (!location->IsValid()) return true;
    const auto* plot = world.yields.map.GetPlot(*location);
    if (!plot) return true;
    const auto& tile = world.yields.plots.at(plot->index);
    auto* record = Simulation::GrowthEffects::EditCity(world, Simulation::TeleportOperations::GetOwningCity(tile));
    if (record && std::int64_t{record->city.GetPopulation()} + amount > 0)
        record->city.ChangePopulation(amount, effects ? effects(*record) : nullptr);
    return true;
}

// Linux XP2 RVA 0x2353680
bool AdjustPopulationFromPlot::Remove() const {
    return false;
}

// Linux XP2 RVA 0x2353690
bool AdjustPopulationFromPlot::SupportsRemove() const {
    return false;
}

// Linux XP2 RVA 0x235c640
bool AdjustWaterHousing::Initialize(Simulation::GrowthEffects::Id amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x235c6c0
bool AdjustWaterHousing::Apply(GameCore::City::Instance& city) const {
    city.growth.housing.ChangeHousingFromWaterModifier(amount);
    return true;
}

// Linux XP2 RVA 0x235c6e0
bool AdjustWaterHousing::Remove(GameCore::City::Instance& city) const {
    city.growth.housing.ChangeHousingFromWaterModifier(-amount);
    return true;
}

// Linux XP2 RVA 0x23a2f30
bool AdjustCityHousingPerDistrict::Initialize(Simulation::GrowthEffects::Id amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23a2fb0
bool AdjustCityHousingPerDistrict::Apply(GameCore::City::Instance& city) const {
    city.ChangeHousingPerDistrict(amount);
    return true;
}

// Linux XP2 RVA 0x23a2fd0
bool AdjustCityHousingPerDistrict::Remove(GameCore::City::Instance& city) const {
    city.ChangeHousingPerDistrict(-amount);
    return true;
}

// Linux XP2 RVA 0x23a3aa0
bool AdjustCitySettlerConsumePop::Initialize(bool value) {
    enabled = value;
    return true;
}

// Linux XP2 RVA 0x23a3b00
bool AdjustCitySettlerConsumePop::Apply(GameCore::City::Instance& city) const {
    city.SetSettlerConsumePop(enabled);
    return true;
}

// Linux XP2 RVA 0x23a3b20
bool AdjustCitySettlerConsumePop::Remove(GameCore::City::Instance& city) const {
    city.SetSettlerConsumePop(!enabled);
    return true;
}

// Linux XP2 RVA 0x23a5060
bool AdjustExtraStartingPopulationOffHomeContinent::Initialize(Simulation::GrowthEffects::Id amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23a50e0
bool AdjustExtraStartingPopulationOffHomeContinent::Apply(Simulation::FoundCity::Player& player) const {
    player.ChangeExtraStartingPopulationOffHomeContinent(amount);
    return true;
}

// Linux XP2 RVA 0x23a5100
bool AdjustExtraStartingPopulationOffHomeContinent::Remove(Simulation::FoundCity::Player& player) const {
    player.ChangeExtraStartingPopulationOffHomeContinent(-amount);
    return true;
}

// Linux XP2 RVA 0x23a5440
bool AdjustImprovementAmenity::Initialize(Simulation::GrowthEffects::Id amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23a54c0
bool AdjustImprovementAmenity::Apply(GameCore::City::Instance& city) const {
    city.growth.amenities.ChangeAmenitiesFromImprovements(amount);
    return true;
}

// Linux XP2 RVA 0x23a54e0
bool AdjustImprovementAmenity::Remove(GameCore::City::Instance& city) const {
    city.growth.amenities.ChangeAmenitiesFromImprovements(-amount);
    return true;
}

// Linux XP2 RVA 0x23a8f50
bool AdjustTraitAmenity::Initialize(Simulation::GrowthEffects::Id amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23a8fd0
bool AdjustTraitAmenity::Apply(GameCore::City::Instance& city) const {
    city.growth.amenities.ChangeAmenitiesFromTraits(amount);
    return true;
}

// Linux XP2 RVA 0x23a8ff0
bool AdjustTraitAmenity::Remove(GameCore::City::Instance& city) const {
    city.growth.amenities.ChangeAmenitiesFromTraits(-amount);
    return true;
}

// Linux XP2 RVA 0x23ce620
bool AdjustCityEntertainment::Initialize(Simulation::GrowthEffects::Id amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23ce6a0
bool AdjustCityEntertainment::Apply(GameCore::City::Instance& city) const {
    city.growth.amenities.ChangeAmenitiesFromEntertainmentModified(amount);
    return false;
}

// Linux XP2 RVA 0x23ce6c0
bool AdjustCityEntertainment::Remove(GameCore::City::Instance& city) const {
    city.growth.amenities.ChangeAmenitiesFromEntertainmentModified(-amount);
    return false;
}

// Linux XP2 RVA 0x23ce6e0
bool AdjustCityEntertainment::SupportsRemove() const {
    return false;
}

} // namespace GameEffects::Effects

namespace Simulation::GrowthEffects {

// Linux XP2 RVA 0x21f1620
Id NameToFreePowerSourceType(std::uint32_t hash) {
    switch (hash) {
    case 0x408bfea3: return 0; // Geothermal
    case 0x910c2a9f: return 1; // Solar
    case 0xf20acca0: return 2; // Water
    case 0xa1f575f4: return 3; // Wind
    case 0xff593bb0: return 4; // Misc
    default: return -1;
    }
}

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23cead0
bool AdjustCityFreePower::Initialize(Simulation::GrowthEffects::Id amount_q8, const std::string& source_type) {
    amount = amount_q8 >> 8;
    source = Simulation::GrowthEffects::NameToFreePowerSourceType(GameCore::Utilities::MakeHash(source_type.c_str()));
    return true;
}

// Linux XP2 RVA 0x23cebc0
bool AdjustCityFreePower::Apply(const Simulation::GrowthEffects::PowerTarget& target, const Simulation::PowerRules& rules) const {
    auto* city = target.city;
    if (!city) return false;
    const auto plot = target.location.value_or(Simulation::PlotCoord::Default());
    city->turn.power.ChangeFreePower(amount << 8, source, plot, {city->buildings, city->queue, rules});
    return true;
}

// Linux XP2 RVA 0x23cec90
bool AdjustCityFreePower::Remove(const Simulation::GrowthEffects::PowerTarget& target, const Simulation::PowerRules& rules) const {
    auto* city = target.city;
    if (!city) return false;
    const auto plot = target.location.value_or(Simulation::PlotCoord::Default());
    city->turn.power.ChangeFreePower(-amount << 8, source, plot, {city->buildings, city->queue, rules});
    return true;
}

// Linux XP2 RVA 0x23cf100
bool AdjustCityPopulationCreateUnit::Initialize(Simulation::GrowthEffects::Id amount_q8, Simulation::GrowthEffects::Id unit_type) {
    amount = amount_q8 >> 8;
    unit = unit_type;
    return true;
}

// Linux XP2 RVA 0x23cf1c0
bool AdjustCityPopulationCreateUnit::Apply(GameCore::City::Instance& city) const {
    city.ChangePopulationUnitCreated(amount, unit);
    return true;
}

// Linux XP2 RVA 0x23cf1e0
bool AdjustCityPopulationCreateUnit::Remove(GameCore::City::Instance& city) const {
    city.ChangePopulationUnitCreated(-amount, unit);
    return true;
}

// Linux XP2 RVA 0x23cf2c0
bool AdjustCityRequiredPower::Initialize(Simulation::GrowthEffects::Id amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23cf340
bool AdjustCityRequiredPower::Apply(GameCore::City::Instance& city, const Simulation::PowerRules& rules) const {
    city.turn.power.ChangeRequiredPowerFromModifiers(amount << 8, {city.buildings, city.queue, rules});
    return true;
}

// Linux XP2 RVA 0x23cf380
bool AdjustCityRequiredPower::Remove(GameCore::City::Instance& city, const Simulation::PowerRules& rules) const {
    city.turn.power.ChangeRequiredPowerFromModifiers(-amount << 8, {city.buildings, city.queue, rules});
    return true;
}

// Linux XP2 RVA 0x23d1de0
bool AdjustModifiedFreePowerInCity::Initialize(Simulation::GrowthEffects::Id amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d1e60
bool AdjustModifiedFreePowerInCity::Apply(GameCore::City::Instance& city, const Simulation::PowerRules& rules) const {
    city.turn.power.ChangeModifiedFreePower(amount, {city.buildings, city.queue, rules});
    return true;
}

// Linux XP2 RVA 0x23d1e80
bool AdjustModifiedFreePowerInCity::Remove(GameCore::City::Instance& city, const Simulation::PowerRules& rules) const {
    city.turn.power.ChangeModifiedFreePower(-amount, {city.buildings, city.queue, rules});
    return true;
}

// Linux XP2 RVA 0x23d1ea0
bool AdjustModifiedFreePowerInCity::SupportsRemove() const {
    return true;
}

// Linux XP2 RVA 0x23d21c0
bool AdjustNaturalWonderAmenity::Initialize(Simulation::GrowthEffects::Id amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d2240
bool AdjustNaturalWonderAmenity::Apply(GameCore::City::Instance& city) const {
    city.growth.amenities.ChangeAmenitiesFromNaturalWonders(amount);
    return true;
}

// Linux XP2 RVA 0x23d2260
bool AdjustNaturalWonderAmenity::Remove(GameCore::City::Instance& city) const {
    city.growth.amenities.ChangeAmenitiesFromNaturalWonders(-amount);
    return true;
}

// Linux XP2 RVA 0x23d2280
bool AdjustNaturalWonderAmenity::SupportsRemove() const {
    return true;
}

// Linux XP2 RVA 0x23d6110
bool AdjustPopulationAfterConquest::Initialize(Simulation::GrowthEffects::Id percent_q8) {
    percent = percent_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d6190
bool AdjustPopulationAfterConquest::Apply(Simulation::CityTransfer::CityRules& rules) const {
    rules.SetPopulationAfterConquest(percent);
    return true;
}

// Linux XP2 RVA 0x23d61b0
bool AdjustPopulationAfterConquest::Remove(Simulation::CityTransfer::CityRules& rules) const {
    rules.SetPopulationAfterConquest(0);
    return true;
}

// Linux XP2 RVA 0x23d6510
bool AdjustReligionAmenitiesForMinimumFollowers::Initialize(Simulation::GrowthEffects::Id amenities_q8, Simulation::GrowthEffects::Id followers_q8) {
    amenities = amenities_q8 >> 8;
    followers = followers_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d65e0
bool AdjustReligionAmenitiesForMinimumFollowers::Apply(GameCore::City::Instance& city) const {
    city.growth.amenities.ChangeAmenitiesFromReligionAmenitiesFollowers(amenities);
    city.growth.amenities.ChangeAmenitiesFromReligionMinimumFollowers(followers);
    return true;
}

// Linux XP2 RVA 0x23d6620
bool AdjustReligionAmenitiesForMinimumFollowers::Remove(GameCore::City::Instance& city) const {
    city.growth.amenities.ChangeAmenitiesFromReligionAmenitiesFollowers(-amenities);
    city.growth.amenities.ChangeAmenitiesFromReligionMinimumFollowers(-followers);
    return true;
}

// Linux XP2 RVA 0x2344830
const char* AdjustAddAmenityPerAdjacentLuxury::GetTypeName() { return "EFFECT_ADJUST_ADD_AMENITY_PER_ADJACENT_LUXURY"; }

// Linux XP2 RVA 0x2344840
void AdjustAddAmenityPerAdjacentLuxury::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x246c5b0
void AdjustAddAmenityPerAdjacentLuxury::Construct() {
    /* XP2 assembly
    0x246c5b0: push   rbx
    0x246c5b1: mov    rbx,rdi
    0x246c5b4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x246c5b9: mov    rax,QWORD PTR [rip+0x16a4118]        # 3b106d8 <vtable for GameEffects::Effects::AdjustAddAmenityPerAdjacentLuxury+0xd66e0>
    0x246c5c0: add    rax,0x10
    0x246c5c4: mov    QWORD PTR [rbx],rax
    0x246c5c7: pop    rbx
    0x246c5c8: ret
    */
    ::xp2::unimplemented(0x246c5b0);
}

// Linux XP2 RVA 0x2344ea0
const char* AdjustBuildingHousing::GetTypeName() { return "EFFECT_ADJUST_BUILDING_HOUSING"; }

// Linux XP2 RVA 0x2344eb0
void AdjustBuildingHousing::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x246e090
void AdjustBuildingHousing::Construct() {
    /* XP2 assembly
    0x246e090: push   rbx
    0x246e091: mov    rbx,rdi
    0x246e094: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x246e099: mov    rax,QWORD PTR [rip+0x16a68d0]        # 3b14970 <vtable for GameEffects::Effects::AdjustBuildingHousing+0xda658>
    0x246e0a0: add    rax,0x10
    0x246e0a4: mov    QWORD PTR [rbx],rax
    0x246e0a7: pop    rbx
    0x246e0a8: ret
    */
    ::xp2::unimplemented(0x246e090);
}

// Linux XP2 RVA 0x2345810
const char* AdjustCitiesFreshWaterBonus::GetTypeName() { return "EFFECT_ADJUST_CITIES_FRESHWATER_HOUSING_BONUS"; }

// Linux XP2 RVA 0x2345820
void AdjustCitiesFreshWaterBonus::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x246fc40
void AdjustCitiesFreshWaterBonus::Construct() {
    /* XP2 assembly
    0x246fc40: push   rbx
    0x246fc41: mov    rbx,rdi
    0x246fc44: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x246fc49: mov    rax,QWORD PTR [rip+0x169e4d8]        # 3b0e128 <vtable for GameEffects::Effects::AdjustCitiesFreshWaterBonus+0xd3ad0>
    0x246fc50: add    rax,0x10
    0x246fc54: mov    QWORD PTR [rbx],rax
    0x246fc57: pop    rbx
    0x246fc58: ret
    */
    ::xp2::unimplemented(0x246fc40);
}

// Linux XP2 RVA 0x2346020
const char* AdjustCityAmenitiesFromCityStates::GetTypeName() { return "EFFECT_ADJUST_CITY_AMENITIES_FROM_CITY_STATES"; }

// Linux XP2 RVA 0x2346030
void AdjustCityAmenitiesFromCityStates::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2470c80
void AdjustCityAmenitiesFromCityStates::Construct() {
    /* XP2 assembly
    0x2470c80: push   rbx
    0x2470c81: mov    rbx,rdi
    0x2470c84: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2470c89: mov    rax,QWORD PTR [rip+0x16977d0]        # 3b08460 <vtable for GameEffects::Effects::AdjustCityAmenitiesFromCityStates+0xcdc28>
    0x2470c90: add    rax,0x10
    0x2470c94: mov    QWORD PTR [rbx],rax
    0x2470c97: pop    rbx
    0x2470c98: ret
    */
    ::xp2::unimplemented(0x2470c80);
}

// Linux XP2 RVA 0x2346100
const char* AdjustCityAmenitiesFromGreatPeople::GetTypeName() { return "EFFECT_ADJUST_CITY_AMENITIES_FROM_GREAT_PEOPLE"; }

// Linux XP2 RVA 0x2346110
void AdjustCityAmenitiesFromGreatPeople::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24711e0
void AdjustCityAmenitiesFromGreatPeople::Construct() {
    /* XP2 assembly
    0x24711e0: push   rbx
    0x24711e1: mov    rbx,rdi
    0x24711e4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24711e9: mov    rax,QWORD PTR [rip+0x1696b70]        # 3b07d60 <vtable for GameEffects::Effects::AdjustCityAmenitiesFromGreatPeople+0xcd488>
    0x24711f0: add    rax,0x10
    0x24711f4: mov    QWORD PTR [rbx],rax
    0x24711f7: pop    rbx
    0x24711f8: ret
    */
    ::xp2::unimplemented(0x24711e0);
}

// Linux XP2 RVA 0x23461e0
const char* AdjustCityAmenitiesFromReligion::GetTypeName() { return "EFFECT_ADJUST_CITY_AMENITIES_FROM_RELIGION"; }

// Linux XP2 RVA 0x23461f0
void AdjustCityAmenitiesFromReligion::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2471740
void AdjustCityAmenitiesFromReligion::Construct() {
    /* XP2 assembly
    0x2471740: push   rbx
    0x2471741: mov    rbx,rdi
    0x2471744: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2471749: mov    rax,QWORD PTR [rip+0x16a4390]        # 3b15ae0 <vtable for GameEffects::Effects::AdjustCityAmenitiesFromReligion+0xdb168>
    0x2471750: add    rax,0x10
    0x2471754: mov    QWORD PTR [rbx],rax
    0x2471757: pop    rbx
    0x2471758: ret
    */
    ::xp2::unimplemented(0x2471740);
}

// Linux XP2 RVA 0x23ce600
const char* AdjustCityEntertainment::GetTypeName() { return "EFFECT_ADJUST_CITY_ENTERTAINMENT"; }

// Linux XP2 RVA 0x23ce610
void AdjustCityEntertainment::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25e8f60
void AdjustCityEntertainment::Construct() {
    /* XP2 assembly
    0x25e8f60: push   rbx
    0x25e8f61: mov    rbx,rdi
    0x25e8f64: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x25e8f69: mov    rax,QWORD PTR [rip+0x1523f88]        # 3b0cef8 <vtable for GameEffects::Effects::AdjustCityEntertainment+0xb46f0>
    0x25e8f70: add    rax,0x10
    0x25e8f74: mov    QWORD PTR [rbx],rax
    0x25e8f77: pop    rbx
    0x25e8f78: ret
    */
    ::xp2::unimplemented(0x25e8f60);
}

// Linux XP2 RVA 0x2346700
const char* AdjustCityEntertainmentFromWonderAdjacentNextToLake::GetTypeName() { return "EFFECT_ADJUST_CITY_ENTERTAINMENT_FROM_WONDER_ADJACENT_TO_LAKE"; }

// Linux XP2 RVA 0x2346710
void AdjustCityEntertainmentFromWonderAdjacentNextToLake::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2472790
void AdjustCityEntertainmentFromWonderAdjacentNextToLake::Construct() {
    /* XP2 assembly
    0x2472790: push   rbx
    0x2472791: mov    rbx,rdi
    0x2472794: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2472799: mov    rax,QWORD PTR [rip+0x16af490]        # 3b21c30 <vtable for GameEffects::Effects::AdjustCityEntertainmentFromWonderAdjacentNextToLake+0xe70d8>
    0x24727a0: add    rax,0x10
    0x24727a4: mov    QWORD PTR [rbx],rax
    0x24727a7: pop    rbx
    0x24727a8: ret
    */
    ::xp2::unimplemented(0x2472790);
}

// Linux XP2 RVA 0x23ceab0
const char* AdjustCityFreePower::GetTypeName() { return "EFFECT_ADJUST_CITY_FREE_POWER"; }

// Linux XP2 RVA 0x23ceac0
void AdjustCityFreePower::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25eaa40
void AdjustCityFreePower::Construct() {
    /* XP2 assembly
    0x25eaa40: push   rbx
    0x25eaa41: mov    rbx,rdi
    0x25eaa44: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x25eaa49: mov    rax,QWORD PTR [rip+0x151efc8]        # 3b09a18 <vtable for GameEffects::Effects::AdjustCityFreePower+0xb0ef0>
    0x25eaa50: add    rax,0x10
    0x25eaa54: mov    QWORD PTR [rbx],rax
    0x25eaa57: pop    rbx
    0x25eaa58: ret
    */
    ::xp2::unimplemented(0x25eaa40);
}

// Linux XP2 RVA 0x2346bb0
const char* AdjustCityGrowth::GetTypeName() { return "EFFECT_ADJUST_CITY_GROWTH"; }

// Linux XP2 RVA 0x2346bc0
void AdjustCityGrowth::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24737b0
void AdjustCityGrowth::Construct() {
    /* XP2 assembly
    0x24737b0: push   rbx
    0x24737b1: mov    rbx,rdi
    0x24737b4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24737b9: mov    rax,QWORD PTR [rip+0x16aa8f8]        # 3b1e0b8 <vtable for GameEffects::Effects::AdjustCityGrowth+0xe3380>
    0x24737c0: add    rax,0x10
    0x24737c4: mov    QWORD PTR [rbx],rax
    0x24737c7: pop    rbx
    0x24737c8: ret
    */
    ::xp2::unimplemented(0x24737b0);
}

// Linux XP2 RVA 0x2346e40
const char* AdjustCityHappinessYield::GetTypeName() { return "EFFECT_ADJUST_CITY_HAPPINESS_YIELD"; }

// Linux XP2 RVA 0x2346e50
void AdjustCityHappinessYield::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24742a0
void AdjustCityHappinessYield::Construct() {
    /* XP2 assembly
    0x24742a0: push   rbx
    0x24742a1: mov    rbx,rdi
    0x24742a4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24742a9: mov    rax,QWORD PTR [rip+0x1693f00]        # 3b081b0 <vtable for GameEffects::Effects::AdjustCityHappinessYield+0xcd338>
    0x24742b0: add    rax,0x10
    0x24742b4: mov    QWORD PTR [rbx],rax
    0x24742b7: pop    rbx
    0x24742b8: ret
    */
    ::xp2::unimplemented(0x24742a0);
}

// Linux XP2 RVA 0x2346fb0
const char* AdjustCityHousingFromGreatPeople::GetTypeName() { return "EFFECT_ADJUST_CITY_HOUSING_FROM_GREAT_PEOPLE"; }

// Linux XP2 RVA 0x2346fc0
void AdjustCityHousingFromGreatPeople::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2474800
void AdjustCityHousingFromGreatPeople::Construct() {
    /* XP2 assembly
    0x2474800: push   rbx
    0x2474801: mov    rbx,rdi
    0x2474804: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2474809: mov    rax,QWORD PTR [rip+0x1698b48]        # 3b0d358 <vtable for GameEffects::Effects::AdjustCityHousingFromGreatPeople+0xd2440>
    0x2474810: add    rax,0x10
    0x2474814: mov    QWORD PTR [rbx],rax
    0x2474817: pop    rbx
    0x2474818: ret
    */
    ::xp2::unimplemented(0x2474800);
}

// Linux XP2 RVA 0x2347090
const char* AdjustCityHousingFromGreatWorks::GetTypeName() { return "EFFECT_ADJUST_CITY_HOUSING_FROM_GREAT_WORKS"; }

// Linux XP2 RVA 0x23470a0
void AdjustCityHousingFromGreatWorks::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2474d60
void AdjustCityHousingFromGreatWorks::Construct() {
    /* XP2 assembly
    0x2474d60: push   rbx
    0x2474d61: mov    rbx,rdi
    0x2474d64: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2474d69: mov    rax,QWORD PTR [rip+0x169f4b8]        # 3b14228 <vtable for GameEffects::Effects::AdjustCityHousingFromGreatWorks+0xd9270>
    0x2474d70: add    rax,0x10
    0x2474d74: mov    QWORD PTR [rbx],rax
    0x2474d77: pop    rbx
    0x2474d78: ret
    */
    ::xp2::unimplemented(0x2474d60);
}

// Linux XP2 RVA 0x23a2f10
const char* AdjustCityHousingPerDistrict::GetTypeName() { return "EFFECT_ADJUST_CITY_HOUSING_PER_DISTRICT"; }

// Linux XP2 RVA 0x23a2f20
void AdjustCityHousingPerDistrict::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x257a250
void AdjustCityHousingPerDistrict::Construct() {
    /* XP2 assembly
    0x257a250: push   rbx
    0x257a251: mov    rbx,rdi
    0x257a254: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x257a259: mov    rax,QWORD PTR [rip+0x1597fe8]        # 3b12248 <vtable for GameEffects::Effects::AdjustCityHousingPerDistrict+0xc1810>
    0x257a260: add    rax,0x10
    0x257a264: mov    QWORD PTR [rbx],rax
    0x257a267: pop    rbx
    0x257a268: ret
    */
    ::xp2::unimplemented(0x257a250);
}

// Linux XP2 RVA 0x23cf0e0
const char* AdjustCityPopulationCreateUnit::GetTypeName() { return "EFFECT_ADJUST_CITY_POPULATION_UNIT_CREATED"; }

// Linux XP2 RVA 0x23cf0f0
void AdjustCityPopulationCreateUnit::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25ec520
void AdjustCityPopulationCreateUnit::Construct() {
    /* XP2 assembly
    0x25ec520: push   rbx
    0x25ec521: mov    rbx,rdi
    0x25ec524: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x25ec529: mov    rax,QWORD PTR [rip+0x1529238]        # 3b15768 <vtable for GameEffects::Effects::AdjustCityPopulationCreateUnit+0xbc930>
    0x25ec530: add    rax,0x10
    0x25ec534: mov    QWORD PTR [rbx],rax
    0x25ec537: pop    rbx
    0x25ec538: ret
    */
    ::xp2::unimplemented(0x25ec520);
}

// Linux XP2 RVA 0x23cf2a0
const char* AdjustCityRequiredPower::GetTypeName() { return "EFFECT_ADJUST_CITY_REQUIRED_POWER"; }

// Linux XP2 RVA 0x23cf2b0
void AdjustCityRequiredPower::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25ed500
void AdjustCityRequiredPower::Construct() {
    /* XP2 assembly
    0x25ed500: push   rbx
    0x25ed501: mov    rbx,rdi
    0x25ed504: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x25ed509: mov    rax,QWORD PTR [rip+0x15239c8]        # 3b10ed8 <vtable for GameEffects::Effects::AdjustCityRequiredPower+0xb7ec0>
    0x25ed510: add    rax,0x10
    0x25ed514: mov    QWORD PTR [rbx],rax
    0x25ed517: pop    rbx
    0x25ed518: ret
    */
    ::xp2::unimplemented(0x25ed500);
}

// Linux XP2 RVA 0x23a3a80
const char* AdjustCitySettlerConsumePop::GetTypeName() { return "EFFECT_ADJUST_CITY_SETTLER_CONSUME_POP"; }

// Linux XP2 RVA 0x23a3a90
void AdjustCitySettlerConsumePop::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x257e310
void AdjustCitySettlerConsumePop::Construct() {
    /* XP2 assembly
    0x257e310: push   rbx
    0x257e311: mov    rbx,rdi
    0x257e314: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x257e319: mov    rax,QWORD PTR [rip+0x159f658]        # 3b1d978 <vtable for GameEffects::Effects::AdjustCitySettlerConsumePop+0xcc7c0>
    0x257e320: add    rax,0x10
    0x257e324: mov    QWORD PTR [rbx],rax
    0x257e327: pop    rbx
    0x257e328: ret
    */
    ::xp2::unimplemented(0x257e310);
}

// Linux XP2 RVA 0x234a1a0
const char* AdjustDistrictAmenity::GetTypeName() { return "EFFECT_ADJUST_DISTRICT_AMENITY"; }

// Linux XP2 RVA 0x234a1b0
void AdjustDistrictAmenity::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24813b0
void AdjustDistrictAmenity::Construct() {
    /* XP2 assembly
    0x24813b0: push   rbx
    0x24813b1: mov    rbx,rdi
    0x24813b4: call   1f9d890 <GameEffects::Effects::DistrictEffect::DistrictEffect()@plt>
    0x24813b9: mov    rax,QWORD PTR [rip+0x168d088]        # 3b0e448 <vtable for GameEffects::Effects::AdjustDistrictAmenity+0xd1e00>
    0x24813c0: add    rax,0x10
    0x24813c4: mov    QWORD PTR [rbx],rax
    0x24813c7: pop    rbx
    0x24813c8: ret
    */
    ::xp2::unimplemented(0x24813b0);
}

// Linux XP2 RVA 0x234a3c0
const char* AdjustDistrictExtraEntertainment::GetTypeName() { return "EFFECT_ADJUST_DISTRICT_EXTRA_ENTERTAINMENT"; }

// Linux XP2 RVA 0x234a3d0
void AdjustDistrictExtraEntertainment::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2481e70
void AdjustDistrictExtraEntertainment::Construct() {
    /* XP2 assembly
    0x2481e70: push   rbx
    0x2481e71: mov    rbx,rdi
    0x2481e74: call   1f9d890 <GameEffects::Effects::DistrictEffect::DistrictEffect()@plt>
    0x2481e79: mov    rax,QWORD PTR [rip+0x169a5d0]        # 3b1c450 <vtable for GameEffects::Effects::AdjustDistrictExtraEntertainment+0xdfcc8>
    0x2481e80: add    rax,0x10
    0x2481e84: mov    QWORD PTR [rbx],rax
    0x2481e87: pop    rbx
    0x2481e88: ret
    */
    ::xp2::unimplemented(0x2481e70);
}

// Linux XP2 RVA 0x234a4a0
const char* AdjustDistrictExtraRegionalEntertainment::GetTypeName() { return "EFFECT_ADJUST_DISTRICT_EXTRA_REGIONAL_ENTERTAINMENT"; }

// Linux XP2 RVA 0x234a4b0
void AdjustDistrictExtraRegionalEntertainment::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24823d0
void AdjustDistrictExtraRegionalEntertainment::Construct() {
    /* XP2 assembly
    0x24823d0: push   rbx
    0x24823d1: mov    rbx,rdi
    0x24823d4: call   1f9d890 <GameEffects::Effects::DistrictEffect::DistrictEffect()@plt>
    0x24823d9: mov    rax,QWORD PTR [rip+0x1699c10]        # 3b1bff0 <vtable for GameEffects::Effects::AdjustDistrictExtraRegionalEntertainment+0xdf7c8>
    0x24823e0: add    rax,0x10
    0x24823e4: mov    QWORD PTR [rbx],rax
    0x24823e7: pop    rbx
    0x24823e8: ret
    */
    ::xp2::unimplemented(0x24823d0);
}

// Linux XP2 RVA 0x234a580
const char* AdjustDistrictExtraRegionalRange::GetTypeName() { return "EFFECT_ADJUST_DISTRICT_EXTRA_REGIONAL_RANGE"; }

// Linux XP2 RVA 0x234a590
void AdjustDistrictExtraRegionalRange::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2482930
void AdjustDistrictExtraRegionalRange::Construct() {
    /* XP2 assembly
    0x2482930: push   rbx
    0x2482931: mov    rbx,rdi
    0x2482934: call   1f9d890 <GameEffects::Effects::DistrictEffect::DistrictEffect()@plt>
    0x2482939: mov    rax,QWORD PTR [rip+0x168d7e8]        # 3b10128 <vtable for GameEffects::Effects::AdjustDistrictExtraRegionalRange+0xd3860>
    0x2482940: add    rax,0x10
    0x2482944: mov    QWORD PTR [rbx],rax
    0x2482947: pop    rbx
    0x2482948: ret
    */
    ::xp2::unimplemented(0x2482930);
}

// Linux XP2 RVA 0x234a780
const char* AdjustDistrictHousing::GetTypeName() { return "EFFECT_ADJUST_DISTRICT_HOUSING"; }

// Linux XP2 RVA 0x234a790
void AdjustDistrictHousing::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24833f0
void AdjustDistrictHousing::Construct() {
    /* XP2 assembly
    0x24833f0: push   rbx
    0x24833f1: mov    rbx,rdi
    0x24833f4: call   1f9d890 <GameEffects::Effects::DistrictEffect::DistrictEffect()@plt>
    0x24833f9: mov    rax,QWORD PTR [rip+0x168e248]        # 3b11648 <vtable for GameEffects::Effects::AdjustDistrictHousing+0xd4c40>
    0x2483400: add    rax,0x10
    0x2483404: mov    QWORD PTR [rbx],rax
    0x2483407: pop    rbx
    0x2483408: ret
    */
    ::xp2::unimplemented(0x24833f0);
}

// Linux XP2 RVA 0x23a5040
const char* AdjustExtraStartingPopulationOffHomeContinent::GetTypeName() { return "EFFECT_ADJUST_EXTRA_STARTING_POPULATION_OFF_HOME_CONTINENT"; }

// Linux XP2 RVA 0x23a5050
void AdjustExtraStartingPopulationOffHomeContinent::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2582f70
void AdjustExtraStartingPopulationOffHomeContinent::Construct() {
    /* XP2 assembly
    0x2582f70: push   rbx
    0x2582f71: mov    rbx,rdi
    0x2582f74: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2582f79: mov    rax,QWORD PTR [rip+0x15998e8]        # 3b1c868 <vtable for GameEffects::Effects::AdjustExtraStartingPopulationOffHomeContinent+0xcae10>
    0x2582f80: add    rax,0x10
    0x2582f84: mov    QWORD PTR [rbx],rax
    0x2582f87: pop    rbx
    0x2582f88: ret
    */
    ::xp2::unimplemented(0x2582f70);
}

// Linux XP2 RVA 0x23a5420
const char* AdjustImprovementAmenity::GetTypeName() { return "EFFECT_ADJUST_IMPROVEMENT_AMENITY"; }

// Linux XP2 RVA 0x23a5430
void AdjustImprovementAmenity::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2583a70
void AdjustImprovementAmenity::Construct() {
    /* XP2 assembly
    0x2583a70: push   rbx
    0x2583a71: mov    rbx,rdi
    0x2583a74: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2583a79: mov    rax,QWORD PTR [rip+0x158ad30]        # 3b0e7b0 <vtable for GameEffects::Effects::AdjustImprovementAmenity+0xbcbf8>
    0x2583a80: add    rax,0x10
    0x2583a84: mov    QWORD PTR [rbx],rax
    0x2583a87: pop    rbx
    0x2583a88: ret
    */
    ::xp2::unimplemented(0x2583a70);
}

// Linux XP2 RVA 0x234d730
const char* AdjustImprovementHousing::GetTypeName() { return "EFFECT_ADJUST_IMPROVEMENT_HOUSING"; }

// Linux XP2 RVA 0x234d740
void AdjustImprovementHousing::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2490620
void AdjustImprovementHousing::Construct() {
    /* XP2 assembly
    0x2490620: push   rbx
    0x2490621: mov    rbx,rdi
    0x2490624: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2490629: mov    rax,QWORD PTR [rip+0x16781b8]        # 3b087e8 <vtable for GameEffects::Effects::AdjustImprovementHousing+0xca580>
    0x2490630: add    rax,0x10
    0x2490634: mov    QWORD PTR [rbx],rax
    0x2490637: pop    rbx
    0x2490638: ret
    */
    ::xp2::unimplemented(0x2490620);
}

// Linux XP2 RVA 0x23d1dc0
const char* AdjustModifiedFreePowerInCity::GetTypeName() { return "EFFECT_ADJUST_MODIFIED_FREE_POWER_IN_CITY"; }

// Linux XP2 RVA 0x23d1dd0
void AdjustModifiedFreePowerInCity::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25f83f0
void AdjustModifiedFreePowerInCity::Construct() {
    /* XP2 assembly
    0x25f83f0: push   rbx
    0x25f83f1: mov    rbx,rdi
    0x25f83f4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x25f83f9: mov    rax,QWORD PTR [rip+0x150e2f8]        # 3b066f8 <vtable for GameEffects::Effects::AdjustModifiedFreePowerInCity+0xac2f0>
    0x25f8400: add    rax,0x10
    0x25f8404: mov    QWORD PTR [rbx],rax
    0x25f8407: pop    rbx
    0x25f8408: ret
    */
    ::xp2::unimplemented(0x25f83f0);
}

// Linux XP2 RVA 0x23d21a0
const char* AdjustNaturalWonderAmenity::GetTypeName() { return "EFFECT_ADJUST_NATURAL_WONDER_AMENITY"; }

// Linux XP2 RVA 0x23d21b0
void AdjustNaturalWonderAmenity::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25f8eb0
void AdjustNaturalWonderAmenity::Construct() {
    /* XP2 assembly
    0x25f8eb0: push   rbx
    0x25f8eb1: mov    rbx,rdi
    0x25f8eb4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x25f8eb9: mov    rax,QWORD PTR [rip+0x1525d88]        # 3b1ec48 <vtable for GameEffects::Effects::AdjustNaturalWonderAmenity+0xc4700>
    0x25f8ec0: add    rax,0x10
    0x25f8ec4: mov    QWORD PTR [rbx],rax
    0x25f8ec7: pop    rbx
    0x25f8ec8: ret
    */
    ::xp2::unimplemented(0x25f8eb0);
}

// Linux XP2 RVA 0x234dd30
const char* AdjustNoFreshWaterHousing::GetTypeName() { return "EFFECT_ADJUST_NO_FRESH_WATER_HOUSING"; }

// Linux XP2 RVA 0x234dd40
void AdjustNoFreshWaterHousing::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2491be0
void AdjustNoFreshWaterHousing::Construct() {
    /* XP2 assembly
    0x2491be0: push   rbx
    0x2491be1: mov    rbx,rdi
    0x2491be4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2491be9: mov    rax,QWORD PTR [rip+0x1674128]        # 3b05d18 <vtable for GameEffects::Effects::AdjustNoFreshWaterHousing+0xc7840>
    0x2491bf0: add    rax,0x10
    0x2491bf4: mov    QWORD PTR [rbx],rax
    0x2491bf7: pop    rbx
    0x2491bf8: ret
    */
    ::xp2::unimplemented(0x2491be0);
}

// Linux XP2 RVA 0x2353320
const char* AdjustPolicyAmenity::GetTypeName() { return "EFFECT_ADJUST_POLICY_AMENITY"; }

// Linux XP2 RVA 0x2353330
void AdjustPolicyAmenity::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24a7960
void AdjustPolicyAmenity::Construct() {
    /* XP2 assembly
    0x24a7960: push   rbx
    0x24a7961: mov    rbx,rdi
    0x24a7964: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24a7969: mov    rax,QWORD PTR [rip+0x16662b8]        # 3b0dc28 <vtable for GameEffects::Effects::AdjustPolicyAmenity+0xcd010>
    0x24a7970: add    rax,0x10
    0x24a7974: mov    QWORD PTR [rbx],rax
    0x24a7977: pop    rbx
    0x24a7978: ret
    */
    ::xp2::unimplemented(0x24a7960);
}

// Linux XP2 RVA 0x2353400
const char* AdjustPolicyHousing::GetTypeName() { return "EFFECT_ADJUST_POLICY_HOUSING"; }

// Linux XP2 RVA 0x2353410
void AdjustPolicyHousing::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24a7ec0
void AdjustPolicyHousing::Construct() {
    /* XP2 assembly
    0x24a7ec0: push   rbx
    0x24a7ec1: mov    rbx,rdi
    0x24a7ec4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24a7ec9: mov    rax,QWORD PTR [rip+0x1665708]        # 3b0d5d8 <vtable for GameEffects::Effects::AdjustPolicyHousing+0xcc920>
    0x24a7ed0: add    rax,0x10
    0x24a7ed4: mov    QWORD PTR [rbx],rax
    0x24a7ed7: pop    rbx
    0x24a7ed8: ret
    */
    ::xp2::unimplemented(0x24a7ec0);
}

// Linux XP2 RVA 0x23d60f0
const char* AdjustPopulationAfterConquest::GetTypeName() { return "EFFECT_ADJUST_POPULATION_AFTER_CONQUEST"; }

// Linux XP2 RVA 0x23d6100
void AdjustPopulationAfterConquest::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2609200
void AdjustPopulationAfterConquest::Construct() {
    /* XP2 assembly
    0x2609200: push   rbx
    0x2609201: mov    rbx,rdi
    0x2609204: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2609209: mov    rax,QWORD PTR [rip+0x1510ab0]        # 3b19cc0 <vtable for GameEffects::Effects::AdjustPopulationAfterConquest+0xbd958>
    0x2609210: add    rax,0x10
    0x2609214: mov    QWORD PTR [rbx],rax
    0x2609217: pop    rbx
    0x2609218: ret
    */
    ::xp2::unimplemented(0x2609200);
}

// Linux XP2 RVA 0x23534e0
const char* AdjustPopulationFromPlot::GetTypeName() { return "EFFECT_ADJUST_POPULATION_FROM_PLOT"; }

// Linux XP2 RVA 0x23534f0
void AdjustPopulationFromPlot::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24a8420
void AdjustPopulationFromPlot::Construct() {
    /* XP2 assembly
    0x24a8420: push   rbx
    0x24a8421: mov    rbx,rdi
    0x24a8424: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x24a8429: mov    rax,QWORD PTR [rip+0x1679240]        # 3b21670 <vtable for GameEffects::Effects::AdjustPopulationFromPlot+0xe0918>
    0x24a8430: add    rax,0x10
    0x24a8434: mov    QWORD PTR [rbx],rax
    0x24a8437: xorps  xmm0,xmm0
    0x24a843a: movups XMMWORD PTR [rbx+0x10],xmm0
    0x24a843e: pop    rbx
    0x24a843f: ret
    */
    ::xp2::unimplemented(0x24a8420);
}

// Linux XP2 RVA 0x23d64f0
const char* AdjustReligionAmenitiesForMinimumFollowers::GetTypeName() { return "EFFECT_ADJUST_RELIGION_AMENITIES_FOR_MINIMUM_FOLLOWERS"; }

// Linux XP2 RVA 0x23d6500
void AdjustReligionAmenitiesForMinimumFollowers::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x260a780
void AdjustReligionAmenitiesForMinimumFollowers::Construct() {
    /* XP2 assembly
    0x260a780: push   rbx
    0x260a781: mov    rbx,rdi
    0x260a784: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x260a789: mov    rax,QWORD PTR [rip+0x150ddb0]        # 3b18540 <vtable for GameEffects::Effects::AdjustReligionAmenitiesForMinimumFollowers+0xbbf58>
    0x260a790: add    rax,0x10
    0x260a794: mov    QWORD PTR [rbx],rax
    0x260a797: pop    rbx
    0x260a798: ret
    */
    ::xp2::unimplemented(0x260a780);
}

// Linux XP2 RVA 0x23a8f30
const char* AdjustTraitAmenity::GetTypeName() { return "EFFECT_ADJUST_TRAIT_AMENITY"; }

// Linux XP2 RVA 0x23a8f40
void AdjustTraitAmenity::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2593840
void AdjustTraitAmenity::Construct() {
    /* XP2 assembly
    0x2593840: push   rbx
    0x2593841: mov    rbx,rdi
    0x2593844: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2593849: mov    rax,QWORD PTR [rip+0x1578d18]        # 3b0c568 <vtable for GameEffects::Effects::AdjustTraitAmenity+0xb8c30>
    0x2593850: add    rax,0x10
    0x2593854: mov    QWORD PTR [rbx],rax
    0x2593857: pop    rbx
    0x2593858: ret
    */
    ::xp2::unimplemented(0x2593840);
}

// Linux XP2 RVA 0x235c620
const char* AdjustWaterHousing::GetTypeName() { return "EFFECT_ADJUST_WATER_HOUSING"; }

// Linux XP2 RVA 0x235c630
void AdjustWaterHousing::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24cd100
void AdjustWaterHousing::Construct() {
    /* XP2 assembly
    0x24cd100: push   rbx
    0x24cd101: mov    rbx,rdi
    0x24cd104: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24cd109: mov    rax,QWORD PTR [rip+0x1648560]        # 3b15670 <vtable for GameEffects::Effects::AdjustWaterHousing+0xd0528>
    0x24cd110: add    rax,0x10
    0x24cd114: mov    QWORD PTR [rbx],rax
    0x24cd117: pop    rbx
    0x24cd118: ret
    */
    ::xp2::unimplemented(0x24cd100);
}

} // namespace GameEffects::Effects
