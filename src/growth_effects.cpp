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
    /* XP2 assembly
    0x2430f90: push   rbx
    0x2430f91: mov    rbx,rdi
    0x2430f94: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2430f99: mov    rdi,rbx
    0x2430f9c: pop    rbx
    0x2430f9d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2430f90";
}
// XP2 pending 0x246c5b0
c6::growth_effects::AdjustAddAmenityPerAdjacentLuxury::AdjustAddAmenityPerAdjacentLuxury() {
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
    throw "TODO: reconstruct 0x246c5b0";
}
// XP2 pending 0x2344830
const char * c6::growth_effects::AdjustAddAmenityPerAdjacentLuxury::GetTypeName() {
    /* XP2 assembly
    0x2344830: lea    rax,[rip+0xb52963]        # 2e9719a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1a6a>
    0x2344837: ret
    */
    throw "TODO: reconstruct 0x2344830";
}
// XP2 pending 0x2344840
void c6::growth_effects::AdjustAddAmenityPerAdjacentLuxury::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2344840: ret
    */
    throw "TODO: reconstruct 0x2344840";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustBuildingHousing
// XP2 pending 0x2431030
c6::growth_effects::AdjustBuildingHousing::~AdjustBuildingHousing() {
    /* XP2 assembly
    0x2431030: push   rbx
    0x2431031: mov    rbx,rdi
    0x2431034: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431039: mov    rdi,rbx
    0x243103c: pop    rbx
    0x243103d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2431030";
}
// XP2 pending 0x246e090
c6::growth_effects::AdjustBuildingHousing::AdjustBuildingHousing() {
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
    throw "TODO: reconstruct 0x246e090";
}
// XP2 pending 0x2344ea0
const char * c6::growth_effects::AdjustBuildingHousing::GetTypeName() {
    /* XP2 assembly
    0x2344ea0: lea    rax,[rip+0xaccd68]        # 2e11c0f <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x15f>
    0x2344ea7: ret
    */
    throw "TODO: reconstruct 0x2344ea0";
}
// XP2 pending 0x2344eb0
void c6::growth_effects::AdjustBuildingHousing::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2344eb0: ret
    */
    throw "TODO: reconstruct 0x2344eb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCitiesFreshWaterBonus
// XP2 pending 0x2431100
c6::growth_effects::AdjustCitiesFreshWaterBonus::~AdjustCitiesFreshWaterBonus() {
    /* XP2 assembly
    0x2431100: push   rbx
    0x2431101: mov    rbx,rdi
    0x2431104: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431109: mov    rdi,rbx
    0x243110c: pop    rbx
    0x243110d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2431100";
}
// XP2 pending 0x246fc40
c6::growth_effects::AdjustCitiesFreshWaterBonus::AdjustCitiesFreshWaterBonus() {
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
    throw "TODO: reconstruct 0x246fc40";
}
// XP2 pending 0x2345810
const char * c6::growth_effects::AdjustCitiesFreshWaterBonus::GetTypeName() {
    /* XP2 assembly
    0x2345810: lea    rax,[rip+0xb51a69]        # 2e97280 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1b50>
    0x2345817: ret
    */
    throw "TODO: reconstruct 0x2345810";
}
// XP2 pending 0x2345820
void c6::growth_effects::AdjustCitiesFreshWaterBonus::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2345820: ret
    */
    throw "TODO: reconstruct 0x2345820";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityAmenitiesFromCityStates
// XP2 pending 0x2431190
c6::growth_effects::AdjustCityAmenitiesFromCityStates::~AdjustCityAmenitiesFromCityStates() {
    /* XP2 assembly
    0x2431190: push   rbx
    0x2431191: mov    rbx,rdi
    0x2431194: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431199: mov    rdi,rbx
    0x243119c: pop    rbx
    0x243119d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2431190";
}
// XP2 pending 0x2470c80
c6::growth_effects::AdjustCityAmenitiesFromCityStates::AdjustCityAmenitiesFromCityStates() {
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
    throw "TODO: reconstruct 0x2470c80";
}
// XP2 pending 0x2346020
const char * c6::growth_effects::AdjustCityAmenitiesFromCityStates::GetTypeName() {
    /* XP2 assembly
    0x2346020: lea    rax,[rip+0xb512c5]        # 2e972ec <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1bbc>
    0x2346027: ret
    */
    throw "TODO: reconstruct 0x2346020";
}
// XP2 pending 0x2346030
void c6::growth_effects::AdjustCityAmenitiesFromCityStates::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2346030: ret
    */
    throw "TODO: reconstruct 0x2346030";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityAmenitiesFromGreatPeople
// XP2 pending 0x24311b0
c6::growth_effects::AdjustCityAmenitiesFromGreatPeople::~AdjustCityAmenitiesFromGreatPeople() {
    /* XP2 assembly
    0x24311b0: push   rbx
    0x24311b1: mov    rbx,rdi
    0x24311b4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24311b9: mov    rdi,rbx
    0x24311bc: pop    rbx
    0x24311bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24311b0";
}
// XP2 pending 0x24711e0
c6::growth_effects::AdjustCityAmenitiesFromGreatPeople::AdjustCityAmenitiesFromGreatPeople() {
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
    throw "TODO: reconstruct 0x24711e0";
}
// XP2 pending 0x2346100
const char * c6::growth_effects::AdjustCityAmenitiesFromGreatPeople::GetTypeName() {
    /* XP2 assembly
    0x2346100: lea    rax,[rip+0xb51213]        # 2e9731a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1bea>
    0x2346107: ret
    */
    throw "TODO: reconstruct 0x2346100";
}
// XP2 pending 0x2346110
void c6::growth_effects::AdjustCityAmenitiesFromGreatPeople::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2346110: ret
    */
    throw "TODO: reconstruct 0x2346110";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityAmenitiesFromReligion
// XP2 pending 0x24311d0
c6::growth_effects::AdjustCityAmenitiesFromReligion::~AdjustCityAmenitiesFromReligion() {
    /* XP2 assembly
    0x24311d0: push   rbx
    0x24311d1: mov    rbx,rdi
    0x24311d4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24311d9: mov    rdi,rbx
    0x24311dc: pop    rbx
    0x24311dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24311d0";
}
// XP2 pending 0x2471740
c6::growth_effects::AdjustCityAmenitiesFromReligion::AdjustCityAmenitiesFromReligion() {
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
    throw "TODO: reconstruct 0x2471740";
}
// XP2 pending 0x23461e0
const char * c6::growth_effects::AdjustCityAmenitiesFromReligion::GetTypeName() {
    /* XP2 assembly
    0x23461e0: lea    rax,[rip+0xacbb62]        # 2e11d49 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x299>
    0x23461e7: ret
    */
    throw "TODO: reconstruct 0x23461e0";
}
// XP2 pending 0x23461f0
void c6::growth_effects::AdjustCityAmenitiesFromReligion::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23461f0: ret
    */
    throw "TODO: reconstruct 0x23461f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityEntertainment
// XP2 pending 0x2437590
c6::growth_effects::AdjustCityEntertainment::~AdjustCityEntertainment() {
    /* XP2 assembly
    0x2437590: push   rbx
    0x2437591: mov    rbx,rdi
    0x2437594: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437599: mov    rdi,rbx
    0x243759c: pop    rbx
    0x243759d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2437590";
}
// XP2 pending 0x25e8f60
c6::growth_effects::AdjustCityEntertainment::AdjustCityEntertainment() {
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
    throw "TODO: reconstruct 0x25e8f60";
}
// XP2 pending 0x23ce600
const char * c6::growth_effects::AdjustCityEntertainment::GetTypeName() {
    /* XP2 assembly
    0x23ce600: lea    rax,[rip+0xa43832]        # 2e11e39 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x389>
    0x23ce607: ret
    */
    throw "TODO: reconstruct 0x23ce600";
}
// XP2 pending 0x23ce610
void c6::growth_effects::AdjustCityEntertainment::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23ce610: ret
    */
    throw "TODO: reconstruct 0x23ce610";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityEntertainmentFromWonderAdjacentNextToLake
// XP2 pending 0x2431260
c6::growth_effects::AdjustCityEntertainmentFromWonderAdjacentNextToLake::~AdjustCityEntertainmentFromWonderAdjacentNextToLake() {
    /* XP2 assembly
    0x2431260: push   rbx
    0x2431261: mov    rbx,rdi
    0x2431264: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431269: mov    rdi,rbx
    0x243126c: pop    rbx
    0x243126d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2431260";
}
// XP2 pending 0x2472790
c6::growth_effects::AdjustCityEntertainmentFromWonderAdjacentNextToLake::AdjustCityEntertainmentFromWonderAdjacentNextToLake() {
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
    throw "TODO: reconstruct 0x2472790";
}
// XP2 pending 0x2346700
const char * c6::growth_effects::AdjustCityEntertainmentFromWonderAdjacentNextToLake::GetTypeName() {
    /* XP2 assembly
    0x2346700: lea    rax,[rip+0xb50c5c]        # 2e97363 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1c33>
    0x2346707: ret
    */
    throw "TODO: reconstruct 0x2346700";
}
// XP2 pending 0x2346710
void c6::growth_effects::AdjustCityEntertainmentFromWonderAdjacentNextToLake::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2346710: ret
    */
    throw "TODO: reconstruct 0x2346710";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityFreePower
// XP2 pending 0x2437630
c6::growth_effects::AdjustCityFreePower::~AdjustCityFreePower() {
    /* XP2 assembly
    0x2437630: push   rbx
    0x2437631: mov    rbx,rdi
    0x2437634: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437639: mov    rdi,rbx
    0x243763c: pop    rbx
    0x243763d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2437630";
}
// XP2 pending 0x25eaa40
c6::growth_effects::AdjustCityFreePower::AdjustCityFreePower() {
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
    throw "TODO: reconstruct 0x25eaa40";
}
// XP2 pending 0x23ceab0
const char * c6::growth_effects::AdjustCityFreePower::GetTypeName() {
    /* XP2 assembly
    0x23ceab0: lea    rax,[rip+0xa433ff]        # 2e11eb6 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x406>
    0x23ceab7: ret
    */
    throw "TODO: reconstruct 0x23ceab0";
}
// XP2 pending 0x23ceac0
void c6::growth_effects::AdjustCityFreePower::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23ceac0: ret
    */
    throw "TODO: reconstruct 0x23ceac0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityGrowth
// XP2 pending 0x24312c0
c6::growth_effects::AdjustCityGrowth::~AdjustCityGrowth() {
    /* XP2 assembly
    0x24312c0: push   rbx
    0x24312c1: mov    rbx,rdi
    0x24312c4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24312c9: mov    rdi,rbx
    0x24312cc: pop    rbx
    0x24312cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24312c0";
}
// XP2 pending 0x24737b0
c6::growth_effects::AdjustCityGrowth::AdjustCityGrowth() {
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
    throw "TODO: reconstruct 0x24737b0";
}
// XP2 pending 0x2346bb0
const char * c6::growth_effects::AdjustCityGrowth::GetTypeName() {
    /* XP2 assembly
    0x2346bb0: lea    rax,[rip+0xacb373]        # 2e11f2a <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x47a>
    0x2346bb7: ret
    */
    throw "TODO: reconstruct 0x2346bb0";
}
// XP2 pending 0x2346bc0
void c6::growth_effects::AdjustCityGrowth::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2346bc0: ret
    */
    throw "TODO: reconstruct 0x2346bc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityHappinessYield
// XP2 pending 0x2431300
c6::growth_effects::AdjustCityHappinessYield::~AdjustCityHappinessYield() {
    /* XP2 assembly
    0x2431300: push   rbx
    0x2431301: mov    rbx,rdi
    0x2431304: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431309: mov    rdi,rbx
    0x243130c: pop    rbx
    0x243130d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2431300";
}
// XP2 pending 0x24742a0
c6::growth_effects::AdjustCityHappinessYield::AdjustCityHappinessYield() {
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
    throw "TODO: reconstruct 0x24742a0";
}
// XP2 pending 0x2346e40
const char * c6::growth_effects::AdjustCityHappinessYield::GetTypeName() {
    /* XP2 assembly
    0x2346e40: lea    rax,[rip+0xb505d8]        # 2e9741f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1cef>
    0x2346e47: ret
    */
    throw "TODO: reconstruct 0x2346e40";
}
// XP2 pending 0x2346e50
void c6::growth_effects::AdjustCityHappinessYield::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2346e50: ret
    */
    throw "TODO: reconstruct 0x2346e50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityHousingFromGreatPeople
// XP2 pending 0x2431320
c6::growth_effects::AdjustCityHousingFromGreatPeople::~AdjustCityHousingFromGreatPeople() {
    /* XP2 assembly
    0x2431320: push   rbx
    0x2431321: mov    rbx,rdi
    0x2431324: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431329: mov    rdi,rbx
    0x243132c: pop    rbx
    0x243132d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2431320";
}
// XP2 pending 0x2474800
c6::growth_effects::AdjustCityHousingFromGreatPeople::AdjustCityHousingFromGreatPeople() {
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
    throw "TODO: reconstruct 0x2474800";
}
// XP2 pending 0x2346fb0
const char * c6::growth_effects::AdjustCityHousingFromGreatPeople::GetTypeName() {
    /* XP2 assembly
    0x2346fb0: lea    rax,[rip+0xb5048b]        # 2e97442 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1d12>
    0x2346fb7: ret
    */
    throw "TODO: reconstruct 0x2346fb0";
}
// XP2 pending 0x2346fc0
void c6::growth_effects::AdjustCityHousingFromGreatPeople::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2346fc0: ret
    */
    throw "TODO: reconstruct 0x2346fc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityHousingFromGreatWorks
// XP2 pending 0x2431340
c6::growth_effects::AdjustCityHousingFromGreatWorks::~AdjustCityHousingFromGreatWorks() {
    /* XP2 assembly
    0x2431340: push   rbx
    0x2431341: mov    rbx,rdi
    0x2431344: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431349: mov    rdi,rbx
    0x243134c: pop    rbx
    0x243134d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2431340";
}
// XP2 pending 0x2474d60
c6::growth_effects::AdjustCityHousingFromGreatWorks::AdjustCityHousingFromGreatWorks() {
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
    throw "TODO: reconstruct 0x2474d60";
}
// XP2 pending 0x2347090
const char * c6::growth_effects::AdjustCityHousingFromGreatWorks::GetTypeName() {
    /* XP2 assembly
    0x2347090: lea    rax,[rip+0xb503d8]        # 2e9746f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1d3f>
    0x2347097: ret
    */
    throw "TODO: reconstruct 0x2347090";
}
// XP2 pending 0x23470a0
void c6::growth_effects::AdjustCityHousingFromGreatWorks::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23470a0: ret
    */
    throw "TODO: reconstruct 0x23470a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityHousingPerDistrict
// XP2 pending 0x2435ad0
c6::growth_effects::AdjustCityHousingPerDistrict::~AdjustCityHousingPerDistrict() {
    /* XP2 assembly
    0x2435ad0: push   rbx
    0x2435ad1: mov    rbx,rdi
    0x2435ad4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435ad9: mov    rdi,rbx
    0x2435adc: pop    rbx
    0x2435add: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435ad0";
}
// XP2 pending 0x257a250
c6::growth_effects::AdjustCityHousingPerDistrict::AdjustCityHousingPerDistrict() {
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
    throw "TODO: reconstruct 0x257a250";
}
// XP2 pending 0x23a2f10
const char * c6::growth_effects::AdjustCityHousingPerDistrict::GetTypeName() {
    /* XP2 assembly
    0x23a2f10: lea    rax,[rip+0xafaf68]        # 2e9de7f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x874f>
    0x23a2f17: ret
    */
    throw "TODO: reconstruct 0x23a2f10";
}
// XP2 pending 0x23a2f20
void c6::growth_effects::AdjustCityHousingPerDistrict::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a2f20: ret
    */
    throw "TODO: reconstruct 0x23a2f20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityPopulationCreateUnit
// XP2 pending 0x24376d0
c6::growth_effects::AdjustCityPopulationCreateUnit::~AdjustCityPopulationCreateUnit() {
    /* XP2 assembly
    0x24376d0: push   rbx
    0x24376d1: mov    rbx,rdi
    0x24376d4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24376d9: mov    rdi,rbx
    0x24376dc: pop    rbx
    0x24376dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24376d0";
}
// XP2 pending 0x25ec520
c6::growth_effects::AdjustCityPopulationCreateUnit::AdjustCityPopulationCreateUnit() {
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
    throw "TODO: reconstruct 0x25ec520";
}
// XP2 pending 0x23cf0e0
const char * c6::growth_effects::AdjustCityPopulationCreateUnit::GetTypeName() {
    /* XP2 assembly
    0x23cf0e0: lea    rax,[rip+0xad3237]        # 2ea231e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcbee>
    0x23cf0e7: ret
    */
    throw "TODO: reconstruct 0x23cf0e0";
}
// XP2 pending 0x23cf0f0
void c6::growth_effects::AdjustCityPopulationCreateUnit::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23cf0f0: ret
    */
    throw "TODO: reconstruct 0x23cf0f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityRequiredPower
// XP2 pending 0x2437730
c6::growth_effects::AdjustCityRequiredPower::~AdjustCityRequiredPower() {
    /* XP2 assembly
    0x2437730: push   rbx
    0x2437731: mov    rbx,rdi
    0x2437734: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437739: mov    rdi,rbx
    0x243773c: pop    rbx
    0x243773d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2437730";
}
// XP2 pending 0x25ed500
c6::growth_effects::AdjustCityRequiredPower::AdjustCityRequiredPower() {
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
    throw "TODO: reconstruct 0x25ed500";
}
// XP2 pending 0x23cf2a0
const char * c6::growth_effects::AdjustCityRequiredPower::GetTypeName() {
    /* XP2 assembly
    0x23cf2a0: lea    rax,[rip+0xad310a]        # 2ea23b1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcc81>
    0x23cf2a7: ret
    */
    throw "TODO: reconstruct 0x23cf2a0";
}
// XP2 pending 0x23cf2b0
void c6::growth_effects::AdjustCityRequiredPower::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23cf2b0: ret
    */
    throw "TODO: reconstruct 0x23cf2b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCitySettlerConsumePop
// XP2 pending 0x2435c50
c6::growth_effects::AdjustCitySettlerConsumePop::~AdjustCitySettlerConsumePop() {
    /* XP2 assembly
    0x2435c50: push   rbx
    0x2435c51: mov    rbx,rdi
    0x2435c54: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435c59: mov    rdi,rbx
    0x2435c5c: pop    rbx
    0x2435c5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435c50";
}
// XP2 pending 0x257e310
c6::growth_effects::AdjustCitySettlerConsumePop::AdjustCitySettlerConsumePop() {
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
    throw "TODO: reconstruct 0x257e310";
}
// XP2 pending 0x23a3a80
const char * c6::growth_effects::AdjustCitySettlerConsumePop::GetTypeName() {
    /* XP2 assembly
    0x23a3a80: lea    rax,[rip+0xafa58d]        # 2e9e014 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x88e4>
    0x23a3a87: ret
    */
    throw "TODO: reconstruct 0x23a3a80";
}
// XP2 pending 0x23a3a90
void c6::growth_effects::AdjustCitySettlerConsumePop::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a3a90: ret
    */
    throw "TODO: reconstruct 0x23a3a90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDistrictAmenity
// XP2 pending 0x2431880
c6::growth_effects::AdjustDistrictAmenity::~AdjustDistrictAmenity() {
    /* XP2 assembly
    0x2431880: push   rbx
    0x2431881: mov    rbx,rdi
    0x2431884: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431889: mov    rdi,rbx
    0x243188c: pop    rbx
    0x243188d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2431880";
}
// XP2 pending 0x24813b0
c6::growth_effects::AdjustDistrictAmenity::AdjustDistrictAmenity() {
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
    throw "TODO: reconstruct 0x24813b0";
}
// XP2 pending 0x234a1a0
const char * c6::growth_effects::AdjustDistrictAmenity::GetTypeName() {
    /* XP2 assembly
    0x234a1a0: lea    rax,[rip+0xac81b0]        # 2e12357 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x8a7>
    0x234a1a7: ret
    */
    throw "TODO: reconstruct 0x234a1a0";
}
// XP2 pending 0x234a1b0
void c6::growth_effects::AdjustDistrictAmenity::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234a1b0: ret
    */
    throw "TODO: reconstruct 0x234a1b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDistrictExtraEntertainment
// XP2 pending 0x24318c0
c6::growth_effects::AdjustDistrictExtraEntertainment::~AdjustDistrictExtraEntertainment() {
    /* XP2 assembly
    0x24318c0: push   rbx
    0x24318c1: mov    rbx,rdi
    0x24318c4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24318c9: mov    rdi,rbx
    0x24318cc: pop    rbx
    0x24318cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24318c0";
}
// XP2 pending 0x2481e70
c6::growth_effects::AdjustDistrictExtraEntertainment::AdjustDistrictExtraEntertainment() {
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
    throw "TODO: reconstruct 0x2481e70";
}
// XP2 pending 0x234a3c0
const char * c6::growth_effects::AdjustDistrictExtraEntertainment::GetTypeName() {
    /* XP2 assembly
    0x234a3c0: lea    rax,[rip+0xb4d503]        # 2e978ca <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x219a>
    0x234a3c7: ret
    */
    throw "TODO: reconstruct 0x234a3c0";
}
// XP2 pending 0x234a3d0
void c6::growth_effects::AdjustDistrictExtraEntertainment::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234a3d0: ret
    */
    throw "TODO: reconstruct 0x234a3d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDistrictExtraRegionalEntertainment
// XP2 pending 0x24318e0
c6::growth_effects::AdjustDistrictExtraRegionalEntertainment::~AdjustDistrictExtraRegionalEntertainment() {
    /* XP2 assembly
    0x24318e0: push   rbx
    0x24318e1: mov    rbx,rdi
    0x24318e4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24318e9: mov    rdi,rbx
    0x24318ec: pop    rbx
    0x24318ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24318e0";
}
// XP2 pending 0x24823d0
c6::growth_effects::AdjustDistrictExtraRegionalEntertainment::AdjustDistrictExtraRegionalEntertainment() {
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
    throw "TODO: reconstruct 0x24823d0";
}
// XP2 pending 0x234a4a0
const char * c6::growth_effects::AdjustDistrictExtraRegionalEntertainment::GetTypeName() {
    /* XP2 assembly
    0x234a4a0: lea    rax,[rip+0xb4d44e]        # 2e978f5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x21c5>
    0x234a4a7: ret
    */
    throw "TODO: reconstruct 0x234a4a0";
}
// XP2 pending 0x234a4b0
void c6::growth_effects::AdjustDistrictExtraRegionalEntertainment::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234a4b0: ret
    */
    throw "TODO: reconstruct 0x234a4b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDistrictExtraRegionalRange
// XP2 pending 0x2431900
c6::growth_effects::AdjustDistrictExtraRegionalRange::~AdjustDistrictExtraRegionalRange() {
    /* XP2 assembly
    0x2431900: push   rbx
    0x2431901: mov    rbx,rdi
    0x2431904: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431909: mov    rdi,rbx
    0x243190c: pop    rbx
    0x243190d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2431900";
}
// XP2 pending 0x2482930
c6::growth_effects::AdjustDistrictExtraRegionalRange::AdjustDistrictExtraRegionalRange() {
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
    throw "TODO: reconstruct 0x2482930";
}
// XP2 pending 0x234a580
const char * c6::growth_effects::AdjustDistrictExtraRegionalRange::GetTypeName() {
    /* XP2 assembly
    0x234a580: lea    rax,[rip+0xb4d3a2]        # 2e97929 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x21f9>
    0x234a587: ret
    */
    throw "TODO: reconstruct 0x234a580";
}
// XP2 pending 0x234a590
void c6::growth_effects::AdjustDistrictExtraRegionalRange::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234a590: ret
    */
    throw "TODO: reconstruct 0x234a590";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDistrictHousing
// XP2 pending 0x2431940
c6::growth_effects::AdjustDistrictHousing::~AdjustDistrictHousing() {
    /* XP2 assembly
    0x2431940: push   rbx
    0x2431941: mov    rbx,rdi
    0x2431944: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431949: mov    rdi,rbx
    0x243194c: pop    rbx
    0x243194d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2431940";
}
// XP2 pending 0x24833f0
c6::growth_effects::AdjustDistrictHousing::AdjustDistrictHousing() {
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
    throw "TODO: reconstruct 0x24833f0";
}
// XP2 pending 0x234a780
const char * c6::growth_effects::AdjustDistrictHousing::GetTypeName() {
    /* XP2 assembly
    0x234a780: lea    rax,[rip+0xac7c1a]        # 2e123a1 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x8f1>
    0x234a787: ret
    */
    throw "TODO: reconstruct 0x234a780";
}
// XP2 pending 0x234a790
void c6::growth_effects::AdjustDistrictHousing::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234a790: ret
    */
    throw "TODO: reconstruct 0x234a790";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustExtraStartingPopulationOffHomeContinent
// XP2 pending 0x2435e70
c6::growth_effects::AdjustExtraStartingPopulationOffHomeContinent::~AdjustExtraStartingPopulationOffHomeContinent() {
    /* XP2 assembly
    0x2435e70: push   rbx
    0x2435e71: mov    rbx,rdi
    0x2435e74: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435e79: mov    rdi,rbx
    0x2435e7c: pop    rbx
    0x2435e7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435e70";
}
// XP2 pending 0x2582f70
c6::growth_effects::AdjustExtraStartingPopulationOffHomeContinent::AdjustExtraStartingPopulationOffHomeContinent() {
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
    throw "TODO: reconstruct 0x2582f70";
}
// XP2 pending 0x23a5040
const char * c6::growth_effects::AdjustExtraStartingPopulationOffHomeContinent::GetTypeName() {
    /* XP2 assembly
    0x23a5040: lea    rax,[rip+0xaf9144]        # 2e9e18b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8a5b>
    0x23a5047: ret
    */
    throw "TODO: reconstruct 0x23a5040";
}
// XP2 pending 0x23a5050
void c6::growth_effects::AdjustExtraStartingPopulationOffHomeContinent::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a5050: ret
    */
    throw "TODO: reconstruct 0x23a5050";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustImprovementAmenity
// XP2 pending 0x2435eb0
c6::growth_effects::AdjustImprovementAmenity::~AdjustImprovementAmenity() {
    /* XP2 assembly
    0x2435eb0: push   rbx
    0x2435eb1: mov    rbx,rdi
    0x2435eb4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435eb9: mov    rdi,rbx
    0x2435ebc: pop    rbx
    0x2435ebd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435eb0";
}
// XP2 pending 0x2583a70
c6::growth_effects::AdjustImprovementAmenity::AdjustImprovementAmenity() {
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
    throw "TODO: reconstruct 0x2583a70";
}
// XP2 pending 0x23a5420
const char * c6::growth_effects::AdjustImprovementAmenity::GetTypeName() {
    /* XP2 assembly
    0x23a5420: lea    rax,[rip+0xa6d2e0]        # 2e12707 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xc57>
    0x23a5427: ret
    */
    throw "TODO: reconstruct 0x23a5420";
}
// XP2 pending 0x23a5430
void c6::growth_effects::AdjustImprovementAmenity::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a5430: ret
    */
    throw "TODO: reconstruct 0x23a5430";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustImprovementHousing
// XP2 pending 0x2431ec0
c6::growth_effects::AdjustImprovementHousing::~AdjustImprovementHousing() {
    /* XP2 assembly
    0x2431ec0: push   rbx
    0x2431ec1: mov    rbx,rdi
    0x2431ec4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431ec9: mov    rdi,rbx
    0x2431ecc: pop    rbx
    0x2431ecd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2431ec0";
}
// XP2 pending 0x2490620
c6::growth_effects::AdjustImprovementHousing::AdjustImprovementHousing() {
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
    throw "TODO: reconstruct 0x2490620";
}
// XP2 pending 0x234d730
const char * c6::growth_effects::AdjustImprovementHousing::GetTypeName() {
    /* XP2 assembly
    0x234d730: lea    rax,[rip+0xac5015]        # 2e1274c <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xc9c>
    0x234d737: ret
    */
    throw "TODO: reconstruct 0x234d730";
}
// XP2 pending 0x234d740
void c6::growth_effects::AdjustImprovementHousing::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234d740: ret
    */
    throw "TODO: reconstruct 0x234d740";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustModifiedFreePowerInCity
// XP2 pending 0x2437b60
c6::growth_effects::AdjustModifiedFreePowerInCity::~AdjustModifiedFreePowerInCity() {
    /* XP2 assembly
    0x2437b60: push   rbx
    0x2437b61: mov    rbx,rdi
    0x2437b64: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437b69: mov    rdi,rbx
    0x2437b6c: pop    rbx
    0x2437b6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2437b60";
}
// XP2 pending 0x25f83f0
c6::growth_effects::AdjustModifiedFreePowerInCity::AdjustModifiedFreePowerInCity() {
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
    throw "TODO: reconstruct 0x25f83f0";
}
// XP2 pending 0x23d1dc0
const char * c6::growth_effects::AdjustModifiedFreePowerInCity::GetTypeName() {
    /* XP2 assembly
    0x23d1dc0: lea    rax,[rip+0xad0f32]        # 2ea2cf9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd5c9>
    0x23d1dc7: ret
    */
    throw "TODO: reconstruct 0x23d1dc0";
}
// XP2 pending 0x23d1dd0
void c6::growth_effects::AdjustModifiedFreePowerInCity::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d1dd0: ret
    */
    throw "TODO: reconstruct 0x23d1dd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustNaturalWonderAmenity
// XP2 pending 0x2437ba0
c6::growth_effects::AdjustNaturalWonderAmenity::~AdjustNaturalWonderAmenity() {
    /* XP2 assembly
    0x2437ba0: push   rbx
    0x2437ba1: mov    rbx,rdi
    0x2437ba4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437ba9: mov    rdi,rbx
    0x2437bac: pop    rbx
    0x2437bad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2437ba0";
}
// XP2 pending 0x25f8eb0
c6::growth_effects::AdjustNaturalWonderAmenity::AdjustNaturalWonderAmenity() {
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
    throw "TODO: reconstruct 0x25f8eb0";
}
// XP2 pending 0x23d21a0
const char * c6::growth_effects::AdjustNaturalWonderAmenity::GetTypeName() {
    /* XP2 assembly
    0x23d21a0: lea    rax,[rip+0xad0bb1]        # 2ea2d58 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd628>
    0x23d21a7: ret
    */
    throw "TODO: reconstruct 0x23d21a0";
}
// XP2 pending 0x23d21b0
void c6::growth_effects::AdjustNaturalWonderAmenity::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d21b0: ret
    */
    throw "TODO: reconstruct 0x23d21b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustNoFreshWaterHousing
// XP2 pending 0x2431f40
c6::growth_effects::AdjustNoFreshWaterHousing::~AdjustNoFreshWaterHousing() {
    /* XP2 assembly
    0x2431f40: push   rbx
    0x2431f41: mov    rbx,rdi
    0x2431f44: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431f49: mov    rdi,rbx
    0x2431f4c: pop    rbx
    0x2431f4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2431f40";
}
// XP2 pending 0x2491be0
c6::growth_effects::AdjustNoFreshWaterHousing::AdjustNoFreshWaterHousing() {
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
    throw "TODO: reconstruct 0x2491be0";
}
// XP2 pending 0x234dd30
const char * c6::growth_effects::AdjustNoFreshWaterHousing::GetTypeName() {
    /* XP2 assembly
    0x234dd30: lea    rax,[rip+0xb4a0d4]        # 2e97e0b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x26db>
    0x234dd37: ret
    */
    throw "TODO: reconstruct 0x234dd30";
}
// XP2 pending 0x234dd40
void c6::growth_effects::AdjustNoFreshWaterHousing::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234dd40: ret
    */
    throw "TODO: reconstruct 0x234dd40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPolicyAmenity
// XP2 pending 0x24327f0
c6::growth_effects::AdjustPolicyAmenity::~AdjustPolicyAmenity() {
    /* XP2 assembly
    0x24327f0: push   rbx
    0x24327f1: mov    rbx,rdi
    0x24327f4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24327f9: mov    rdi,rbx
    0x24327fc: pop    rbx
    0x24327fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24327f0";
}
// XP2 pending 0x24a7960
c6::growth_effects::AdjustPolicyAmenity::AdjustPolicyAmenity() {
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
    throw "TODO: reconstruct 0x24a7960";
}
// XP2 pending 0x2353320
const char * c6::growth_effects::AdjustPolicyAmenity::GetTypeName() {
    /* XP2 assembly
    0x2353320: lea    rax,[rip+0xabfbca]        # 2e12ef1 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1441>
    0x2353327: ret
    */
    throw "TODO: reconstruct 0x2353320";
}
// XP2 pending 0x2353330
void c6::growth_effects::AdjustPolicyAmenity::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2353330: ret
    */
    throw "TODO: reconstruct 0x2353330";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPolicyHousing
// XP2 pending 0x2432810
c6::growth_effects::AdjustPolicyHousing::~AdjustPolicyHousing() {
    /* XP2 assembly
    0x2432810: push   rbx
    0x2432811: mov    rbx,rdi
    0x2432814: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432819: mov    rdi,rbx
    0x243281c: pop    rbx
    0x243281d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2432810";
}
// XP2 pending 0x24a7ec0
c6::growth_effects::AdjustPolicyHousing::AdjustPolicyHousing() {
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
    throw "TODO: reconstruct 0x24a7ec0";
}
// XP2 pending 0x2353400
const char * c6::growth_effects::AdjustPolicyHousing::GetTypeName() {
    /* XP2 assembly
    0x2353400: lea    rax,[rip+0xabfb07]        # 2e12f0e <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x145e>
    0x2353407: ret
    */
    throw "TODO: reconstruct 0x2353400";
}
// XP2 pending 0x2353410
void c6::growth_effects::AdjustPolicyHousing::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2353410: ret
    */
    throw "TODO: reconstruct 0x2353410";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPopulationAfterConquest
// XP2 pending 0x24381c0
c6::growth_effects::AdjustPopulationAfterConquest::~AdjustPopulationAfterConquest() {
    /* XP2 assembly
    0x24381c0: push   rbx
    0x24381c1: mov    rbx,rdi
    0x24381c4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24381c9: mov    rdi,rbx
    0x24381cc: pop    rbx
    0x24381cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24381c0";
}
// XP2 pending 0x2609200
c6::growth_effects::AdjustPopulationAfterConquest::AdjustPopulationAfterConquest() {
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
    throw "TODO: reconstruct 0x2609200";
}
// XP2 pending 0x23d60f0
const char * c6::growth_effects::AdjustPopulationAfterConquest::GetTypeName() {
    /* XP2 assembly
    0x23d60f0: lea    rax,[rip+0xacd6e2]        # 2ea37d9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe0a9>
    0x23d60f7: ret
    */
    throw "TODO: reconstruct 0x23d60f0";
}
// XP2 pending 0x23d6100
void c6::growth_effects::AdjustPopulationAfterConquest::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d6100: ret
    */
    throw "TODO: reconstruct 0x23d6100";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPopulationFromPlot
// XP2 pending 0x2432830
c6::growth_effects::AdjustPopulationFromPlot::~AdjustPopulationFromPlot() {
    /* XP2 assembly
    0x2432830: push   rbx
    0x2432831: mov    rbx,rdi
    0x2432834: mov    rax,QWORD PTR [rip+0x16eee35]        # 3b21670 <vtable for GameEffects::Effects::AdjustPopulationFromPlot+0xe0918>
    0x243283b: add    rax,0x10
    0x243283f: mov    QWORD PTR [rbx],rax
    0x2432842: lea    rdi,[rbx+0x10]
    0x2432846: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x243284b: mov    rdi,rbx
    0x243284e: pop    rbx
    0x243284f: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    throw "TODO: reconstruct 0x2432830";
}
// XP2 pending 0x2432860
c6::growth_effects::AdjustPopulationFromPlot::~AdjustPopulationFromPlot() {
    /* XP2 assembly
    0x2432860: push   rbx
    0x2432861: mov    rbx,rdi
    0x2432864: call   1f643b0 <GameEffects::Effects::AdjustPopulationFromPlot::~AdjustPopulationFromPlot()@plt>
    0x2432869: mov    rdi,rbx
    0x243286c: pop    rbx
    0x243286d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2432860";
}
// XP2 pending 0x24a8420
c6::growth_effects::AdjustPopulationFromPlot::AdjustPopulationFromPlot() {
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
    throw "TODO: reconstruct 0x24a8420";
}
// XP2 pending 0x23534e0
const char * c6::growth_effects::AdjustPopulationFromPlot::GetTypeName() {
    /* XP2 assembly
    0x23534e0: lea    rax,[rip+0xb4526b]        # 2e98752 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3022>
    0x23534e7: ret
    */
    throw "TODO: reconstruct 0x23534e0";
}
// XP2 pending 0x23534f0
void c6::growth_effects::AdjustPopulationFromPlot::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23534f0: ret
    */
    throw "TODO: reconstruct 0x23534f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustReligionAmenitiesForMinimumFollowers
// XP2 pending 0x2438240
c6::growth_effects::AdjustReligionAmenitiesForMinimumFollowers::~AdjustReligionAmenitiesForMinimumFollowers() {
    /* XP2 assembly
    0x2438240: push   rbx
    0x2438241: mov    rbx,rdi
    0x2438244: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438249: mov    rdi,rbx
    0x243824c: pop    rbx
    0x243824d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2438240";
}
// XP2 pending 0x260a780
c6::growth_effects::AdjustReligionAmenitiesForMinimumFollowers::AdjustReligionAmenitiesForMinimumFollowers() {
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
    throw "TODO: reconstruct 0x260a780";
}
// XP2 pending 0x23d64f0
const char * c6::growth_effects::AdjustReligionAmenitiesForMinimumFollowers::GetTypeName() {
    /* XP2 assembly
    0x23d64f0: lea    rax,[rip+0xacd3a8]        # 2ea389f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe16f>
    0x23d64f7: ret
    */
    throw "TODO: reconstruct 0x23d64f0";
}
// XP2 pending 0x23d6500
void c6::growth_effects::AdjustReligionAmenitiesForMinimumFollowers::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d6500: ret
    */
    throw "TODO: reconstruct 0x23d6500";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustTraitAmenity
// XP2 pending 0x2436490
c6::growth_effects::AdjustTraitAmenity::~AdjustTraitAmenity() {
    /* XP2 assembly
    0x2436490: push   rbx
    0x2436491: mov    rbx,rdi
    0x2436494: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436499: mov    rdi,rbx
    0x243649c: pop    rbx
    0x243649d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2436490";
}
// XP2 pending 0x2593840
c6::growth_effects::AdjustTraitAmenity::AdjustTraitAmenity() {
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
    throw "TODO: reconstruct 0x2593840";
}
// XP2 pending 0x23a8f30
const char * c6::growth_effects::AdjustTraitAmenity::GetTypeName() {
    /* XP2 assembly
    0x23a8f30: lea    rax,[rip+0xaf5ea6]        # 2e9eddd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x96ad>
    0x23a8f37: ret
    */
    throw "TODO: reconstruct 0x23a8f30";
}
// XP2 pending 0x23a8f40
void c6::growth_effects::AdjustTraitAmenity::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a8f40: ret
    */
    throw "TODO: reconstruct 0x23a8f40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustWaterHousing
// XP2 pending 0x24338a0
c6::growth_effects::AdjustWaterHousing::~AdjustWaterHousing() {
    /* XP2 assembly
    0x24338a0: push   rbx
    0x24338a1: mov    rbx,rdi
    0x24338a4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24338a9: mov    rdi,rbx
    0x24338ac: pop    rbx
    0x24338ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24338a0";
}
// XP2 pending 0x24cd100
c6::growth_effects::AdjustWaterHousing::AdjustWaterHousing() {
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
    throw "TODO: reconstruct 0x24cd100";
}
// XP2 pending 0x235c620
const char * c6::growth_effects::AdjustWaterHousing::GetTypeName() {
    /* XP2 assembly
    0x235c620: lea    rax,[rip+0xb3d061]        # 2e99688 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3f58>
    0x235c627: ret
    */
    throw "TODO: reconstruct 0x235c620";
}
// XP2 pending 0x235c630
void c6::growth_effects::AdjustWaterHousing::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x235c630: ret
    */
    throw "TODO: reconstruct 0x235c630";
}
#endif // XP2 scaffold
