#include "c6/production_modifiers.hpp"

#include "c6/city_yield.hpp"
#include "c6/training.hpp"

#include <algorithm>
#include <limits>
#include <stdexcept>

namespace c6::production_modifiers {
namespace {

std::vector<Index> CopyArguments(std::span<const Index> source) {
    // Each native argument processor call fills a separate 32-element array.
    source = source.first(std::min<std::size_t>(source.size(), 32));
    return {source.begin(), source.end()};
}

template<class T>
T& Bound(T* value) {
    if (!value) throw std::invalid_argument("missing production effect binding");
    return *value;
}

void ChangeBuildings(CityBuildQueue& queue, const AdjustBuildingProduction& effect, Index amount) {
    const auto& work = Bound(queue.effects.buildings);
    for (const auto district : effect.districts) {
        if (district == -1) continue;
        for (std::size_t i = 0; i < work.definitions.size(); ++i) {
            if (work.definitions[i].rules.prerequisite_district == district)
                queue.ChangeBuildingProductionModifier(static_cast<Index>(i), amount);
        }
    }
    for (const auto type : effect.buildings) {
        const auto index = work.player ? work.player->GetBuildBuilding(type)
            : work.build_building ? work.build_building(type) : type;
        if (index != -1) queue.ChangeBuildingProductionModifier(index, amount);
    }
}

void ChangeProjects(CityBuildQueue& queue, Index amount, bool space_only) {
    const auto definitions = Bound(queue.effects.projects).definitions;
    for (std::size_t i = 0; i < definitions.size(); ++i) {
        const auto& def = definitions[i];
        if (def.present && (!space_only || def.space_race))
            queue.ChangeProjectProductionModifier(static_cast<Index>(i), amount);
    }
}

struct Range {
    const initialization::Configuration& config;
    Index first, last;

    Range(const initialization::Configuration& config, Index start, Index end) : config(config) {
        const auto& rows = config.eras;
        first = rows.at(start == -1 ? 0 : start).chronology;
        last = rows.at(end == -1 ? rows.size() - 1 : end).chronology;
    }

    bool Contains(Index era) const {
        if (era == -1) return true;
        const auto chronology = config.eras.at(era).chronology;
        return first <= chronology && chronology <= last;
    }
};

void ChangeEraBuildings(CityBuildQueue& queue, const initialization::Configuration& config,
    const AdjustWonderEraProduction& effect, Index amount) {
    const Range eras(config, effect.start_era, effect.end_era);
    const auto definitions = Bound(queue.effects.buildings).definitions;
    for (std::size_t i = 0; i < definitions.size(); ++i) {
        const auto& def = definitions[i];
        if (eras.Contains(def.civic_era) && eras.Contains(def.tech_era) && (!effect.is_wonder || def.rules.wonder))
            queue.ChangeBuildingProductionModifier(static_cast<Index>(i), amount);
    }
}

void ChangeMilitary(CityBuildQueue& queue, const initialization::Configuration& config,
    const AdjustCityAllMilitaryUnitsProduction& effect, Index amount) {
    const Range eras(config, effect.start_era, effect.end_era);
    const auto definitions = Bound(queue.effects.units).definitions;
    for (std::size_t i = 0; i < definitions.size(); ++i) {
        const auto& def = definitions[i];
        if (!def.formation_class || *def.formation_class == 2) continue;
        if (!eras.Contains(def.civic_era) || !eras.Contains(def.tech_era)) continue;
        if (def.promotion_class && effect.promotion_class != "XXX_NO_PROMOTION_CLASS_GIVEN_XXX" &&
            *def.promotion_class != effect.promotion_class) continue;
        queue.ChangeProductionModifier(static_cast<Index>(i), amount);
    }
}

void ChangeDomain(CityBuildQueue& queue, const std::string& domain, Index amount, bool discount) {
    const auto definitions = Bound(queue.effects.units).definitions;
    for (std::size_t i = 0; i < definitions.size(); ++i) {
        if (definitions[i].domain_name != domain) continue;
        if (discount) queue.ChangeCorpsArmiesProductionDiscount(static_cast<Index>(i), amount);
        else queue.ChangeProductionModifier(static_cast<Index>(i), amount);
    }
}

void ChangePromotion(CityBuildQueue& queue, const initialization::Configuration& config,
    const AdjustUnitTagEraProduction& effect, Index amount) {
    const auto definitions = Bound(queue.effects.units).definitions;
    for (std::size_t i = 0; i < definitions.size(); ++i) {
        const auto& def = definitions[i];
        if (def.promotion_class != effect.unit_promotion_class) continue;
        if (GetEra(&def, config) == effect.era || effect.era == -1)
            queue.ChangeProductionModifier(static_cast<Index>(i), amount);
    }
}

template<class Target>
bool ChangeUnits(Target& target, const UnitTraining& training, const AdjustUnitProduction& effect, bool remove) {
    for (std::size_t i = 0; i < effect.units.size(); ++i) {
        const auto type = effect.units[i];
        const auto* live = training.creation;
        const auto index = live ? live->grants.players.at(live->owner).GetBuildUnit(type)
            : training.build_unit ? training.build_unit(type)
            : type < 0 ? -1 : training.player.build_units.at(type);
        if (index == -1) continue;
        const auto amount = effect.amounts[i < effect.amounts.size() ? i : 0];
        target.ChangeProductionModifier(index, remove ? -amount : amount);
    }
    return true;
}

} // namespace

// Linux XP2 RVA 0x26afa70
Index GetEra(const TrainingDefinition* unit, const initialization::Configuration& config, bool has_context) {
    if (!unit) return -1;
    Index result = -1;
    if (has_context) {
        const auto start = BuildingCosts{config, {}}.EraIndex(config.start_era);
        result = config.eras.at(start).chronology;
    }
    Index latest = std::numeric_limits<Index>::min();
    if (unit->tech_era != -1) {
        latest = config.eras.at(unit->tech_era).chronology;
        if (latest != std::numeric_limits<Index>::min()) result = unit->tech_era;
    }
    if (unit->civic_era != -1 && config.eras.at(unit->civic_era).chronology > latest)
        result = unit->civic_era;
    return result;
}

// Linux XP2 RVA 0x2344930
bool AdjustAllDistrictProductionModifier::Initialize(const Arguments& args) {
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23449b0
bool AdjustAllDistrictProductionModifier::Apply(CityBuildQueue& queue) const {
    queue.ChangeDistrictProductionModifier(amount);
    return true;
}

// Linux XP2 RVA 0x23449d0
bool AdjustAllDistrictProductionModifier::Remove(CityBuildQueue& queue) const {
    queue.ChangeDistrictProductionModifier(-amount);
    return true;
}

// Linux XP2 RVA 0x2353ee0
bool AdjustRiverDistrictProduction::Initialize(const Arguments& args) {
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2353f60
bool AdjustRiverDistrictProduction::Apply(CityBuildQueue& queue) const {
    queue.ChangeRiverDistrictProductionModifier(amount);
    return true;
}

// Linux XP2 RVA 0x2353f80
bool AdjustRiverDistrictProduction::Remove(CityBuildQueue& queue) const {
    queue.ChangeRiverDistrictProductionModifier(-amount);
    return true;
}

// Linux XP2 RVA 0x2353fc0
bool AdjustRiverWonderProduction::Initialize(const Arguments& args) {
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2354040
bool AdjustRiverWonderProduction::Apply(CityBuildQueue& queue) const {
    queue.ChangeRiverWonderProductionModifier(amount);
    return true;
}

// Linux XP2 RVA 0x2354060
bool AdjustRiverWonderProduction::Remove(CityBuildQueue& queue) const {
    queue.ChangeRiverWonderProductionModifier(-amount);
    return true;
}

// Linux XP2 RVA 0x235cbd0
bool AdjustWonderProduction::Initialize(const Arguments& args) {
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x235cc50
bool AdjustWonderProduction::Apply(CityBuildQueue& queue) const {
    queue.ChangeWonderProductionModifier(amount);
    return true;
}

// Linux XP2 RVA 0x235cc70
bool AdjustWonderProduction::Remove(CityBuildQueue& queue) const {
    queue.ChangeWonderProductionModifier(-amount);
    return true;
}

// Linux XP2 RVA 0x23a1980
bool AdjustAllUnitProductionModifier::Initialize(const Arguments& args) {
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23a1a00
bool AdjustAllUnitProductionModifier::Apply(CityBuildQueue& queue) const {
    queue.ChangeCityUnitProductionModifier(amount);
    return true;
}

// Linux XP2 RVA 0x23a1a20
bool AdjustAllUnitProductionModifier::Remove(CityBuildQueue& queue) const {
    queue.ChangeCityUnitProductionModifier(-amount);
    return true;
}

// Linux XP2 RVA 0x23cceb0
bool AdjustAdjacentCityRiverBuildingProduction::Initialize(const Arguments& args) {
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23ccf30
bool AdjustAdjacentCityRiverBuildingProduction::Apply(CityBuildQueue& queue) const {
    queue.ChangeAdjacentCityRiverBuildingProductionModifier(amount);
    return true;
}

// Linux XP2 RVA 0x23ccf50
bool AdjustAdjacentCityRiverBuildingProduction::Remove(CityBuildQueue& queue) const {
    queue.ChangeAdjacentCityRiverBuildingProductionModifier(-amount);
    return true;
}

// Linux XP2 RVA 0x23ccf90
bool AdjustAdjacentCityRiverDistrictProduction::Initialize(const Arguments& args) {
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23cd010
bool AdjustAdjacentCityRiverDistrictProduction::Apply(CityBuildQueue& queue) const {
    queue.ChangeAdjacentCityRiverDistrictProductionModifier(amount);
    return true;
}

// Linux XP2 RVA 0x23cd030
bool AdjustAdjacentCityRiverDistrictProduction::Remove(CityBuildQueue& queue) const {
    queue.ChangeAdjacentCityRiverDistrictProductionModifier(-amount);
    return true;
}

// Linux XP2 RVA 0x23cf430
bool AdjustCityStrategicResourceRequirementModifier::Initialize(const Arguments& args) {
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23cf4b0
bool AdjustCityStrategicResourceRequirementModifier::Apply(CityBuildQueue& queue) const {
    queue.ChangeStrategicResourceRequirementModifier(amount);
    return true;
}

// Linux XP2 RVA 0x23cf4d0
bool AdjustCityStrategicResourceRequirementModifier::Remove(CityBuildQueue& queue) const {
    queue.ChangeStrategicResourceRequirementModifier(-amount);
    return true;
}

// Linux XP2 RVA 0x23a16b0
bool AdjustAllBuildingProductionModifier::Initialize(const Arguments& args) {
    amount = args.amount_q8 >> 8;
    is_wonder = args.is_wonder.value_or(true);
    return true;
}

// Linux XP2 RVA 0x23a1760
bool AdjustAllBuildingProductionModifier::Apply(CityBuildQueue& queue) const {
    if (is_wonder) queue.ChangeBuildingProductionModifier(amount);
    else queue.ChangeBuildingNonWonderProductionModifier(amount);
    return true;
}

// Linux XP2 RVA 0x23a1790
bool AdjustAllBuildingProductionModifier::Remove(CityBuildQueue& queue) const {
    if (is_wonder) queue.ChangeBuildingProductionModifier(-amount);
    else queue.ChangeBuildingNonWonderProductionModifier(-amount);
    return true;
}

// Linux XP2 RVA 0x2347420
bool AdjustCityProductionBuilding::Initialize(const Arguments& args) {
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23474b0
bool AdjustCityProductionBuilding::Apply(CityYields* city) const {
    if (city) city->ChangeBuildingProductionBonus(amount);
    return true;
}

// Linux XP2 RVA 0x23474d0
bool AdjustCityProductionBuilding::Remove(CityYields* city) const {
    if (city) city->ChangeBuildingProductionBonus(-amount);
    return true;
}

// Linux XP2 RVA 0x2347510
bool AdjustCityProductionDistrict::Initialize(const Arguments& args) {
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2347590
bool AdjustCityProductionDistrict::Apply(CityYields* city) const {
    if (city) city->ChangeDistrictProductionBonus(amount);
    return true;
}

// Linux XP2 RVA 0x23475b0
bool AdjustCityProductionDistrict::Remove(CityYields* city) const {
    if (city) city->ChangeDistrictProductionBonus(-amount);
    return true;
}

// Linux XP2 RVA 0x23475f0
bool AdjustCityProductionUnit::Initialize(const Arguments& args) {
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2347670
bool AdjustCityProductionUnit::Apply(CityYields* city) const {
    if (city) city->ChangeUnitProductionBonus(amount);
    return true;
}

// Linux XP2 RVA 0x2347690
bool AdjustCityProductionUnit::Remove(CityYields* city) const {
    if (city) city->ChangeUnitProductionBonus(-amount);
    return true;
}

// Linux XP2 RVA 0x23cfce0
bool AdjustDistrictAdjacentNaturalWonderProduction::Initialize(const Arguments& args) {
    amount = args.amount_q8 >> 8;
    feature = args.feature;
    return true;
}

// Linux XP2 RVA 0x23cfda0
bool AdjustDistrictAdjacentNaturalWonderProduction::Apply(CityBuildQueue& queue) const {
    if (feature != -1) queue.ChangeDistrictAdjacentNaturalWonderProductionModifier(amount, feature);
    return true;
}

// Linux XP2 RVA 0x23cfdd0
bool AdjustDistrictAdjacentNaturalWonderProduction::Remove(CityBuildQueue& queue) const {
    if (feature != -1) queue.ChangeDistrictAdjacentNaturalWonderProductionModifier(-amount, feature);
    return true;
}

// Linux XP2 RVA 0x23d8880
bool AdjustWonderAdjacentNaturalWonderProduction::Initialize(const Arguments& args) {
    amount = args.amount_q8 >> 8;
    feature = args.feature;
    return true;
}

// Linux XP2 RVA 0x23d8940
bool AdjustWonderAdjacentNaturalWonderProduction::Apply(CityBuildQueue& queue) const {
    if (feature != -1) queue.ChangeWonderAdjacentNaturalWonderProductionModifier(amount, feature);
    return true;
}

// Linux XP2 RVA 0x23d8970
bool AdjustWonderAdjacentNaturalWonderProduction::Remove(CityBuildQueue& queue) const {
    if (feature != -1) queue.ChangeWonderAdjacentNaturalWonderProductionModifier(-amount, feature);
    return true;
}

// Linux XP2 RVA 0x23cff30
bool AdjustDistrictBuildingProduction::Initialize(const Arguments& args) {
    district = args.district;
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23cfff0
bool AdjustDistrictBuildingProduction::Apply(CityBuildQueue& queue) const {
    if (district != -1) queue.AddDistrictBuildingModifier(district, amount);
    return true;
}

// Linux XP2 RVA 0x23d0020
bool AdjustDistrictBuildingProduction::Remove(CityBuildQueue& queue) const {
    if (district != -1) queue.RemoveDistrictBuildingModifier(district, amount);
    return true;
}

// Linux XP2 RVA 0x2344c20
bool AdjustAllProjectsProduction::Initialize(const Arguments& args) {
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2344ca0
bool AdjustAllProjectsProduction::Apply(CityBuildQueue& queue) const {
    ChangeProjects(queue, amount, false);
    return true;
}

// Linux XP2 RVA 0x2344d30
bool AdjustAllProjectsProduction::Remove(CityBuildQueue& queue) const {
    ChangeProjects(queue, -amount, false);
    return true;
}

// Linux XP2 RVA 0x23540a0
bool AdjustSpaceRaceProjectsProduction::Initialize(const Arguments& args) {
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2354120
bool AdjustSpaceRaceProjectsProduction::Apply(CityBuildQueue& queue) const {
    ChangeProjects(queue, amount, true);
    return true;
}

// Linux XP2 RVA 0x23541b0
bool AdjustSpaceRaceProjectsProduction::Remove(CityBuildQueue& queue) const {
    ChangeProjects(queue, -amount, true);
    return true;
}

// Linux XP2 RVA 0x23a84f0
bool AdjustProjectProduction::Initialize(const Arguments& args) {
    project = args.project;
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23a85b0
bool AdjustProjectProduction::Apply(CityBuildQueue& queue) const {
    if (project != -1) queue.ChangeProjectProductionModifier(project, amount);
    return true;
}

// Linux XP2 RVA 0x23a85e0
bool AdjustProjectProduction::Remove(CityBuildQueue& queue) const {
    if (project != -1) queue.ChangeProjectProductionModifier(project, -amount);
    return true;
}

// Linux XP2 RVA 0x234a8a0
bool AdjustDistrictProduction::Initialize(const Arguments& args) {
    amount = args.amount_q8 >> 8;
    district = args.district;
    return true;
}

// Linux XP2 RVA 0x234a960
bool AdjustDistrictProduction::Apply(CityBuildQueue& queue) {
    district = Bound(queue.effects.districts).player.GetBuildDistrict(district);
    if (district != -1) queue.ChangeDistrictProductionModifier(district, amount);
    return true;
}

// Linux XP2 RVA 0x234a9c0
bool AdjustDistrictProduction::Remove(CityBuildQueue& queue) {
    district = Bound(queue.effects.districts).player.GetBuildDistrict(district);
    if (district != -1) queue.ChangeDistrictProductionModifier(district, -amount);
    return true;
}

// Linux XP2 RVA 0x2344a10
bool AdjustAllDistrictsProduction::Initialize(const Arguments& args) {
    not_specialty = args.not_specialty;
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2344ac0
bool AdjustAllDistrictsProduction::Apply(CityBuildQueue& queue) const {
    const auto definitions = Bound(queue.effects.districts).player.definitions;
    for (std::size_t i = 0; i < definitions.size(); ++i) {
        const auto& def = definitions[i];
        if (def.present && (!not_specialty || !def.requires_population))
            queue.ChangeDistrictProductionModifier(static_cast<Index>(i), amount);
    }
    return true;
}

// Linux XP2 RVA 0x2344b60
bool AdjustAllDistrictsProduction::Remove(CityBuildQueue& queue) const {
    const auto definitions = Bound(queue.effects.districts).player.definitions;
    for (std::size_t i = 0; i < definitions.size(); ++i) {
        const auto& def = definitions[i];
        // XP2 reverses this predicate on removal (0x2344bb9).
        if (def.present && (!not_specialty || def.requires_population))
            queue.ChangeDistrictProductionModifier(static_cast<Index>(i), -amount);
    }
    return true;
}

// Linux XP2 RVA 0x2344fa0
bool AdjustBuildingProduction::Initialize(const Arguments& args) {
    amount = args.amount_q8 >> 8;
    buildings = CopyArguments(args.buildings);
    districts = CopyArguments(args.districts);
    return true;
}

// Linux XP2 RVA 0x2345150
bool AdjustBuildingProduction::Apply(CityBuildQueue& queue) const {
    ChangeBuildings(queue, *this, amount);
    return true;
}

// Linux XP2 RVA 0x23452a0
bool AdjustBuildingProduction::Remove(CityBuildQueue& queue) const {
    ChangeBuildings(queue, *this, -amount);
    return true;
}

// Linux XP2 RVA 0x235c720
bool AdjustWonderEraProduction::Initialize(const Arguments& args) {
    amount = args.amount_q8 >> 8;
    is_wonder = args.is_wonder.value_or(false);
    start_era = args.start_era;
    end_era = args.end_era;
    return true;
}

// Linux XP2 RVA 0x235c840
bool AdjustWonderEraProduction::Apply(CityBuildQueue& queue, const initialization::Configuration& config) const {
    ChangeEraBuildings(queue, config, *this, amount);
    return true;
}

// Linux XP2 RVA 0x235c9f0
bool AdjustWonderEraProduction::Remove(CityBuildQueue& queue, const initialization::Configuration& config) const {
    ChangeEraBuildings(queue, config, *this, -amount);
    return true;
}

// Linux XP2 RVA 0x23459f0
bool AdjustCityAllMilitaryUnitsProduction::Initialize(const Arguments& args) {
    amount = args.amount_q8 >> 8;
    start_era = args.start_era;
    end_era = args.end_era;
    promotion_class = args.promotion_class;
    return true;
}

// Linux XP2 RVA 0x2345ba0
bool AdjustCityAllMilitaryUnitsProduction::Apply(CityBuildQueue& queue, const initialization::Configuration& config) const {
    ChangeMilitary(queue, config, *this, amount);
    return true;
}

// Linux XP2 RVA 0x2345de0
bool AdjustCityAllMilitaryUnitsProduction::Remove(CityBuildQueue& queue, const initialization::Configuration& config) const {
    ChangeMilitary(queue, config, *this, -amount);
    return true;
}

// Linux XP2 RVA 0x2356ac0
bool AdjustUnitDomainProduction::Initialize(const Arguments& args) {
    domain = args.domain;
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2356c00
bool AdjustUnitDomainProduction::Apply(CityBuildQueue& queue) const {
    ChangeDomain(queue, domain, amount, false);
    return true;
}

// Linux XP2 RVA 0x2356d00
bool AdjustUnitDomainProduction::Remove(CityBuildQueue& queue) const {
    ChangeDomain(queue, domain, -amount, false);
    return true;
}

// Linux XP2 RVA 0x23463c0
bool AdjustCityCorpsArmyProduction::Initialize(const Arguments& args) {
    amount = args.amount_q8 >> 8;
    unit_domain = args.unit_domain;
    return true;
}

// Linux XP2 RVA 0x2346500
bool AdjustCityCorpsArmyProduction::Apply(CityBuildQueue& queue) const {
    ChangeDomain(queue, unit_domain, amount, true);
    return true;
}

// Linux XP2 RVA 0x2346600
bool AdjustCityCorpsArmyProduction::Remove(CityBuildQueue& queue) const {
    ChangeDomain(queue, unit_domain, -amount, true);
    return true;
}

// Linux XP2 RVA 0x235b960
bool AdjustUnitTagEraProduction::Initialize(const Arguments& args) {
    unit_promotion_class = args.unit_promotion_class;
    era = args.era;
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x235bad0
bool AdjustUnitTagEraProduction::Apply(CityBuildQueue& queue, const initialization::Configuration& config) const {
    ChangePromotion(queue, config, *this, amount);
    return true;
}

// Linux XP2 RVA 0x235bbf0
bool AdjustUnitTagEraProduction::Remove(CityBuildQueue& queue, const initialization::Configuration& config) const {
    ChangePromotion(queue, config, *this, -amount);
    return true;
}

// Linux XP2 RVA 0x235a230
bool AdjustUnitProduction::Initialize(const Arguments& args) {
    units = CopyArguments(args.units);
    amounts = CopyArguments(args.amounts_q8);
    for (auto& value : amounts) value >>= 8;
    return true;
}

// Linux XP2 RVA 0x235a3b0
bool AdjustUnitProduction::Apply(UnitTarget target) const {
    if (target.city) return *target.city && Apply(**target.city);
    return target.player && Apply(*target.player);
}

// Linux XP2 RVA 0x235a420
bool AdjustUnitProduction::Apply(CityBuildQueue& queue) const {
    if (amounts.empty()) return false;
    return ChangeUnits(queue, Bound(queue.effects.units), *this, false);
}

// Linux XP2 RVA 0x235a500
bool AdjustUnitProduction::Apply(const UnitTraining& training) const {
    if (amounts.empty()) return false;
    return ChangeUnits(training.player, training, *this, false);
}

// Linux XP2 RVA 0x235a5d0
bool AdjustUnitProduction::Remove(UnitTarget target) const {
    if (target.city) return *target.city && Remove(**target.city);
    return target.player && Remove(*target.player);
}

// Linux XP2 RVA 0x235a640
bool AdjustUnitProduction::Remove(CityBuildQueue& queue) const {
    if (amounts.empty()) return false;
    return ChangeUnits(queue, Bound(queue.effects.units), *this, true);
}

// Linux XP2 RVA 0x235a730
bool AdjustUnitProduction::Remove(const UnitTraining& training) const {
    if (amounts.empty()) return false;
    return ChangeUnits(training.player, training, *this, true);
}

} // namespace c6::production_modifiers
