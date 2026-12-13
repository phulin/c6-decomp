#include "c6/production_modifiers.hpp"

#include "c6/city_transfer.hpp"
#include "c6/city_yield.hpp"
#include "c6/production_commands.hpp"
#include "c6/training.hpp"
#include "c6/wonders.hpp"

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
        if (def.present && (!space_only || def.IsSpaceRace()))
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

// Linux XP2 RVA 0x235a390
void AdjustUnitProduction::AttachModifier(Index) {}

// Linux XP2 RVA 0x235a3a0
void AdjustUnitProduction::DetachModifier(Index) {}

// Linux XP2 RVA 0x24334f0
void AdjustUnitProduction::BeforeUpdate(Index) {}

// Linux XP2 RVA 0x2433500
void AdjustUnitProduction::AfterUpdate(Index) {}

// Linux XP2 RVA 0x2433510
bool AdjustUnitProduction::SupportsRemove() const { return true; }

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

// Linux XP2 RVA 0x234b8b0
bool AdjustExtraUnitCopy::Initialize(const Arguments& args) {
    amount = args.amount_q8 >> 8;
    unit = args.unit;
    return true;
}

// Linux XP2 RVA 0x234b970
void AdjustExtraUnitCopy::AttachModifier(Index) {}

// Linux XP2 RVA 0x234b980
void AdjustExtraUnitCopy::DetachModifier(Index) {}

// Linux XP2 RVA 0x2431b20
void AdjustExtraUnitCopy::BeforeUpdate(Index) {}

// Linux XP2 RVA 0x2431b30
void AdjustExtraUnitCopy::AfterUpdate(Index) {}

// Linux XP2 RVA 0x2431b40
bool AdjustExtraUnitCopy::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x234b990
bool AdjustExtraUnitCopy::Apply(UnitTarget target) const {
    if (target.city) return *target.city && Apply(**target.city);
    return target.player && Apply(*target.player);
}

// Linux XP2 RVA 0x234ba00
bool AdjustExtraUnitCopy::Apply(CityBuildQueue& queue) const {
    queue.ChangeExtraUnitCopy(unit, amount);
    return true;
}

// Linux XP2 RVA 0x234ba20
bool AdjustExtraUnitCopy::Apply(const UnitTraining& training) const {
    training.player.ChangeExtraUnitCopy(unit, amount);
    return true;
}

// Linux XP2 RVA 0x234ba40
bool AdjustExtraUnitCopy::Remove(UnitTarget target) const {
    if (target.city) return *target.city && Remove(**target.city);
    return target.player && Remove(*target.player);
}

// Linux XP2 RVA 0x234bab0
bool AdjustExtraUnitCopy::Remove(CityBuildQueue& queue) const {
    queue.ChangeExtraUnitCopy(unit, -amount);
    return true;
}

// Linux XP2 RVA 0x234bad0
bool AdjustExtraUnitCopy::Remove(const UnitTraining& training) const {
    training.player.ChangeExtraUnitCopy(unit, -amount);
    return true;
}

// Linux XP2 RVA 0x234bb40
bool AdjustExtraUnitCopyTag::Initialize(const Arguments& args) {
    amount = args.amount_q8 >> 8;
    tag = args.tag;
    return true;
}

// Linux XP2 RVA 0x234bc80
void AdjustExtraUnitCopyTag::AttachModifier(Index) {}

// Linux XP2 RVA 0x234bc90
void AdjustExtraUnitCopyTag::DetachModifier(Index) {}

// Linux XP2 RVA 0x2431b80
void AdjustExtraUnitCopyTag::BeforeUpdate(Index) {}

// Linux XP2 RVA 0x2431b90
void AdjustExtraUnitCopyTag::AfterUpdate(Index) {}

// Linux XP2 RVA 0x2431ba0
bool AdjustExtraUnitCopyTag::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x234bca0
bool AdjustExtraUnitCopyTag::Apply(UnitTarget target) const {
    if (target.city) return *target.city && Apply(**target.city);
    return target.player && Apply(*target.player);
}

// Linux XP2 RVA 0x234bd10
bool AdjustExtraUnitCopyTag::Apply(CityBuildQueue& queue) const {
    queue.ChangeExtraUnitCopyTag(tag, amount);
    return true;
}

// Linux XP2 RVA 0x234bd80
bool AdjustExtraUnitCopyTag::Apply(const UnitTraining& training) const {
    training.player.ChangeExtraUnitCopyTag(tag, amount, training.definitions, Bound(training.tags));
    return true;
}

// Linux XP2 RVA 0x234bdf0
bool AdjustExtraUnitCopyTag::Remove(UnitTarget target) const {
    if (target.city) return *target.city && Remove(**target.city);
    return target.player && Remove(*target.player);
}

// Linux XP2 RVA 0x234be60
bool AdjustExtraUnitCopyTag::Remove(CityBuildQueue& queue) const {
    queue.ChangeExtraUnitCopyTag(tag, -amount);
    return true;
}

// Linux XP2 RVA 0x234bed0
bool AdjustExtraUnitCopyTag::Remove(const UnitTraining& training) const {
    training.player.ChangeExtraUnitCopyTag(tag, -amount, training.definitions, Bound(training.tags));
    return true;
}

// Linux XP2 RVA 0x2369e00
bool GrantCityYieldBuildingCreated::Initialize(const Arguments& args) {
    include_wonder = args.include_wonder;
    yield = args.yield.value_or(0);
    percent = args.building_production_percent_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2369ef0
bool GrantCityYieldBuildingCreated::Apply(CompletionYields& city, wonders::Construction& wonders) const {
    city.ChangeYieldPerBuildingComplete(yield, percent);
    if (include_wonder) wonders.ChangeYieldPerWonderComplete(yield, percent);
    return true;
}

// Linux XP2 RVA 0x2369f30
bool GrantCityYieldBuildingCreated::Remove(CompletionYields& city, wonders::Construction& wonders) const {
    city.ChangeYieldPerBuildingComplete(yield, -percent);
    if (include_wonder) wonders.ChangeYieldPerWonderComplete(yield, -percent);
    return true;
}

// Linux XP2 RVA 0x2369f90
bool GrantCityYieldUnitCreated::Initialize(const Arguments& args) {
    yield = args.yield.value_or(0);
    percent = args.unit_production_percent_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x236a050
bool GrantCityYieldUnitCreated::Apply(CompletionYields& city) const {
    city.ChangeYieldPerUnitComplete(yield, percent);
    return true;
}

// Linux XP2 RVA 0x236a070
bool GrantCityYieldUnitCreated::Remove(CompletionYields& city) const {
    city.ChangeYieldPerUnitComplete(yield, -percent);
    return true;
}

namespace {

Index CityCenter(const CityBuildQueue& queue) {
    const auto& work = Bound(queue.effects.buildings);
    if (work.wonders) {
        const auto& sites = *work.wonders;
        return sites.world.builder.yields.map.GetPlotIndex(sites.city.identity.location);
    }
    if (work.city && work.game && work.game->grants.game.map)
        return work.game->grants.game.map->GetPlotIndex(work.city->identity.location);
    if (queue.effects.districts) return queue.effects.districts->center;
    for (const auto& def : work.definitions) {
        if (def.completion && def.completion->work) return def.completion->work->center;
    }
    return -1;
}

// CanConstruct uses resolved references. The grant checks the prerequisite names
// independently, including names for which there is no corresponding definition.
bool KnowsPrerequisite(const BuildingProduction& work, const BuildingDefinition& def, bool civic) {
    const auto& name = civic ? def.prerequisite_civic_name : def.prerequisite_tech_name;
    auto index = civic ? def.civic : def.technology;
    if (!name && index == -1) return true;
    const auto* game = work.wonders ? &work.wonders->world.builder.game : work.game;
    if (name) {
        const auto hash = initialization::MakeHash(name->c_str());
        const auto hashes = civic ? work.civic_hashes : work.tech_hashes;
        if (civic && hashes.empty() && game) {
            const auto& definitions = game->grants.civics.definitions;
            const auto row = std::ranges::find_if(definitions, [&](const auto& entry) {
                return entry.present && GrantFreeCheapestBuilding::MatchesCivic(entry.hash, hash);
            });
            if (row == definitions.end()) return false;
            index = static_cast<Index>(row - definitions.begin());
        } else {
            const auto matches = civic ? GrantFreeCheapestBuilding::MatchesCivic :
                GrantFreeCheapestBuilding::MatchesTech;
            const auto row = std::ranges::find_if(hashes, [&](auto candidate) { return matches(candidate, hash); });
            if (row == hashes.end()) return false;
            index = static_cast<Index>(row - hashes.begin());
        }
    }
    const auto& knows = civic ? work.has_civic : work.has_tech;
    if (knows) return knows(index);
    const auto* city = work.wonders ? &work.wonders->city : work.city;
    if (!city || !game) return false;
    const auto& grants = game->grants;
    const auto owner = grants.players.find(city->key.owner);
    if (owner == grants.players.end()) return false;
    return civic ? owner->second.culture.HasCivic(grants.civics, index) :
        owner->second.techs.HasTech(grants.techs, index);
}

} // namespace

// Linux XP2 RVA 0x236a170
bool GrantFreeBuilding::Initialize(const Arguments& args) {
    building = args.building;
    ignore_prereqs = args.ignore_prereqs;
    return true;
}

// Linux XP2 RVA 0x236a210
bool GrantFreeBuilding::Apply(CityBuildQueue& queue) const {
    const ConstructionOptions options{false, ignore_prereqs, ignore_prereqs, true};
    if (queue.CanConstruct(building, CityCenter(queue), false, options))
        queue.CreateBuilding(building, -1, 100, true, false);
    return false;
}

// Linux XP2 RVA 0x236a2b0
bool GrantFreeBuilding::Remove(CityBuildQueue&) const { return false; }

// Linux XP2 RVA 0x236a2c0
bool GrantFreeBuilding::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x236a2f0
bool GrantFreeBuildingIgnore::Initialize(const Arguments& args) {
    building = args.building;
    return true;
}

// Linux XP2 RVA 0x236a360
bool GrantFreeBuildingIgnore::Apply(CityBuildQueue& queue) const {
    const ConstructionOptions options{true, true, true, true};
    if (queue.CanConstruct(building, CityCenter(queue), false, options))
        queue.CreateBuilding(building, -1, 100, true, true);
    return false;
}

// Linux XP2 RVA 0x236a400
bool GrantFreeBuildingIgnore::Remove(CityBuildQueue&) const { return false; }

// Linux XP2 RVA 0x236a410
bool GrantFreeBuildingIgnore::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x236a440
bool GrantFreeCheapestBuilding::Initialize(const Arguments& args) {
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23fcdb0
bool GrantFreeCheapestBuilding::MatchesCivic(std::uint32_t candidate, std::uint32_t hash) {
    return candidate == hash;
}

// Linux XP2 RVA 0x23fcdd0
bool GrantFreeCheapestBuilding::MatchesTech(std::uint32_t candidate, std::uint32_t hash) {
    return candidate == hash;
}

// Linux XP2 RVA 0x236a4c0
bool GrantFreeCheapestBuilding::Apply(CityBuildQueue& queue) const {
    const auto& work = Bound(queue.effects.buildings);
    std::vector<Index> selected;
    for (Index pass = 0; pass < amount; ++pass) {
        Index best = -1, cost = -1;
        for (std::size_t i = 0; i < work.definitions.size(); ++i) {
            const auto& def = work.definitions[i];
            const auto index = static_cast<Index>(i);
            if (!def.completion || def.completion->buildings.HasBuilding(index)) continue;
            if (std::ranges::find(selected, index) != selected.end()) continue;
            if (!queue.CanConstruct(index, CityCenter(queue))) continue;
            if (!KnowsPrerequisite(work, def, true) || !KnowsPrerequisite(work, def, false)) continue;
            if (def.max_world != -1 || def.max_player != -1 || def.rules.wonder) continue;
            const auto candidate = def.completion->definition_cost;
            if (cost < 0 || candidate < cost) {
                best = index;
                cost = candidate;
            }
        }
        selected.push_back(best);
    }
    const auto center = CityCenter(queue);
    for (const auto index : selected) {
        if (index != -1) queue.CreateBuilding(index, center, 100, false, false);
    }
    return false;
}

// Linux XP2 RVA 0x236a970
bool GrantFreeCheapestBuilding::Remove(CityBuildQueue&) const { return false; }

// Linux XP2 RVA 0x236a980
bool GrantFreeCheapestBuilding::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x23468c0
bool AdjustCityExtraDistricts::Initialize(const Arguments& args) {
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2346940
bool AdjustCityExtraDistricts::Apply(DistrictProduction& city) const {
    city.ChangeExtraDistricts(amount);
    return true;
}

// Linux XP2 RVA 0x2346960
bool AdjustCityExtraDistricts::Remove(DistrictProduction& city) const {
    city.ChangeExtraDistricts(-amount);
    return true;
}

// Linux XP2 RVA 0x23a8300
bool AdjustPlayerUnitProjectPercent::Initialize(const Arguments& args) {
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23a8380
bool AdjustPlayerUnitProjectPercent::Apply(production_commands::Player& player) const {
    player.EditUnitModifiedProjectPercent(amount);
    return true;
}

// Linux XP2 RVA 0x23a83a0
bool AdjustPlayerUnitProjectPercent::Remove(production_commands::Player& player) const {
    player.EditUnitModifiedProjectPercent(-amount);
    return true;
}

// Linux XP2 RVA 0x2351f80
bool AdjustPlayerUnitWonderPercent::Initialize(const Arguments& args) {
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2352000
bool AdjustPlayerUnitWonderPercent::Apply(production_commands::Player& player) const {
    player.EditUnitModifiedWonderPercent(amount);
    return true;
}

// Linux XP2 RVA 0x2352020
bool AdjustPlayerUnitWonderPercent::Remove(production_commands::Player& player) const {
    player.EditUnitModifiedWonderPercent(-amount);
    return true;
}

// Linux XP2 RVA 0x235c280
bool AdjustValidFeaturesDistricts::Initialize(const Arguments& args) {
    district = args.district;
    feature = args.feature;
    return true;
}

// Linux XP2 RVA 0x235c330
bool AdjustValidFeaturesDistricts::Apply(CityBuildQueue& queue) const {
    queue.SetModifierValidFeatureDistricts(district, feature);
    return true;
}

// Linux XP2 RVA 0x235c350
bool AdjustValidFeaturesDistricts::Remove(CityBuildQueue& queue) const {
    queue.RemoveModifierValidFeatureDistricts(district, feature);
    return true;
}

// Linux XP2 RVA 0x23d0070
bool AdjustDistrictPrereq::Initialize(const Arguments& args) {
    district = args.district;
    civic = args.civic;
    tech = args.tech;
    return true;
}

// Linux XP2 RVA 0x23d0150
bool AdjustDistrictPrereq::Apply(PlayerDistrictProduction& player) const {
    if (civic != -1) player.SetDistrictUnlockCivic(district, civic);
    if (tech != -1) player.SetDistrictUnlockTech(district, tech);
    return true;
}

// Linux XP2 RVA 0x23d01a0
bool AdjustDistrictPrereq::Remove(PlayerDistrictProduction&) const {
    return false;
}

// Linux XP2 RVA 0x23d01b0
bool AdjustDistrictPrereq::SupportsRemove() const {
    return false;
}

// Linux XP2 RVA 0x236fdd0
bool PlayerAdjustEnvoysNonSpecialty::Initialize(const Arguments& args) {
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x236fe50
bool PlayerAdjustEnvoysNonSpecialty::Apply(PlayerDistrictProduction& player) const {
    player.ChangeEnvoysNonSpecialty(amount);
    return true;
}

// Linux XP2 RVA 0x236fe70
bool PlayerAdjustEnvoysNonSpecialty::Remove(PlayerDistrictProduction& player) const {
    player.ChangeEnvoysNonSpecialty(-amount);
    return true;
}

// Linux XP2 RVA 0x236ffb0
bool PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed::Initialize(const Arguments&) {
    return true;
}

// Linux XP2 RVA 0x236ffd0
bool PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed::Apply(PlayerDistrictProduction& player) const {
    player.AddFreeBuildingWhenSpecialtyDistrictConstructed();
    return true;
}

// Linux XP2 RVA 0x236fff0
bool PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed::Remove(PlayerDistrictProduction& player) const {
    player.RemoveFreeBuildingWhenSpecialtyDistrictConstructed();
    return true;
}

// Linux XP2 RVA 0x2370030
bool PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept::Initialize(const Arguments& args) {
    district = args.district;
    return true;
}

// Linux XP2 RVA 0x23700a0
bool PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept::Apply(PlayerDistrictProduction& player) const {
    player.ChangeFreeBuildingWhenSpecialtyDistrictConstructedExcept(district, 1);
    return true;
}

// Linux XP2 RVA 0x23700c0
bool PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept::Remove(PlayerDistrictProduction& player) const {
    player.ChangeFreeBuildingWhenSpecialtyDistrictConstructedExcept(district, -1);
    return true;
}

// Linux XP2 RVA 0x2370240
bool PlayerAdjustSpecificDistrictGrantEnvoys::Initialize(const Arguments& args) {
    district = args.district;
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2370300
bool PlayerAdjustSpecificDistrictGrantEnvoys::Apply(PlayerDistrictProduction& player) const {
    player.ChangeSpecificDistrictGrantEnvoys(district, amount);
    return true;
}

// Linux XP2 RVA 0x2370320
bool PlayerAdjustSpecificDistrictGrantEnvoys::Remove(PlayerDistrictProduction& player) const {
    player.ChangeSpecificDistrictGrantEnvoys(district, -amount);
    return true;
}

// Linux XP2 RVA 0x2370840
bool PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass::Initialize(const Arguments& args) {
    district = args.district;
    promotion_class = args.unit_promotion_class_index;
    ability = args.unit_ability;
    return district != -1 && promotion_class != -1;
}

// Linux XP2 RVA 0x2370930
bool PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass::Apply(PlayerDistrictProduction& player) const {
    player.AddDistrictAndBuildingsCreateUnitWithAbilityByClass(ability, district, promotion_class);
    return true;
}

// Linux XP2 RVA 0x2370960
bool PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass::Remove(PlayerDistrictProduction& player) const {
    player.RemoveDistrictAndBuildingsCreateUnitWithAbilityByClass(ability, district, promotion_class);
    return true;
}

// Linux XP2 RVA 0x2370a20
bool PlayerDistrictCreateUnit::Initialize(const Arguments& args) {
    unit = args.unit;
    district = args.district;
    return true;
}

// Linux XP2 RVA 0x2370ad0
bool PlayerDistrictCreateUnit::Apply(PlayerDistrictProduction& player) {
    unit = Bound(player.GetPlayer().GetUnits()).GetBuildUnit(unit);
    if (unit != -1) player.AddDistrictCreateUnit(district, unit);
    return false;
}

// Linux XP2 RVA 0x2370b20
bool PlayerDistrictCreateUnit::Remove(PlayerDistrictProduction& player) const {
    player.RemoveDistrictCreateUnit(district);
    return false;
}

// Linux XP2 RVA 0x2370bc0
bool PlayerDistrictCreateYield::Initialize(const Arguments& args) {
    amount = args.amount_q8 >> 8;
    yield = args.yield.value_or(-1);
    district = args.district;
    improvement = args.improvement;
    per_appeal = args.yield_based_on_appeal;
    require_improvement = args.must_replace_improvement;
    return amount != 0 && yield != -1;
}

// Linux XP2 RVA 0x2370d60
bool PlayerDistrictCreateYield::Apply(PlayerDistrictProduction& player) const {
    player.AddDistrictCreateYield(yield, district, amount, per_appeal, require_improvement, improvement);
    return false;
}

// Linux XP2 RVA 0x2370da0
bool PlayerDistrictCreateYield::Remove(PlayerDistrictProduction& player) const {
    player.RemoveDistrictCreateYield(yield, district);
    return false;
}

// Linux XP2 RVA 0x23aecd0
bool PlayerUnitBuildDisabled::Initialize(const Arguments& args) {
    unit = args.unit;
    return true;
}

// Linux XP2 RVA 0x23aed40
bool PlayerUnitBuildDisabled::Apply(PlayerUnitProduction& player) const {
    if (unit != -1) player.SetBuildDisabled(unit, true);
    return true;
}

// Linux XP2 RVA 0x23aed70
bool PlayerUnitBuildDisabled::Remove(PlayerUnitProduction& player) const {
    if (unit != -1) player.SetBuildDisabled(unit, false);
    return true;
}

// Linux XP2 RVA 0x23d2ec0
bool AdjustPlayerBuffUnitProductionYield::Initialize(const Arguments& args) {
    yield = static_cast<PurchaseYield>(args.yield.value_or(-1));
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d2f80
bool AdjustPlayerBuffUnitProductionYield::Apply(PlayerUnitProduction& player) const {
    player.SetFavoredProductionYield(yield);
    player.ChangeFavoredProductionYieldModifier(amount);
    return true;
}

// Linux XP2 RVA 0x23d2fc0
bool AdjustPlayerBuffUnitProductionYield::Remove(PlayerUnitProduction& player) const {
    player.SetFavoredProductionYield(PurchaseYield::none);
    player.ChangeFavoredProductionYieldModifier(-amount);
    return true;
}

// Linux XP2 RVA 0x23d3000
bool AdjustPlayerBuffUnitProductionYield::SupportsRemove() const {
    return true;
}

namespace {
void ChangeBan(const AdjustPlayerBanCityProduction& effect, city_transfer::CityRules& rules,
    found_city::Player& cities, bool ban) {
    if (effect.building != -1) {
        Bound(rules.buildings).SetCityProductionBanned(effect.building, ban);
    } else if (effect.district != -1) {
        if (effect.ban_district_buildings)
            Bound(rules.buildings).SetDistrictBuildingBanned(effect.district, ban);
        else
            rules.SetDistrictProductionBanned(cities, effect.district, ban);
    } else if (effect.project != -1) {
        rules.SetProjectProductionBanned(cities, effect.project, ban);
    }
}
} // namespace

// Linux XP2 RVA 0x23d2820
bool AdjustPlayerBanCityProduction::Initialize(const Arguments& args) {
    building = args.building;
    district = args.district;
    project = args.project;
    ban_district_buildings = args.ban_district_buildings;
    return true;
}

// Linux XP2 RVA 0x23d2920
bool AdjustPlayerBanCityProduction::Apply(city_transfer::CityRules& rules, found_city::Player& cities) const {
    ChangeBan(*this, rules, cities, true);
    return true;
}

// Linux XP2 RVA 0x23d29a0
bool AdjustPlayerBanCityProduction::Remove(city_transfer::CityRules& rules, found_city::Player& cities) const {
    ChangeBan(*this, rules, cities, false);
    return true;
}

// Linux XP2 RVA 0x236c640
bool GrantProductionInCity::Initialize(const Arguments& args) {
    amount = args.amount_q8 >> 8;
    keep_overflow = args.keep_overflow;
    return true;
}

// Linux XP2 RVA 0x236c6f0
bool GrantProductionInCity::Apply(CityBuildQueue& queue, const ProductionRules& rules) const {
    // KeepOverflow is converted to a second whole Q8 input. The fourth argument is always true.
    queue.AddProgress(rules, amount * 256, keep_overflow ? 256 : 0, true);
    return true;
}

// Linux XP2 RVA 0x236c750
bool GrantProductionInCity::Remove(CityBuildQueue&) const {
    return false;
}

// Linux XP2 RVA 0x236c760
bool GrantProductionInCity::SupportsRemove() const {
    return false;
}

} // namespace c6::production_modifiers

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustAdjacentCityRiverBuildingProduction
// XP2 pending 0x2437320
c6::production_modifiers::AdjustAdjacentCityRiverBuildingProduction::~AdjustAdjacentCityRiverBuildingProduction() {
    throw "TODO: reconstruct 0x2437320";
}
// XP2 pending 0x25e2e60
c6::production_modifiers::AdjustAdjacentCityRiverBuildingProduction::AdjustAdjacentCityRiverBuildingProduction() {
    throw "TODO: reconstruct 0x25e2e60";
}
// XP2 pending 0x23cce90
const char * c6::production_modifiers::AdjustAdjacentCityRiverBuildingProduction::GetTypeName() {
    throw "TODO: reconstruct 0x23cce90";
}
// XP2 pending 0x23ccea0
void c6::production_modifiers::AdjustAdjacentCityRiverBuildingProduction::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23ccea0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustAdjacentCityRiverDistrictProduction
// XP2 pending 0x2437340
c6::production_modifiers::AdjustAdjacentCityRiverDistrictProduction::~AdjustAdjacentCityRiverDistrictProduction() {
    throw "TODO: reconstruct 0x2437340";
}
// XP2 pending 0x25e33c0
c6::production_modifiers::AdjustAdjacentCityRiverDistrictProduction::AdjustAdjacentCityRiverDistrictProduction() {
    throw "TODO: reconstruct 0x25e33c0";
}
// XP2 pending 0x23ccf70
const char * c6::production_modifiers::AdjustAdjacentCityRiverDistrictProduction::GetTypeName() {
    throw "TODO: reconstruct 0x23ccf70";
}
// XP2 pending 0x23ccf80
void c6::production_modifiers::AdjustAdjacentCityRiverDistrictProduction::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23ccf80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustAllBuildingProductionModifier
// XP2 pending 0x2435810
c6::production_modifiers::AdjustAllBuildingProductionModifier::~AdjustAllBuildingProductionModifier() {
    throw "TODO: reconstruct 0x2435810";
}
// XP2 pending 0x2573c10
c6::production_modifiers::AdjustAllBuildingProductionModifier::AdjustAllBuildingProductionModifier() {
    throw "TODO: reconstruct 0x2573c10";
}
// XP2 pending 0x23a1690
const char * c6::production_modifiers::AdjustAllBuildingProductionModifier::GetTypeName() {
    throw "TODO: reconstruct 0x23a1690";
}
// XP2 pending 0x23a16a0
void c6::production_modifiers::AdjustAllBuildingProductionModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a16a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustAllDistrictProductionModifier
// XP2 pending 0x2430fb0
c6::production_modifiers::AdjustAllDistrictProductionModifier::~AdjustAllDistrictProductionModifier() {
    throw "TODO: reconstruct 0x2430fb0";
}
// XP2 pending 0x246cb10
c6::production_modifiers::AdjustAllDistrictProductionModifier::AdjustAllDistrictProductionModifier() {
    throw "TODO: reconstruct 0x246cb10";
}
// XP2 pending 0x2344910
const char * c6::production_modifiers::AdjustAllDistrictProductionModifier::GetTypeName() {
    throw "TODO: reconstruct 0x2344910";
}
// XP2 pending 0x2344920
void c6::production_modifiers::AdjustAllDistrictProductionModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2344920";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustAllDistrictsProduction
// XP2 pending 0x2430fd0
c6::production_modifiers::AdjustAllDistrictsProduction::~AdjustAllDistrictsProduction() {
    throw "TODO: reconstruct 0x2430fd0";
}
// XP2 pending 0x246d070
c6::production_modifiers::AdjustAllDistrictsProduction::AdjustAllDistrictsProduction() {
    throw "TODO: reconstruct 0x246d070";
}
// XP2 pending 0x23449f0
const char * c6::production_modifiers::AdjustAllDistrictsProduction::GetTypeName() {
    throw "TODO: reconstruct 0x23449f0";
}
// XP2 pending 0x2344a00
void c6::production_modifiers::AdjustAllDistrictsProduction::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2344a00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustAllProjectsProduction
// XP2 pending 0x2430ff0
c6::production_modifiers::AdjustAllProjectsProduction::~AdjustAllProjectsProduction() {
    throw "TODO: reconstruct 0x2430ff0";
}
// XP2 pending 0x246d5d0
c6::production_modifiers::AdjustAllProjectsProduction::AdjustAllProjectsProduction() {
    throw "TODO: reconstruct 0x246d5d0";
}
// XP2 pending 0x2344c00
const char * c6::production_modifiers::AdjustAllProjectsProduction::GetTypeName() {
    throw "TODO: reconstruct 0x2344c00";
}
// XP2 pending 0x2344c10
void c6::production_modifiers::AdjustAllProjectsProduction::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2344c10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustAllUnitProductionModifier
// XP2 pending 0x2435850
c6::production_modifiers::AdjustAllUnitProductionModifier::~AdjustAllUnitProductionModifier() {
    throw "TODO: reconstruct 0x2435850";
}
// XP2 pending 0x25746d0
c6::production_modifiers::AdjustAllUnitProductionModifier::AdjustAllUnitProductionModifier() {
    throw "TODO: reconstruct 0x25746d0";
}
// XP2 pending 0x23a1960
const char * c6::production_modifiers::AdjustAllUnitProductionModifier::GetTypeName() {
    throw "TODO: reconstruct 0x23a1960";
}
// XP2 pending 0x23a1970
void c6::production_modifiers::AdjustAllUnitProductionModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a1970";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustBuildingProduction
// XP2 pending 0x2431050
c6::production_modifiers::AdjustBuildingProduction::~AdjustBuildingProduction() {
    throw "TODO: reconstruct 0x2431050";
}
// XP2 pending 0x2431080
c6::production_modifiers::AdjustBuildingProduction::~AdjustBuildingProduction() {
    throw "TODO: reconstruct 0x2431080";
}
// XP2 pending 0x246e630
c6::production_modifiers::AdjustBuildingProduction::AdjustBuildingProduction() {
    throw "TODO: reconstruct 0x246e630";
}
// XP2 pending 0x2344f80
const char * c6::production_modifiers::AdjustBuildingProduction::GetTypeName() {
    throw "TODO: reconstruct 0x2344f80";
}
// XP2 pending 0x2344f90
void c6::production_modifiers::AdjustBuildingProduction::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2344f90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityAllMilitaryUnitsProduction
// XP2 pending 0x2431140
c6::production_modifiers::AdjustCityAllMilitaryUnitsProduction::~AdjustCityAllMilitaryUnitsProduction() {
    throw "TODO: reconstruct 0x2431140";
}
// XP2 pending 0x2431170
c6::production_modifiers::AdjustCityAllMilitaryUnitsProduction::~AdjustCityAllMilitaryUnitsProduction() {
    throw "TODO: reconstruct 0x2431170";
}
// XP2 pending 0x2470710
c6::production_modifiers::AdjustCityAllMilitaryUnitsProduction::AdjustCityAllMilitaryUnitsProduction() {
    throw "TODO: reconstruct 0x2470710";
}
// XP2 pending 0x23459d0
const char * c6::production_modifiers::AdjustCityAllMilitaryUnitsProduction::GetTypeName() {
    throw "TODO: reconstruct 0x23459d0";
}
// XP2 pending 0x23459e0
void c6::production_modifiers::AdjustCityAllMilitaryUnitsProduction::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23459e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityCorpsArmyProduction
// XP2 pending 0x2431210
c6::production_modifiers::AdjustCityCorpsArmyProduction::~AdjustCityCorpsArmyProduction() {
    throw "TODO: reconstruct 0x2431210";
}
// XP2 pending 0x2431240
c6::production_modifiers::AdjustCityCorpsArmyProduction::~AdjustCityCorpsArmyProduction() {
    throw "TODO: reconstruct 0x2431240";
}
// XP2 pending 0x2472220
c6::production_modifiers::AdjustCityCorpsArmyProduction::AdjustCityCorpsArmyProduction() {
    throw "TODO: reconstruct 0x2472220";
}
// XP2 pending 0x23463a0
const char * c6::production_modifiers::AdjustCityCorpsArmyProduction::GetTypeName() {
    throw "TODO: reconstruct 0x23463a0";
}
// XP2 pending 0x23463b0
void c6::production_modifiers::AdjustCityCorpsArmyProduction::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23463b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityExtraDistricts
// XP2 pending 0x2431280
c6::production_modifiers::AdjustCityExtraDistricts::~AdjustCityExtraDistricts() {
    throw "TODO: reconstruct 0x2431280";
}
// XP2 pending 0x2472cf0
c6::production_modifiers::AdjustCityExtraDistricts::AdjustCityExtraDistricts() {
    throw "TODO: reconstruct 0x2472cf0";
}
// XP2 pending 0x23468a0
const char * c6::production_modifiers::AdjustCityExtraDistricts::GetTypeName() {
    throw "TODO: reconstruct 0x23468a0";
}
// XP2 pending 0x23468b0
void c6::production_modifiers::AdjustCityExtraDistricts::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23468b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityProductionBuilding
// XP2 pending 0x24313c0
c6::production_modifiers::AdjustCityProductionBuilding::~AdjustCityProductionBuilding() {
    throw "TODO: reconstruct 0x24313c0";
}
// XP2 pending 0x24762e0
c6::production_modifiers::AdjustCityProductionBuilding::AdjustCityProductionBuilding() {
    throw "TODO: reconstruct 0x24762e0";
}
// XP2 pending 0x2347410
const char * c6::production_modifiers::AdjustCityProductionBuilding::GetTypeName() {
    throw "TODO: reconstruct 0x2347410";
}
// XP2 pending 0x23474a0
void c6::production_modifiers::AdjustCityProductionBuilding::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23474a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityProductionDistrict
// XP2 pending 0x24313e0
c6::production_modifiers::AdjustCityProductionDistrict::~AdjustCityProductionDistrict() {
    throw "TODO: reconstruct 0x24313e0";
}
// XP2 pending 0x2476840
c6::production_modifiers::AdjustCityProductionDistrict::AdjustCityProductionDistrict() {
    throw "TODO: reconstruct 0x2476840";
}
// XP2 pending 0x23474f0
const char * c6::production_modifiers::AdjustCityProductionDistrict::GetTypeName() {
    throw "TODO: reconstruct 0x23474f0";
}
// XP2 pending 0x2347500
void c6::production_modifiers::AdjustCityProductionDistrict::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2347500";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityProductionUnit
// XP2 pending 0x2431400
c6::production_modifiers::AdjustCityProductionUnit::~AdjustCityProductionUnit() {
    throw "TODO: reconstruct 0x2431400";
}
// XP2 pending 0x2476da0
c6::production_modifiers::AdjustCityProductionUnit::AdjustCityProductionUnit() {
    throw "TODO: reconstruct 0x2476da0";
}
// XP2 pending 0x23475d0
const char * c6::production_modifiers::AdjustCityProductionUnit::GetTypeName() {
    throw "TODO: reconstruct 0x23475d0";
}
// XP2 pending 0x23475e0
void c6::production_modifiers::AdjustCityProductionUnit::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23475e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityStrategicResourceRequirementModifier
// XP2 pending 0x2437750
c6::production_modifiers::AdjustCityStrategicResourceRequirementModifier::~AdjustCityStrategicResourceRequirementModifier() {
    throw "TODO: reconstruct 0x2437750";
}
// XP2 pending 0x25eda60
c6::production_modifiers::AdjustCityStrategicResourceRequirementModifier::AdjustCityStrategicResourceRequirementModifier() {
    throw "TODO: reconstruct 0x25eda60";
}
// XP2 pending 0x23cf3c0
const char * c6::production_modifiers::AdjustCityStrategicResourceRequirementModifier::GetTypeName() {
    throw "TODO: reconstruct 0x23cf3c0";
}
// XP2 pending 0x23cf3d0
void c6::production_modifiers::AdjustCityStrategicResourceRequirementModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23cf3d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDistrictAdjacentNaturalWonderProduction
// XP2 pending 0x2437850
c6::production_modifiers::AdjustDistrictAdjacentNaturalWonderProduction::~AdjustDistrictAdjacentNaturalWonderProduction() {
    throw "TODO: reconstruct 0x2437850";
}
// XP2 pending 0x25f0560
c6::production_modifiers::AdjustDistrictAdjacentNaturalWonderProduction::AdjustDistrictAdjacentNaturalWonderProduction() {
    throw "TODO: reconstruct 0x25f0560";
}
// XP2 pending 0x23cfcc0
const char * c6::production_modifiers::AdjustDistrictAdjacentNaturalWonderProduction::GetTypeName() {
    throw "TODO: reconstruct 0x23cfcc0";
}
// XP2 pending 0x23cfcd0
void c6::production_modifiers::AdjustDistrictAdjacentNaturalWonderProduction::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23cfcd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDistrictBuildingProduction
// XP2 pending 0x2437890
c6::production_modifiers::AdjustDistrictBuildingProduction::~AdjustDistrictBuildingProduction() {
    throw "TODO: reconstruct 0x2437890";
}
// XP2 pending 0x25f1020
c6::production_modifiers::AdjustDistrictBuildingProduction::AdjustDistrictBuildingProduction() {
    throw "TODO: reconstruct 0x25f1020";
}
// XP2 pending 0x23cff10
const char * c6::production_modifiers::AdjustDistrictBuildingProduction::GetTypeName() {
    throw "TODO: reconstruct 0x23cff10";
}
// XP2 pending 0x23cff20
void c6::production_modifiers::AdjustDistrictBuildingProduction::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23cff20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDistrictPrereq
// XP2 pending 0x24378b0
c6::production_modifiers::AdjustDistrictPrereq::~AdjustDistrictPrereq() {
    throw "TODO: reconstruct 0x24378b0";
}
// XP2 pending 0x25f1580
c6::production_modifiers::AdjustDistrictPrereq::AdjustDistrictPrereq() {
    throw "TODO: reconstruct 0x25f1580";
}
// XP2 pending 0x23d0050
const char * c6::production_modifiers::AdjustDistrictPrereq::GetTypeName() {
    throw "TODO: reconstruct 0x23d0050";
}
// XP2 pending 0x23d0060
void c6::production_modifiers::AdjustDistrictPrereq::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d0060";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDistrictProduction
// XP2 pending 0x2431960
c6::production_modifiers::AdjustDistrictProduction::~AdjustDistrictProduction() {
    throw "TODO: reconstruct 0x2431960";
}
// XP2 pending 0x2483950
c6::production_modifiers::AdjustDistrictProduction::AdjustDistrictProduction() {
    throw "TODO: reconstruct 0x2483950";
}
// XP2 pending 0x234a880
const char * c6::production_modifiers::AdjustDistrictProduction::GetTypeName() {
    throw "TODO: reconstruct 0x234a880";
}
// XP2 pending 0x234a890
void c6::production_modifiers::AdjustDistrictProduction::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x234a890";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustExtraUnitCopy
// XP2 pending 0x2488490
c6::production_modifiers::AdjustExtraUnitCopy::AdjustExtraUnitCopy() {
    throw "TODO: reconstruct 0x2488490";
}
// XP2 pending 0x2431b50
c6::production_modifiers::AdjustExtraUnitCopy::~AdjustExtraUnitCopy() {
    throw "TODO: reconstruct 0x2431b50";
}
// XP2 pending 0x2431b60
c6::production_modifiers::AdjustExtraUnitCopy::~AdjustExtraUnitCopy() {
    throw "TODO: reconstruct 0x2431b60";
}
// XP2 pending 0x234b890
const char * c6::production_modifiers::AdjustExtraUnitCopy::GetTypeName() {
    throw "TODO: reconstruct 0x234b890";
}
// XP2 pending 0x234b8a0
void c6::production_modifiers::AdjustExtraUnitCopy::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x234b8a0";
}
// XP2 pending 0x234baf0
void c6::production_modifiers::AdjustExtraUnitCopy::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    throw "TODO: reconstruct 0x234baf0";
}
// XP2 pending 0x234bb00
bool c6::production_modifiers::AdjustExtraUnitCopy::GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const {
    throw "TODO: reconstruct 0x234bb00";
}
// XP2 pending 0x234bb10
bool c6::production_modifiers::AdjustExtraUnitCopy::GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::__1::string & value) const {
    throw "TODO: reconstruct 0x234bb10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustExtraUnitCopyTag
// XP2 pending 0x2488a10
c6::production_modifiers::AdjustExtraUnitCopyTag::AdjustExtraUnitCopyTag() {
    throw "TODO: reconstruct 0x2488a10";
}
// XP2 pending 0x2431bb0
c6::production_modifiers::AdjustExtraUnitCopyTag::~AdjustExtraUnitCopyTag() {
    throw "TODO: reconstruct 0x2431bb0";
}
// XP2 pending 0x2431bd0
c6::production_modifiers::AdjustExtraUnitCopyTag::~AdjustExtraUnitCopyTag() {
    throw "TODO: reconstruct 0x2431bd0";
}
// XP2 pending 0x234bb20
const char * c6::production_modifiers::AdjustExtraUnitCopyTag::GetTypeName() {
    throw "TODO: reconstruct 0x234bb20";
}
// XP2 pending 0x234bb30
void c6::production_modifiers::AdjustExtraUnitCopyTag::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x234bb30";
}
// XP2 pending 0x234bf40
void c6::production_modifiers::AdjustExtraUnitCopyTag::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    throw "TODO: reconstruct 0x234bf40";
}
// XP2 pending 0x234bf50
bool c6::production_modifiers::AdjustExtraUnitCopyTag::GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const {
    throw "TODO: reconstruct 0x234bf50";
}
// XP2 pending 0x234bf60
bool c6::production_modifiers::AdjustExtraUnitCopyTag::GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::__1::string & value) const {
    throw "TODO: reconstruct 0x234bf60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerBanCityProduction
// XP2 pending 0x2437c80
c6::production_modifiers::AdjustPlayerBanCityProduction::~AdjustPlayerBanCityProduction() {
    throw "TODO: reconstruct 0x2437c80";
}
// XP2 pending 0x25fb430
c6::production_modifiers::AdjustPlayerBanCityProduction::AdjustPlayerBanCityProduction() {
    throw "TODO: reconstruct 0x25fb430";
}
// XP2 pending 0x23d2800
const char * c6::production_modifiers::AdjustPlayerBanCityProduction::GetTypeName() {
    throw "TODO: reconstruct 0x23d2800";
}
// XP2 pending 0x23d2810
void c6::production_modifiers::AdjustPlayerBanCityProduction::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d2810";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerBuffUnitProductionYield
// XP2 pending 0x2437d20
c6::production_modifiers::AdjustPlayerBuffUnitProductionYield::~AdjustPlayerBuffUnitProductionYield() {
    throw "TODO: reconstruct 0x2437d20";
}
// XP2 pending 0x25fcf10
c6::production_modifiers::AdjustPlayerBuffUnitProductionYield::AdjustPlayerBuffUnitProductionYield() {
    throw "TODO: reconstruct 0x25fcf10";
}
// XP2 pending 0x23d2e10
const char * c6::production_modifiers::AdjustPlayerBuffUnitProductionYield::GetTypeName() {
    throw "TODO: reconstruct 0x23d2e10";
}
// XP2 pending 0x23d2e20
void c6::production_modifiers::AdjustPlayerBuffUnitProductionYield::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d2e20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerUnitProjectPercent
// XP2 pending 0x2436390
c6::production_modifiers::AdjustPlayerUnitProjectPercent::~AdjustPlayerUnitProjectPercent() {
    throw "TODO: reconstruct 0x2436390";
}
// XP2 pending 0x2590c50
c6::production_modifiers::AdjustPlayerUnitProjectPercent::AdjustPlayerUnitProjectPercent() {
    throw "TODO: reconstruct 0x2590c50";
}
// XP2 pending 0x23a82e0
const char * c6::production_modifiers::AdjustPlayerUnitProjectPercent::GetTypeName() {
    throw "TODO: reconstruct 0x23a82e0";
}
// XP2 pending 0x23a82f0
void c6::production_modifiers::AdjustPlayerUnitProjectPercent::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a82f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerUnitWonderPercent
// XP2 pending 0x24325f0
c6::production_modifiers::AdjustPlayerUnitWonderPercent::~AdjustPlayerUnitWonderPercent() {
    throw "TODO: reconstruct 0x24325f0";
}
// XP2 pending 0x24a2ce0
c6::production_modifiers::AdjustPlayerUnitWonderPercent::AdjustPlayerUnitWonderPercent() {
    throw "TODO: reconstruct 0x24a2ce0";
}
// XP2 pending 0x2351f60
const char * c6::production_modifiers::AdjustPlayerUnitWonderPercent::GetTypeName() {
    throw "TODO: reconstruct 0x2351f60";
}
// XP2 pending 0x2351f70
void c6::production_modifiers::AdjustPlayerUnitWonderPercent::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2351f70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustProjectProduction
// XP2 pending 0x24363d0
c6::production_modifiers::AdjustProjectProduction::~AdjustProjectProduction() {
    throw "TODO: reconstruct 0x24363d0";
}
// XP2 pending 0x2591750
c6::production_modifiers::AdjustProjectProduction::AdjustProjectProduction() {
    throw "TODO: reconstruct 0x2591750";
}
// XP2 pending 0x23a84d0
const char * c6::production_modifiers::AdjustProjectProduction::GetTypeName() {
    throw "TODO: reconstruct 0x23a84d0";
}
// XP2 pending 0x23a84e0
void c6::production_modifiers::AdjustProjectProduction::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a84e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustRiverDistrictProduction
// XP2 pending 0x2432960
c6::production_modifiers::AdjustRiverDistrictProduction::~AdjustRiverDistrictProduction() {
    throw "TODO: reconstruct 0x2432960";
}
// XP2 pending 0x24aaf20
c6::production_modifiers::AdjustRiverDistrictProduction::AdjustRiverDistrictProduction() {
    throw "TODO: reconstruct 0x24aaf20";
}
// XP2 pending 0x2353ec0
const char * c6::production_modifiers::AdjustRiverDistrictProduction::GetTypeName() {
    throw "TODO: reconstruct 0x2353ec0";
}
// XP2 pending 0x2353ed0
void c6::production_modifiers::AdjustRiverDistrictProduction::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2353ed0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustRiverWonderProduction
// XP2 pending 0x2432980
c6::production_modifiers::AdjustRiverWonderProduction::~AdjustRiverWonderProduction() {
    throw "TODO: reconstruct 0x2432980";
}
// XP2 pending 0x24ab480
c6::production_modifiers::AdjustRiverWonderProduction::AdjustRiverWonderProduction() {
    throw "TODO: reconstruct 0x24ab480";
}
// XP2 pending 0x2353fa0
const char * c6::production_modifiers::AdjustRiverWonderProduction::GetTypeName() {
    throw "TODO: reconstruct 0x2353fa0";
}
// XP2 pending 0x2353fb0
void c6::production_modifiers::AdjustRiverWonderProduction::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2353fb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustSpaceRaceProjectsProduction
// XP2 pending 0x24329a0
c6::production_modifiers::AdjustSpaceRaceProjectsProduction::~AdjustSpaceRaceProjectsProduction() {
    throw "TODO: reconstruct 0x24329a0";
}
// XP2 pending 0x24ab9e0
c6::production_modifiers::AdjustSpaceRaceProjectsProduction::AdjustSpaceRaceProjectsProduction() {
    throw "TODO: reconstruct 0x24ab9e0";
}
// XP2 pending 0x2354080
const char * c6::production_modifiers::AdjustSpaceRaceProjectsProduction::GetTypeName() {
    throw "TODO: reconstruct 0x2354080";
}
// XP2 pending 0x2354090
void c6::production_modifiers::AdjustSpaceRaceProjectsProduction::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2354090";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitDomainProduction
// XP2 pending 0x2432db0
c6::production_modifiers::AdjustUnitDomainProduction::~AdjustUnitDomainProduction() {
    throw "TODO: reconstruct 0x2432db0";
}
// XP2 pending 0x2432de0
c6::production_modifiers::AdjustUnitDomainProduction::~AdjustUnitDomainProduction() {
    throw "TODO: reconstruct 0x2432de0";
}
// XP2 pending 0x24b51f0
c6::production_modifiers::AdjustUnitDomainProduction::AdjustUnitDomainProduction() {
    throw "TODO: reconstruct 0x24b51f0";
}
// XP2 pending 0x2356aa0
const char * c6::production_modifiers::AdjustUnitDomainProduction::GetTypeName() {
    throw "TODO: reconstruct 0x2356aa0";
}
// XP2 pending 0x2356ab0
void c6::production_modifiers::AdjustUnitDomainProduction::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2356ab0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitProduction
// XP2 pending 0x24c59c0
c6::production_modifiers::AdjustUnitProduction::AdjustUnitProduction() {
    throw "TODO: reconstruct 0x24c59c0";
}
// XP2 pending 0x2433520
c6::production_modifiers::AdjustUnitProduction::~AdjustUnitProduction() {
    throw "TODO: reconstruct 0x2433520";
}
// XP2 pending 0x2433550
c6::production_modifiers::AdjustUnitProduction::~AdjustUnitProduction() {
    throw "TODO: reconstruct 0x2433550";
}
// XP2 pending 0x235a210
const char * c6::production_modifiers::AdjustUnitProduction::GetTypeName() {
    throw "TODO: reconstruct 0x235a210";
}
// XP2 pending 0x235a220
void c6::production_modifiers::AdjustUnitProduction::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x235a220";
}
// XP2 pending 0x235a810
void c6::production_modifiers::AdjustUnitProduction::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    throw "TODO: reconstruct 0x235a810";
}
// XP2 pending 0x235a820
bool c6::production_modifiers::AdjustUnitProduction::GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const {
    throw "TODO: reconstruct 0x235a820";
}
// XP2 pending 0x235a830
bool c6::production_modifiers::AdjustUnitProduction::GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::__1::string & value) const {
    throw "TODO: reconstruct 0x235a830";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitTagEraProduction
// XP2 pending 0x2433770
c6::production_modifiers::AdjustUnitTagEraProduction::~AdjustUnitTagEraProduction() {
    throw "TODO: reconstruct 0x2433770";
}
// XP2 pending 0x24337a0
c6::production_modifiers::AdjustUnitTagEraProduction::~AdjustUnitTagEraProduction() {
    throw "TODO: reconstruct 0x24337a0";
}
// XP2 pending 0x24ca5f0
c6::production_modifiers::AdjustUnitTagEraProduction::AdjustUnitTagEraProduction() {
    throw "TODO: reconstruct 0x24ca5f0";
}
// XP2 pending 0x235b940
const char * c6::production_modifiers::AdjustUnitTagEraProduction::GetTypeName() {
    throw "TODO: reconstruct 0x235b940";
}
// XP2 pending 0x235b950
void c6::production_modifiers::AdjustUnitTagEraProduction::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x235b950";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustValidFeaturesDistricts
// XP2 pending 0x2433840
c6::production_modifiers::AdjustValidFeaturesDistricts::~AdjustValidFeaturesDistricts() {
    throw "TODO: reconstruct 0x2433840";
}
// XP2 pending 0x24cc0e0
c6::production_modifiers::AdjustValidFeaturesDistricts::AdjustValidFeaturesDistricts() {
    throw "TODO: reconstruct 0x24cc0e0";
}
// XP2 pending 0x235c260
const char * c6::production_modifiers::AdjustValidFeaturesDistricts::GetTypeName() {
    throw "TODO: reconstruct 0x235c260";
}
// XP2 pending 0x235c270
void c6::production_modifiers::AdjustValidFeaturesDistricts::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x235c270";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustWonderAdjacentNaturalWonderProduction
// XP2 pending 0x24386e0
c6::production_modifiers::AdjustWonderAdjacentNaturalWonderProduction::~AdjustWonderAdjacentNaturalWonderProduction() {
    throw "TODO: reconstruct 0x24386e0";
}
// XP2 pending 0x2615e60
c6::production_modifiers::AdjustWonderAdjacentNaturalWonderProduction::AdjustWonderAdjacentNaturalWonderProduction() {
    throw "TODO: reconstruct 0x2615e60";
}
// XP2 pending 0x23d8860
const char * c6::production_modifiers::AdjustWonderAdjacentNaturalWonderProduction::GetTypeName() {
    throw "TODO: reconstruct 0x23d8860";
}
// XP2 pending 0x23d8870
void c6::production_modifiers::AdjustWonderAdjacentNaturalWonderProduction::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d8870";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustWonderEraProduction
// XP2 pending 0x24338c0
c6::production_modifiers::AdjustWonderEraProduction::~AdjustWonderEraProduction() {
    throw "TODO: reconstruct 0x24338c0";
}
// XP2 pending 0x24cd660
c6::production_modifiers::AdjustWonderEraProduction::AdjustWonderEraProduction() {
    throw "TODO: reconstruct 0x24cd660";
}
// XP2 pending 0x235c700
const char * c6::production_modifiers::AdjustWonderEraProduction::GetTypeName() {
    throw "TODO: reconstruct 0x235c700";
}
// XP2 pending 0x235c710
void c6::production_modifiers::AdjustWonderEraProduction::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x235c710";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustWonderProduction
// XP2 pending 0x24338e0
c6::production_modifiers::AdjustWonderProduction::~AdjustWonderProduction() {
    throw "TODO: reconstruct 0x24338e0";
}
// XP2 pending 0x24cdbc0
c6::production_modifiers::AdjustWonderProduction::AdjustWonderProduction() {
    throw "TODO: reconstruct 0x24cdbc0";
}
// XP2 pending 0x235cbb0
const char * c6::production_modifiers::AdjustWonderProduction::GetTypeName() {
    throw "TODO: reconstruct 0x235cbb0";
}
// XP2 pending 0x235cbc0
void c6::production_modifiers::AdjustWonderProduction::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x235cbc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantCityYieldBuildingCreated
// XP2 pending 0x24343f0
c6::production_modifiers::GrantCityYieldBuildingCreated::~GrantCityYieldBuildingCreated() {
    throw "TODO: reconstruct 0x24343f0";
}
// XP2 pending 0x24e39a0
c6::production_modifiers::GrantCityYieldBuildingCreated::GrantCityYieldBuildingCreated() {
    throw "TODO: reconstruct 0x24e39a0";
}
// XP2 pending 0x2369de0
const char * c6::production_modifiers::GrantCityYieldBuildingCreated::GetTypeName() {
    throw "TODO: reconstruct 0x2369de0";
}
// XP2 pending 0x2369df0
void c6::production_modifiers::GrantCityYieldBuildingCreated::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2369df0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantCityYieldUnitCreated
// XP2 pending 0x2434410
c6::production_modifiers::GrantCityYieldUnitCreated::~GrantCityYieldUnitCreated() {
    throw "TODO: reconstruct 0x2434410";
}
// XP2 pending 0x24e3f00
c6::production_modifiers::GrantCityYieldUnitCreated::GrantCityYieldUnitCreated() {
    throw "TODO: reconstruct 0x24e3f00";
}
// XP2 pending 0x2369f70
const char * c6::production_modifiers::GrantCityYieldUnitCreated::GetTypeName() {
    throw "TODO: reconstruct 0x2369f70";
}
// XP2 pending 0x2369f80
void c6::production_modifiers::GrantCityYieldUnitCreated::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2369f80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantFreeBuilding
// XP2 pending 0x2434450
c6::production_modifiers::GrantFreeBuilding::~GrantFreeBuilding() {
    throw "TODO: reconstruct 0x2434450";
}
// XP2 pending 0x24e49c0
c6::production_modifiers::GrantFreeBuilding::GrantFreeBuilding() {
    throw "TODO: reconstruct 0x24e49c0";
}
// XP2 pending 0x236a150
const char * c6::production_modifiers::GrantFreeBuilding::GetTypeName() {
    throw "TODO: reconstruct 0x236a150";
}
// XP2 pending 0x236a160
void c6::production_modifiers::GrantFreeBuilding::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x236a160";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantFreeBuildingIgnore
// XP2 pending 0x2434470
c6::production_modifiers::GrantFreeBuildingIgnore::~GrantFreeBuildingIgnore() {
    throw "TODO: reconstruct 0x2434470";
}
// XP2 pending 0x24e4f20
c6::production_modifiers::GrantFreeBuildingIgnore::GrantFreeBuildingIgnore() {
    throw "TODO: reconstruct 0x24e4f20";
}
// XP2 pending 0x236a2d0
const char * c6::production_modifiers::GrantFreeBuildingIgnore::GetTypeName() {
    throw "TODO: reconstruct 0x236a2d0";
}
// XP2 pending 0x236a2e0
void c6::production_modifiers::GrantFreeBuildingIgnore::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x236a2e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantFreeCheapestBuilding
// XP2 pending 0x2434490
c6::production_modifiers::GrantFreeCheapestBuilding::~GrantFreeCheapestBuilding() {
    throw "TODO: reconstruct 0x2434490";
}
// XP2 pending 0x24e5480
c6::production_modifiers::GrantFreeCheapestBuilding::GrantFreeCheapestBuilding() {
    throw "TODO: reconstruct 0x24e5480";
}
// XP2 pending 0x236a420
const char * c6::production_modifiers::GrantFreeCheapestBuilding::GetTypeName() {
    throw "TODO: reconstruct 0x236a420";
}
// XP2 pending 0x236a430
void c6::production_modifiers::GrantFreeCheapestBuilding::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x236a430";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantProductionInCity
// XP2 pending 0x2434770
c6::production_modifiers::GrantProductionInCity::~GrantProductionInCity() {
    throw "TODO: reconstruct 0x2434770";
}
// XP2 pending 0x24ec770
c6::production_modifiers::GrantProductionInCity::GrantProductionInCity() {
    throw "TODO: reconstruct 0x24ec770";
}
// XP2 pending 0x236c620
const char * c6::production_modifiers::GrantProductionInCity::GetTypeName() {
    throw "TODO: reconstruct 0x236c620";
}
// XP2 pending 0x236c630
void c6::production_modifiers::GrantProductionInCity::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x236c630";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::PlayerAdjustEnvoysNonSpecialty
// XP2 pending 0x2434b80
c6::production_modifiers::PlayerAdjustEnvoysNonSpecialty::~PlayerAdjustEnvoysNonSpecialty() {
    throw "TODO: reconstruct 0x2434b80";
}
// XP2 pending 0x24f5670
c6::production_modifiers::PlayerAdjustEnvoysNonSpecialty::PlayerAdjustEnvoysNonSpecialty() {
    throw "TODO: reconstruct 0x24f5670";
}
// XP2 pending 0x236fdb0
const char * c6::production_modifiers::PlayerAdjustEnvoysNonSpecialty::GetTypeName() {
    throw "TODO: reconstruct 0x236fdb0";
}
// XP2 pending 0x236fdc0
void c6::production_modifiers::PlayerAdjustEnvoysNonSpecialty::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x236fdc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed
// XP2 pending 0x2434bc0
c6::production_modifiers::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed::~PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed() {
    throw "TODO: reconstruct 0x2434bc0";
}
// XP2 pending 0x24f6120
c6::production_modifiers::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed() {
    throw "TODO: reconstruct 0x24f6120";
}
// XP2 pending 0x236ff90
const char * c6::production_modifiers::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed::GetTypeName() {
    throw "TODO: reconstruct 0x236ff90";
}
// XP2 pending 0x236ffa0
void c6::production_modifiers::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x236ffa0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept
// XP2 pending 0x2434be0
c6::production_modifiers::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept::~PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept() {
    throw "TODO: reconstruct 0x2434be0";
}
// XP2 pending 0x24f6680
c6::production_modifiers::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept() {
    throw "TODO: reconstruct 0x24f6680";
}
// XP2 pending 0x2370010
const char * c6::production_modifiers::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept::GetTypeName() {
    throw "TODO: reconstruct 0x2370010";
}
// XP2 pending 0x2370020
void c6::production_modifiers::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2370020";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::PlayerAdjustSpecificDistrictGrantEnvoys
// XP2 pending 0x2434c20
c6::production_modifiers::PlayerAdjustSpecificDistrictGrantEnvoys::~PlayerAdjustSpecificDistrictGrantEnvoys() {
    throw "TODO: reconstruct 0x2434c20";
}
// XP2 pending 0x24f7130
c6::production_modifiers::PlayerAdjustSpecificDistrictGrantEnvoys::PlayerAdjustSpecificDistrictGrantEnvoys() {
    throw "TODO: reconstruct 0x24f7130";
}
// XP2 pending 0x2370220
const char * c6::production_modifiers::PlayerAdjustSpecificDistrictGrantEnvoys::GetTypeName() {
    throw "TODO: reconstruct 0x2370220";
}
// XP2 pending 0x2370230
void c6::production_modifiers::PlayerAdjustSpecificDistrictGrantEnvoys::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2370230";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass
// XP2 pending 0x2434ca0
c6::production_modifiers::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass::~PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass() {
    throw "TODO: reconstruct 0x2434ca0";
}
// XP2 pending 0x24f86b0
c6::production_modifiers::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass() {
    throw "TODO: reconstruct 0x24f86b0";
}
// XP2 pending 0x23707f0
const char * c6::production_modifiers::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass::GetTypeName() {
    throw "TODO: reconstruct 0x23707f0";
}
// XP2 pending 0x2370800
void c6::production_modifiers::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2370800";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::PlayerDistrictCreateUnit
// XP2 pending 0x2434cc0
c6::production_modifiers::PlayerDistrictCreateUnit::~PlayerDistrictCreateUnit() {
    throw "TODO: reconstruct 0x2434cc0";
}
// XP2 pending 0x24f8c10
c6::production_modifiers::PlayerDistrictCreateUnit::PlayerDistrictCreateUnit() {
    throw "TODO: reconstruct 0x24f8c10";
}
// XP2 pending 0x2370990
const char * c6::production_modifiers::PlayerDistrictCreateUnit::GetTypeName() {
    throw "TODO: reconstruct 0x2370990";
}
// XP2 pending 0x23709a0
void c6::production_modifiers::PlayerDistrictCreateUnit::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23709a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::PlayerDistrictCreateYield
// XP2 pending 0x2434ce0
c6::production_modifiers::PlayerDistrictCreateYield::~PlayerDistrictCreateYield() {
    throw "TODO: reconstruct 0x2434ce0";
}
// XP2 pending 0x24f9160
c6::production_modifiers::PlayerDistrictCreateYield::PlayerDistrictCreateYield() {
    throw "TODO: reconstruct 0x24f9160";
}
// XP2 pending 0x2370b40
const char * c6::production_modifiers::PlayerDistrictCreateYield::GetTypeName() {
    throw "TODO: reconstruct 0x2370b40";
}
// XP2 pending 0x2370b50
void c6::production_modifiers::PlayerDistrictCreateYield::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2370b50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::PlayerUnitBuildDisabled
// XP2 pending 0x2436e10
c6::production_modifiers::PlayerUnitBuildDisabled::~PlayerUnitBuildDisabled() {
    throw "TODO: reconstruct 0x2436e10";
}
// XP2 pending 0x25a24d0
c6::production_modifiers::PlayerUnitBuildDisabled::PlayerUnitBuildDisabled() {
    throw "TODO: reconstruct 0x25a24d0";
}
// XP2 pending 0x23aec80
const char * c6::production_modifiers::PlayerUnitBuildDisabled::GetTypeName() {
    throw "TODO: reconstruct 0x23aec80";
}
// XP2 pending 0x23aec90
void c6::production_modifiers::PlayerUnitBuildDisabled::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23aec90";
}
#endif // XP2 scaffold
