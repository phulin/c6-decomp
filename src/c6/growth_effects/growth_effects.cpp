#include "c6/growth_effects/growth_effects.hpp"

#include "c6/city_transfer/city_transfer.hpp"
#include "c6/district_placement.hpp"
#include "c6/teleport_operations/teleport_operations.hpp"

#include <cmath>
#include <stdexcept>
#include <utility>

namespace c6::growth_effects {
namespace {

Record& owner(DistrictWork& district, district_placement::World& world) {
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

// Linux XP2 RVA 0x2344850
bool AdjustAddAmenityPerAdjacentLuxury::Initialize(bool add_amenity) {
    add = add_amenity;
    return true;
}

// Linux XP2 RVA 0x23448b0
bool AdjustAddAmenityPerAdjacentLuxury::Apply(Record& city) const {
    city.growth.amenities.ChangeAddAmenityPerAdjacentLuxury(add ? 1 : -1);
    return true;
}

// Linux XP2 RVA 0x23448e0
bool AdjustAddAmenityPerAdjacentLuxury::Remove(Record& city) const {
    city.growth.amenities.ChangeAddAmenityPerAdjacentLuxury(add ? -1 : 1);
    return true;
}

// Linux XP2 RVA 0x2344ec0
bool AdjustBuildingHousing::Initialize(Id amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2344f40
bool AdjustBuildingHousing::Apply(Record& city) const {
    city.growth.housing.ChangeHousingFromBuildingsModifier(amount);
    return true;
}

// Linux XP2 RVA 0x2344f60
bool AdjustBuildingHousing::Remove(Record& city) const {
    city.growth.housing.ChangeHousingFromBuildingsModifier(-amount);
    return true;
}

// Linux XP2 RVA 0x2345830
bool AdjustCitiesFreshWaterBonus::Initialize(bool has_bonus) {
    bonus = has_bonus;
    return true;
}

// Linux XP2 RVA 0x2345890
bool AdjustCitiesFreshWaterBonus::Apply(found_city::Player& player) const {
    player.SetCitiesFreshWaterHousingBonus(bonus);
    return true;
}

// Linux XP2 RVA 0x23458b0
bool AdjustCitiesFreshWaterBonus::Remove(found_city::Player& player) const {
    player.SetCitiesFreshWaterHousingBonus(!bonus);
    return true;
}

// Linux XP2 RVA 0x2346040
bool AdjustCityAmenitiesFromCityStates::Initialize(Id amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23460c0
bool AdjustCityAmenitiesFromCityStates::Apply(Record& city) const {
    city.growth.amenities.ChangeAmenitiesFromCityStates(amount);
    return true;
}

// Linux XP2 RVA 0x23460e0
bool AdjustCityAmenitiesFromCityStates::Remove(Record& city) const {
    city.growth.amenities.ChangeAmenitiesFromCityStates(-amount);
    return true;
}

// Linux XP2 RVA 0x2346120
bool AdjustCityAmenitiesFromGreatPeople::Initialize(Id amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23461a0
bool AdjustCityAmenitiesFromGreatPeople::Apply(Record& city) const {
    city.growth.amenities.ChangeAmenitiesFromGreatPeople(amount);
    return true;
}

// Linux XP2 RVA 0x23461c0
bool AdjustCityAmenitiesFromGreatPeople::Remove(Record& city) const {
    city.growth.amenities.ChangeAmenitiesFromGreatPeople(-amount);
    return true;
}

// Linux XP2 RVA 0x2346200
bool AdjustCityAmenitiesFromReligion::Initialize(Id amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2346280
bool AdjustCityAmenitiesFromReligion::Apply(Record& city) const {
    city.growth.amenities.ChangeAmenitiesFromReligion(amount);
    return true;
}

// Linux XP2 RVA 0x23462a0
bool AdjustCityAmenitiesFromReligion::Remove(Record& city) const {
    city.growth.amenities.ChangeAmenitiesFromReligion(-amount);
    return true;
}

// Linux XP2 RVA 0x2346720
bool AdjustCityEntertainmentFromWonderAdjacentNextToLake::Initialize(Id building_type) {
    building = building_type;
    return building != -1;
}

// Linux XP2 RVA 0x23467b0
bool AdjustCityEntertainmentFromWonderAdjacentNextToLake::Apply(Record& city, const wonders::World& world) const {
    const auto& map = world.builder.yields.map;
    const auto* site = map.GetPlot(city.GetBuildings().GetBuildingLocation(building));
    if (!site) return false;
    Id count = world.IsLake(*site);
    for (Id direction = 0; direction < 6; ++direction) {
        const auto* plot = map.GetAdjacentPlot(site->location, direction);
        if (plot && world.IsLake(*plot)) ++count;
    }
    city.growth.amenities.ChangeAmenitiesFromEntertainmentModified(count);
    return true;
}

// Linux XP2 RVA 0x2346880
bool AdjustCityEntertainmentFromWonderAdjacentNextToLake::Remove(Record&) const {
    return false;
}

// Linux XP2 RVA 0x2346890
bool AdjustCityEntertainmentFromWonderAdjacentNextToLake::SupportsRemove() const {
    return false;
}

// Linux XP2 RVA 0x2346bd0
bool AdjustCityGrowth::Initialize(Id amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2346c50
bool AdjustCityGrowth::Apply(Record& city) const {
    city.city.growth.ChangeOtherGrowthModifier(fraction_q8(static_cast<float>(amount) * 0.01f));
    return true;
}

// Convert the negative percentage independently. Rounding can leave a Q8 remainder.
// Linux XP2 RVA 0x2346c90
bool AdjustCityGrowth::Remove(Record& city) const {
    city.city.growth.ChangeOtherGrowthModifier(fraction_q8(static_cast<float>(amount) * -0.01f));
    return true;
}

// Linux XP2 RVA 0x2346e60
bool AdjustCityHappinessYield::Initialize(Happiness level, Id yield_type, Id amount_q8) {
    happiness = level;
    yield = yield_type;
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2346f50
bool AdjustCityHappinessYield::Apply(Record& city) const {
    city.yields.value().AddCityHappinessModifier(happiness, yield, -1, amount, 0);
    return true;
}

// Linux XP2 RVA 0x2346f80
bool AdjustCityHappinessYield::Remove(Record& city) const {
    city.yields.value().RemoveCityHappinessModifier(happiness, yield, -1, amount, 0);
    return true;
}

// Linux XP2 RVA 0x2346fd0
bool AdjustCityHousingFromGreatPeople::Initialize(Id amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2347050
bool AdjustCityHousingFromGreatPeople::Apply(Record& city) const {
    city.growth.housing.ChangeHousingFromGreatPeopleModifier(amount);
    return true;
}

// Linux XP2 RVA 0x2347070
bool AdjustCityHousingFromGreatPeople::Remove(Record& city) const {
    city.growth.housing.ChangeHousingFromGreatPeopleModifier(-amount);
    return true;
}

// Linux XP2 RVA 0x23470b0
bool AdjustCityHousingFromGreatWorks::Initialize(Id amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2347130
bool AdjustCityHousingFromGreatWorks::Apply(Record& city) const {
    city.growth.housing.ChangeHousingFromGreatWorksModifier(amount);
    return true;
}

// Linux XP2 RVA 0x2347150
bool AdjustCityHousingFromGreatWorks::Remove(Record& city) const {
    city.growth.housing.ChangeHousingFromGreatWorksModifier(-amount);
    return true;
}

// Linux XP2 RVA 0x234a1c0
bool AdjustDistrictAmenity::Initialize(Id amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x234a240
bool AdjustDistrictAmenity::Apply(DistrictWork& district, district_placement::World& world) const {
    owner(district, world).growth.amenities.ChangeAmenitiesFromDistricts(amount);
    return true;
}

// Linux XP2 RVA 0x234a270
bool AdjustDistrictAmenity::Remove(DistrictWork& district, district_placement::World& world) const {
    owner(district, world).growth.amenities.ChangeAmenitiesFromDistricts(-amount);
    return true;
}

// Linux XP2 RVA 0x234a3e0
bool AdjustDistrictExtraEntertainment::Initialize(Id amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x234a460
bool AdjustDistrictExtraEntertainment::Apply(DistrictWork& district) const {
    district.ChangeExtraEntertainment(amount);
    return true;
}

// Linux XP2 RVA 0x234a480
bool AdjustDistrictExtraEntertainment::Remove(DistrictWork& district) const {
    district.ChangeExtraEntertainment(-amount);
    return true;
}

// Linux XP2 RVA 0x234a4c0
bool AdjustDistrictExtraRegionalEntertainment::Initialize(Id amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x234a540
bool AdjustDistrictExtraRegionalEntertainment::Apply(DistrictWork& district) const {
    district.ChangeExtraRegionalEntertainment(amount);
    return true;
}

// Linux XP2 RVA 0x234a560
bool AdjustDistrictExtraRegionalEntertainment::Remove(DistrictWork& district) const {
    district.ChangeExtraRegionalEntertainment(-amount);
    return true;
}

// Linux XP2 RVA 0x234a5a0
bool AdjustDistrictExtraRegionalRange::Initialize(Id amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x234a620
bool AdjustDistrictExtraRegionalRange::Apply(DistrictWork& district) const {
    district.ChangeExtraRegionalRange(amount);
    return true;
}

// Linux XP2 RVA 0x234a640
bool AdjustDistrictExtraRegionalRange::Remove(DistrictWork& district) const {
    district.ChangeExtraRegionalRange(-amount);
    return true;
}

// Linux XP2 RVA 0x234a7a0
bool AdjustDistrictHousing::Initialize(Id amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x234a820
bool AdjustDistrictHousing::Apply(DistrictWork& district, district_placement::World& world) const {
    owner(district, world).growth.housing.ChangeHousingFromDistrictsModifier(amount);
    return true;
}

// Linux XP2 RVA 0x234a850
bool AdjustDistrictHousing::Remove(DistrictWork& district, district_placement::World& world) const {
    owner(district, world).growth.housing.ChangeHousingFromDistrictsModifier(-amount);
    return true;
}

// Linux XP2 RVA 0x234d750
bool AdjustImprovementHousing::Initialize(Id amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x234d7d0
bool AdjustImprovementHousing::Apply(Record& city) const {
    city.growth.housing.ChangeHousingFromImprovementsModifier(amount);
    return true;
}

// Linux XP2 RVA 0x234d7f0
bool AdjustImprovementHousing::Remove(Record& city) const {
    city.growth.housing.ChangeHousingFromImprovementsModifier(-amount);
    return true;
}

// Linux XP2 RVA 0x234dd50
bool AdjustNoFreshWaterHousing::Initialize(bool value) {
    no_housing = value;
    return true;
}

// Linux XP2 RVA 0x234ddb0
bool AdjustNoFreshWaterHousing::Apply(Record& city) const {
    city.growth.housing.ChangeNoFreshWaterHousing(no_housing ? 1 : -1);
    return true;
}

// Linux XP2 RVA 0x234dde0
bool AdjustNoFreshWaterHousing::Remove(Record& city) const {
    city.growth.housing.ChangeNoFreshWaterHousing(no_housing ? -1 : 1);
    return true;
}

// Linux XP2 RVA 0x2353340
bool AdjustPolicyAmenity::Initialize(Id amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23533c0
bool AdjustPolicyAmenity::Apply(Record& city) const {
    city.growth.amenities.ChangeAmenitiesFromCivics(amount);
    return true;
}

// Linux XP2 RVA 0x23533e0
bool AdjustPolicyAmenity::Remove(Record& city) const {
    city.growth.amenities.ChangeAmenitiesFromCivics(-amount);
    return true;
}

// Linux XP2 RVA 0x2353420
bool AdjustPolicyHousing::Initialize(Id amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23534a0
bool AdjustPolicyHousing::Apply(Record& city) const {
    city.growth.housing.ChangeHousingFromCivicsModifier(amount);
    return true;
}

// Linux XP2 RVA 0x23534c0
bool AdjustPolicyHousing::Remove(Record& city) const {
    city.growth.housing.ChangeHousingFromCivicsModifier(-amount);
    return true;
}

// Linux XP2 RVA 0x286df40
Record* EditCity(const builder::World& world, Id player, std::uint32_t id) {
    if (!world.yields.players.GetValidPlayer(player)) return nullptr;
    const auto it = world.game.players.find(player);
    if (it == world.game.players.end()) return nullptr;
    // FindCity returns a read-only view, even when the owning roster is mutable.
    return const_cast<Record*>(teleport_operations::FindCity(it->second, id));
}

// Linux XP2 RVA 0x286df80
Record* EditCity(const builder::World& world, NotificationTarget city) {
    if (!city.IsValid()) return nullptr;
    return EditCity(world, city.GetOwner(), city.GetID());
}

// Linux XP2 RVA 0x2353500
bool AdjustPopulationFromPlot::Initialize(Id amount_q8, std::shared_ptr<modifiers::ModifierObject> object) {
    amount = amount_q8 >> 8;
    owner = std::move(object);
    return true;
}

// Linux XP2 RVA 0x23535d0
bool AdjustPopulationFromPlot::Apply(const builder::World& world, std::optional<PlotCoord> location,
    const std::function<const PopulationEffects*(Record&)>& effects) const {
    if (!location) return false;
    if (!location->IsValid()) return true;
    const auto* plot = world.yields.map.GetPlot(*location);
    if (!plot) return true;
    const auto& tile = world.yields.plots.at(plot->index);
    auto* record = EditCity(world, teleport_operations::GetOwningCity(tile));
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
bool AdjustWaterHousing::Initialize(Id amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x235c6c0
bool AdjustWaterHousing::Apply(Record& city) const {
    city.growth.housing.ChangeHousingFromWaterModifier(amount);
    return true;
}

// Linux XP2 RVA 0x235c6e0
bool AdjustWaterHousing::Remove(Record& city) const {
    city.growth.housing.ChangeHousingFromWaterModifier(-amount);
    return true;
}

// Linux XP2 RVA 0x23a2f30
bool AdjustCityHousingPerDistrict::Initialize(Id amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23a2fb0
bool AdjustCityHousingPerDistrict::Apply(Record& city) const {
    city.ChangeHousingPerDistrict(amount);
    return true;
}

// Linux XP2 RVA 0x23a2fd0
bool AdjustCityHousingPerDistrict::Remove(Record& city) const {
    city.ChangeHousingPerDistrict(-amount);
    return true;
}

// Linux XP2 RVA 0x23a3aa0
bool AdjustCitySettlerConsumePop::Initialize(bool value) {
    enabled = value;
    return true;
}

// Linux XP2 RVA 0x23a3b00
bool AdjustCitySettlerConsumePop::Apply(Record& city) const {
    city.SetSettlerConsumePop(enabled);
    return true;
}

// Linux XP2 RVA 0x23a3b20
bool AdjustCitySettlerConsumePop::Remove(Record& city) const {
    city.SetSettlerConsumePop(!enabled);
    return true;
}

// Linux XP2 RVA 0x23a5060
bool AdjustExtraStartingPopulationOffHomeContinent::Initialize(Id amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23a50e0
bool AdjustExtraStartingPopulationOffHomeContinent::Apply(found_city::Player& player) const {
    player.ChangeExtraStartingPopulationOffHomeContinent(amount);
    return true;
}

// Linux XP2 RVA 0x23a5100
bool AdjustExtraStartingPopulationOffHomeContinent::Remove(found_city::Player& player) const {
    player.ChangeExtraStartingPopulationOffHomeContinent(-amount);
    return true;
}

// Linux XP2 RVA 0x23a5440
bool AdjustImprovementAmenity::Initialize(Id amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23a54c0
bool AdjustImprovementAmenity::Apply(Record& city) const {
    city.growth.amenities.ChangeAmenitiesFromImprovements(amount);
    return true;
}

// Linux XP2 RVA 0x23a54e0
bool AdjustImprovementAmenity::Remove(Record& city) const {
    city.growth.amenities.ChangeAmenitiesFromImprovements(-amount);
    return true;
}

// Linux XP2 RVA 0x23a8f50
bool AdjustTraitAmenity::Initialize(Id amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23a8fd0
bool AdjustTraitAmenity::Apply(Record& city) const {
    city.growth.amenities.ChangeAmenitiesFromTraits(amount);
    return true;
}

// Linux XP2 RVA 0x23a8ff0
bool AdjustTraitAmenity::Remove(Record& city) const {
    city.growth.amenities.ChangeAmenitiesFromTraits(-amount);
    return true;
}

// Linux XP2 RVA 0x23ce620
bool AdjustCityEntertainment::Initialize(Id amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23ce6a0
bool AdjustCityEntertainment::Apply(Record& city) const {
    city.growth.amenities.ChangeAmenitiesFromEntertainmentModified(amount);
    return false;
}

// Linux XP2 RVA 0x23ce6c0
bool AdjustCityEntertainment::Remove(Record& city) const {
    city.growth.amenities.ChangeAmenitiesFromEntertainmentModified(-amount);
    return false;
}

// Linux XP2 RVA 0x23ce6e0
bool AdjustCityEntertainment::SupportsRemove() const {
    return false;
}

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

// Linux XP2 RVA 0x23cead0
bool AdjustCityFreePower::Initialize(Id amount_q8, const std::string& source_type) {
    amount = amount_q8 >> 8;
    source = NameToFreePowerSourceType(initialization::MakeHash(source_type.c_str()));
    return true;
}

// Linux XP2 RVA 0x23cebc0
bool AdjustCityFreePower::Apply(const PowerTarget& target, const PowerRules& rules) const {
    auto* city = target.city;
    if (!city) return false;
    const auto plot = target.location.value_or(PlotCoord::Default());
    city->turn.power.ChangeFreePower(amount << 8, source, plot, {city->buildings, city->queue, rules});
    return true;
}

// Linux XP2 RVA 0x23cec90
bool AdjustCityFreePower::Remove(const PowerTarget& target, const PowerRules& rules) const {
    auto* city = target.city;
    if (!city) return false;
    const auto plot = target.location.value_or(PlotCoord::Default());
    city->turn.power.ChangeFreePower(-amount << 8, source, plot, {city->buildings, city->queue, rules});
    return true;
}

// Linux XP2 RVA 0x23cf100
bool AdjustCityPopulationCreateUnit::Initialize(Id amount_q8, Id unit_type) {
    amount = amount_q8 >> 8;
    unit = unit_type;
    return true;
}

// Linux XP2 RVA 0x23cf1c0
bool AdjustCityPopulationCreateUnit::Apply(Record& city) const {
    city.ChangePopulationUnitCreated(amount, unit);
    return true;
}

// Linux XP2 RVA 0x23cf1e0
bool AdjustCityPopulationCreateUnit::Remove(Record& city) const {
    city.ChangePopulationUnitCreated(-amount, unit);
    return true;
}

// Linux XP2 RVA 0x23cf2c0
bool AdjustCityRequiredPower::Initialize(Id amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23cf340
bool AdjustCityRequiredPower::Apply(Record& city, const PowerRules& rules) const {
    city.turn.power.ChangeRequiredPowerFromModifiers(amount << 8, {city.buildings, city.queue, rules});
    return true;
}

// Linux XP2 RVA 0x23cf380
bool AdjustCityRequiredPower::Remove(Record& city, const PowerRules& rules) const {
    city.turn.power.ChangeRequiredPowerFromModifiers(-amount << 8, {city.buildings, city.queue, rules});
    return true;
}

// Linux XP2 RVA 0x23d1de0
bool AdjustModifiedFreePowerInCity::Initialize(Id amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d1e60
bool AdjustModifiedFreePowerInCity::Apply(Record& city, const PowerRules& rules) const {
    city.turn.power.ChangeModifiedFreePower(amount, {city.buildings, city.queue, rules});
    return true;
}

// Linux XP2 RVA 0x23d1e80
bool AdjustModifiedFreePowerInCity::Remove(Record& city, const PowerRules& rules) const {
    city.turn.power.ChangeModifiedFreePower(-amount, {city.buildings, city.queue, rules});
    return true;
}

// Linux XP2 RVA 0x23d1ea0
bool AdjustModifiedFreePowerInCity::SupportsRemove() const {
    return true;
}

// Linux XP2 RVA 0x23d21c0
bool AdjustNaturalWonderAmenity::Initialize(Id amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d2240
bool AdjustNaturalWonderAmenity::Apply(Record& city) const {
    city.growth.amenities.ChangeAmenitiesFromNaturalWonders(amount);
    return true;
}

// Linux XP2 RVA 0x23d2260
bool AdjustNaturalWonderAmenity::Remove(Record& city) const {
    city.growth.amenities.ChangeAmenitiesFromNaturalWonders(-amount);
    return true;
}

// Linux XP2 RVA 0x23d2280
bool AdjustNaturalWonderAmenity::SupportsRemove() const {
    return true;
}

// Linux XP2 RVA 0x23d6110
bool AdjustPopulationAfterConquest::Initialize(Id percent_q8) {
    percent = percent_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d6190
bool AdjustPopulationAfterConquest::Apply(city_transfer::CityRules& rules) const {
    rules.SetPopulationAfterConquest(percent);
    return true;
}

// Linux XP2 RVA 0x23d61b0
bool AdjustPopulationAfterConquest::Remove(city_transfer::CityRules& rules) const {
    rules.SetPopulationAfterConquest(0);
    return true;
}

// Linux XP2 RVA 0x23d6510
bool AdjustReligionAmenitiesForMinimumFollowers::Initialize(Id amenities_q8, Id followers_q8) {
    amenities = amenities_q8 >> 8;
    followers = followers_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d65e0
bool AdjustReligionAmenitiesForMinimumFollowers::Apply(Record& city) const {
    city.growth.amenities.ChangeAmenitiesFromReligionAmenitiesFollowers(amenities);
    city.growth.amenities.ChangeAmenitiesFromReligionMinimumFollowers(followers);
    return true;
}

// Linux XP2 RVA 0x23d6620
bool AdjustReligionAmenitiesForMinimumFollowers::Remove(Record& city) const {
    city.growth.amenities.ChangeAmenitiesFromReligionAmenitiesFollowers(-amenities);
    city.growth.amenities.ChangeAmenitiesFromReligionMinimumFollowers(-followers);
    return true;
}

} // namespace c6::growth_effects
