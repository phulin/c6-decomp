#include "c6/growth_effects.hpp"

#include "c6/city_transfer.hpp"
#include "c6/district_placement.hpp"
#include "c6/teleport_operations.hpp"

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

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustAddAmenityPerAdjacentLuxury
// XP2 pending 0x2430f90
c6::growth_effects::AdjustAddAmenityPerAdjacentLuxury::~AdjustAddAmenityPerAdjacentLuxury() {
    throw "TODO: reconstruct 0x2430f90";
}
// XP2 pending 0x246c5b0
c6::growth_effects::AdjustAddAmenityPerAdjacentLuxury::AdjustAddAmenityPerAdjacentLuxury() {
    throw "TODO: reconstruct 0x246c5b0";
}
// XP2 pending 0x2344830
const char * c6::growth_effects::AdjustAddAmenityPerAdjacentLuxury::GetTypeName() {
    throw "TODO: reconstruct 0x2344830";
}
// XP2 pending 0x2344840
void c6::growth_effects::AdjustAddAmenityPerAdjacentLuxury::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2344840";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustBuildingHousing
// XP2 pending 0x2431030
c6::growth_effects::AdjustBuildingHousing::~AdjustBuildingHousing() {
    throw "TODO: reconstruct 0x2431030";
}
// XP2 pending 0x246e090
c6::growth_effects::AdjustBuildingHousing::AdjustBuildingHousing() {
    throw "TODO: reconstruct 0x246e090";
}
// XP2 pending 0x2344ea0
const char * c6::growth_effects::AdjustBuildingHousing::GetTypeName() {
    throw "TODO: reconstruct 0x2344ea0";
}
// XP2 pending 0x2344eb0
void c6::growth_effects::AdjustBuildingHousing::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2344eb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCitiesFreshWaterBonus
// XP2 pending 0x2431100
c6::growth_effects::AdjustCitiesFreshWaterBonus::~AdjustCitiesFreshWaterBonus() {
    throw "TODO: reconstruct 0x2431100";
}
// XP2 pending 0x246fc40
c6::growth_effects::AdjustCitiesFreshWaterBonus::AdjustCitiesFreshWaterBonus() {
    throw "TODO: reconstruct 0x246fc40";
}
// XP2 pending 0x2345810
const char * c6::growth_effects::AdjustCitiesFreshWaterBonus::GetTypeName() {
    throw "TODO: reconstruct 0x2345810";
}
// XP2 pending 0x2345820
void c6::growth_effects::AdjustCitiesFreshWaterBonus::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2345820";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityAmenitiesFromCityStates
// XP2 pending 0x2431190
c6::growth_effects::AdjustCityAmenitiesFromCityStates::~AdjustCityAmenitiesFromCityStates() {
    throw "TODO: reconstruct 0x2431190";
}
// XP2 pending 0x2470c80
c6::growth_effects::AdjustCityAmenitiesFromCityStates::AdjustCityAmenitiesFromCityStates() {
    throw "TODO: reconstruct 0x2470c80";
}
// XP2 pending 0x2346020
const char * c6::growth_effects::AdjustCityAmenitiesFromCityStates::GetTypeName() {
    throw "TODO: reconstruct 0x2346020";
}
// XP2 pending 0x2346030
void c6::growth_effects::AdjustCityAmenitiesFromCityStates::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2346030";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityAmenitiesFromGreatPeople
// XP2 pending 0x24311b0
c6::growth_effects::AdjustCityAmenitiesFromGreatPeople::~AdjustCityAmenitiesFromGreatPeople() {
    throw "TODO: reconstruct 0x24311b0";
}
// XP2 pending 0x24711e0
c6::growth_effects::AdjustCityAmenitiesFromGreatPeople::AdjustCityAmenitiesFromGreatPeople() {
    throw "TODO: reconstruct 0x24711e0";
}
// XP2 pending 0x2346100
const char * c6::growth_effects::AdjustCityAmenitiesFromGreatPeople::GetTypeName() {
    throw "TODO: reconstruct 0x2346100";
}
// XP2 pending 0x2346110
void c6::growth_effects::AdjustCityAmenitiesFromGreatPeople::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2346110";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityAmenitiesFromReligion
// XP2 pending 0x24311d0
c6::growth_effects::AdjustCityAmenitiesFromReligion::~AdjustCityAmenitiesFromReligion() {
    throw "TODO: reconstruct 0x24311d0";
}
// XP2 pending 0x2471740
c6::growth_effects::AdjustCityAmenitiesFromReligion::AdjustCityAmenitiesFromReligion() {
    throw "TODO: reconstruct 0x2471740";
}
// XP2 pending 0x23461e0
const char * c6::growth_effects::AdjustCityAmenitiesFromReligion::GetTypeName() {
    throw "TODO: reconstruct 0x23461e0";
}
// XP2 pending 0x23461f0
void c6::growth_effects::AdjustCityAmenitiesFromReligion::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23461f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityEntertainment
// XP2 pending 0x2437590
c6::growth_effects::AdjustCityEntertainment::~AdjustCityEntertainment() {
    throw "TODO: reconstruct 0x2437590";
}
// XP2 pending 0x25e8f60
c6::growth_effects::AdjustCityEntertainment::AdjustCityEntertainment() {
    throw "TODO: reconstruct 0x25e8f60";
}
// XP2 pending 0x23ce600
const char * c6::growth_effects::AdjustCityEntertainment::GetTypeName() {
    throw "TODO: reconstruct 0x23ce600";
}
// XP2 pending 0x23ce610
void c6::growth_effects::AdjustCityEntertainment::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23ce610";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityEntertainmentFromWonderAdjacentNextToLake
// XP2 pending 0x2431260
c6::growth_effects::AdjustCityEntertainmentFromWonderAdjacentNextToLake::~AdjustCityEntertainmentFromWonderAdjacentNextToLake() {
    throw "TODO: reconstruct 0x2431260";
}
// XP2 pending 0x2472790
c6::growth_effects::AdjustCityEntertainmentFromWonderAdjacentNextToLake::AdjustCityEntertainmentFromWonderAdjacentNextToLake() {
    throw "TODO: reconstruct 0x2472790";
}
// XP2 pending 0x2346700
const char * c6::growth_effects::AdjustCityEntertainmentFromWonderAdjacentNextToLake::GetTypeName() {
    throw "TODO: reconstruct 0x2346700";
}
// XP2 pending 0x2346710
void c6::growth_effects::AdjustCityEntertainmentFromWonderAdjacentNextToLake::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2346710";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityFreePower
// XP2 pending 0x2437630
c6::growth_effects::AdjustCityFreePower::~AdjustCityFreePower() {
    throw "TODO: reconstruct 0x2437630";
}
// XP2 pending 0x25eaa40
c6::growth_effects::AdjustCityFreePower::AdjustCityFreePower() {
    throw "TODO: reconstruct 0x25eaa40";
}
// XP2 pending 0x23ceab0
const char * c6::growth_effects::AdjustCityFreePower::GetTypeName() {
    throw "TODO: reconstruct 0x23ceab0";
}
// XP2 pending 0x23ceac0
void c6::growth_effects::AdjustCityFreePower::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23ceac0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityGrowth
// XP2 pending 0x24312c0
c6::growth_effects::AdjustCityGrowth::~AdjustCityGrowth() {
    throw "TODO: reconstruct 0x24312c0";
}
// XP2 pending 0x24737b0
c6::growth_effects::AdjustCityGrowth::AdjustCityGrowth() {
    throw "TODO: reconstruct 0x24737b0";
}
// XP2 pending 0x2346bb0
const char * c6::growth_effects::AdjustCityGrowth::GetTypeName() {
    throw "TODO: reconstruct 0x2346bb0";
}
// XP2 pending 0x2346bc0
void c6::growth_effects::AdjustCityGrowth::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2346bc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityHappinessYield
// XP2 pending 0x2431300
c6::growth_effects::AdjustCityHappinessYield::~AdjustCityHappinessYield() {
    throw "TODO: reconstruct 0x2431300";
}
// XP2 pending 0x24742a0
c6::growth_effects::AdjustCityHappinessYield::AdjustCityHappinessYield() {
    throw "TODO: reconstruct 0x24742a0";
}
// XP2 pending 0x2346e40
const char * c6::growth_effects::AdjustCityHappinessYield::GetTypeName() {
    throw "TODO: reconstruct 0x2346e40";
}
// XP2 pending 0x2346e50
void c6::growth_effects::AdjustCityHappinessYield::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2346e50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityHousingFromGreatPeople
// XP2 pending 0x2431320
c6::growth_effects::AdjustCityHousingFromGreatPeople::~AdjustCityHousingFromGreatPeople() {
    throw "TODO: reconstruct 0x2431320";
}
// XP2 pending 0x2474800
c6::growth_effects::AdjustCityHousingFromGreatPeople::AdjustCityHousingFromGreatPeople() {
    throw "TODO: reconstruct 0x2474800";
}
// XP2 pending 0x2346fb0
const char * c6::growth_effects::AdjustCityHousingFromGreatPeople::GetTypeName() {
    throw "TODO: reconstruct 0x2346fb0";
}
// XP2 pending 0x2346fc0
void c6::growth_effects::AdjustCityHousingFromGreatPeople::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2346fc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityHousingFromGreatWorks
// XP2 pending 0x2431340
c6::growth_effects::AdjustCityHousingFromGreatWorks::~AdjustCityHousingFromGreatWorks() {
    throw "TODO: reconstruct 0x2431340";
}
// XP2 pending 0x2474d60
c6::growth_effects::AdjustCityHousingFromGreatWorks::AdjustCityHousingFromGreatWorks() {
    throw "TODO: reconstruct 0x2474d60";
}
// XP2 pending 0x2347090
const char * c6::growth_effects::AdjustCityHousingFromGreatWorks::GetTypeName() {
    throw "TODO: reconstruct 0x2347090";
}
// XP2 pending 0x23470a0
void c6::growth_effects::AdjustCityHousingFromGreatWorks::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23470a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityHousingPerDistrict
// XP2 pending 0x2435ad0
c6::growth_effects::AdjustCityHousingPerDistrict::~AdjustCityHousingPerDistrict() {
    throw "TODO: reconstruct 0x2435ad0";
}
// XP2 pending 0x257a250
c6::growth_effects::AdjustCityHousingPerDistrict::AdjustCityHousingPerDistrict() {
    throw "TODO: reconstruct 0x257a250";
}
// XP2 pending 0x23a2f10
const char * c6::growth_effects::AdjustCityHousingPerDistrict::GetTypeName() {
    throw "TODO: reconstruct 0x23a2f10";
}
// XP2 pending 0x23a2f20
void c6::growth_effects::AdjustCityHousingPerDistrict::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a2f20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityPopulationCreateUnit
// XP2 pending 0x24376d0
c6::growth_effects::AdjustCityPopulationCreateUnit::~AdjustCityPopulationCreateUnit() {
    throw "TODO: reconstruct 0x24376d0";
}
// XP2 pending 0x25ec520
c6::growth_effects::AdjustCityPopulationCreateUnit::AdjustCityPopulationCreateUnit() {
    throw "TODO: reconstruct 0x25ec520";
}
// XP2 pending 0x23cf0e0
const char * c6::growth_effects::AdjustCityPopulationCreateUnit::GetTypeName() {
    throw "TODO: reconstruct 0x23cf0e0";
}
// XP2 pending 0x23cf0f0
void c6::growth_effects::AdjustCityPopulationCreateUnit::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23cf0f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityRequiredPower
// XP2 pending 0x2437730
c6::growth_effects::AdjustCityRequiredPower::~AdjustCityRequiredPower() {
    throw "TODO: reconstruct 0x2437730";
}
// XP2 pending 0x25ed500
c6::growth_effects::AdjustCityRequiredPower::AdjustCityRequiredPower() {
    throw "TODO: reconstruct 0x25ed500";
}
// XP2 pending 0x23cf2a0
const char * c6::growth_effects::AdjustCityRequiredPower::GetTypeName() {
    throw "TODO: reconstruct 0x23cf2a0";
}
// XP2 pending 0x23cf2b0
void c6::growth_effects::AdjustCityRequiredPower::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23cf2b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCitySettlerConsumePop
// XP2 pending 0x2435c50
c6::growth_effects::AdjustCitySettlerConsumePop::~AdjustCitySettlerConsumePop() {
    throw "TODO: reconstruct 0x2435c50";
}
// XP2 pending 0x257e310
c6::growth_effects::AdjustCitySettlerConsumePop::AdjustCitySettlerConsumePop() {
    throw "TODO: reconstruct 0x257e310";
}
// XP2 pending 0x23a3a80
const char * c6::growth_effects::AdjustCitySettlerConsumePop::GetTypeName() {
    throw "TODO: reconstruct 0x23a3a80";
}
// XP2 pending 0x23a3a90
void c6::growth_effects::AdjustCitySettlerConsumePop::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a3a90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDistrictAmenity
// XP2 pending 0x2431880
c6::growth_effects::AdjustDistrictAmenity::~AdjustDistrictAmenity() {
    throw "TODO: reconstruct 0x2431880";
}
// XP2 pending 0x24813b0
c6::growth_effects::AdjustDistrictAmenity::AdjustDistrictAmenity() {
    throw "TODO: reconstruct 0x24813b0";
}
// XP2 pending 0x234a1a0
const char * c6::growth_effects::AdjustDistrictAmenity::GetTypeName() {
    throw "TODO: reconstruct 0x234a1a0";
}
// XP2 pending 0x234a1b0
void c6::growth_effects::AdjustDistrictAmenity::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x234a1b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDistrictExtraEntertainment
// XP2 pending 0x24318c0
c6::growth_effects::AdjustDistrictExtraEntertainment::~AdjustDistrictExtraEntertainment() {
    throw "TODO: reconstruct 0x24318c0";
}
// XP2 pending 0x2481e70
c6::growth_effects::AdjustDistrictExtraEntertainment::AdjustDistrictExtraEntertainment() {
    throw "TODO: reconstruct 0x2481e70";
}
// XP2 pending 0x234a3c0
const char * c6::growth_effects::AdjustDistrictExtraEntertainment::GetTypeName() {
    throw "TODO: reconstruct 0x234a3c0";
}
// XP2 pending 0x234a3d0
void c6::growth_effects::AdjustDistrictExtraEntertainment::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x234a3d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDistrictExtraRegionalEntertainment
// XP2 pending 0x24318e0
c6::growth_effects::AdjustDistrictExtraRegionalEntertainment::~AdjustDistrictExtraRegionalEntertainment() {
    throw "TODO: reconstruct 0x24318e0";
}
// XP2 pending 0x24823d0
c6::growth_effects::AdjustDistrictExtraRegionalEntertainment::AdjustDistrictExtraRegionalEntertainment() {
    throw "TODO: reconstruct 0x24823d0";
}
// XP2 pending 0x234a4a0
const char * c6::growth_effects::AdjustDistrictExtraRegionalEntertainment::GetTypeName() {
    throw "TODO: reconstruct 0x234a4a0";
}
// XP2 pending 0x234a4b0
void c6::growth_effects::AdjustDistrictExtraRegionalEntertainment::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x234a4b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDistrictExtraRegionalRange
// XP2 pending 0x2431900
c6::growth_effects::AdjustDistrictExtraRegionalRange::~AdjustDistrictExtraRegionalRange() {
    throw "TODO: reconstruct 0x2431900";
}
// XP2 pending 0x2482930
c6::growth_effects::AdjustDistrictExtraRegionalRange::AdjustDistrictExtraRegionalRange() {
    throw "TODO: reconstruct 0x2482930";
}
// XP2 pending 0x234a580
const char * c6::growth_effects::AdjustDistrictExtraRegionalRange::GetTypeName() {
    throw "TODO: reconstruct 0x234a580";
}
// XP2 pending 0x234a590
void c6::growth_effects::AdjustDistrictExtraRegionalRange::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x234a590";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDistrictHousing
// XP2 pending 0x2431940
c6::growth_effects::AdjustDistrictHousing::~AdjustDistrictHousing() {
    throw "TODO: reconstruct 0x2431940";
}
// XP2 pending 0x24833f0
c6::growth_effects::AdjustDistrictHousing::AdjustDistrictHousing() {
    throw "TODO: reconstruct 0x24833f0";
}
// XP2 pending 0x234a780
const char * c6::growth_effects::AdjustDistrictHousing::GetTypeName() {
    throw "TODO: reconstruct 0x234a780";
}
// XP2 pending 0x234a790
void c6::growth_effects::AdjustDistrictHousing::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x234a790";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustExtraStartingPopulationOffHomeContinent
// XP2 pending 0x2435e70
c6::growth_effects::AdjustExtraStartingPopulationOffHomeContinent::~AdjustExtraStartingPopulationOffHomeContinent() {
    throw "TODO: reconstruct 0x2435e70";
}
// XP2 pending 0x2582f70
c6::growth_effects::AdjustExtraStartingPopulationOffHomeContinent::AdjustExtraStartingPopulationOffHomeContinent() {
    throw "TODO: reconstruct 0x2582f70";
}
// XP2 pending 0x23a5040
const char * c6::growth_effects::AdjustExtraStartingPopulationOffHomeContinent::GetTypeName() {
    throw "TODO: reconstruct 0x23a5040";
}
// XP2 pending 0x23a5050
void c6::growth_effects::AdjustExtraStartingPopulationOffHomeContinent::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a5050";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustImprovementAmenity
// XP2 pending 0x2435eb0
c6::growth_effects::AdjustImprovementAmenity::~AdjustImprovementAmenity() {
    throw "TODO: reconstruct 0x2435eb0";
}
// XP2 pending 0x2583a70
c6::growth_effects::AdjustImprovementAmenity::AdjustImprovementAmenity() {
    throw "TODO: reconstruct 0x2583a70";
}
// XP2 pending 0x23a5420
const char * c6::growth_effects::AdjustImprovementAmenity::GetTypeName() {
    throw "TODO: reconstruct 0x23a5420";
}
// XP2 pending 0x23a5430
void c6::growth_effects::AdjustImprovementAmenity::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a5430";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustImprovementHousing
// XP2 pending 0x2431ec0
c6::growth_effects::AdjustImprovementHousing::~AdjustImprovementHousing() {
    throw "TODO: reconstruct 0x2431ec0";
}
// XP2 pending 0x2490620
c6::growth_effects::AdjustImprovementHousing::AdjustImprovementHousing() {
    throw "TODO: reconstruct 0x2490620";
}
// XP2 pending 0x234d730
const char * c6::growth_effects::AdjustImprovementHousing::GetTypeName() {
    throw "TODO: reconstruct 0x234d730";
}
// XP2 pending 0x234d740
void c6::growth_effects::AdjustImprovementHousing::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x234d740";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustModifiedFreePowerInCity
// XP2 pending 0x2437b60
c6::growth_effects::AdjustModifiedFreePowerInCity::~AdjustModifiedFreePowerInCity() {
    throw "TODO: reconstruct 0x2437b60";
}
// XP2 pending 0x25f83f0
c6::growth_effects::AdjustModifiedFreePowerInCity::AdjustModifiedFreePowerInCity() {
    throw "TODO: reconstruct 0x25f83f0";
}
// XP2 pending 0x23d1dc0
const char * c6::growth_effects::AdjustModifiedFreePowerInCity::GetTypeName() {
    throw "TODO: reconstruct 0x23d1dc0";
}
// XP2 pending 0x23d1dd0
void c6::growth_effects::AdjustModifiedFreePowerInCity::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d1dd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustNaturalWonderAmenity
// XP2 pending 0x2437ba0
c6::growth_effects::AdjustNaturalWonderAmenity::~AdjustNaturalWonderAmenity() {
    throw "TODO: reconstruct 0x2437ba0";
}
// XP2 pending 0x25f8eb0
c6::growth_effects::AdjustNaturalWonderAmenity::AdjustNaturalWonderAmenity() {
    throw "TODO: reconstruct 0x25f8eb0";
}
// XP2 pending 0x23d21a0
const char * c6::growth_effects::AdjustNaturalWonderAmenity::GetTypeName() {
    throw "TODO: reconstruct 0x23d21a0";
}
// XP2 pending 0x23d21b0
void c6::growth_effects::AdjustNaturalWonderAmenity::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d21b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustNoFreshWaterHousing
// XP2 pending 0x2431f40
c6::growth_effects::AdjustNoFreshWaterHousing::~AdjustNoFreshWaterHousing() {
    throw "TODO: reconstruct 0x2431f40";
}
// XP2 pending 0x2491be0
c6::growth_effects::AdjustNoFreshWaterHousing::AdjustNoFreshWaterHousing() {
    throw "TODO: reconstruct 0x2491be0";
}
// XP2 pending 0x234dd30
const char * c6::growth_effects::AdjustNoFreshWaterHousing::GetTypeName() {
    throw "TODO: reconstruct 0x234dd30";
}
// XP2 pending 0x234dd40
void c6::growth_effects::AdjustNoFreshWaterHousing::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x234dd40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPolicyAmenity
// XP2 pending 0x24327f0
c6::growth_effects::AdjustPolicyAmenity::~AdjustPolicyAmenity() {
    throw "TODO: reconstruct 0x24327f0";
}
// XP2 pending 0x24a7960
c6::growth_effects::AdjustPolicyAmenity::AdjustPolicyAmenity() {
    throw "TODO: reconstruct 0x24a7960";
}
// XP2 pending 0x2353320
const char * c6::growth_effects::AdjustPolicyAmenity::GetTypeName() {
    throw "TODO: reconstruct 0x2353320";
}
// XP2 pending 0x2353330
void c6::growth_effects::AdjustPolicyAmenity::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2353330";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPolicyHousing
// XP2 pending 0x2432810
c6::growth_effects::AdjustPolicyHousing::~AdjustPolicyHousing() {
    throw "TODO: reconstruct 0x2432810";
}
// XP2 pending 0x24a7ec0
c6::growth_effects::AdjustPolicyHousing::AdjustPolicyHousing() {
    throw "TODO: reconstruct 0x24a7ec0";
}
// XP2 pending 0x2353400
const char * c6::growth_effects::AdjustPolicyHousing::GetTypeName() {
    throw "TODO: reconstruct 0x2353400";
}
// XP2 pending 0x2353410
void c6::growth_effects::AdjustPolicyHousing::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2353410";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPopulationAfterConquest
// XP2 pending 0x24381c0
c6::growth_effects::AdjustPopulationAfterConquest::~AdjustPopulationAfterConquest() {
    throw "TODO: reconstruct 0x24381c0";
}
// XP2 pending 0x2609200
c6::growth_effects::AdjustPopulationAfterConquest::AdjustPopulationAfterConquest() {
    throw "TODO: reconstruct 0x2609200";
}
// XP2 pending 0x23d60f0
const char * c6::growth_effects::AdjustPopulationAfterConquest::GetTypeName() {
    throw "TODO: reconstruct 0x23d60f0";
}
// XP2 pending 0x23d6100
void c6::growth_effects::AdjustPopulationAfterConquest::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d6100";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPopulationFromPlot
// XP2 pending 0x2432830
c6::growth_effects::AdjustPopulationFromPlot::~AdjustPopulationFromPlot() {
    throw "TODO: reconstruct 0x2432830";
}
// XP2 pending 0x2432860
c6::growth_effects::AdjustPopulationFromPlot::~AdjustPopulationFromPlot() {
    throw "TODO: reconstruct 0x2432860";
}
// XP2 pending 0x24a8420
c6::growth_effects::AdjustPopulationFromPlot::AdjustPopulationFromPlot() {
    throw "TODO: reconstruct 0x24a8420";
}
// XP2 pending 0x23534e0
const char * c6::growth_effects::AdjustPopulationFromPlot::GetTypeName() {
    throw "TODO: reconstruct 0x23534e0";
}
// XP2 pending 0x23534f0
void c6::growth_effects::AdjustPopulationFromPlot::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23534f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustReligionAmenitiesForMinimumFollowers
// XP2 pending 0x2438240
c6::growth_effects::AdjustReligionAmenitiesForMinimumFollowers::~AdjustReligionAmenitiesForMinimumFollowers() {
    throw "TODO: reconstruct 0x2438240";
}
// XP2 pending 0x260a780
c6::growth_effects::AdjustReligionAmenitiesForMinimumFollowers::AdjustReligionAmenitiesForMinimumFollowers() {
    throw "TODO: reconstruct 0x260a780";
}
// XP2 pending 0x23d64f0
const char * c6::growth_effects::AdjustReligionAmenitiesForMinimumFollowers::GetTypeName() {
    throw "TODO: reconstruct 0x23d64f0";
}
// XP2 pending 0x23d6500
void c6::growth_effects::AdjustReligionAmenitiesForMinimumFollowers::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d6500";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustTraitAmenity
// XP2 pending 0x2436490
c6::growth_effects::AdjustTraitAmenity::~AdjustTraitAmenity() {
    throw "TODO: reconstruct 0x2436490";
}
// XP2 pending 0x2593840
c6::growth_effects::AdjustTraitAmenity::AdjustTraitAmenity() {
    throw "TODO: reconstruct 0x2593840";
}
// XP2 pending 0x23a8f30
const char * c6::growth_effects::AdjustTraitAmenity::GetTypeName() {
    throw "TODO: reconstruct 0x23a8f30";
}
// XP2 pending 0x23a8f40
void c6::growth_effects::AdjustTraitAmenity::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a8f40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustWaterHousing
// XP2 pending 0x24338a0
c6::growth_effects::AdjustWaterHousing::~AdjustWaterHousing() {
    throw "TODO: reconstruct 0x24338a0";
}
// XP2 pending 0x24cd100
c6::growth_effects::AdjustWaterHousing::AdjustWaterHousing() {
    throw "TODO: reconstruct 0x24cd100";
}
// XP2 pending 0x235c620
const char * c6::growth_effects::AdjustWaterHousing::GetTypeName() {
    throw "TODO: reconstruct 0x235c620";
}
// XP2 pending 0x235c630
void c6::growth_effects::AdjustWaterHousing::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x235c630";
}
#endif // XP2 scaffold
