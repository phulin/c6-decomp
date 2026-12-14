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
    /* XP2 assembly
    0x2437320: push   rbx
    0x2437321: mov    rbx,rdi
    0x2437324: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437329: mov    rdi,rbx
    0x243732c: pop    rbx
    0x243732d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2437320";
}
// XP2 pending 0x25e2e60
c6::production_modifiers::AdjustAdjacentCityRiverBuildingProduction::AdjustAdjacentCityRiverBuildingProduction() {
    /* XP2 assembly
    0x25e2e60: push   rbx
    0x25e2e61: mov    rbx,rdi
    0x25e2e64: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x25e2e69: mov    rax,QWORD PTR [rip+0x1531830]        # 3b146a0 <vtable for GameEffects::Effects::AdjustAdjacentCityRiverBuildingProduction+0xbc9c8>
    0x25e2e70: add    rax,0x10
    0x25e2e74: mov    QWORD PTR [rbx],rax
    0x25e2e77: pop    rbx
    0x25e2e78: ret
    */
    throw "TODO: reconstruct 0x25e2e60";
}
// XP2 pending 0x23cce90
const char * c6::production_modifiers::AdjustAdjacentCityRiverBuildingProduction::GetTypeName() {
    /* XP2 assembly
    0x23cce90: lea    rax,[rip+0xad50e4]        # 2ea1f7b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc84b>
    0x23cce97: ret
    */
    throw "TODO: reconstruct 0x23cce90";
}
// XP2 pending 0x23ccea0
void c6::production_modifiers::AdjustAdjacentCityRiverBuildingProduction::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23ccea0: ret
    */
    throw "TODO: reconstruct 0x23ccea0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustAdjacentCityRiverDistrictProduction
// XP2 pending 0x2437340
c6::production_modifiers::AdjustAdjacentCityRiverDistrictProduction::~AdjustAdjacentCityRiverDistrictProduction() {
    /* XP2 assembly
    0x2437340: push   rbx
    0x2437341: mov    rbx,rdi
    0x2437344: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437349: mov    rdi,rbx
    0x243734c: pop    rbx
    0x243734d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2437340";
}
// XP2 pending 0x25e33c0
c6::production_modifiers::AdjustAdjacentCityRiverDistrictProduction::AdjustAdjacentCityRiverDistrictProduction() {
    /* XP2 assembly
    0x25e33c0: push   rbx
    0x25e33c1: mov    rbx,rdi
    0x25e33c4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x25e33c9: mov    rax,QWORD PTR [rip+0x1525dc8]        # 3b09198 <vtable for GameEffects::Effects::AdjustAdjacentCityRiverDistrictProduction+0xb1420>
    0x25e33d0: add    rax,0x10
    0x25e33d4: mov    QWORD PTR [rbx],rax
    0x25e33d7: pop    rbx
    0x25e33d8: ret
    */
    throw "TODO: reconstruct 0x25e33c0";
}
// XP2 pending 0x23ccf70
const char * c6::production_modifiers::AdjustAdjacentCityRiverDistrictProduction::GetTypeName() {
    /* XP2 assembly
    0x23ccf70: lea    rax,[rip+0xad503a]        # 2ea1fb1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc881>
    0x23ccf77: ret
    */
    throw "TODO: reconstruct 0x23ccf70";
}
// XP2 pending 0x23ccf80
void c6::production_modifiers::AdjustAdjacentCityRiverDistrictProduction::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23ccf80: ret
    */
    throw "TODO: reconstruct 0x23ccf80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustAllBuildingProductionModifier
// XP2 pending 0x2435810
c6::production_modifiers::AdjustAllBuildingProductionModifier::~AdjustAllBuildingProductionModifier() {
    /* XP2 assembly
    0x2435810: push   rbx
    0x2435811: mov    rbx,rdi
    0x2435814: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435819: mov    rdi,rbx
    0x243581c: pop    rbx
    0x243581d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435810";
}
// XP2 pending 0x2573c10
c6::production_modifiers::AdjustAllBuildingProductionModifier::AdjustAllBuildingProductionModifier() {
    /* XP2 assembly
    0x2573c10: push   rbx
    0x2573c11: mov    rbx,rdi
    0x2573c14: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2573c19: mov    rax,QWORD PTR [rip+0x15a18a0]        # 3b154c0 <vtable for GameEffects::Effects::AdjustAllBuildingProductionModifier+0xc5648>
    0x2573c20: add    rax,0x10
    0x2573c24: mov    QWORD PTR [rbx],rax
    0x2573c27: pop    rbx
    0x2573c28: ret
    */
    throw "TODO: reconstruct 0x2573c10";
}
// XP2 pending 0x23a1690
const char * c6::production_modifiers::AdjustAllBuildingProductionModifier::GetTypeName() {
    /* XP2 assembly
    0x23a1690: lea    rax,[rip+0xafc625]        # 2e9dcbc <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x858c>
    0x23a1697: ret
    */
    throw "TODO: reconstruct 0x23a1690";
}
// XP2 pending 0x23a16a0
void c6::production_modifiers::AdjustAllBuildingProductionModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a16a0: ret
    */
    throw "TODO: reconstruct 0x23a16a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustAllDistrictProductionModifier
// XP2 pending 0x2430fb0
c6::production_modifiers::AdjustAllDistrictProductionModifier::~AdjustAllDistrictProductionModifier() {
    /* XP2 assembly
    0x2430fb0: push   rbx
    0x2430fb1: mov    rbx,rdi
    0x2430fb4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2430fb9: mov    rdi,rbx
    0x2430fbc: pop    rbx
    0x2430fbd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2430fb0";
}
// XP2 pending 0x246cb10
c6::production_modifiers::AdjustAllDistrictProductionModifier::AdjustAllDistrictProductionModifier() {
    /* XP2 assembly
    0x246cb10: push   rbx
    0x246cb11: mov    rbx,rdi
    0x246cb14: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x246cb19: mov    rax,QWORD PTR [rip+0x16af768]        # 3b1c288 <vtable for GameEffects::Effects::AdjustAllDistrictProductionModifier+0xe21f0>
    0x246cb20: add    rax,0x10
    0x246cb24: mov    QWORD PTR [rbx],rax
    0x246cb27: pop    rbx
    0x246cb28: ret
    */
    throw "TODO: reconstruct 0x246cb10";
}
// XP2 pending 0x2344910
const char * c6::production_modifiers::AdjustAllDistrictProductionModifier::GetTypeName() {
    /* XP2 assembly
    0x2344910: lea    rax,[rip+0xb528bc]        # 2e971d3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1aa3>
    0x2344917: ret
    */
    throw "TODO: reconstruct 0x2344910";
}
// XP2 pending 0x2344920
void c6::production_modifiers::AdjustAllDistrictProductionModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2344920: ret
    */
    throw "TODO: reconstruct 0x2344920";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustAllDistrictsProduction
// XP2 pending 0x2430fd0
c6::production_modifiers::AdjustAllDistrictsProduction::~AdjustAllDistrictsProduction() {
    /* XP2 assembly
    0x2430fd0: push   rbx
    0x2430fd1: mov    rbx,rdi
    0x2430fd4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2430fd9: mov    rdi,rbx
    0x2430fdc: pop    rbx
    0x2430fdd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2430fd0";
}
// XP2 pending 0x246d070
c6::production_modifiers::AdjustAllDistrictsProduction::AdjustAllDistrictsProduction() {
    /* XP2 assembly
    0x246d070: push   rbx
    0x246d071: mov    rbx,rdi
    0x246d074: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x246d079: mov    rax,QWORD PTR [rip+0x16a8230]        # 3b152b0 <vtable for GameEffects::Effects::AdjustAllDistrictsProduction+0xdb178>
    0x246d080: add    rax,0x10
    0x246d084: mov    QWORD PTR [rbx],rax
    0x246d087: pop    rbx
    0x246d088: ret
    */
    throw "TODO: reconstruct 0x246d070";
}
// XP2 pending 0x23449f0
const char * c6::production_modifiers::AdjustAllDistrictsProduction::GetTypeName() {
    /* XP2 assembly
    0x23449f0: lea    rax,[rip+0xacd154]        # 2e11b4b <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x9b>
    0x23449f7: ret
    */
    throw "TODO: reconstruct 0x23449f0";
}
// XP2 pending 0x2344a00
void c6::production_modifiers::AdjustAllDistrictsProduction::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2344a00: ret
    */
    throw "TODO: reconstruct 0x2344a00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustAllProjectsProduction
// XP2 pending 0x2430ff0
c6::production_modifiers::AdjustAllProjectsProduction::~AdjustAllProjectsProduction() {
    /* XP2 assembly
    0x2430ff0: push   rbx
    0x2430ff1: mov    rbx,rdi
    0x2430ff4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2430ff9: mov    rdi,rbx
    0x2430ffc: pop    rbx
    0x2430ffd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2430ff0";
}
// XP2 pending 0x246d5d0
c6::production_modifiers::AdjustAllProjectsProduction::AdjustAllProjectsProduction() {
    /* XP2 assembly
    0x246d5d0: push   rbx
    0x246d5d1: mov    rbx,rdi
    0x246d5d4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x246d5d9: mov    rax,QWORD PTR [rip+0x16a3498]        # 3b10a78 <vtable for GameEffects::Effects::AdjustAllProjectsProduction+0xd68a0>
    0x246d5e0: add    rax,0x10
    0x246d5e4: mov    QWORD PTR [rbx],rax
    0x246d5e7: pop    rbx
    0x246d5e8: ret
    */
    throw "TODO: reconstruct 0x246d5d0";
}
// XP2 pending 0x2344c00
const char * c6::production_modifiers::AdjustAllProjectsProduction::GetTypeName() {
    /* XP2 assembly
    0x2344c00: lea    rax,[rip+0xb52608]        # 2e9720f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1adf>
    0x2344c07: ret
    */
    throw "TODO: reconstruct 0x2344c00";
}
// XP2 pending 0x2344c10
void c6::production_modifiers::AdjustAllProjectsProduction::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2344c10: ret
    */
    throw "TODO: reconstruct 0x2344c10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustAllUnitProductionModifier
// XP2 pending 0x2435850
c6::production_modifiers::AdjustAllUnitProductionModifier::~AdjustAllUnitProductionModifier() {
    /* XP2 assembly
    0x2435850: push   rbx
    0x2435851: mov    rbx,rdi
    0x2435854: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435859: mov    rdi,rbx
    0x243585c: pop    rbx
    0x243585d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435850";
}
// XP2 pending 0x25746d0
c6::production_modifiers::AdjustAllUnitProductionModifier::AdjustAllUnitProductionModifier() {
    /* XP2 assembly
    0x25746d0: push   rbx
    0x25746d1: mov    rbx,rdi
    0x25746d4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x25746d9: mov    rax,QWORD PTR [rip+0x1593a38]        # 3b08118 <vtable for GameEffects::Effects::AdjustAllUnitProductionModifier+0xb8160>
    0x25746e0: add    rax,0x10
    0x25746e4: mov    QWORD PTR [rbx],rax
    0x25746e7: pop    rbx
    0x25746e8: ret
    */
    throw "TODO: reconstruct 0x25746d0";
}
// XP2 pending 0x23a1960
const char * c6::production_modifiers::AdjustAllUnitProductionModifier::GetTypeName() {
    /* XP2 assembly
    0x23a1960: lea    rax,[rip+0xafc3ae]        # 2e9dd15 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x85e5>
    0x23a1967: ret
    */
    throw "TODO: reconstruct 0x23a1960";
}
// XP2 pending 0x23a1970
void c6::production_modifiers::AdjustAllUnitProductionModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a1970: ret
    */
    throw "TODO: reconstruct 0x23a1970";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustBuildingProduction
// XP2 pending 0x2431050
c6::production_modifiers::AdjustBuildingProduction::~AdjustBuildingProduction() {
    /* XP2 assembly
    0x2431050: push   rbx
    0x2431051: mov    rbx,rdi
    0x2431054: mov    rax,QWORD PTR [rip+0x16ee975]        # 3b1f9d0 <vtable for GameEffects::Effects::AdjustBuildingProduction+0xe5618>
    0x243105b: add    rax,0x10
    0x243105f: mov    QWORD PTR [rbx],rax
    0x2431062: lea    rdi,[rbx+0x28]
    0x2431066: call   1fb8cb8 <Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x243106b: lea    rdi,[rbx+0x8]
    0x243106f: call   1fb9150 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2431074: mov    rdi,rbx
    0x2431077: pop    rbx
    0x2431078: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    throw "TODO: reconstruct 0x2431050";
}
// XP2 pending 0x2431080
c6::production_modifiers::AdjustBuildingProduction::~AdjustBuildingProduction() {
    /* XP2 assembly
    0x2431080: push   rbx
    0x2431081: mov    rbx,rdi
    0x2431084: call   1e6ea20 <GameEffects::Effects::AdjustBuildingProduction::~AdjustBuildingProduction()@plt>
    0x2431089: mov    rdi,rbx
    0x243108c: pop    rbx
    0x243108d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2431080";
}
// XP2 pending 0x246e630
c6::production_modifiers::AdjustBuildingProduction::AdjustBuildingProduction() {
    /* XP2 assembly
    0x246e630: push   r15
    0x246e632: push   r14
    0x246e634: push   rbx
    0x246e635: mov    rbx,rdi
    0x246e638: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x246e63d: mov    rax,QWORD PTR [rip+0x16b138c]        # 3b1f9d0 <vtable for GameEffects::Effects::AdjustBuildingProduction+0xe5618>
    0x246e644: add    rax,0x10
    0x246e648: mov    QWORD PTR [rbx],rax
    0x246e64b: lea    r14,[rbx+0x8]
    0x246e64f: mov    rdi,r14
    0x246e652: call   1e32900 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x246e657: lea    rdi,[rbx+0x28]
    0x246e65b: call   1f46780 <Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x246e660: pop    rbx
    0x246e661: pop    r14
    0x246e663: pop    r15
    0x246e665: ret
    0x246e666: mov    r15,rax
    0x246e669: mov    rdi,r14
    0x246e66c: call   1fb9150 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x246e671: jmp    246e676
    0x246e673: mov    r15,rax
    0x246e676: mov    rdi,rbx
    0x246e679: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x246e67e: mov    rdi,r15
    0x246e681: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x246e630";
}
// XP2 pending 0x2344f80
const char * c6::production_modifiers::AdjustBuildingProduction::GetTypeName() {
    /* XP2 assembly
    0x2344f80: lea    rax,[rip+0xaccca7]        # 2e11c2e <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x17e>
    0x2344f87: ret
    */
    throw "TODO: reconstruct 0x2344f80";
}
// XP2 pending 0x2344f90
void c6::production_modifiers::AdjustBuildingProduction::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2344f90: ret
    */
    throw "TODO: reconstruct 0x2344f90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityAllMilitaryUnitsProduction
// XP2 pending 0x2431140
c6::production_modifiers::AdjustCityAllMilitaryUnitsProduction::~AdjustCityAllMilitaryUnitsProduction() {
    /* XP2 assembly
    0x2431140: push   rbx
    0x2431141: mov    rbx,rdi
    0x2431144: mov    rax,QWORD PTR [rip+0x16e06c5]        # 3b11810 <vtable for GameEffects::Effects::AdjustCityAllMilitaryUnitsProduction+0xd7078>
    0x243114b: add    rax,0x10
    0x243114f: mov    QWORD PTR [rbx],rax
    0x2431152: lea    rdi,[rbx+0x18]
    0x2431156: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x243115b: mov    rdi,rbx
    0x243115e: pop    rbx
    0x243115f: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    throw "TODO: reconstruct 0x2431140";
}
// XP2 pending 0x2431170
c6::production_modifiers::AdjustCityAllMilitaryUnitsProduction::~AdjustCityAllMilitaryUnitsProduction() {
    /* XP2 assembly
    0x2431170: push   rbx
    0x2431171: mov    rbx,rdi
    0x2431174: call   1f9d640 <GameEffects::Effects::AdjustCityAllMilitaryUnitsProduction::~AdjustCityAllMilitaryUnitsProduction()@plt>
    0x2431179: mov    rdi,rbx
    0x243117c: pop    rbx
    0x243117d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2431170";
}
// XP2 pending 0x2470710
c6::production_modifiers::AdjustCityAllMilitaryUnitsProduction::AdjustCityAllMilitaryUnitsProduction() {
    /* XP2 assembly
    0x2470710: push   rbx
    0x2470711: mov    rbx,rdi
    0x2470714: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2470719: mov    rax,QWORD PTR [rip+0x16a10f0]        # 3b11810 <vtable for GameEffects::Effects::AdjustCityAllMilitaryUnitsProduction+0xd7078>
    0x2470720: add    rax,0x10
    0x2470724: mov    QWORD PTR [rbx],rax
    0x2470727: xorps  xmm0,xmm0
    0x247072a: movups XMMWORD PTR [rbx+0x18],xmm0
    0x247072e: mov    QWORD PTR [rbx+0x28],0x0
    0x2470736: pop    rbx
    0x2470737: ret
    */
    throw "TODO: reconstruct 0x2470710";
}
// XP2 pending 0x23459d0
const char * c6::production_modifiers::AdjustCityAllMilitaryUnitsProduction::GetTypeName() {
    /* XP2 assembly
    0x23459d0: lea    rax,[rip+0xacc31c]        # 2e11cf3 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x243>
    0x23459d7: ret
    */
    throw "TODO: reconstruct 0x23459d0";
}
// XP2 pending 0x23459e0
void c6::production_modifiers::AdjustCityAllMilitaryUnitsProduction::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23459e0: ret
    */
    throw "TODO: reconstruct 0x23459e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityCorpsArmyProduction
// XP2 pending 0x2431210
c6::production_modifiers::AdjustCityCorpsArmyProduction::~AdjustCityCorpsArmyProduction() {
    /* XP2 assembly
    0x2431210: push   rbx
    0x2431211: mov    rbx,rdi
    0x2431214: mov    rax,QWORD PTR [rip+0x16d8765]        # 3b09980 <vtable for GameEffects::Effects::AdjustCityCorpsArmyProduction+0xceec8>
    0x243121b: add    rax,0x10
    0x243121f: mov    QWORD PTR [rbx],rax
    0x2431222: lea    rdi,[rbx+0x10]
    0x2431226: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x243122b: mov    rdi,rbx
    0x243122e: pop    rbx
    0x243122f: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    throw "TODO: reconstruct 0x2431210";
}
// XP2 pending 0x2431240
c6::production_modifiers::AdjustCityCorpsArmyProduction::~AdjustCityCorpsArmyProduction() {
    /* XP2 assembly
    0x2431240: push   rbx
    0x2431241: mov    rbx,rdi
    0x2431244: call   1f5ecc0 <GameEffects::Effects::AdjustCityCorpsArmyProduction::~AdjustCityCorpsArmyProduction()@plt>
    0x2431249: mov    rdi,rbx
    0x243124c: pop    rbx
    0x243124d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2431240";
}
// XP2 pending 0x2472220
c6::production_modifiers::AdjustCityCorpsArmyProduction::AdjustCityCorpsArmyProduction() {
    /* XP2 assembly
    0x2472220: push   rbx
    0x2472221: mov    rbx,rdi
    0x2472224: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2472229: mov    rax,QWORD PTR [rip+0x1697750]        # 3b09980 <vtable for GameEffects::Effects::AdjustCityCorpsArmyProduction+0xceec8>
    0x2472230: add    rax,0x10
    0x2472234: mov    QWORD PTR [rbx],rax
    0x2472237: xorps  xmm0,xmm0
    0x247223a: movups XMMWORD PTR [rbx+0x10],xmm0
    0x247223e: mov    QWORD PTR [rbx+0x20],0x0
    0x2472246: pop    rbx
    0x2472247: ret
    */
    throw "TODO: reconstruct 0x2472220";
}
// XP2 pending 0x23463a0
const char * c6::production_modifiers::AdjustCityCorpsArmyProduction::GetTypeName() {
    /* XP2 assembly
    0x23463a0: lea    rax,[rip+0xacba3d]        # 2e11de4 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x334>
    0x23463a7: ret
    */
    throw "TODO: reconstruct 0x23463a0";
}
// XP2 pending 0x23463b0
void c6::production_modifiers::AdjustCityCorpsArmyProduction::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23463b0: ret
    */
    throw "TODO: reconstruct 0x23463b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityExtraDistricts
// XP2 pending 0x2431280
c6::production_modifiers::AdjustCityExtraDistricts::~AdjustCityExtraDistricts() {
    /* XP2 assembly
    0x2431280: push   rbx
    0x2431281: mov    rbx,rdi
    0x2431284: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431289: mov    rdi,rbx
    0x243128c: pop    rbx
    0x243128d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2431280";
}
// XP2 pending 0x2472cf0
c6::production_modifiers::AdjustCityExtraDistricts::AdjustCityExtraDistricts() {
    /* XP2 assembly
    0x2472cf0: push   rbx
    0x2472cf1: mov    rbx,rdi
    0x2472cf4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2472cf9: mov    rax,QWORD PTR [rip+0x16ac7e0]        # 3b1f4e0 <vtable for GameEffects::Effects::AdjustCityExtraDistricts+0xe48e8>
    0x2472d00: add    rax,0x10
    0x2472d04: mov    QWORD PTR [rbx],rax
    0x2472d07: pop    rbx
    0x2472d08: ret
    */
    throw "TODO: reconstruct 0x2472cf0";
}
// XP2 pending 0x23468a0
const char * c6::production_modifiers::AdjustCityExtraDistricts::GetTypeName() {
    /* XP2 assembly
    0x23468a0: lea    rax,[rip+0xb50afa]        # 2e973a1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1c71>
    0x23468a7: ret
    */
    throw "TODO: reconstruct 0x23468a0";
}
// XP2 pending 0x23468b0
void c6::production_modifiers::AdjustCityExtraDistricts::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23468b0: ret
    */
    throw "TODO: reconstruct 0x23468b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityProductionBuilding
// XP2 pending 0x24313c0
c6::production_modifiers::AdjustCityProductionBuilding::~AdjustCityProductionBuilding() {
    /* XP2 assembly
    0x24313c0: push   rbx
    0x24313c1: mov    rbx,rdi
    0x24313c4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24313c9: mov    rdi,rbx
    0x24313cc: pop    rbx
    0x24313cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24313c0";
}
// XP2 pending 0x24762e0
c6::production_modifiers::AdjustCityProductionBuilding::AdjustCityProductionBuilding() {
    /* XP2 assembly
    0x24762e0: push   rbx
    0x24762e1: mov    rbx,rdi
    0x24762e4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24762e9: mov    rax,QWORD PTR [rip+0x1698998]        # 3b0ec88 <vtable for GameEffects::Effects::AdjustCityProductionBuilding+0xd3a50>
    0x24762f0: add    rax,0x10
    0x24762f4: mov    QWORD PTR [rbx],rax
    0x24762f7: pop    rbx
    0x24762f8: ret
    */
    throw "TODO: reconstruct 0x24762e0";
}
// XP2 pending 0x2347410
const char * c6::production_modifiers::AdjustCityProductionBuilding::GetTypeName() {
    /* XP2 assembly
    0x2347410: lea    rax,[rip+0xacabc7]        # 2e11fde <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x52e>
    0x2347417: ret
    */
    throw "TODO: reconstruct 0x2347410";
}
// XP2 pending 0x23474a0
void c6::production_modifiers::AdjustCityProductionBuilding::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23474a0: ret
    */
    throw "TODO: reconstruct 0x23474a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityProductionDistrict
// XP2 pending 0x24313e0
c6::production_modifiers::AdjustCityProductionDistrict::~AdjustCityProductionDistrict() {
    /* XP2 assembly
    0x24313e0: push   rbx
    0x24313e1: mov    rbx,rdi
    0x24313e4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24313e9: mov    rdi,rbx
    0x24313ec: pop    rbx
    0x24313ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24313e0";
}
// XP2 pending 0x2476840
c6::production_modifiers::AdjustCityProductionDistrict::AdjustCityProductionDistrict() {
    /* XP2 assembly
    0x2476840: push   rbx
    0x2476841: mov    rbx,rdi
    0x2476844: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2476849: mov    rax,QWORD PTR [rip+0x1695258]        # 3b0baa8 <vtable for GameEffects::Effects::AdjustCityProductionDistrict+0xd07d0>
    0x2476850: add    rax,0x10
    0x2476854: mov    QWORD PTR [rbx],rax
    0x2476857: pop    rbx
    0x2476858: ret
    */
    throw "TODO: reconstruct 0x2476840";
}
// XP2 pending 0x23474f0
const char * c6::production_modifiers::AdjustCityProductionDistrict::GetTypeName() {
    /* XP2 assembly
    0x23474f0: lea    rax,[rip+0xacab0e]        # 2e12005 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x555>
    0x23474f7: ret
    */
    throw "TODO: reconstruct 0x23474f0";
}
// XP2 pending 0x2347500
void c6::production_modifiers::AdjustCityProductionDistrict::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2347500: ret
    */
    throw "TODO: reconstruct 0x2347500";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityProductionUnit
// XP2 pending 0x2431400
c6::production_modifiers::AdjustCityProductionUnit::~AdjustCityProductionUnit() {
    /* XP2 assembly
    0x2431400: push   rbx
    0x2431401: mov    rbx,rdi
    0x2431404: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431409: mov    rdi,rbx
    0x243140c: pop    rbx
    0x243140d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2431400";
}
// XP2 pending 0x2476da0
c6::production_modifiers::AdjustCityProductionUnit::AdjustCityProductionUnit() {
    /* XP2 assembly
    0x2476da0: push   rbx
    0x2476da1: mov    rbx,rdi
    0x2476da4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2476da9: mov    rax,QWORD PTR [rip+0x169a5f0]        # 3b113a0 <vtable for GameEffects::Effects::AdjustCityProductionUnit+0xd6028>
    0x2476db0: add    rax,0x10
    0x2476db4: mov    QWORD PTR [rbx],rax
    0x2476db7: pop    rbx
    0x2476db8: ret
    */
    throw "TODO: reconstruct 0x2476da0";
}
// XP2 pending 0x23475d0
const char * c6::production_modifiers::AdjustCityProductionUnit::GetTypeName() {
    /* XP2 assembly
    0x23475d0: lea    rax,[rip+0xacaa55]        # 2e1202c <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x57c>
    0x23475d7: ret
    */
    throw "TODO: reconstruct 0x23475d0";
}
// XP2 pending 0x23475e0
void c6::production_modifiers::AdjustCityProductionUnit::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23475e0: ret
    */
    throw "TODO: reconstruct 0x23475e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityStrategicResourceRequirementModifier
// XP2 pending 0x2437750
c6::production_modifiers::AdjustCityStrategicResourceRequirementModifier::~AdjustCityStrategicResourceRequirementModifier() {
    /* XP2 assembly
    0x2437750: push   rbx
    0x2437751: mov    rbx,rdi
    0x2437754: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437759: mov    rdi,rbx
    0x243775c: pop    rbx
    0x243775d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2437750";
}
// XP2 pending 0x25eda60
c6::production_modifiers::AdjustCityStrategicResourceRequirementModifier::AdjustCityStrategicResourceRequirementModifier() {
    /* XP2 assembly
    0x25eda60: push   rbx
    0x25eda61: mov    rbx,rdi
    0x25eda64: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x25eda69: mov    rax,QWORD PTR [rip+0x1526f28]        # 3b14998 <vtable for GameEffects::Effects::AdjustCityStrategicResourceRequirementModifier+0xbb8e0>
    0x25eda70: add    rax,0x10
    0x25eda74: mov    QWORD PTR [rbx],rax
    0x25eda77: pop    rbx
    0x25eda78: ret
    */
    throw "TODO: reconstruct 0x25eda60";
}
// XP2 pending 0x23cf3c0
const char * c6::production_modifiers::AdjustCityStrategicResourceRequirementModifier::GetTypeName() {
    /* XP2 assembly
    0x23cf3c0: lea    rax,[rip+0xad300c]        # 2ea23d3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcca3>
    0x23cf3c7: ret
    */
    throw "TODO: reconstruct 0x23cf3c0";
}
// XP2 pending 0x23cf3d0
void c6::production_modifiers::AdjustCityStrategicResourceRequirementModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23cf3d0: push   rbx
    0x23cf3d1: mov    rbx,rdi
    0x23cf3d4: lea    rsi,[rip+0xad3033]        # 2ea240e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xccde>
    0x23cf3db: call   1e9b9a0 <GameEffects::TypeInfo::CommonName(char const*)@plt>
    0x23cf3e0: mov    rdi,rbx
    0x23cf3e3: call   1e7c640 <GameEffects::TypeInfo& GameEffects::TypeInfo::SubjectInterface<GameEffects::IUnitInterface>()@plt>
    0x23cf3e8: lea    rsi,[rip+0xad304e]        # 2ea243d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcd0d>
    0x23cf3ef: mov    rdi,rbx
    0x23cf3f2: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x23cf3f7: lea    rsi,[rip+0xac97b8]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x23cf3fe: mov    rdi,rbx
    0x23cf401: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23cf406: lea    rsi,[rip+0xad3079]        # 2ea2486 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcd56>
    0x23cf40d: mov    rdi,rax
    0x23cf410: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x23cf415: lea    rsi,[rip+0xbb10d0]        # 2f804ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x14c>
    0x23cf41c: mov    rdi,rax
    0x23cf41f: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23cf424: xor    esi,esi
    0x23cf426: mov    rdi,rax
    0x23cf429: pop    rbx
    0x23cf42a: jmp    1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    */
    throw "TODO: reconstruct 0x23cf3d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDistrictAdjacentNaturalWonderProduction
// XP2 pending 0x2437850
c6::production_modifiers::AdjustDistrictAdjacentNaturalWonderProduction::~AdjustDistrictAdjacentNaturalWonderProduction() {
    /* XP2 assembly
    0x2437850: push   rbx
    0x2437851: mov    rbx,rdi
    0x2437854: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437859: mov    rdi,rbx
    0x243785c: pop    rbx
    0x243785d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2437850";
}
// XP2 pending 0x25f0560
c6::production_modifiers::AdjustDistrictAdjacentNaturalWonderProduction::AdjustDistrictAdjacentNaturalWonderProduction() {
    /* XP2 assembly
    0x25f0560: push   rbx
    0x25f0561: mov    rbx,rdi
    0x25f0564: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x25f0569: mov    rax,QWORD PTR [rip+0x1516bc0]        # 3b07130 <vtable for GameEffects::Effects::AdjustDistrictAdjacentNaturalWonderProduction+0xadb88>
    0x25f0570: add    rax,0x10
    0x25f0574: mov    QWORD PTR [rbx],rax
    0x25f0577: pop    rbx
    0x25f0578: ret
    */
    throw "TODO: reconstruct 0x25f0560";
}
// XP2 pending 0x23cfcc0
const char * c6::production_modifiers::AdjustDistrictAdjacentNaturalWonderProduction::GetTypeName() {
    /* XP2 assembly
    0x23cfcc0: lea    rax,[rip+0xad28f1]        # 2ea25b8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xce88>
    0x23cfcc7: ret
    */
    throw "TODO: reconstruct 0x23cfcc0";
}
// XP2 pending 0x23cfcd0
void c6::production_modifiers::AdjustDistrictAdjacentNaturalWonderProduction::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23cfcd0: ret
    */
    throw "TODO: reconstruct 0x23cfcd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDistrictBuildingProduction
// XP2 pending 0x2437890
c6::production_modifiers::AdjustDistrictBuildingProduction::~AdjustDistrictBuildingProduction() {
    /* XP2 assembly
    0x2437890: push   rbx
    0x2437891: mov    rbx,rdi
    0x2437894: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437899: mov    rdi,rbx
    0x243789c: pop    rbx
    0x243789d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2437890";
}
// XP2 pending 0x25f1020
c6::production_modifiers::AdjustDistrictBuildingProduction::AdjustDistrictBuildingProduction() {
    /* XP2 assembly
    0x25f1020: push   rbx
    0x25f1021: mov    rbx,rdi
    0x25f1024: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x25f1029: mov    rax,QWORD PTR [rip+0x1528230]        # 3b19260 <vtable for GameEffects::Effects::AdjustDistrictBuildingProduction+0xbfb78>
    0x25f1030: add    rax,0x10
    0x25f1034: mov    QWORD PTR [rbx],rax
    0x25f1037: pop    rbx
    0x25f1038: ret
    */
    throw "TODO: reconstruct 0x25f1020";
}
// XP2 pending 0x23cff10
const char * c6::production_modifiers::AdjustDistrictBuildingProduction::GetTypeName() {
    /* XP2 assembly
    0x23cff10: lea    rax,[rip+0xad26ff]        # 2ea2616 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcee6>
    0x23cff17: ret
    */
    throw "TODO: reconstruct 0x23cff10";
}
// XP2 pending 0x23cff20
void c6::production_modifiers::AdjustDistrictBuildingProduction::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23cff20: ret
    */
    throw "TODO: reconstruct 0x23cff20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDistrictPrereq
// XP2 pending 0x24378b0
c6::production_modifiers::AdjustDistrictPrereq::~AdjustDistrictPrereq() {
    /* XP2 assembly
    0x24378b0: push   rbx
    0x24378b1: mov    rbx,rdi
    0x24378b4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24378b9: mov    rdi,rbx
    0x24378bc: pop    rbx
    0x24378bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24378b0";
}
// XP2 pending 0x25f1580
c6::production_modifiers::AdjustDistrictPrereq::AdjustDistrictPrereq() {
    /* XP2 assembly
    0x25f1580: push   rbx
    0x25f1581: mov    rbx,rdi
    0x25f1584: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25f1589: mov    rax,QWORD PTR [rip+0x1526160]        # 3b176f0 <vtable for GameEffects::Effects::AdjustDistrictPrereq+0xbdf68>
    0x25f1590: add    rax,0x10
    0x25f1594: mov    QWORD PTR [rbx],rax
    0x25f1597: pop    rbx
    0x25f1598: ret
    */
    throw "TODO: reconstruct 0x25f1580";
}
// XP2 pending 0x23d0050
const char * c6::production_modifiers::AdjustDistrictPrereq::GetTypeName() {
    /* XP2 assembly
    0x23d0050: lea    rax,[rip+0xad25ea]        # 2ea2641 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcf11>
    0x23d0057: ret
    */
    throw "TODO: reconstruct 0x23d0050";
}
// XP2 pending 0x23d0060
void c6::production_modifiers::AdjustDistrictPrereq::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d0060: ret
    */
    throw "TODO: reconstruct 0x23d0060";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDistrictProduction
// XP2 pending 0x2431960
c6::production_modifiers::AdjustDistrictProduction::~AdjustDistrictProduction() {
    /* XP2 assembly
    0x2431960: push   rbx
    0x2431961: mov    rbx,rdi
    0x2431964: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431969: mov    rdi,rbx
    0x243196c: pop    rbx
    0x243196d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2431960";
}
// XP2 pending 0x2483950
c6::production_modifiers::AdjustDistrictProduction::AdjustDistrictProduction() {
    /* XP2 assembly
    0x2483950: push   rbx
    0x2483951: mov    rbx,rdi
    0x2483954: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2483959: mov    rax,QWORD PTR [rip+0x169bd80]        # 3b1f6e0 <vtable for GameEffects::Effects::AdjustDistrictProduction+0xe2c38>
    0x2483960: add    rax,0x10
    0x2483964: mov    QWORD PTR [rbx],rax
    0x2483967: pop    rbx
    0x2483968: ret
    */
    throw "TODO: reconstruct 0x2483950";
}
// XP2 pending 0x234a880
const char * c6::production_modifiers::AdjustDistrictProduction::GetTypeName() {
    /* XP2 assembly
    0x234a880: lea    rax,[rip+0xac7b39]        # 2e123c0 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x910>
    0x234a887: ret
    */
    throw "TODO: reconstruct 0x234a880";
}
// XP2 pending 0x234a890
void c6::production_modifiers::AdjustDistrictProduction::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234a890: ret
    */
    throw "TODO: reconstruct 0x234a890";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustExtraUnitCopy
// XP2 pending 0x2488490
c6::production_modifiers::AdjustExtraUnitCopy::AdjustExtraUnitCopy() {
    /* XP2 assembly
    0x2488490: push   rbx
    0x2488491: mov    rbx,rdi
    0x2488494: call   1efb440 <GameEffects::IModifierEffect::IModifierEffect()@plt>
    0x2488499: mov    rax,QWORD PTR [rip+0x168ac68]        # 3b13108 <vtable for GameEffects::Effects::AdjustExtraUnitCopy+0xd5da0>
    0x24884a0: add    rax,0x10
    0x24884a4: mov    QWORD PTR [rbx],rax
    0x24884a7: pop    rbx
    0x24884a8: ret
    */
    throw "TODO: reconstruct 0x2488490";
}
// XP2 pending 0x2431b50
c6::production_modifiers::AdjustExtraUnitCopy::~AdjustExtraUnitCopy() {
    /* XP2 assembly
    0x2431b50: ret
    */
    throw "TODO: reconstruct 0x2431b50";
}
// XP2 pending 0x2431b60
c6::production_modifiers::AdjustExtraUnitCopy::~AdjustExtraUnitCopy() {
    /* XP2 assembly
    0x2431b60: push   rbx
    0x2431b61: mov    rbx,rdi
    0x2431b64: call   1fb6080 <GameEffects::Effects::AdjustExtraUnitCopy::~AdjustExtraUnitCopy()@plt>
    0x2431b69: mov    rdi,rbx
    0x2431b6c: pop    rbx
    0x2431b6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2431b60";
}
// XP2 pending 0x234b890
const char * c6::production_modifiers::AdjustExtraUnitCopy::GetTypeName() {
    /* XP2 assembly
    0x234b890: lea    rax,[rip+0xac6d8a]        # 2e12621 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xb71>
    0x234b897: ret
    */
    throw "TODO: reconstruct 0x234b890";
}
// XP2 pending 0x234b8a0
void c6::production_modifiers::AdjustExtraUnitCopy::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234b8a0: ret
    */
    throw "TODO: reconstruct 0x234b8a0";
}
// XP2 pending 0x234baf0
void c6::production_modifiers::AdjustExtraUnitCopy::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x234baf0: ret
    */
    throw "TODO: reconstruct 0x234baf0";
}
// XP2 pending 0x234bb00
bool c6::production_modifiers::AdjustExtraUnitCopy::GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const {
    /* XP2 assembly
    0x234bb00: xor    eax,eax
    0x234bb02: ret
    */
    throw "TODO: reconstruct 0x234bb00";
}
// XP2 pending 0x234bb10
bool c6::production_modifiers::AdjustExtraUnitCopy::GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::__1::string & value) const {
    /* XP2 assembly
    0x234bb10: xor    eax,eax
    0x234bb12: ret
    */
    throw "TODO: reconstruct 0x234bb10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustExtraUnitCopyTag
// XP2 pending 0x2488a10
c6::production_modifiers::AdjustExtraUnitCopyTag::AdjustExtraUnitCopyTag() {
    /* XP2 assembly
    0x2488a10: push   rbx
    0x2488a11: mov    rbx,rdi
    0x2488a14: call   1efb440 <GameEffects::IModifierEffect::IModifierEffect()@plt>
    0x2488a19: mov    rax,QWORD PTR [rip+0x1692c20]        # 3b1b640 <vtable for GameEffects::Effects::AdjustExtraUnitCopyTag+0xde248>
    0x2488a20: add    rax,0x10
    0x2488a24: mov    QWORD PTR [rbx],rax
    0x2488a27: xorps  xmm0,xmm0
    0x2488a2a: movups XMMWORD PTR [rbx+0x8],xmm0
    0x2488a2e: mov    QWORD PTR [rbx+0x18],0x0
    0x2488a36: pop    rbx
    0x2488a37: ret
    */
    throw "TODO: reconstruct 0x2488a10";
}
// XP2 pending 0x2431bb0
c6::production_modifiers::AdjustExtraUnitCopyTag::~AdjustExtraUnitCopyTag() {
    /* XP2 assembly
    0x2431bb0: mov    rax,QWORD PTR [rip+0x16e9a89]        # 3b1b640 <vtable for GameEffects::Effects::AdjustExtraUnitCopyTag+0xde248>
    0x2431bb7: add    rax,0x10
    0x2431bbb: mov    QWORD PTR [rdi],rax
    0x2431bbe: add    rdi,0x8
    0x2431bc2: jmp    1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    */
    throw "TODO: reconstruct 0x2431bb0";
}
// XP2 pending 0x2431bd0
c6::production_modifiers::AdjustExtraUnitCopyTag::~AdjustExtraUnitCopyTag() {
    /* XP2 assembly
    0x2431bd0: push   rbx
    0x2431bd1: mov    rbx,rdi
    0x2431bd4: call   1e08660 <GameEffects::Effects::AdjustExtraUnitCopyTag::~AdjustExtraUnitCopyTag()@plt>
    0x2431bd9: mov    rdi,rbx
    0x2431bdc: pop    rbx
    0x2431bdd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2431bd0";
}
// XP2 pending 0x234bb20
const char * c6::production_modifiers::AdjustExtraUnitCopyTag::GetTypeName() {
    /* XP2 assembly
    0x234bb20: lea    rax,[rip+0xb4bffc]        # 2e97b23 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x23f3>
    0x234bb27: ret
    */
    throw "TODO: reconstruct 0x234bb20";
}
// XP2 pending 0x234bb30
void c6::production_modifiers::AdjustExtraUnitCopyTag::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234bb30: ret
    */
    throw "TODO: reconstruct 0x234bb30";
}
// XP2 pending 0x234bf40
void c6::production_modifiers::AdjustExtraUnitCopyTag::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x234bf40: ret
    */
    throw "TODO: reconstruct 0x234bf40";
}
// XP2 pending 0x234bf50
bool c6::production_modifiers::AdjustExtraUnitCopyTag::GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const {
    /* XP2 assembly
    0x234bf50: xor    eax,eax
    0x234bf52: ret
    */
    throw "TODO: reconstruct 0x234bf50";
}
// XP2 pending 0x234bf60
bool c6::production_modifiers::AdjustExtraUnitCopyTag::GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::__1::string & value) const {
    /* XP2 assembly
    0x234bf60: xor    eax,eax
    0x234bf62: ret
    */
    throw "TODO: reconstruct 0x234bf60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerBanCityProduction
// XP2 pending 0x2437c80
c6::production_modifiers::AdjustPlayerBanCityProduction::~AdjustPlayerBanCityProduction() {
    /* XP2 assembly
    0x2437c80: push   rbx
    0x2437c81: mov    rbx,rdi
    0x2437c84: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437c89: mov    rdi,rbx
    0x2437c8c: pop    rbx
    0x2437c8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2437c80";
}
// XP2 pending 0x25fb430
c6::production_modifiers::AdjustPlayerBanCityProduction::AdjustPlayerBanCityProduction() {
    /* XP2 assembly
    0x25fb430: push   rbx
    0x25fb431: mov    rbx,rdi
    0x25fb434: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25fb439: mov    rax,QWORD PTR [rip+0x1514738]        # 3b0fb78 <vtable for GameEffects::Effects::AdjustPlayerBanCityProduction+0xb51d0>
    0x25fb440: add    rax,0x10
    0x25fb444: mov    QWORD PTR [rbx],rax
    0x25fb447: pop    rbx
    0x25fb448: ret
    */
    throw "TODO: reconstruct 0x25fb430";
}
// XP2 pending 0x23d2800
const char * c6::production_modifiers::AdjustPlayerBanCityProduction::GetTypeName() {
    /* XP2 assembly
    0x23d2800: lea    rax,[rip+0xa4003f]        # 2e12846 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xd96>
    0x23d2807: ret
    */
    throw "TODO: reconstruct 0x23d2800";
}
// XP2 pending 0x23d2810
void c6::production_modifiers::AdjustPlayerBanCityProduction::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d2810: ret
    */
    throw "TODO: reconstruct 0x23d2810";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerBuffUnitProductionYield
// XP2 pending 0x2437d20
c6::production_modifiers::AdjustPlayerBuffUnitProductionYield::~AdjustPlayerBuffUnitProductionYield() {
    /* XP2 assembly
    0x2437d20: push   rbx
    0x2437d21: mov    rbx,rdi
    0x2437d24: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437d29: mov    rdi,rbx
    0x2437d2c: pop    rbx
    0x2437d2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2437d20";
}
// XP2 pending 0x25fcf10
c6::production_modifiers::AdjustPlayerBuffUnitProductionYield::AdjustPlayerBuffUnitProductionYield() {
    /* XP2 assembly
    0x25fcf10: push   rbx
    0x25fcf11: mov    rbx,rdi
    0x25fcf14: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25fcf19: mov    rax,QWORD PTR [rip+0x15177e0]        # 3b14700 <vtable for GameEffects::Effects::AdjustPlayerBuffUnitProductionYield+0xb9a38>
    0x25fcf20: add    rax,0x10
    0x25fcf24: mov    QWORD PTR [rbx],rax
    0x25fcf27: pop    rbx
    0x25fcf28: ret
    */
    throw "TODO: reconstruct 0x25fcf10";
}
// XP2 pending 0x23d2e10
const char * c6::production_modifiers::AdjustPlayerBuffUnitProductionYield::GetTypeName() {
    /* XP2 assembly
    0x23d2e10: lea    rax,[rip+0xa3f72d]        # 2e12544 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xa94>
    0x23d2e17: ret
    */
    throw "TODO: reconstruct 0x23d2e10";
}
// XP2 pending 0x23d2e20
void c6::production_modifiers::AdjustPlayerBuffUnitProductionYield::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d2e20: push   rbx
    0x23d2e21: mov    rbx,rdi
    0x23d2e24: lea    rsi,[rip+0xad016c]        # 2ea2f97 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd867>
    0x23d2e2b: call   1e9b9a0 <GameEffects::TypeInfo::CommonName(char const*)@plt>
    0x23d2e30: lea    rsi,[rip+0xad0184]        # 2ea2fbb <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd88b>
    0x23d2e37: mov    rdi,rbx
    0x23d2e3a: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x23d2e3f: lea    rsi,[rip+0xac42ce]        # 2e97114 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x19e4>
    0x23d2e46: mov    rdi,rbx
    0x23d2e49: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23d2e4e: lea    rsi,[rip+0xad00ce]        # 2ea2f23 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd7f3>
    0x23d2e55: mov    rdi,rax
    0x23d2e58: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x23d2e5d: lea    rsi,[rip+0xbacbf9]        # 2f7fa5d <typeinfo name for GameCore::Lua::IGameEffects+0x37d>
    0x23d2e64: mov    rdi,rax
    0x23d2e67: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23d2e6c: lea    rsi,[rip+0xad00f4]        # 2ea2f67 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd837>
    0x23d2e73: mov    rdi,rax
    0x23d2e76: call   1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    0x23d2e7b: lea    rsi,[rip+0xac5d34]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x23d2e82: mov    rdi,rbx
    0x23d2e85: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23d2e8a: lea    rsi,[rip+0xad01a7]        # 2ea3038 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd908>
    0x23d2e91: mov    rdi,rax
    0x23d2e94: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x23d2e99: lea    rsi,[rip+0xbad64c]        # 2f804ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x14c>
    0x23d2ea0: mov    rdi,rax
    0x23d2ea3: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23d2ea8: xor    esi,esi
    0x23d2eaa: mov    rdi,rax
    0x23d2ead: pop    rbx
    0x23d2eae: jmp    1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    */
    throw "TODO: reconstruct 0x23d2e20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerUnitProjectPercent
// XP2 pending 0x2436390
c6::production_modifiers::AdjustPlayerUnitProjectPercent::~AdjustPlayerUnitProjectPercent() {
    /* XP2 assembly
    0x2436390: push   rbx
    0x2436391: mov    rbx,rdi
    0x2436394: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436399: mov    rdi,rbx
    0x243639c: pop    rbx
    0x243639d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2436390";
}
// XP2 pending 0x2590c50
c6::production_modifiers::AdjustPlayerUnitProjectPercent::AdjustPlayerUnitProjectPercent() {
    /* XP2 assembly
    0x2590c50: push   rbx
    0x2590c51: mov    rbx,rdi
    0x2590c54: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2590c59: mov    rax,QWORD PTR [rip+0x1589238]        # 3b19e98 <vtable for GameEffects::Effects::AdjustPlayerUnitProjectPercent+0xc6a80>
    0x2590c60: add    rax,0x10
    0x2590c64: mov    QWORD PTR [rbx],rax
    0x2590c67: pop    rbx
    0x2590c68: ret
    */
    throw "TODO: reconstruct 0x2590c50";
}
// XP2 pending 0x23a82e0
const char * c6::production_modifiers::AdjustPlayerUnitProjectPercent::GetTypeName() {
    /* XP2 assembly
    0x23a82e0: lea    rax,[rip+0xaf69f2]        # 2e9ecd9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x95a9>
    0x23a82e7: ret
    */
    throw "TODO: reconstruct 0x23a82e0";
}
// XP2 pending 0x23a82f0
void c6::production_modifiers::AdjustPlayerUnitProjectPercent::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a82f0: ret
    */
    throw "TODO: reconstruct 0x23a82f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerUnitWonderPercent
// XP2 pending 0x24325f0
c6::production_modifiers::AdjustPlayerUnitWonderPercent::~AdjustPlayerUnitWonderPercent() {
    /* XP2 assembly
    0x24325f0: push   rbx
    0x24325f1: mov    rbx,rdi
    0x24325f4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24325f9: mov    rdi,rbx
    0x24325fc: pop    rbx
    0x24325fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24325f0";
}
// XP2 pending 0x24a2ce0
c6::production_modifiers::AdjustPlayerUnitWonderPercent::AdjustPlayerUnitWonderPercent() {
    /* XP2 assembly
    0x24a2ce0: push   rbx
    0x24a2ce1: mov    rbx,rdi
    0x24a2ce4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24a2ce9: mov    rax,QWORD PTR [rip+0x166ff20]        # 3b12c10 <vtable for GameEffects::Effects::AdjustPlayerUnitWonderPercent+0xd2808>
    0x24a2cf0: add    rax,0x10
    0x24a2cf4: mov    QWORD PTR [rbx],rax
    0x24a2cf7: pop    rbx
    0x24a2cf8: ret
    */
    throw "TODO: reconstruct 0x24a2ce0";
}
// XP2 pending 0x2351f60
const char * c6::production_modifiers::AdjustPlayerUnitWonderPercent::GetTypeName() {
    /* XP2 assembly
    0x2351f60: lea    rax,[rip+0xb46635]        # 2e9859c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2e6c>
    0x2351f67: ret
    */
    throw "TODO: reconstruct 0x2351f60";
}
// XP2 pending 0x2351f70
void c6::production_modifiers::AdjustPlayerUnitWonderPercent::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2351f70: ret
    */
    throw "TODO: reconstruct 0x2351f70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustProjectProduction
// XP2 pending 0x24363d0
c6::production_modifiers::AdjustProjectProduction::~AdjustProjectProduction() {
    /* XP2 assembly
    0x24363d0: push   rbx
    0x24363d1: mov    rbx,rdi
    0x24363d4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24363d9: mov    rdi,rbx
    0x24363dc: pop    rbx
    0x24363dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24363d0";
}
// XP2 pending 0x2591750
c6::production_modifiers::AdjustProjectProduction::AdjustProjectProduction() {
    /* XP2 assembly
    0x2591750: push   rbx
    0x2591751: mov    rbx,rdi
    0x2591754: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2591759: mov    rax,QWORD PTR [rip+0x1576ca0]        # 3b08400 <vtable for GameEffects::Effects::AdjustProjectProduction+0xb4ea8>
    0x2591760: add    rax,0x10
    0x2591764: mov    QWORD PTR [rbx],rax
    0x2591767: pop    rbx
    0x2591768: ret
    */
    throw "TODO: reconstruct 0x2591750";
}
// XP2 pending 0x23a84d0
const char * c6::production_modifiers::AdjustProjectProduction::GetTypeName() {
    /* XP2 assembly
    0x23a84d0: lea    rax,[rip+0xa6a978]        # 2e12e4f <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x139f>
    0x23a84d7: ret
    */
    throw "TODO: reconstruct 0x23a84d0";
}
// XP2 pending 0x23a84e0
void c6::production_modifiers::AdjustProjectProduction::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a84e0: ret
    */
    throw "TODO: reconstruct 0x23a84e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustRiverDistrictProduction
// XP2 pending 0x2432960
c6::production_modifiers::AdjustRiverDistrictProduction::~AdjustRiverDistrictProduction() {
    /* XP2 assembly
    0x2432960: push   rbx
    0x2432961: mov    rbx,rdi
    0x2432964: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432969: mov    rdi,rbx
    0x243296c: pop    rbx
    0x243296d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2432960";
}
// XP2 pending 0x24aaf20
c6::production_modifiers::AdjustRiverDistrictProduction::AdjustRiverDistrictProduction() {
    /* XP2 assembly
    0x24aaf20: push   rbx
    0x24aaf21: mov    rbx,rdi
    0x24aaf24: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24aaf29: mov    rax,QWORD PTR [rip+0x1667368]        # 3b12298 <vtable for GameEffects::Effects::AdjustRiverDistrictProduction+0xd1050>
    0x24aaf30: add    rax,0x10
    0x24aaf34: mov    QWORD PTR [rbx],rax
    0x24aaf37: pop    rbx
    0x24aaf38: ret
    */
    throw "TODO: reconstruct 0x24aaf20";
}
// XP2 pending 0x2353ec0
const char * c6::production_modifiers::AdjustRiverDistrictProduction::GetTypeName() {
    /* XP2 assembly
    0x2353ec0: lea    rax,[rip+0xabf064]        # 2e12f2b <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x147b>
    0x2353ec7: ret
    */
    throw "TODO: reconstruct 0x2353ec0";
}
// XP2 pending 0x2353ed0
void c6::production_modifiers::AdjustRiverDistrictProduction::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2353ed0: ret
    */
    throw "TODO: reconstruct 0x2353ed0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustRiverWonderProduction
// XP2 pending 0x2432980
c6::production_modifiers::AdjustRiverWonderProduction::~AdjustRiverWonderProduction() {
    /* XP2 assembly
    0x2432980: push   rbx
    0x2432981: mov    rbx,rdi
    0x2432984: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432989: mov    rdi,rbx
    0x243298c: pop    rbx
    0x243298d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2432980";
}
// XP2 pending 0x24ab480
c6::production_modifiers::AdjustRiverWonderProduction::AdjustRiverWonderProduction() {
    /* XP2 assembly
    0x24ab480: push   rbx
    0x24ab481: mov    rbx,rdi
    0x24ab484: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24ab489: mov    rax,QWORD PTR [rip+0x1660a48]        # 3b0bed8 <vtable for GameEffects::Effects::AdjustRiverWonderProduction+0xcabf0>
    0x24ab490: add    rax,0x10
    0x24ab494: mov    QWORD PTR [rbx],rax
    0x24ab497: pop    rbx
    0x24ab498: ret
    */
    throw "TODO: reconstruct 0x24ab480";
}
// XP2 pending 0x2353fa0
const char * c6::production_modifiers::AdjustRiverWonderProduction::GetTypeName() {
    /* XP2 assembly
    0x2353fa0: lea    rax,[rip+0xabefac]        # 2e12f53 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x14a3>
    0x2353fa7: ret
    */
    throw "TODO: reconstruct 0x2353fa0";
}
// XP2 pending 0x2353fb0
void c6::production_modifiers::AdjustRiverWonderProduction::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2353fb0: ret
    */
    throw "TODO: reconstruct 0x2353fb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustSpaceRaceProjectsProduction
// XP2 pending 0x24329a0
c6::production_modifiers::AdjustSpaceRaceProjectsProduction::~AdjustSpaceRaceProjectsProduction() {
    /* XP2 assembly
    0x24329a0: push   rbx
    0x24329a1: mov    rbx,rdi
    0x24329a4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24329a9: mov    rdi,rbx
    0x24329ac: pop    rbx
    0x24329ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24329a0";
}
// XP2 pending 0x24ab9e0
c6::production_modifiers::AdjustSpaceRaceProjectsProduction::AdjustSpaceRaceProjectsProduction() {
    /* XP2 assembly
    0x24ab9e0: push   rbx
    0x24ab9e1: mov    rbx,rdi
    0x24ab9e4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24ab9e9: mov    rax,QWORD PTR [rip+0x1666778]        # 3b12168 <vtable for GameEffects::Effects::AdjustSpaceRaceProjectsProduction+0xd0de0>
    0x24ab9f0: add    rax,0x10
    0x24ab9f4: mov    QWORD PTR [rbx],rax
    0x24ab9f7: pop    rbx
    0x24ab9f8: ret
    */
    throw "TODO: reconstruct 0x24ab9e0";
}
// XP2 pending 0x2354080
const char * c6::production_modifiers::AdjustSpaceRaceProjectsProduction::GetTypeName() {
    /* XP2 assembly
    0x2354080: lea    rax,[rip+0xabeef2]        # 2e12f79 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x14c9>
    0x2354087: ret
    */
    throw "TODO: reconstruct 0x2354080";
}
// XP2 pending 0x2354090
void c6::production_modifiers::AdjustSpaceRaceProjectsProduction::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2354090: ret
    */
    throw "TODO: reconstruct 0x2354090";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitDomainProduction
// XP2 pending 0x2432db0
c6::production_modifiers::AdjustUnitDomainProduction::~AdjustUnitDomainProduction() {
    /* XP2 assembly
    0x2432db0: push   rbx
    0x2432db1: mov    rbx,rdi
    0x2432db4: mov    rax,QWORD PTR [rip+0x16d6915]        # 3b096d0 <vtable for GameEffects::Effects::AdjustUnitDomainProduction+0xc71d8>
    0x2432dbb: add    rax,0x10
    0x2432dbf: mov    QWORD PTR [rbx],rax
    0x2432dc2: lea    rdi,[rbx+0x8]
    0x2432dc6: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2432dcb: mov    rdi,rbx
    0x2432dce: pop    rbx
    0x2432dcf: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    throw "TODO: reconstruct 0x2432db0";
}
// XP2 pending 0x2432de0
c6::production_modifiers::AdjustUnitDomainProduction::~AdjustUnitDomainProduction() {
    /* XP2 assembly
    0x2432de0: push   rbx
    0x2432de1: mov    rbx,rdi
    0x2432de4: call   1f8bb40 <GameEffects::Effects::AdjustUnitDomainProduction::~AdjustUnitDomainProduction()@plt>
    0x2432de9: mov    rdi,rbx
    0x2432dec: pop    rbx
    0x2432ded: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2432de0";
}
// XP2 pending 0x24b51f0
c6::production_modifiers::AdjustUnitDomainProduction::AdjustUnitDomainProduction() {
    /* XP2 assembly
    0x24b51f0: push   rbx
    0x24b51f1: mov    rbx,rdi
    0x24b51f4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24b51f9: mov    rax,QWORD PTR [rip+0x16544d0]        # 3b096d0 <vtable for GameEffects::Effects::AdjustUnitDomainProduction+0xc71d8>
    0x24b5200: add    rax,0x10
    0x24b5204: mov    QWORD PTR [rbx],rax
    0x24b5207: xorps  xmm0,xmm0
    0x24b520a: movups XMMWORD PTR [rbx+0x8],xmm0
    0x24b520e: mov    QWORD PTR [rbx+0x18],0x0
    0x24b5216: pop    rbx
    0x24b5217: ret
    */
    throw "TODO: reconstruct 0x24b51f0";
}
// XP2 pending 0x2356aa0
const char * c6::production_modifiers::AdjustUnitDomainProduction::GetTypeName() {
    /* XP2 assembly
    0x2356aa0: lea    rax,[rip+0xabb27d]        # 2e11d24 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x274>
    0x2356aa7: ret
    */
    throw "TODO: reconstruct 0x2356aa0";
}
// XP2 pending 0x2356ab0
void c6::production_modifiers::AdjustUnitDomainProduction::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2356ab0: ret
    */
    throw "TODO: reconstruct 0x2356ab0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitProduction
// XP2 pending 0x24c59c0
c6::production_modifiers::AdjustUnitProduction::AdjustUnitProduction() {
    /* XP2 assembly
    0x24c59c0: push   r14
    0x24c59c2: push   rbx
    0x24c59c3: push   rax
    0x24c59c4: mov    rbx,rdi
    0x24c59c7: call   1efb440 <GameEffects::IModifierEffect::IModifierEffect()@plt>
    0x24c59cc: mov    rax,QWORD PTR [rip+0x16468d5]        # 3b0c2a8 <vtable for GameEffects::Effects::AdjustUnitProduction+0xc7f10>
    0x24c59d3: add    rax,0x10
    0x24c59d7: mov    QWORD PTR [rbx],rax
    0x24c59da: lea    r14,[rbx+0x8]
    0x24c59de: mov    rdi,r14
    0x24c59e1: call   1e66a70 <Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x24c59e6: add    rbx,0x20
    0x24c59ea: mov    rdi,rbx
    0x24c59ed: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x24c59f2: add    rsp,0x8
    0x24c59f6: pop    rbx
    0x24c59f7: pop    r14
    0x24c59f9: ret
    0x24c59fa: mov    rbx,rax
    0x24c59fd: mov    rdi,r14
    0x24c5a00: call   1f66f10 <Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x24c5a05: mov    rdi,rbx
    0x24c5a08: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24c59c0";
}
// XP2 pending 0x2433520
c6::production_modifiers::AdjustUnitProduction::~AdjustUnitProduction() {
    /* XP2 assembly
    0x2433520: push   rbx
    0x2433521: mov    rbx,rdi
    0x2433524: mov    rax,QWORD PTR [rip+0x16d8d7d]        # 3b0c2a8 <vtable for GameEffects::Effects::AdjustUnitProduction+0xc7f10>
    0x243352b: add    rax,0x10
    0x243352f: mov    QWORD PTR [rbx],rax
    0x2433532: lea    rdi,[rbx+0x20]
    0x2433536: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x243353b: add    rbx,0x8
    0x243353f: mov    rdi,rbx
    0x2433542: pop    rbx
    0x2433543: jmp    1f66f10 <Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x2433520";
}
// XP2 pending 0x2433550
c6::production_modifiers::AdjustUnitProduction::~AdjustUnitProduction() {
    /* XP2 assembly
    0x2433550: push   rbx
    0x2433551: mov    rbx,rdi
    0x2433554: call   1ec0030 <GameEffects::Effects::AdjustUnitProduction::~AdjustUnitProduction()@plt>
    0x2433559: mov    rdi,rbx
    0x243355c: pop    rbx
    0x243355d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2433550";
}
// XP2 pending 0x235a210
const char * c6::production_modifiers::AdjustUnitProduction::GetTypeName() {
    /* XP2 assembly
    0x235a210: lea    rax,[rip+0xab9259]        # 2e13470 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x19c0>
    0x235a217: ret
    */
    throw "TODO: reconstruct 0x235a210";
}
// XP2 pending 0x235a220
void c6::production_modifiers::AdjustUnitProduction::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x235a220: ret
    */
    throw "TODO: reconstruct 0x235a220";
}
// XP2 pending 0x235a810
void c6::production_modifiers::AdjustUnitProduction::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x235a810: ret
    */
    throw "TODO: reconstruct 0x235a810";
}
// XP2 pending 0x235a820
bool c6::production_modifiers::AdjustUnitProduction::GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const {
    /* XP2 assembly
    0x235a820: xor    eax,eax
    0x235a822: ret
    */
    throw "TODO: reconstruct 0x235a820";
}
// XP2 pending 0x235a830
bool c6::production_modifiers::AdjustUnitProduction::GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::__1::string & value) const {
    /* XP2 assembly
    0x235a830: xor    eax,eax
    0x235a832: ret
    */
    throw "TODO: reconstruct 0x235a830";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitTagEraProduction
// XP2 pending 0x2433770
c6::production_modifiers::AdjustUnitTagEraProduction::~AdjustUnitTagEraProduction() {
    /* XP2 assembly
    0x2433770: push   rbx
    0x2433771: mov    rbx,rdi
    0x2433774: mov    rax,QWORD PTR [rip+0x16e063d]        # 3b13db8 <vtable for GameEffects::Effects::AdjustUnitTagEraProduction+0xcf170>
    0x243377b: add    rax,0x10
    0x243377f: mov    QWORD PTR [rbx],rax
    0x2433782: lea    rdi,[rbx+0x8]
    0x2433786: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x243378b: mov    rdi,rbx
    0x243378e: pop    rbx
    0x243378f: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    throw "TODO: reconstruct 0x2433770";
}
// XP2 pending 0x24337a0
c6::production_modifiers::AdjustUnitTagEraProduction::~AdjustUnitTagEraProduction() {
    /* XP2 assembly
    0x24337a0: push   rbx
    0x24337a1: mov    rbx,rdi
    0x24337a4: call   1e83830 <GameEffects::Effects::AdjustUnitTagEraProduction::~AdjustUnitTagEraProduction()@plt>
    0x24337a9: mov    rdi,rbx
    0x24337ac: pop    rbx
    0x24337ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24337a0";
}
// XP2 pending 0x24ca5f0
c6::production_modifiers::AdjustUnitTagEraProduction::AdjustUnitTagEraProduction() {
    /* XP2 assembly
    0x24ca5f0: push   rbx
    0x24ca5f1: mov    rbx,rdi
    0x24ca5f4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24ca5f9: mov    rax,QWORD PTR [rip+0x16497b8]        # 3b13db8 <vtable for GameEffects::Effects::AdjustUnitTagEraProduction+0xcf170>
    0x24ca600: add    rax,0x10
    0x24ca604: mov    QWORD PTR [rbx],rax
    0x24ca607: xorps  xmm0,xmm0
    0x24ca60a: movups XMMWORD PTR [rbx+0x8],xmm0
    0x24ca60e: mov    QWORD PTR [rbx+0x18],0x0
    0x24ca616: pop    rbx
    0x24ca617: ret
    */
    throw "TODO: reconstruct 0x24ca5f0";
}
// XP2 pending 0x235b940
const char * c6::production_modifiers::AdjustUnitTagEraProduction::GetTypeName() {
    /* XP2 assembly
    0x235b940: lea    rax,[rip+0xab7a76]        # 2e133bd <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x190d>
    0x235b947: ret
    */
    throw "TODO: reconstruct 0x235b940";
}
// XP2 pending 0x235b950
void c6::production_modifiers::AdjustUnitTagEraProduction::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x235b950: ret
    */
    throw "TODO: reconstruct 0x235b950";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustValidFeaturesDistricts
// XP2 pending 0x2433840
c6::production_modifiers::AdjustValidFeaturesDistricts::~AdjustValidFeaturesDistricts() {
    /* XP2 assembly
    0x2433840: push   rbx
    0x2433841: mov    rbx,rdi
    0x2433844: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2433849: mov    rdi,rbx
    0x243384c: pop    rbx
    0x243384d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2433840";
}
// XP2 pending 0x24cc0e0
c6::production_modifiers::AdjustValidFeaturesDistricts::AdjustValidFeaturesDistricts() {
    /* XP2 assembly
    0x24cc0e0: push   rbx
    0x24cc0e1: mov    rbx,rdi
    0x24cc0e4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24cc0e9: mov    rax,QWORD PTR [rip+0x163fad0]        # 3b0bbc0 <vtable for GameEffects::Effects::AdjustValidFeaturesDistricts+0xc6c58>
    0x24cc0f0: add    rax,0x10
    0x24cc0f4: mov    QWORD PTR [rbx],rax
    0x24cc0f7: pop    rbx
    0x24cc0f8: ret
    */
    throw "TODO: reconstruct 0x24cc0e0";
}
// XP2 pending 0x235c260
const char * c6::production_modifiers::AdjustValidFeaturesDistricts::GetTypeName() {
    /* XP2 assembly
    0x235c260: lea    rax,[rip+0xab72f7]        # 2e1355e <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1aae>
    0x235c267: ret
    */
    throw "TODO: reconstruct 0x235c260";
}
// XP2 pending 0x235c270
void c6::production_modifiers::AdjustValidFeaturesDistricts::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x235c270: ret
    */
    throw "TODO: reconstruct 0x235c270";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustWonderAdjacentNaturalWonderProduction
// XP2 pending 0x24386e0
c6::production_modifiers::AdjustWonderAdjacentNaturalWonderProduction::~AdjustWonderAdjacentNaturalWonderProduction() {
    /* XP2 assembly
    0x24386e0: push   rbx
    0x24386e1: mov    rbx,rdi
    0x24386e4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24386e9: mov    rdi,rbx
    0x24386ec: pop    rbx
    0x24386ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24386e0";
}
// XP2 pending 0x2615e60
c6::production_modifiers::AdjustWonderAdjacentNaturalWonderProduction::AdjustWonderAdjacentNaturalWonderProduction() {
    /* XP2 assembly
    0x2615e60: push   rbx
    0x2615e61: mov    rbx,rdi
    0x2615e64: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2615e69: mov    rax,QWORD PTR [rip+0x14fff68]        # 3b15dd8 <vtable for GameEffects::Effects::AdjustWonderAdjacentNaturalWonderProduction+0xb82c0>
    0x2615e70: add    rax,0x10
    0x2615e74: mov    QWORD PTR [rbx],rax
    0x2615e77: pop    rbx
    0x2615e78: ret
    */
    throw "TODO: reconstruct 0x2615e60";
}
// XP2 pending 0x23d8860
const char * c6::production_modifiers::AdjustWonderAdjacentNaturalWonderProduction::GetTypeName() {
    /* XP2 assembly
    0x23d8860: lea    rax,[rip+0xacb676]        # 2ea3edd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe7ad>
    0x23d8867: ret
    */
    throw "TODO: reconstruct 0x23d8860";
}
// XP2 pending 0x23d8870
void c6::production_modifiers::AdjustWonderAdjacentNaturalWonderProduction::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d8870: ret
    */
    throw "TODO: reconstruct 0x23d8870";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustWonderEraProduction
// XP2 pending 0x24338c0
c6::production_modifiers::AdjustWonderEraProduction::~AdjustWonderEraProduction() {
    /* XP2 assembly
    0x24338c0: push   rbx
    0x24338c1: mov    rbx,rdi
    0x24338c4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24338c9: mov    rdi,rbx
    0x24338cc: pop    rbx
    0x24338cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24338c0";
}
// XP2 pending 0x24cd660
c6::production_modifiers::AdjustWonderEraProduction::AdjustWonderEraProduction() {
    /* XP2 assembly
    0x24cd660: push   rbx
    0x24cd661: mov    rbx,rdi
    0x24cd664: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24cd669: mov    rax,QWORD PTR [rip+0x1643cb8]        # 3b11328 <vtable for GameEffects::Effects::AdjustWonderEraProduction+0xcc140>
    0x24cd670: add    rax,0x10
    0x24cd674: mov    QWORD PTR [rbx],rax
    0x24cd677: pop    rbx
    0x24cd678: ret
    */
    throw "TODO: reconstruct 0x24cd660";
}
// XP2 pending 0x235c700
const char * c6::production_modifiers::AdjustWonderEraProduction::GetTypeName() {
    /* XP2 assembly
    0x235c700: lea    rax,[rip+0xb3cf9d]        # 2e996a4 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3f74>
    0x235c707: ret
    */
    throw "TODO: reconstruct 0x235c700";
}
// XP2 pending 0x235c710
void c6::production_modifiers::AdjustWonderEraProduction::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x235c710: ret
    */
    throw "TODO: reconstruct 0x235c710";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustWonderProduction
// XP2 pending 0x24338e0
c6::production_modifiers::AdjustWonderProduction::~AdjustWonderProduction() {
    /* XP2 assembly
    0x24338e0: push   rbx
    0x24338e1: mov    rbx,rdi
    0x24338e4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24338e9: mov    rdi,rbx
    0x24338ec: pop    rbx
    0x24338ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24338e0";
}
// XP2 pending 0x24cdbc0
c6::production_modifiers::AdjustWonderProduction::AdjustWonderProduction() {
    /* XP2 assembly
    0x24cdbc0: push   rbx
    0x24cdbc1: mov    rbx,rdi
    0x24cdbc4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24cdbc9: mov    rax,QWORD PTR [rip+0x164de78]        # 3b1ba48 <vtable for GameEffects::Effects::AdjustWonderProduction+0xd67c0>
    0x24cdbd0: add    rax,0x10
    0x24cdbd4: mov    QWORD PTR [rbx],rax
    0x24cdbd7: pop    rbx
    0x24cdbd8: ret
    */
    throw "TODO: reconstruct 0x24cdbc0";
}
// XP2 pending 0x235cbb0
const char * c6::production_modifiers::AdjustWonderProduction::GetTypeName() {
    /* XP2 assembly
    0x235cbb0: lea    rax,[rip+0xb3cb1a]        # 2e996d1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3fa1>
    0x235cbb7: ret
    */
    throw "TODO: reconstruct 0x235cbb0";
}
// XP2 pending 0x235cbc0
void c6::production_modifiers::AdjustWonderProduction::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x235cbc0: ret
    */
    throw "TODO: reconstruct 0x235cbc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantCityYieldBuildingCreated
// XP2 pending 0x24343f0
c6::production_modifiers::GrantCityYieldBuildingCreated::~GrantCityYieldBuildingCreated() {
    /* XP2 assembly
    0x24343f0: push   rbx
    0x24343f1: mov    rbx,rdi
    0x24343f4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24343f9: mov    rdi,rbx
    0x24343fc: pop    rbx
    0x24343fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24343f0";
}
// XP2 pending 0x24e39a0
c6::production_modifiers::GrantCityYieldBuildingCreated::GrantCityYieldBuildingCreated() {
    /* XP2 assembly
    0x24e39a0: push   rbx
    0x24e39a1: mov    rbx,rdi
    0x24e39a4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24e39a9: mov    rax,QWORD PTR [rip+0x162d748]        # 3b110f8 <vtable for GameEffects::Effects::GrantCityYieldBuildingCreated+0xc9240>
    0x24e39b0: add    rax,0x10
    0x24e39b4: mov    QWORD PTR [rbx],rax
    0x24e39b7: pop    rbx
    0x24e39b8: ret
    */
    throw "TODO: reconstruct 0x24e39a0";
}
// XP2 pending 0x2369de0
const char * c6::production_modifiers::GrantCityYieldBuildingCreated::GetTypeName() {
    /* XP2 assembly
    0x2369de0: lea    rax,[rip+0xb31042]        # 2e9ae29 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x56f9>
    0x2369de7: ret
    */
    throw "TODO: reconstruct 0x2369de0";
}
// XP2 pending 0x2369df0
void c6::production_modifiers::GrantCityYieldBuildingCreated::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2369df0: ret
    */
    throw "TODO: reconstruct 0x2369df0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantCityYieldUnitCreated
// XP2 pending 0x2434410
c6::production_modifiers::GrantCityYieldUnitCreated::~GrantCityYieldUnitCreated() {
    /* XP2 assembly
    0x2434410: push   rbx
    0x2434411: mov    rbx,rdi
    0x2434414: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434419: mov    rdi,rbx
    0x243441c: pop    rbx
    0x243441d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2434410";
}
// XP2 pending 0x24e3f00
c6::production_modifiers::GrantCityYieldUnitCreated::GrantCityYieldUnitCreated() {
    /* XP2 assembly
    0x24e3f00: push   rbx
    0x24e3f01: mov    rbx,rdi
    0x24e3f04: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24e3f09: mov    rax,QWORD PTR [rip+0x1636008]        # 3b19f18 <vtable for GameEffects::Effects::GrantCityYieldUnitCreated+0xd1fc0>
    0x24e3f10: add    rax,0x10
    0x24e3f14: mov    QWORD PTR [rbx],rax
    0x24e3f17: pop    rbx
    0x24e3f18: ret
    */
    throw "TODO: reconstruct 0x24e3f00";
}
// XP2 pending 0x2369f70
const char * c6::production_modifiers::GrantCityYieldUnitCreated::GetTypeName() {
    /* XP2 assembly
    0x2369f70: lea    rax,[rip+0xaa99e0]        # 2e13957 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1ea7>
    0x2369f77: ret
    */
    throw "TODO: reconstruct 0x2369f70";
}
// XP2 pending 0x2369f80
void c6::production_modifiers::GrantCityYieldUnitCreated::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2369f80: ret
    */
    throw "TODO: reconstruct 0x2369f80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantFreeBuilding
// XP2 pending 0x2434450
c6::production_modifiers::GrantFreeBuilding::~GrantFreeBuilding() {
    /* XP2 assembly
    0x2434450: push   rbx
    0x2434451: mov    rbx,rdi
    0x2434454: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434459: mov    rdi,rbx
    0x243445c: pop    rbx
    0x243445d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2434450";
}
// XP2 pending 0x24e49c0
c6::production_modifiers::GrantFreeBuilding::GrantFreeBuilding() {
    /* XP2 assembly
    0x24e49c0: push   rbx
    0x24e49c1: mov    rbx,rdi
    0x24e49c4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24e49c9: mov    rax,QWORD PTR [rip+0x16367d0]        # 3b1b1a0 <vtable for GameEffects::Effects::GrantFreeBuilding+0xd3108>
    0x24e49d0: add    rax,0x10
    0x24e49d4: mov    QWORD PTR [rbx],rax
    0x24e49d7: pop    rbx
    0x24e49d8: ret
    */
    throw "TODO: reconstruct 0x24e49c0";
}
// XP2 pending 0x236a150
const char * c6::production_modifiers::GrantFreeBuilding::GetTypeName() {
    /* XP2 assembly
    0x236a150: lea    rax,[rip+0xaa97b3]        # 2e1390a <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1e5a>
    0x236a157: ret
    */
    throw "TODO: reconstruct 0x236a150";
}
// XP2 pending 0x236a160
void c6::production_modifiers::GrantFreeBuilding::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236a160: ret
    */
    throw "TODO: reconstruct 0x236a160";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantFreeBuildingIgnore
// XP2 pending 0x2434470
c6::production_modifiers::GrantFreeBuildingIgnore::~GrantFreeBuildingIgnore() {
    /* XP2 assembly
    0x2434470: push   rbx
    0x2434471: mov    rbx,rdi
    0x2434474: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434479: mov    rdi,rbx
    0x243447c: pop    rbx
    0x243447d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2434470";
}
// XP2 pending 0x24e4f20
c6::production_modifiers::GrantFreeBuildingIgnore::GrantFreeBuildingIgnore() {
    /* XP2 assembly
    0x24e4f20: push   rbx
    0x24e4f21: mov    rbx,rdi
    0x24e4f24: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24e4f29: mov    rax,QWORD PTR [rip+0x162d070]        # 3b11fa0 <vtable for GameEffects::Effects::GrantFreeBuildingIgnore+0xc9e68>
    0x24e4f30: add    rax,0x10
    0x24e4f34: mov    QWORD PTR [rbx],rax
    0x24e4f37: pop    rbx
    0x24e4f38: ret
    */
    throw "TODO: reconstruct 0x24e4f20";
}
// XP2 pending 0x236a2d0
const char * c6::production_modifiers::GrantFreeBuildingIgnore::GetTypeName() {
    /* XP2 assembly
    0x236a2d0: lea    rax,[rip+0xb30bbe]        # 2e9ae95 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5765>
    0x236a2d7: ret
    */
    throw "TODO: reconstruct 0x236a2d0";
}
// XP2 pending 0x236a2e0
void c6::production_modifiers::GrantFreeBuildingIgnore::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236a2e0: ret
    */
    throw "TODO: reconstruct 0x236a2e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantFreeCheapestBuilding
// XP2 pending 0x2434490
c6::production_modifiers::GrantFreeCheapestBuilding::~GrantFreeCheapestBuilding() {
    /* XP2 assembly
    0x2434490: push   rbx
    0x2434491: mov    rbx,rdi
    0x2434494: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434499: mov    rdi,rbx
    0x243449c: pop    rbx
    0x243449d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2434490";
}
// XP2 pending 0x24e5480
c6::production_modifiers::GrantFreeCheapestBuilding::GrantFreeCheapestBuilding() {
    /* XP2 assembly
    0x24e5480: push   rbx
    0x24e5481: mov    rbx,rdi
    0x24e5484: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24e5489: mov    rax,QWORD PTR [rip+0x1630eb0]        # 3b16340 <vtable for GameEffects::Effects::GrantFreeCheapestBuilding+0xce168>
    0x24e5490: add    rax,0x10
    0x24e5494: mov    QWORD PTR [rbx],rax
    0x24e5497: pop    rbx
    0x24e5498: ret
    */
    throw "TODO: reconstruct 0x24e5480";
}
// XP2 pending 0x236a420
const char * c6::production_modifiers::GrantFreeCheapestBuilding::GetTypeName() {
    /* XP2 assembly
    0x236a420: lea    rax,[rip+0xb30a93]        # 2e9aeba <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x578a>
    0x236a427: ret
    */
    throw "TODO: reconstruct 0x236a420";
}
// XP2 pending 0x236a430
void c6::production_modifiers::GrantFreeCheapestBuilding::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236a430: ret
    */
    throw "TODO: reconstruct 0x236a430";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantProductionInCity
// XP2 pending 0x2434770
c6::production_modifiers::GrantProductionInCity::~GrantProductionInCity() {
    /* XP2 assembly
    0x2434770: push   rbx
    0x2434771: mov    rbx,rdi
    0x2434774: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434779: mov    rdi,rbx
    0x243477c: pop    rbx
    0x243477d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2434770";
}
// XP2 pending 0x24ec770
c6::production_modifiers::GrantProductionInCity::GrantProductionInCity() {
    /* XP2 assembly
    0x24ec770: push   rbx
    0x24ec771: mov    rbx,rdi
    0x24ec774: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24ec779: mov    rax,QWORD PTR [rip+0x1621598]        # 3b0dd18 <vtable for GameEffects::Effects::GrantProductionInCity+0xc4e70>
    0x24ec780: add    rax,0x10
    0x24ec784: mov    QWORD PTR [rbx],rax
    0x24ec787: pop    rbx
    0x24ec788: ret
    */
    throw "TODO: reconstruct 0x24ec770";
}
// XP2 pending 0x236c620
const char * c6::production_modifiers::GrantProductionInCity::GetTypeName() {
    /* XP2 assembly
    0x236c620: lea    rax,[rip+0xb2eb21]        # 2e9b148 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5a18>
    0x236c627: ret
    */
    throw "TODO: reconstruct 0x236c620";
}
// XP2 pending 0x236c630
void c6::production_modifiers::GrantProductionInCity::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236c630: ret
    */
    throw "TODO: reconstruct 0x236c630";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::PlayerAdjustEnvoysNonSpecialty
// XP2 pending 0x2434b80
c6::production_modifiers::PlayerAdjustEnvoysNonSpecialty::~PlayerAdjustEnvoysNonSpecialty() {
    /* XP2 assembly
    0x2434b80: push   rbx
    0x2434b81: mov    rbx,rdi
    0x2434b84: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434b89: mov    rdi,rbx
    0x2434b8c: pop    rbx
    0x2434b8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2434b80";
}
// XP2 pending 0x24f5670
c6::production_modifiers::PlayerAdjustEnvoysNonSpecialty::PlayerAdjustEnvoysNonSpecialty() {
    /* XP2 assembly
    0x24f5670: push   rbx
    0x24f5671: mov    rbx,rdi
    0x24f5674: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24f5679: mov    rax,QWORD PTR [rip+0x161d928]        # 3b12fa8 <vtable for GameEffects::Effects::PlayerAdjustEnvoysNonSpecialty+0xc90f0>
    0x24f5680: add    rax,0x10
    0x24f5684: mov    QWORD PTR [rbx],rax
    0x24f5687: pop    rbx
    0x24f5688: ret
    */
    throw "TODO: reconstruct 0x24f5670";
}
// XP2 pending 0x236fdb0
const char * c6::production_modifiers::PlayerAdjustEnvoysNonSpecialty::GetTypeName() {
    /* XP2 assembly
    0x236fdb0: lea    rax,[rip+0xb2b76c]        # 2e9b523 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5df3>
    0x236fdb7: ret
    */
    throw "TODO: reconstruct 0x236fdb0";
}
// XP2 pending 0x236fdc0
void c6::production_modifiers::PlayerAdjustEnvoysNonSpecialty::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236fdc0: ret
    */
    throw "TODO: reconstruct 0x236fdc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed
// XP2 pending 0x2434bc0
c6::production_modifiers::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed::~PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed() {
    /* XP2 assembly
    0x2434bc0: push   rbx
    0x2434bc1: mov    rbx,rdi
    0x2434bc4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434bc9: mov    rdi,rbx
    0x2434bcc: pop    rbx
    0x2434bcd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2434bc0";
}
// XP2 pending 0x24f6120
c6::production_modifiers::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed() {
    /* XP2 assembly
    0x24f6120: push   rbx
    0x24f6121: mov    rbx,rdi
    0x24f6124: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24f6129: mov    rax,QWORD PTR [rip+0x1615738]        # 3b0b868 <vtable for GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed+0xc1870>
    0x24f6130: add    rax,0x10
    0x24f6134: mov    QWORD PTR [rbx],rax
    0x24f6137: pop    rbx
    0x24f6138: ret
    */
    throw "TODO: reconstruct 0x24f6120";
}
// XP2 pending 0x236ff90
const char * c6::production_modifiers::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed::GetTypeName() {
    /* XP2 assembly
    0x236ff90: lea    rax,[rip+0xb2b5fa]        # 2e9b591 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5e61>
    0x236ff97: ret
    */
    throw "TODO: reconstruct 0x236ff90";
}
// XP2 pending 0x236ffa0
void c6::production_modifiers::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236ffa0: ret
    */
    throw "TODO: reconstruct 0x236ffa0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept
// XP2 pending 0x2434be0
c6::production_modifiers::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept::~PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept() {
    /* XP2 assembly
    0x2434be0: push   rbx
    0x2434be1: mov    rbx,rdi
    0x2434be4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434be9: mov    rdi,rbx
    0x2434bec: pop    rbx
    0x2434bed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2434be0";
}
// XP2 pending 0x24f6680
c6::production_modifiers::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept() {
    /* XP2 assembly
    0x24f6680: push   rbx
    0x24f6681: mov    rbx,rdi
    0x24f6684: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24f6689: mov    rax,QWORD PTR [rip+0x162ad18]        # 3b213a8 <vtable for GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept+0xd7310>
    0x24f6690: add    rax,0x10
    0x24f6694: mov    QWORD PTR [rbx],rax
    0x24f6697: pop    rbx
    0x24f6698: ret
    */
    throw "TODO: reconstruct 0x24f6680";
}
// XP2 pending 0x2370010
const char * c6::production_modifiers::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept::GetTypeName() {
    /* XP2 assembly
    0x2370010: lea    rax,[rip+0xb2b5c1]        # 2e9b5d8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5ea8>
    0x2370017: ret
    */
    throw "TODO: reconstruct 0x2370010";
}
// XP2 pending 0x2370020
void c6::production_modifiers::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2370020: ret
    */
    throw "TODO: reconstruct 0x2370020";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::PlayerAdjustSpecificDistrictGrantEnvoys
// XP2 pending 0x2434c20
c6::production_modifiers::PlayerAdjustSpecificDistrictGrantEnvoys::~PlayerAdjustSpecificDistrictGrantEnvoys() {
    /* XP2 assembly
    0x2434c20: push   rbx
    0x2434c21: mov    rbx,rdi
    0x2434c24: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434c29: mov    rdi,rbx
    0x2434c2c: pop    rbx
    0x2434c2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2434c20";
}
// XP2 pending 0x24f7130
c6::production_modifiers::PlayerAdjustSpecificDistrictGrantEnvoys::PlayerAdjustSpecificDistrictGrantEnvoys() {
    /* XP2 assembly
    0x24f7130: push   rbx
    0x24f7131: mov    rbx,rdi
    0x24f7134: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24f7139: mov    rax,QWORD PTR [rip+0x16171e0]        # 3b0e320 <vtable for GameEffects::Effects::PlayerAdjustSpecificDistrictGrantEnvoys+0xc4148>
    0x24f7140: add    rax,0x10
    0x24f7144: mov    QWORD PTR [rbx],rax
    0x24f7147: pop    rbx
    0x24f7148: ret
    */
    throw "TODO: reconstruct 0x24f7130";
}
// XP2 pending 0x2370220
const char * c6::production_modifiers::PlayerAdjustSpecificDistrictGrantEnvoys::GetTypeName() {
    /* XP2 assembly
    0x2370220: lea    rax,[rip+0xb2b448]        # 2e9b66f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5f3f>
    0x2370227: ret
    */
    throw "TODO: reconstruct 0x2370220";
}
// XP2 pending 0x2370230
void c6::production_modifiers::PlayerAdjustSpecificDistrictGrantEnvoys::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2370230: ret
    */
    throw "TODO: reconstruct 0x2370230";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass
// XP2 pending 0x2434ca0
c6::production_modifiers::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass::~PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass() {
    /* XP2 assembly
    0x2434ca0: push   rbx
    0x2434ca1: mov    rbx,rdi
    0x2434ca4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434ca9: mov    rdi,rbx
    0x2434cac: pop    rbx
    0x2434cad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2434ca0";
}
// XP2 pending 0x24f86b0
c6::production_modifiers::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass() {
    /* XP2 assembly
    0x24f86b0: push   rbx
    0x24f86b1: mov    rbx,rdi
    0x24f86b4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24f86b9: mov    rax,QWORD PTR [rip+0x161d040]        # 3b15700 <vtable for GameEffects::Effects::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass+0xcb2a8>
    0x24f86c0: add    rax,0x10
    0x24f86c4: mov    QWORD PTR [rbx],rax
    0x24f86c7: pop    rbx
    0x24f86c8: ret
    */
    throw "TODO: reconstruct 0x24f86b0";
}
// XP2 pending 0x23707f0
const char * c6::production_modifiers::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass::GetTypeName() {
    /* XP2 assembly
    0x23707f0: lea    rax,[rip+0xb2af6b]        # 2e9b762 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6032>
    0x23707f7: ret
    */
    throw "TODO: reconstruct 0x23707f0";
}
// XP2 pending 0x2370800
void c6::production_modifiers::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2370800: push   rbx
    0x2370801: mov    rbx,rdi
    0x2370804: lea    rsi,[rip+0xbc037d]        # 2f30b88 <Serialization::CurrentVersion+0x80>
    0x237080b: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x2370810: mov    rdi,rax
    0x2370813: call   1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    0x2370818: lea    rsi,[rip+0xa9a7b7]        # 2e0afd6 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x236>
    0x237081f: mov    rdi,rbx
    0x2370822: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x2370827: mov    rdi,rax
    0x237082a: call   1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    0x237082f: lea    rsi,[rip+0xb2af7a]        # 2e9b7b0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6080>
    0x2370836: mov    rdi,rbx
    0x2370839: pop    rbx
    0x237083a: jmp    1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    */
    throw "TODO: reconstruct 0x2370800";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::PlayerDistrictCreateUnit
// XP2 pending 0x2434cc0
c6::production_modifiers::PlayerDistrictCreateUnit::~PlayerDistrictCreateUnit() {
    /* XP2 assembly
    0x2434cc0: push   rbx
    0x2434cc1: mov    rbx,rdi
    0x2434cc4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434cc9: mov    rdi,rbx
    0x2434ccc: pop    rbx
    0x2434ccd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2434cc0";
}
// XP2 pending 0x24f8c10
c6::production_modifiers::PlayerDistrictCreateUnit::PlayerDistrictCreateUnit() {
    /* XP2 assembly
    0x24f8c10: push   rbx
    0x24f8c11: mov    rbx,rdi
    0x24f8c14: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24f8c19: mov    rax,QWORD PTR [rip+0x160e2c0]        # 3b06ee0 <vtable for GameEffects::Effects::PlayerDistrictCreateUnit+0xbc9e8>
    0x24f8c20: add    rax,0x10
    0x24f8c24: mov    QWORD PTR [rbx],rax
    0x24f8c27: pop    rbx
    0x24f8c28: ret
    */
    throw "TODO: reconstruct 0x24f8c10";
}
// XP2 pending 0x2370990
const char * c6::production_modifiers::PlayerDistrictCreateUnit::GetTypeName() {
    /* XP2 assembly
    0x2370990: lea    rax,[rip+0xb2ae29]        # 2e9b7c0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6090>
    0x2370997: ret
    */
    throw "TODO: reconstruct 0x2370990";
}
// XP2 pending 0x23709a0
void c6::production_modifiers::PlayerDistrictCreateUnit::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23709a0: push   r14
    0x23709a2: push   rbx
    0x23709a3: push   rax
    0x23709a4: mov    rbx,rdi
    0x23709a7: lea    rsi,[rip+0xbc01da]        # 2f30b88 <Serialization::CurrentVersion+0x80>
    0x23709ae: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23709b3: lea    r14,[rip+0xb27d23]        # 2e986dd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2fad>
    0x23709ba: mov    rdi,rax
    0x23709bd: mov    rsi,r14
    0x23709c0: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23709c5: lea    rsi,[rip+0xb2ae1e]        # 2e9b7ea <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x60ba>
    0x23709cc: mov    rdi,rax
    0x23709cf: call   1f41a90 <GameEffects::TypeInfoArgument::DatabaseKind(char const*)@plt>
    0x23709d4: mov    rdi,rax
    0x23709d7: call   1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    0x23709dc: lea    rsi,[rip+0xb99097]        # 2f09a7a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x21a>
    0x23709e3: mov    rdi,rbx
    0x23709e6: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23709eb: mov    rdi,rax
    0x23709ee: mov    rsi,r14
    0x23709f1: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23709f6: lea    rsi,[rip+0xb2a91c]        # 2e9b319 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5be9>
    0x23709fd: mov    rdi,rax
    0x2370a00: call   1f41a90 <GameEffects::TypeInfoArgument::DatabaseKind(char const*)@plt>
    0x2370a05: mov    rdi,rax
    0x2370a08: add    rsp,0x8
    0x2370a0c: pop    rbx
    0x2370a0d: pop    r14
    0x2370a0f: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    throw "TODO: reconstruct 0x23709a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::PlayerDistrictCreateYield
// XP2 pending 0x2434ce0
c6::production_modifiers::PlayerDistrictCreateYield::~PlayerDistrictCreateYield() {
    /* XP2 assembly
    0x2434ce0: push   rbx
    0x2434ce1: mov    rbx,rdi
    0x2434ce4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434ce9: mov    rdi,rbx
    0x2434cec: pop    rbx
    0x2434ced: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2434ce0";
}
// XP2 pending 0x24f9160
c6::production_modifiers::PlayerDistrictCreateYield::PlayerDistrictCreateYield() {
    /* XP2 assembly
    0x24f9160: push   rbx
    0x24f9161: mov    rbx,rdi
    0x24f9164: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24f9169: mov    rax,QWORD PTR [rip+0x161a458]        # 3b135c8 <vtable for GameEffects::Effects::PlayerDistrictCreateYield+0xc9030>
    0x24f9170: add    rax,0x10
    0x24f9174: mov    QWORD PTR [rbx],rax
    0x24f9177: pop    rbx
    0x24f9178: ret
    */
    throw "TODO: reconstruct 0x24f9160";
}
// XP2 pending 0x2370b40
const char * c6::production_modifiers::PlayerDistrictCreateYield::GetTypeName() {
    /* XP2 assembly
    0x2370b40: lea    rax,[rip+0xaa1d94]        # 2e128db <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xe2b>
    0x2370b47: ret
    */
    throw "TODO: reconstruct 0x2370b40";
}
// XP2 pending 0x2370b50
void c6::production_modifiers::PlayerDistrictCreateYield::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2370b50: push   rbx
    0x2370b51: mov    rbx,rdi
    0x2370b54: lea    rsi,[rip+0xb2805b]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x2370b5b: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x2370b60: mov    rdi,rax
    0x2370b63: call   1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    0x2370b68: lea    rsi,[rip+0xb265a5]        # 2e97114 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x19e4>
    0x2370b6f: mov    rdi,rbx
    0x2370b72: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x2370b77: mov    rdi,rax
    0x2370b7a: call   1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    0x2370b7f: lea    rsi,[rip+0xbc0002]        # 2f30b88 <Serialization::CurrentVersion+0x80>
    0x2370b86: mov    rdi,rbx
    0x2370b89: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x2370b8e: lea    rsi,[rip+0xa9a34f]        # 2e0aee4 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x144>
    0x2370b95: mov    rdi,rbx
    0x2370b98: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x2370b9d: lea    rsi,[rip+0xa9a353]        # 2e0aef7 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x157>
    0x2370ba4: mov    rdi,rbx
    0x2370ba7: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x2370bac: lea    rsi,[rip+0xacbc65]        # 2e3c818 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x6bf8>
    0x2370bb3: mov    rdi,rbx
    0x2370bb6: pop    rbx
    0x2370bb7: jmp    1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    */
    throw "TODO: reconstruct 0x2370b50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::PlayerUnitBuildDisabled
// XP2 pending 0x2436e10
c6::production_modifiers::PlayerUnitBuildDisabled::~PlayerUnitBuildDisabled() {
    /* XP2 assembly
    0x2436e10: push   rbx
    0x2436e11: mov    rbx,rdi
    0x2436e14: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436e19: mov    rdi,rbx
    0x2436e1c: pop    rbx
    0x2436e1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2436e10";
}
// XP2 pending 0x25a24d0
c6::production_modifiers::PlayerUnitBuildDisabled::PlayerUnitBuildDisabled() {
    /* XP2 assembly
    0x25a24d0: push   rbx
    0x25a24d1: mov    rbx,rdi
    0x25a24d4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25a24d9: mov    rax,QWORD PTR [rip+0x1575430]        # 3b17910 <vtable for GameEffects::Effects::PlayerUnitBuildDisabled+0xc2338>
    0x25a24e0: add    rax,0x10
    0x25a24e4: mov    QWORD PTR [rbx],rax
    0x25a24e7: pop    rbx
    0x25a24e8: ret
    */
    throw "TODO: reconstruct 0x25a24d0";
}
// XP2 pending 0x23aec80
const char * c6::production_modifiers::PlayerUnitBuildDisabled::GetTypeName() {
    /* XP2 assembly
    0x23aec80: lea    rax,[rip+0xaf08dd]        # 2e9f564 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9e34>
    0x23aec87: ret
    */
    throw "TODO: reconstruct 0x23aec80";
}
// XP2 pending 0x23aec90
void c6::production_modifiers::PlayerUnitBuildDisabled::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23aec90: push   rax
    0x23aec91: lea    rsi,[rip+0xb5ade2]        # 2f09a7a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x21a>
    0x23aec98: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23aec9d: lea    rsi,[rip+0xae9a39]        # 2e986dd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2fad>
    0x23aeca4: mov    rdi,rax
    0x23aeca7: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23aecac: lea    rsi,[rip+0xaec666]        # 2e9b319 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5be9>
    0x23aecb3: mov    rdi,rax
    0x23aecb6: call   1f41a90 <GameEffects::TypeInfoArgument::DatabaseKind(char const*)@plt>
    0x23aecbb: mov    rdi,rax
    0x23aecbe: pop    rax
    0x23aecbf: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    throw "TODO: reconstruct 0x23aec90";
}
#endif // XP2 scaffold
