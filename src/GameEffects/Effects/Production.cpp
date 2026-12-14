#include "GameEffects/Effects/Production.hpp"
#include "GameEffects/Effects/CityOwner.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameEffects/TypeInfo.hpp"

#include "GameCore/City/Transfer.hpp"
#include "GameCore/City/Yields.hpp"
#include "GameCore/Unit/Commands/Production.hpp"
#include "GameCore/City/Training.hpp"
#include "GameCore/City/BuildQueue/Wonders.hpp"

#include <algorithm>
#include <limits>
#include <stdexcept>

namespace Simulation::ProductionModifiers {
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

void ChangeBuildings(GameCore::City::Instance& city, std::span<const GameCore::DistrictTypes> districts,
                     std::span<const GameCore::BuildingTypes> buildings, const int& modifier, bool remove) {
    auto& queue = city.EditBuildQueue();
    const auto& player = Modifiers::CityEffectOwner(city.GetOwner());
    // Construction leaves the scalar untouched. XP2 reads it only for an actual write.
    const auto amount = [&] {
        return remove ? static_cast<int>(0u - static_cast<unsigned>(modifier)) : modifier;
    };
    for (const auto district : districts) {
        if (static_cast<int>(district) == -1) continue;
        for (const auto& row : GameCore::Definitions::GetBuildingDefinitions()) {
            if (row->GetPrereqDistrict() &&
                row->GetPrereqDistrictReference()->GetCollectionIndex() == static_cast<unsigned>(district))
                queue.ChangeBuildingProductionModifier(row->GetCollectionIndex(), amount());
        }
    }
    for (const auto type : buildings) {
        const auto& production = Bound(Bound(player.GetCities()).production);
        const auto index = production.GetBuildBuilding(static_cast<int>(type));
        if (index != -1) queue.ChangeBuildingProductionModifier(index, amount());
    }
}

void ChangeProjects(GameCore::City::BuildQueue& queue, Index amount, bool space_only) {
    const auto definitions = Bound(queue.effects.projects).definitions;
    for (std::size_t i = 0; i < definitions.size(); ++i) {
        const auto& def = definitions[i];
        if (def.present && (!space_only || def.IsSpaceRace()))
            queue.ChangeProjectProductionModifier(static_cast<Index>(i), amount);
    }
}

struct Range {
    const GameCore::Configuration::Game::Instance& config;
    Index first, last;

    Range(const GameCore::Configuration::Game::Instance& config, Index start, Index end) : config(config) {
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

void ChangeEraBuildings(GameCore::City::BuildQueue& queue, const GameCore::Configuration::Game::Instance& config,
    const GameEffects::Effects::AdjustWonderEraProduction& effect, Index amount) {
    const Range eras(config, effect.start_era, effect.end_era);
    const auto definitions = Bound(queue.effects.buildings).definitions;
    for (std::size_t i = 0; i < definitions.size(); ++i) {
        const auto& def = definitions[i];
        if (eras.Contains(def.civic_era) && eras.Contains(def.tech_era) && (!effect.is_wonder || def.rules.wonder))
            queue.ChangeBuildingProductionModifier(static_cast<Index>(i), amount);
    }
}

void ChangeMilitary(GameCore::City::BuildQueue& queue, const GameCore::Configuration::Game::Instance& config,
    const GameEffects::Effects::AdjustCityAllMilitaryUnitsProduction& effect, Index amount) {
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

void ChangeDomain(GameCore::City::BuildQueue& queue, const std::string& domain, Index amount, bool discount) {
    const auto definitions = Bound(queue.effects.units).definitions;
    for (std::size_t i = 0; i < definitions.size(); ++i) {
        if (definitions[i].domain_name != domain) continue;
        if (discount) queue.ChangeCorpsArmiesProductionDiscount(static_cast<Index>(i), amount);
        else queue.ChangeProductionModifier(static_cast<Index>(i), amount);
    }
}

void ChangePromotion(GameCore::City::BuildQueue& queue, const GameCore::Configuration::Game::Instance& config,
    const GameEffects::Effects::AdjustUnitTagEraProduction& effect, Index amount) {
    const auto definitions = Bound(queue.effects.units).definitions;
    for (std::size_t i = 0; i < definitions.size(); ++i) {
        const auto& def = definitions[i];
        if (def.promotion_class != effect.unit_promotion_class) continue;
        if (GetEra(&def, config) == effect.era || effect.era == -1)
            queue.ChangeProductionModifier(static_cast<Index>(i), amount);
    }
}

template<class Target>
bool ChangeUnits(Target& target, const UnitTraining& training, const GameEffects::Effects::AdjustUnitProduction& effect, bool remove) {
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
Index GetEra(const TrainingDefinition* unit, const GameCore::Configuration::Game::Instance& config, bool has_context) {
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

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2344930
bool AdjustAllDistrictProductionModifier::Initialize(const Simulation::ProductionModifiers::Arguments& args) {
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23449b0
bool AdjustAllDistrictProductionModifier::Apply(GameCore::City::BuildQueue& queue) const {
    queue.ChangeDistrictProductionModifier(amount);
    return true;
}

// Linux XP2 RVA 0x23449d0
bool AdjustAllDistrictProductionModifier::Remove(GameCore::City::BuildQueue& queue) const {
    queue.ChangeDistrictProductionModifier(-amount);
    return true;
}

// Linux XP2 RVA 0x2353ee0
bool AdjustRiverDistrictProduction::Initialize(const Simulation::ProductionModifiers::Arguments& args) {
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2353f60
bool AdjustRiverDistrictProduction::Apply(GameCore::City::BuildQueue& queue) const {
    queue.ChangeRiverDistrictProductionModifier(amount);
    return true;
}

// Linux XP2 RVA 0x2353f80
bool AdjustRiverDistrictProduction::Remove(GameCore::City::BuildQueue& queue) const {
    queue.ChangeRiverDistrictProductionModifier(-amount);
    return true;
}

// Linux XP2 RVA 0x2353fc0
bool AdjustRiverWonderProduction::Initialize(const Simulation::ProductionModifiers::Arguments& args) {
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2354040
bool AdjustRiverWonderProduction::Apply(GameCore::City::BuildQueue& queue) const {
    queue.ChangeRiverWonderProductionModifier(amount);
    return true;
}

// Linux XP2 RVA 0x2354060
bool AdjustRiverWonderProduction::Remove(GameCore::City::BuildQueue& queue) const {
    queue.ChangeRiverWonderProductionModifier(-amount);
    return true;
}

// Linux XP2 RVA 0x235cbd0
bool AdjustWonderProduction::Initialize(const Simulation::ProductionModifiers::Arguments& args) {
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x235cc50
bool AdjustWonderProduction::Apply(GameCore::City::BuildQueue& queue) const {
    queue.ChangeWonderProductionModifier(amount);
    return true;
}

// Linux XP2 RVA 0x235cc70
bool AdjustWonderProduction::Remove(GameCore::City::BuildQueue& queue) const {
    queue.ChangeWonderProductionModifier(-amount);
    return true;
}

// Linux XP2 RVA 0x23a1980
bool AdjustAllUnitProductionModifier::Initialize(const Simulation::ProductionModifiers::Arguments& args) {
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23a1a00
bool AdjustAllUnitProductionModifier::Apply(GameCore::City::BuildQueue& queue) const {
    queue.ChangeCityUnitProductionModifier(amount);
    return true;
}

// Linux XP2 RVA 0x23a1a20
bool AdjustAllUnitProductionModifier::Remove(GameCore::City::BuildQueue& queue) const {
    queue.ChangeCityUnitProductionModifier(-amount);
    return true;
}

// Linux XP2 RVA 0x23cceb0
bool AdjustAdjacentCityRiverBuildingProduction::Initialize(const Simulation::ProductionModifiers::Arguments& args) {
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23ccf30
bool AdjustAdjacentCityRiverBuildingProduction::Apply(GameCore::City::BuildQueue& queue) const {
    queue.ChangeAdjacentCityRiverBuildingProductionModifier(amount);
    return true;
}

// Linux XP2 RVA 0x23ccf50
bool AdjustAdjacentCityRiverBuildingProduction::Remove(GameCore::City::BuildQueue& queue) const {
    queue.ChangeAdjacentCityRiverBuildingProductionModifier(-amount);
    return true;
}

// Linux XP2 RVA 0x23ccf90
bool AdjustAdjacentCityRiverDistrictProduction::Initialize(const Simulation::ProductionModifiers::Arguments& args) {
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23cd010
bool AdjustAdjacentCityRiverDistrictProduction::Apply(GameCore::City::BuildQueue& queue) const {
    queue.ChangeAdjacentCityRiverDistrictProductionModifier(amount);
    return true;
}

// Linux XP2 RVA 0x23cd030
bool AdjustAdjacentCityRiverDistrictProduction::Remove(GameCore::City::BuildQueue& queue) const {
    queue.ChangeAdjacentCityRiverDistrictProductionModifier(-amount);
    return true;
}

// Linux XP2 RVA 0x23cf430
bool AdjustCityStrategicResourceRequirementModifier::Initialize(const Simulation::ProductionModifiers::Arguments& args) {
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23cf4b0
bool AdjustCityStrategicResourceRequirementModifier::Apply(GameCore::City::BuildQueue& queue) const {
    queue.ChangeStrategicResourceRequirementModifier(amount);
    return true;
}

// Linux XP2 RVA 0x23cf4d0
bool AdjustCityStrategicResourceRequirementModifier::Remove(GameCore::City::BuildQueue& queue) const {
    queue.ChangeStrategicResourceRequirementModifier(-amount);
    return true;
}

// Linux XP2 RVA 0x23a16b0
bool AdjustAllBuildingProductionModifier::Initialize(const Simulation::ProductionModifiers::Arguments& args) {
    amount = args.amount_q8 >> 8;
    is_wonder = args.is_wonder.value_or(true);
    return true;
}

// Linux XP2 RVA 0x23a1760
bool AdjustAllBuildingProductionModifier::Apply(GameCore::City::BuildQueue& queue) const {
    if (is_wonder) queue.ChangeBuildingProductionModifier(amount);
    else queue.ChangeBuildingNonWonderProductionModifier(amount);
    return true;
}

// Linux XP2 RVA 0x23a1790
bool AdjustAllBuildingProductionModifier::Remove(GameCore::City::BuildQueue& queue) const {
    if (is_wonder) queue.ChangeBuildingProductionModifier(-amount);
    else queue.ChangeBuildingNonWonderProductionModifier(-amount);
    return true;
}

// Linux XP2 RVA 0x2347420
bool AdjustCityProductionBuilding::Initialize(const Simulation::ProductionModifiers::Arguments& args) {
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23474b0
bool AdjustCityProductionBuilding::Apply(Simulation::CityYields* city) const {
    if (city) city->ChangeBuildingProductionBonus(amount);
    return true;
}

// Linux XP2 RVA 0x23474d0
bool AdjustCityProductionBuilding::Remove(Simulation::CityYields* city) const {
    if (city) city->ChangeBuildingProductionBonus(-amount);
    return true;
}

// Linux XP2 RVA 0x2347510
bool AdjustCityProductionDistrict::Initialize(const Simulation::ProductionModifiers::Arguments& args) {
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2347590
bool AdjustCityProductionDistrict::Apply(Simulation::CityYields* city) const {
    if (city) city->ChangeDistrictProductionBonus(amount);
    return true;
}

// Linux XP2 RVA 0x23475b0
bool AdjustCityProductionDistrict::Remove(Simulation::CityYields* city) const {
    if (city) city->ChangeDistrictProductionBonus(-amount);
    return true;
}

// Linux XP2 RVA 0x23475f0
bool AdjustCityProductionUnit::Initialize(const Simulation::ProductionModifiers::Arguments& args) {
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2347670
bool AdjustCityProductionUnit::Apply(Simulation::CityYields* city) const {
    if (city) city->ChangeUnitProductionBonus(amount);
    return true;
}

// Linux XP2 RVA 0x2347690
bool AdjustCityProductionUnit::Remove(Simulation::CityYields* city) const {
    if (city) city->ChangeUnitProductionBonus(-amount);
    return true;
}

// Linux XP2 RVA 0x23cfce0
bool AdjustDistrictAdjacentNaturalWonderProduction::Initialize(const Simulation::ProductionModifiers::Arguments& args) {
    amount = args.amount_q8 >> 8;
    feature = args.feature;
    return true;
}

// Linux XP2 RVA 0x23cfda0
bool AdjustDistrictAdjacentNaturalWonderProduction::Apply(GameCore::City::BuildQueue& queue) const {
    if (feature != -1) queue.ChangeDistrictAdjacentNaturalWonderProductionModifier(amount, feature);
    return true;
}

// Linux XP2 RVA 0x23cfdd0
bool AdjustDistrictAdjacentNaturalWonderProduction::Remove(GameCore::City::BuildQueue& queue) const {
    if (feature != -1) queue.ChangeDistrictAdjacentNaturalWonderProductionModifier(-amount, feature);
    return true;
}

// Linux XP2 RVA 0x23d8880
bool AdjustWonderAdjacentNaturalWonderProduction::Initialize(const Simulation::ProductionModifiers::Arguments& args) {
    amount = args.amount_q8 >> 8;
    feature = args.feature;
    return true;
}

// Linux XP2 RVA 0x23d8940
bool AdjustWonderAdjacentNaturalWonderProduction::Apply(GameCore::City::BuildQueue& queue) const {
    if (feature != -1) queue.ChangeWonderAdjacentNaturalWonderProductionModifier(amount, feature);
    return true;
}

// Linux XP2 RVA 0x23d8970
bool AdjustWonderAdjacentNaturalWonderProduction::Remove(GameCore::City::BuildQueue& queue) const {
    if (feature != -1) queue.ChangeWonderAdjacentNaturalWonderProductionModifier(-amount, feature);
    return true;
}

// Linux XP2 RVA 0x23cff30
bool AdjustDistrictBuildingProduction::Initialize(const Simulation::ProductionModifiers::Arguments& args) {
    district = args.district;
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23cfff0
bool AdjustDistrictBuildingProduction::Apply(GameCore::City::BuildQueue& queue) const {
    if (district != -1) queue.AddDistrictBuildingModifier(district, amount);
    return true;
}

// Linux XP2 RVA 0x23d0020
bool AdjustDistrictBuildingProduction::Remove(GameCore::City::BuildQueue& queue) const {
    if (district != -1) queue.RemoveDistrictBuildingModifier(district, amount);
    return true;
}

// Linux XP2 RVA 0x2344c20
bool AdjustAllProjectsProduction::Initialize(const Simulation::ProductionModifiers::Arguments& args) {
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2344ca0
bool AdjustAllProjectsProduction::Apply(GameCore::City::BuildQueue& queue) const {
    Simulation::ProductionModifiers::ChangeProjects(queue, amount, false);
    return true;
}

// Linux XP2 RVA 0x2344d30
bool AdjustAllProjectsProduction::Remove(GameCore::City::BuildQueue& queue) const {
    Simulation::ProductionModifiers::ChangeProjects(queue, -amount, false);
    return true;
}

// Linux XP2 RVA 0x23540a0
bool AdjustSpaceRaceProjectsProduction::Initialize(const Simulation::ProductionModifiers::Arguments& args) {
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2354120
bool AdjustSpaceRaceProjectsProduction::Apply(GameCore::City::BuildQueue& queue) const {
    Simulation::ProductionModifiers::ChangeProjects(queue, amount, true);
    return true;
}

// Linux XP2 RVA 0x23541b0
bool AdjustSpaceRaceProjectsProduction::Remove(GameCore::City::BuildQueue& queue) const {
    Simulation::ProductionModifiers::ChangeProjects(queue, -amount, true);
    return true;
}

// Linux XP2 RVA 0x23a84f0
bool AdjustProjectProduction::Initialize(const Simulation::ProductionModifiers::Arguments& args) {
    project = args.project;
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23a85b0
bool AdjustProjectProduction::Apply(GameCore::City::BuildQueue& queue) const {
    if (project != -1) queue.ChangeProjectProductionModifier(project, amount);
    return true;
}

// Linux XP2 RVA 0x23a85e0
bool AdjustProjectProduction::Remove(GameCore::City::BuildQueue& queue) const {
    if (project != -1) queue.ChangeProjectProductionModifier(project, -amount);
    return true;
}

// Linux XP2 RVA 0x234a8a0
bool AdjustDistrictProduction::Initialize(const Simulation::ProductionModifiers::Arguments& args) {
    amount = args.amount_q8 >> 8;
    district = args.district;
    return true;
}

// Linux XP2 RVA 0x234a960
bool AdjustDistrictProduction::Apply(GameCore::City::BuildQueue& queue) {
    district = Simulation::ProductionModifiers::Bound(queue.effects.districts).player.GetBuildDistrict(district);
    if (district != -1) queue.ChangeDistrictProductionModifier(district, amount);
    return true;
}

// Linux XP2 RVA 0x234a9c0
bool AdjustDistrictProduction::Remove(GameCore::City::BuildQueue& queue) {
    district = Simulation::ProductionModifiers::Bound(queue.effects.districts).player.GetBuildDistrict(district);
    if (district != -1) queue.ChangeDistrictProductionModifier(district, -amount);
    return true;
}

// Linux XP2 RVA 0x2344a10
bool AdjustAllDistrictsProduction::Initialize(const Simulation::ProductionModifiers::Arguments& args) {
    not_specialty = args.not_specialty;
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2344ac0
bool AdjustAllDistrictsProduction::Apply(GameCore::City::BuildQueue& queue) const {
    const auto definitions = Simulation::ProductionModifiers::Bound(queue.effects.districts).player.definitions;
    for (std::size_t i = 0; i < definitions.size(); ++i) {
        const auto& def = definitions[i];
        if (def.present && (!not_specialty || !def.requires_population))
            queue.ChangeDistrictProductionModifier(static_cast<Simulation::ProductionModifiers::Index>(i), amount);
    }
    return true;
}

// Linux XP2 RVA 0x2344b60
bool AdjustAllDistrictsProduction::Remove(GameCore::City::BuildQueue& queue) const {
    const auto definitions = Simulation::ProductionModifiers::Bound(queue.effects.districts).player.definitions;
    for (std::size_t i = 0; i < definitions.size(); ++i) {
        const auto& def = definitions[i];
        // XP2 reverses this predicate on removal (0x2344bb9).
        if (def.present && (!not_specialty || def.requires_population))
            queue.ChangeDistrictProductionModifier(static_cast<Simulation::ProductionModifiers::Index>(i), -amount);
    }
    return true;
}

// Linux XP2 RVA 0x246e630
AdjustBuildingProduction::AdjustBuildingProduction() = default;

// Linux XP2 RVA 0x2344fa0
bool AdjustBuildingProduction::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_ProductionModifier = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));

    ArgumentProcessor::ArgumentIndexList buildings;
    const auto end = args.GetDefinitionIndices("BuildingType", GameCore::Definitions::GetBuildingDefinitions(), buildings);
    m_Buildings.clear();
    m_Buildings.reserve(buildings.size());
    for (auto it = buildings.begin(); it != end; ++it)
        m_Buildings.push_back(GameCore::BuildingTypes(*it));

    ArgumentProcessor::ArgumentIndexList districts;
    const auto last = args.GetDefinitionIndices("DistrictType", GameCore::Definitions::GetDistrictDefinitions(), districts);
    m_Districts.clear();
    m_Districts.reserve(districts.size());
    for (auto it = districts.begin(); it != last; ++it)
        m_Districts.push_back(GameCore::DistrictTypes(*it));
    return true;
}

// Linux XP2 RVA 0x2345150
bool AdjustBuildingProduction::Apply(CityReference city) {
    Simulation::ProductionModifiers::ChangeBuildings(*city, m_Districts, m_Buildings, m_ProductionModifier, false);
    return true;
}

// Linux XP2 RVA 0x23452a0
bool AdjustBuildingProduction::Remove(CityReference city) {
    Simulation::ProductionModifiers::ChangeBuildings(*city, m_Districts, m_Buildings, m_ProductionModifier, true);
    return true;
}

// Linux XP2 RVA 0x235c720
bool AdjustWonderEraProduction::Initialize(const Simulation::ProductionModifiers::Arguments& args) {
    amount = args.amount_q8 >> 8;
    is_wonder = args.is_wonder.value_or(false);
    start_era = args.start_era;
    end_era = args.end_era;
    return true;
}

// Linux XP2 RVA 0x235c840
bool AdjustWonderEraProduction::Apply(GameCore::City::BuildQueue& queue, const GameCore::Configuration::Game::Instance& config) const {
    Simulation::ProductionModifiers::ChangeEraBuildings(queue, config, *this, amount);
    return true;
}

// Linux XP2 RVA 0x235c9f0
bool AdjustWonderEraProduction::Remove(GameCore::City::BuildQueue& queue, const GameCore::Configuration::Game::Instance& config) const {
    Simulation::ProductionModifiers::ChangeEraBuildings(queue, config, *this, -amount);
    return true;
}

// Linux XP2 RVA 0x23459f0
bool AdjustCityAllMilitaryUnitsProduction::Initialize(const Simulation::ProductionModifiers::Arguments& args) {
    amount = args.amount_q8 >> 8;
    start_era = args.start_era;
    end_era = args.end_era;
    promotion_class = args.promotion_class;
    return true;
}

// Linux XP2 RVA 0x2345ba0
bool AdjustCityAllMilitaryUnitsProduction::Apply(GameCore::City::BuildQueue& queue, const GameCore::Configuration::Game::Instance& config) const {
    Simulation::ProductionModifiers::ChangeMilitary(queue, config, *this, amount);
    return true;
}

// Linux XP2 RVA 0x2345de0
bool AdjustCityAllMilitaryUnitsProduction::Remove(GameCore::City::BuildQueue& queue, const GameCore::Configuration::Game::Instance& config) const {
    Simulation::ProductionModifiers::ChangeMilitary(queue, config, *this, -amount);
    return true;
}

// Linux XP2 RVA 0x2356ac0
bool AdjustUnitDomainProduction::Initialize(const Simulation::ProductionModifiers::Arguments& args) {
    domain = args.domain;
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2356c00
bool AdjustUnitDomainProduction::Apply(GameCore::City::BuildQueue& queue) const {
    Simulation::ProductionModifiers::ChangeDomain(queue, domain, amount, false);
    return true;
}

// Linux XP2 RVA 0x2356d00
bool AdjustUnitDomainProduction::Remove(GameCore::City::BuildQueue& queue) const {
    Simulation::ProductionModifiers::ChangeDomain(queue, domain, -amount, false);
    return true;
}

// Linux XP2 RVA 0x23463c0
bool AdjustCityCorpsArmyProduction::Initialize(const Simulation::ProductionModifiers::Arguments& args) {
    amount = args.amount_q8 >> 8;
    unit_domain = args.unit_domain;
    return true;
}

// Linux XP2 RVA 0x2346500
bool AdjustCityCorpsArmyProduction::Apply(GameCore::City::BuildQueue& queue) const {
    Simulation::ProductionModifiers::ChangeDomain(queue, unit_domain, amount, true);
    return true;
}

// Linux XP2 RVA 0x2346600
bool AdjustCityCorpsArmyProduction::Remove(GameCore::City::BuildQueue& queue) const {
    Simulation::ProductionModifiers::ChangeDomain(queue, unit_domain, -amount, true);
    return true;
}

// Linux XP2 RVA 0x235b960
bool AdjustUnitTagEraProduction::Initialize(const Simulation::ProductionModifiers::Arguments& args) {
    unit_promotion_class = args.unit_promotion_class;
    era = args.era;
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x235bad0
bool AdjustUnitTagEraProduction::Apply(GameCore::City::BuildQueue& queue, const GameCore::Configuration::Game::Instance& config) const {
    Simulation::ProductionModifiers::ChangePromotion(queue, config, *this, amount);
    return true;
}

// Linux XP2 RVA 0x235bbf0
bool AdjustUnitTagEraProduction::Remove(GameCore::City::BuildQueue& queue, const GameCore::Configuration::Game::Instance& config) const {
    Simulation::ProductionModifiers::ChangePromotion(queue, config, *this, -amount);
    return true;
}

// Linux XP2 RVA 0x235a230
bool AdjustUnitProduction::Initialize(const Simulation::ProductionModifiers::Arguments& args) {
    units = Simulation::ProductionModifiers::CopyArguments(args.units);
    amounts = Simulation::ProductionModifiers::CopyArguments(args.amounts_q8);
    for (auto& value : amounts) value >>= 8;
    return true;
}

// Linux XP2 RVA 0x235a390
void AdjustUnitProduction::AttachModifier(Simulation::ProductionModifiers::Index) {}

// Linux XP2 RVA 0x235a3a0
void AdjustUnitProduction::DetachModifier(Simulation::ProductionModifiers::Index) {}

// Linux XP2 RVA 0x24334f0
void AdjustUnitProduction::BeforeUpdate(Simulation::ProductionModifiers::Index) {}

// Linux XP2 RVA 0x2433500
void AdjustUnitProduction::AfterUpdate(Simulation::ProductionModifiers::Index) {}

// Linux XP2 RVA 0x2433510
bool AdjustUnitProduction::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x235a3b0
bool AdjustUnitProduction::Apply(Simulation::ProductionModifiers::UnitTarget target) const {
    if (target.city) return *target.city && Apply(**target.city);
    return target.player && Apply(*target.player);
}

// Linux XP2 RVA 0x235a420
bool AdjustUnitProduction::Apply(GameCore::City::BuildQueue& queue) const {
    if (amounts.empty()) return false;
    return Simulation::ProductionModifiers::ChangeUnits(queue, Simulation::ProductionModifiers::Bound(queue.effects.units), *this, false);
}

// Linux XP2 RVA 0x235a500
bool AdjustUnitProduction::Apply(const Simulation::UnitTraining& training) const {
    if (amounts.empty()) return false;
    return Simulation::ProductionModifiers::ChangeUnits(training.player, training, *this, false);
}

// Linux XP2 RVA 0x235a5d0
bool AdjustUnitProduction::Remove(Simulation::ProductionModifiers::UnitTarget target) const {
    if (target.city) return *target.city && Remove(**target.city);
    return target.player && Remove(*target.player);
}

// Linux XP2 RVA 0x235a640
bool AdjustUnitProduction::Remove(GameCore::City::BuildQueue& queue) const {
    if (amounts.empty()) return false;
    return Simulation::ProductionModifiers::ChangeUnits(queue, Simulation::ProductionModifiers::Bound(queue.effects.units), *this, true);
}

// Linux XP2 RVA 0x235a730
bool AdjustUnitProduction::Remove(const Simulation::UnitTraining& training) const {
    if (amounts.empty()) return false;
    return Simulation::ProductionModifiers::ChangeUnits(training.player, training, *this, true);
}

// Linux XP2 RVA 0x234b8b0
bool AdjustExtraUnitCopy::Initialize(const Simulation::ProductionModifiers::Arguments& args) {
    amount = args.amount_q8 >> 8;
    unit = args.unit;
    return true;
}

// Linux XP2 RVA 0x234b970
void AdjustExtraUnitCopy::AttachModifier(Simulation::ProductionModifiers::Index) {}

// Linux XP2 RVA 0x234b980
void AdjustExtraUnitCopy::DetachModifier(Simulation::ProductionModifiers::Index) {}

// Linux XP2 RVA 0x2431b20
void AdjustExtraUnitCopy::BeforeUpdate(Simulation::ProductionModifiers::Index) {}

// Linux XP2 RVA 0x2431b30
void AdjustExtraUnitCopy::AfterUpdate(Simulation::ProductionModifiers::Index) {}

// Linux XP2 RVA 0x2431b40
bool AdjustExtraUnitCopy::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x234b990
bool AdjustExtraUnitCopy::Apply(Simulation::ProductionModifiers::UnitTarget target) const {
    if (target.city) return *target.city && Apply(**target.city);
    return target.player && Apply(*target.player);
}

// Linux XP2 RVA 0x234ba00
bool AdjustExtraUnitCopy::Apply(GameCore::City::BuildQueue& queue) const {
    queue.ChangeExtraUnitCopy(unit, amount);
    return true;
}

// Linux XP2 RVA 0x234ba20
bool AdjustExtraUnitCopy::Apply(const Simulation::UnitTraining& training) const {
    training.player.ChangeExtraUnitCopy(unit, amount);
    return true;
}

// Linux XP2 RVA 0x234ba40
bool AdjustExtraUnitCopy::Remove(Simulation::ProductionModifiers::UnitTarget target) const {
    if (target.city) return *target.city && Remove(**target.city);
    return target.player && Remove(*target.player);
}

// Linux XP2 RVA 0x234bab0
bool AdjustExtraUnitCopy::Remove(GameCore::City::BuildQueue& queue) const {
    queue.ChangeExtraUnitCopy(unit, -amount);
    return true;
}

// Linux XP2 RVA 0x234bad0
bool AdjustExtraUnitCopy::Remove(const Simulation::UnitTraining& training) const {
    training.player.ChangeExtraUnitCopy(unit, -amount);
    return true;
}

// Linux XP2 RVA 0x234bb40
bool AdjustExtraUnitCopyTag::Initialize(const Simulation::ProductionModifiers::Arguments& args) {
    amount = args.amount_q8 >> 8;
    tag = args.tag;
    return true;
}

// Linux XP2 RVA 0x234bc80
void AdjustExtraUnitCopyTag::AttachModifier(Simulation::ProductionModifiers::Index) {}

// Linux XP2 RVA 0x234bc90
void AdjustExtraUnitCopyTag::DetachModifier(Simulation::ProductionModifiers::Index) {}

// Linux XP2 RVA 0x2431b80
void AdjustExtraUnitCopyTag::BeforeUpdate(Simulation::ProductionModifiers::Index) {}

// Linux XP2 RVA 0x2431b90
void AdjustExtraUnitCopyTag::AfterUpdate(Simulation::ProductionModifiers::Index) {}

// Linux XP2 RVA 0x2431ba0
bool AdjustExtraUnitCopyTag::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x234bca0
bool AdjustExtraUnitCopyTag::Apply(Simulation::ProductionModifiers::UnitTarget target) const {
    if (target.city) return *target.city && Apply(**target.city);
    return target.player && Apply(*target.player);
}

// Linux XP2 RVA 0x234bd10
bool AdjustExtraUnitCopyTag::Apply(GameCore::City::BuildQueue& queue) const {
    queue.ChangeExtraUnitCopyTag(tag, amount);
    return true;
}

// Linux XP2 RVA 0x234bd80
bool AdjustExtraUnitCopyTag::Apply(const Simulation::UnitTraining& training) const {
    training.player.ChangeExtraUnitCopyTag(tag, amount, training.definitions, Simulation::ProductionModifiers::Bound(training.tags));
    return true;
}

// Linux XP2 RVA 0x234bdf0
bool AdjustExtraUnitCopyTag::Remove(Simulation::ProductionModifiers::UnitTarget target) const {
    if (target.city) return *target.city && Remove(**target.city);
    return target.player && Remove(*target.player);
}

// Linux XP2 RVA 0x234be60
bool AdjustExtraUnitCopyTag::Remove(GameCore::City::BuildQueue& queue) const {
    queue.ChangeExtraUnitCopyTag(tag, -amount);
    return true;
}

// Linux XP2 RVA 0x234bed0
bool AdjustExtraUnitCopyTag::Remove(const Simulation::UnitTraining& training) const {
    training.player.ChangeExtraUnitCopyTag(tag, -amount, training.definitions, Simulation::ProductionModifiers::Bound(training.tags));
    return true;
}

// Linux XP2 RVA 0x2369e00
bool GrantCityYieldBuildingCreated::Initialize(const Simulation::ProductionModifiers::Arguments& args) {
    include_wonder = args.include_wonder;
    yield = args.yield.value_or(0);
    percent = args.building_production_percent_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2369ef0
bool GrantCityYieldBuildingCreated::Apply(Simulation::CompletionYields& city, Simulation::Wonders::Construction& wonders) const {
    city.ChangeYieldPerBuildingComplete(yield, percent);
    if (include_wonder) wonders.ChangeYieldPerWonderComplete(yield, percent);
    return true;
}

// Linux XP2 RVA 0x2369f30
bool GrantCityYieldBuildingCreated::Remove(Simulation::CompletionYields& city, Simulation::Wonders::Construction& wonders) const {
    city.ChangeYieldPerBuildingComplete(yield, -percent);
    if (include_wonder) wonders.ChangeYieldPerWonderComplete(yield, -percent);
    return true;
}

// Linux XP2 RVA 0x2369f90
bool GrantCityYieldUnitCreated::Initialize(const Simulation::ProductionModifiers::Arguments& args) {
    yield = args.yield.value_or(0);
    percent = args.unit_production_percent_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x236a050
bool GrantCityYieldUnitCreated::Apply(Simulation::CompletionYields& city) const {
    city.ChangeYieldPerUnitComplete(yield, percent);
    return true;
}

// Linux XP2 RVA 0x236a070
bool GrantCityYieldUnitCreated::Remove(Simulation::CompletionYields& city) const {
    city.ChangeYieldPerUnitComplete(yield, -percent);
    return true;
}

} // namespace GameEffects::Effects

namespace Simulation::ProductionModifiers {

namespace {

Index CityCenter(const GameCore::City::BuildQueue& queue) {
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
        const auto hash = GameCore::Utilities::MakeHash(name->c_str());
        const auto hashes = civic ? work.civic_hashes : work.tech_hashes;
        if (civic && hashes.empty() && game) {
            const auto& definitions = game->grants.civics.definitions;
            const auto row = std::ranges::find_if(definitions, [&](const auto& entry) {
                return entry.present && GameEffects::Effects::GrantFreeCheapestBuilding::MatchesCivic(entry.hash, hash);
            });
            if (row == definitions.end()) return false;
            index = static_cast<Index>(row - definitions.begin());
        } else {
            const auto matches = civic ? GameEffects::Effects::GrantFreeCheapestBuilding::MatchesCivic :
                GameEffects::Effects::GrantFreeCheapestBuilding::MatchesTech;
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

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236a170
bool GrantFreeBuilding::Initialize(const Simulation::ProductionModifiers::Arguments& args) {
    building = args.building;
    ignore_prereqs = args.ignore_prereqs;
    return true;
}

// Linux XP2 RVA 0x236a210
bool GrantFreeBuilding::Apply(GameCore::City::BuildQueue& queue) const {
    const Simulation::ConstructionOptions options{false, ignore_prereqs, ignore_prereqs, true};
    if (queue.CanConstruct(building, Simulation::ProductionModifiers::CityCenter(queue), false, options))
        queue.CreateBuilding(building, -1, 100, true, false);
    return false;
}

// Linux XP2 RVA 0x236a2b0
bool GrantFreeBuilding::Remove(GameCore::City::BuildQueue&) const { return false; }

// Linux XP2 RVA 0x236a2c0
bool GrantFreeBuilding::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x236a2f0
bool GrantFreeBuildingIgnore::Initialize(const Simulation::ProductionModifiers::Arguments& args) {
    building = args.building;
    return true;
}

// Linux XP2 RVA 0x236a360
bool GrantFreeBuildingIgnore::Apply(GameCore::City::BuildQueue& queue) const {
    const Simulation::ConstructionOptions options{true, true, true, true};
    if (queue.CanConstruct(building, Simulation::ProductionModifiers::CityCenter(queue), false, options))
        queue.CreateBuilding(building, -1, 100, true, true);
    return false;
}

// Linux XP2 RVA 0x236a400
bool GrantFreeBuildingIgnore::Remove(GameCore::City::BuildQueue&) const { return false; }

// Linux XP2 RVA 0x236a410
bool GrantFreeBuildingIgnore::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x236a440
bool GrantFreeCheapestBuilding::Initialize(const Simulation::ProductionModifiers::Arguments& args) {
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
bool GrantFreeCheapestBuilding::Apply(GameCore::City::BuildQueue& queue) const {
    const auto& work = Simulation::ProductionModifiers::Bound(queue.effects.buildings);
    std::vector<Simulation::ProductionModifiers::Index> selected;
    for (Simulation::ProductionModifiers::Index pass = 0; pass < amount; ++pass) {
        Simulation::ProductionModifiers::Index best = -1, cost = -1;
        for (std::size_t i = 0; i < work.definitions.size(); ++i) {
            const auto& def = work.definitions[i];
            const auto index = static_cast<Simulation::ProductionModifiers::Index>(i);
            if (!def.completion || def.completion->buildings.HasBuilding(index)) continue;
            if (std::ranges::find(selected, index) != selected.end()) continue;
            if (!queue.CanConstruct(index, Simulation::ProductionModifiers::CityCenter(queue))) continue;
            if (!Simulation::ProductionModifiers::KnowsPrerequisite(work, def, true) || !Simulation::ProductionModifiers::KnowsPrerequisite(work, def, false)) continue;
            if (def.max_world != -1 || def.max_player != -1 || def.rules.wonder) continue;
            const auto candidate = def.completion->definition_cost;
            if (cost < 0 || candidate < cost) {
                best = index;
                cost = candidate;
            }
        }
        selected.push_back(best);
    }
    const auto center = Simulation::ProductionModifiers::CityCenter(queue);
    for (const auto index : selected) {
        if (index != -1) queue.CreateBuilding(index, center, 100, false, false);
    }
    return false;
}

// Linux XP2 RVA 0x236a970
bool GrantFreeCheapestBuilding::Remove(GameCore::City::BuildQueue&) const { return false; }

// Linux XP2 RVA 0x236a980
bool GrantFreeCheapestBuilding::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x23468c0
bool AdjustCityExtraDistricts::Initialize(const Simulation::ProductionModifiers::Arguments& args) {
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2346940
bool AdjustCityExtraDistricts::Apply(GameCore::City::Districts& city) const {
    city.ChangeExtraDistricts(amount);
    return true;
}

// Linux XP2 RVA 0x2346960
bool AdjustCityExtraDistricts::Remove(GameCore::City::Districts& city) const {
    city.ChangeExtraDistricts(-amount);
    return true;
}

// Linux XP2 RVA 0x23a8300
bool AdjustPlayerUnitProjectPercent::Initialize(const Simulation::ProductionModifiers::Arguments& args) {
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23a8380
bool AdjustPlayerUnitProjectPercent::Apply(Simulation::ProductionCommands::Player& player) const {
    player.EditUnitModifiedProjectPercent(amount);
    return true;
}

// Linux XP2 RVA 0x23a83a0
bool AdjustPlayerUnitProjectPercent::Remove(Simulation::ProductionCommands::Player& player) const {
    player.EditUnitModifiedProjectPercent(-amount);
    return true;
}

// Linux XP2 RVA 0x2351f80
bool AdjustPlayerUnitWonderPercent::Initialize(const Simulation::ProductionModifiers::Arguments& args) {
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2352000
bool AdjustPlayerUnitWonderPercent::Apply(Simulation::ProductionCommands::Player& player) const {
    player.EditUnitModifiedWonderPercent(amount);
    return true;
}

// Linux XP2 RVA 0x2352020
bool AdjustPlayerUnitWonderPercent::Remove(Simulation::ProductionCommands::Player& player) const {
    player.EditUnitModifiedWonderPercent(-amount);
    return true;
}

// Linux XP2 RVA 0x235c280
bool AdjustValidFeaturesDistricts::Initialize(const Simulation::ProductionModifiers::Arguments& args) {
    district = args.district;
    feature = args.feature;
    return true;
}

// Linux XP2 RVA 0x235c330
bool AdjustValidFeaturesDistricts::Apply(GameCore::City::BuildQueue& queue) const {
    queue.SetModifierValidFeatureDistricts(district, feature);
    return true;
}

// Linux XP2 RVA 0x235c350
bool AdjustValidFeaturesDistricts::Remove(GameCore::City::BuildQueue& queue) const {
    queue.RemoveModifierValidFeatureDistricts(district, feature);
    return true;
}

// Linux XP2 RVA 0x23d0070
bool AdjustDistrictPrereq::Initialize(const Simulation::ProductionModifiers::Arguments& args) {
    district = args.district;
    civic = args.civic;
    tech = args.tech;
    return true;
}

// Linux XP2 RVA 0x23d0150
bool AdjustDistrictPrereq::Apply(GameCore::Player::Districts& player) const {
    if (civic != -1) player.SetDistrictUnlockCivic(district, civic);
    if (tech != -1) player.SetDistrictUnlockTech(district, tech);
    return true;
}

// Linux XP2 RVA 0x23d01a0
bool AdjustDistrictPrereq::Remove(GameCore::Player::Districts&) const {
    return false;
}

// Linux XP2 RVA 0x23d01b0
bool AdjustDistrictPrereq::SupportsRemove() const {
    return false;
}

// Linux XP2 RVA 0x236fdd0
bool PlayerAdjustEnvoysNonSpecialty::Initialize(const Simulation::ProductionModifiers::Arguments& args) {
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x236fe50
bool PlayerAdjustEnvoysNonSpecialty::Apply(GameCore::Player::Districts& player) const {
    player.ChangeEnvoysNonSpecialty(amount);
    return true;
}

// Linux XP2 RVA 0x236fe70
bool PlayerAdjustEnvoysNonSpecialty::Remove(GameCore::Player::Districts& player) const {
    player.ChangeEnvoysNonSpecialty(-amount);
    return true;
}

// Linux XP2 RVA 0x236ffb0
bool PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed::Initialize(const Simulation::ProductionModifiers::Arguments&) {
    return true;
}

// Linux XP2 RVA 0x236ffd0
bool PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed::Apply(GameCore::Player::Districts& player) const {
    player.AddFreeBuildingWhenSpecialtyDistrictConstructed();
    return true;
}

// Linux XP2 RVA 0x236fff0
bool PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed::Remove(GameCore::Player::Districts& player) const {
    player.RemoveFreeBuildingWhenSpecialtyDistrictConstructed();
    return true;
}

// Linux XP2 RVA 0x2370030
bool PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept::Initialize(const Simulation::ProductionModifiers::Arguments& args) {
    district = args.district;
    return true;
}

// Linux XP2 RVA 0x23700a0
bool PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept::Apply(GameCore::Player::Districts& player) const {
    player.ChangeFreeBuildingWhenSpecialtyDistrictConstructedExcept(district, 1);
    return true;
}

// Linux XP2 RVA 0x23700c0
bool PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept::Remove(GameCore::Player::Districts& player) const {
    player.ChangeFreeBuildingWhenSpecialtyDistrictConstructedExcept(district, -1);
    return true;
}

// Linux XP2 RVA 0x2370240
bool PlayerAdjustSpecificDistrictGrantEnvoys::Initialize(const Simulation::ProductionModifiers::Arguments& args) {
    district = args.district;
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2370300
bool PlayerAdjustSpecificDistrictGrantEnvoys::Apply(GameCore::Player::Districts& player) const {
    player.ChangeSpecificDistrictGrantEnvoys(district, amount);
    return true;
}

// Linux XP2 RVA 0x2370320
bool PlayerAdjustSpecificDistrictGrantEnvoys::Remove(GameCore::Player::Districts& player) const {
    player.ChangeSpecificDistrictGrantEnvoys(district, -amount);
    return true;
}

// Linux XP2 RVA 0x2370840
bool PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass::Initialize(const Simulation::ProductionModifiers::Arguments& args) {
    district = args.district;
    promotion_class = args.unit_promotion_class_index;
    ability = args.unit_ability;
    return district != -1 && promotion_class != -1;
}

// Linux XP2 RVA 0x2370930
bool PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass::Apply(GameCore::Player::Districts& player) const {
    player.AddDistrictAndBuildingsCreateUnitWithAbilityByClass(ability, district, promotion_class);
    return true;
}

// Linux XP2 RVA 0x2370960
bool PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass::Remove(GameCore::Player::Districts& player) const {
    player.RemoveDistrictAndBuildingsCreateUnitWithAbilityByClass(ability, district, promotion_class);
    return true;
}

// Linux XP2 RVA 0x2370a20
bool PlayerDistrictCreateUnit::Initialize(const Simulation::ProductionModifiers::Arguments& args) {
    unit = args.unit;
    district = args.district;
    return true;
}

// Linux XP2 RVA 0x2370ad0
bool PlayerDistrictCreateUnit::Apply(GameCore::Player::Districts& player) {
    unit = Simulation::ProductionModifiers::Bound(player.GetPlayer().GetUnits()).GetBuildUnit(unit);
    if (unit != -1) player.AddDistrictCreateUnit(district, unit);
    return false;
}

// Linux XP2 RVA 0x2370b20
bool PlayerDistrictCreateUnit::Remove(GameCore::Player::Districts& player) const {
    player.RemoveDistrictCreateUnit(district);
    return false;
}

// Linux XP2 RVA 0x2370bc0
bool PlayerDistrictCreateYield::Initialize(const Simulation::ProductionModifiers::Arguments& args) {
    amount = args.amount_q8 >> 8;
    yield = args.yield.value_or(-1);
    district = args.district;
    improvement = args.improvement;
    per_appeal = args.yield_based_on_appeal;
    require_improvement = args.must_replace_improvement;
    return amount != 0 && yield != -1;
}

// Linux XP2 RVA 0x2370d60
bool PlayerDistrictCreateYield::Apply(GameCore::Player::Districts& player) const {
    player.AddDistrictCreateYield(yield, district, amount, per_appeal, require_improvement, improvement);
    return false;
}

// Linux XP2 RVA 0x2370da0
bool PlayerDistrictCreateYield::Remove(GameCore::Player::Districts& player) const {
    player.RemoveDistrictCreateYield(yield, district);
    return false;
}

// Linux XP2 RVA 0x23aecd0
bool PlayerUnitBuildDisabled::Initialize(const Simulation::ProductionModifiers::Arguments& args) {
    unit = args.unit;
    return true;
}

// Linux XP2 RVA 0x23aed40
bool PlayerUnitBuildDisabled::Apply(Simulation::PlayerUnitProduction& player) const {
    if (unit != -1) player.SetBuildDisabled(unit, true);
    return true;
}

// Linux XP2 RVA 0x23aed70
bool PlayerUnitBuildDisabled::Remove(Simulation::PlayerUnitProduction& player) const {
    if (unit != -1) player.SetBuildDisabled(unit, false);
    return true;
}

// Linux XP2 RVA 0x23d2ec0
bool AdjustPlayerBuffUnitProductionYield::Initialize(const Simulation::ProductionModifiers::Arguments& args) {
    yield = static_cast<Simulation::PurchaseYield>(args.yield.value_or(-1));
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d2f80
bool AdjustPlayerBuffUnitProductionYield::Apply(Simulation::PlayerUnitProduction& player) const {
    player.SetFavoredProductionYield(yield);
    player.ChangeFavoredProductionYieldModifier(amount);
    return true;
}

// Linux XP2 RVA 0x23d2fc0
bool AdjustPlayerBuffUnitProductionYield::Remove(Simulation::PlayerUnitProduction& player) const {
    player.SetFavoredProductionYield(Simulation::PurchaseYield::none);
    player.ChangeFavoredProductionYieldModifier(-amount);
    return true;
}

// Linux XP2 RVA 0x23d3000
bool AdjustPlayerBuffUnitProductionYield::SupportsRemove() const {
    return true;
}

} // namespace GameEffects::Effects

namespace Simulation::ProductionModifiers {

namespace {
void ChangeBan(const GameEffects::Effects::AdjustPlayerBanCityProduction& effect, CityTransfer::CityRules& rules,
    FoundCity::Player& cities, bool ban) {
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

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d2820
bool AdjustPlayerBanCityProduction::Initialize(const Simulation::ProductionModifiers::Arguments& args) {
    building = args.building;
    district = args.district;
    project = args.project;
    ban_district_buildings = args.ban_district_buildings;
    return true;
}

// Linux XP2 RVA 0x23d2920
bool AdjustPlayerBanCityProduction::Apply(Simulation::CityTransfer::CityRules& rules, Simulation::FoundCity::Player& cities) const {
    Simulation::ProductionModifiers::ChangeBan(*this, rules, cities, true);
    return true;
}

// Linux XP2 RVA 0x23d29a0
bool AdjustPlayerBanCityProduction::Remove(Simulation::CityTransfer::CityRules& rules, Simulation::FoundCity::Player& cities) const {
    Simulation::ProductionModifiers::ChangeBan(*this, rules, cities, false);
    return true;
}

// Linux XP2 RVA 0x236c640
bool GrantProductionInCity::Initialize(const Simulation::ProductionModifiers::Arguments& args) {
    amount = args.amount_q8 >> 8;
    keep_overflow = args.keep_overflow;
    return true;
}

// Linux XP2 RVA 0x236c6f0
bool GrantProductionInCity::Apply(GameCore::City::BuildQueue& queue, const Simulation::ProductionRules& rules) const {
    // KeepOverflow is converted to a second whole Q8 input. The fourth argument is always true.
    queue.AddProgress(rules, amount * 256, keep_overflow ? 256 : 0, true);
    return true;
}

// Linux XP2 RVA 0x236c750
bool GrantProductionInCity::Remove(GameCore::City::BuildQueue&) const {
    return false;
}

// Linux XP2 RVA 0x236c760
bool GrantProductionInCity::SupportsRemove() const {
    return false;
}

// Linux XP2 RVA 0x23cce90
const char* AdjustAdjacentCityRiverBuildingProduction::GetTypeName() { return "EFFECT_ADJUST_ADJACENT_CITY_RIVER_BUILDING_PRODUCTION"; }

// Linux XP2 RVA 0x23ccea0
void AdjustAdjacentCityRiverBuildingProduction::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25e2e60
void AdjustAdjacentCityRiverBuildingProduction::Construct() {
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
    ::xp2::unimplemented(0x25e2e60);
}

// Linux XP2 RVA 0x23ccf70
const char* AdjustAdjacentCityRiverDistrictProduction::GetTypeName() { return "EFFECT_ADJUST_ADJACENT_CITY_RIVER_DISTRICT_PRODUCTION"; }

// Linux XP2 RVA 0x23ccf80
void AdjustAdjacentCityRiverDistrictProduction::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25e33c0
void AdjustAdjacentCityRiverDistrictProduction::Construct() {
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
    ::xp2::unimplemented(0x25e33c0);
}

// Linux XP2 RVA 0x23a1690
const char* AdjustAllBuildingProductionModifier::GetTypeName() { return "EFFECT_ADJUST_ALL_BUILDING_PRODUCTION_MODIFIER"; }

// Linux XP2 RVA 0x23a16a0
void AdjustAllBuildingProductionModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2573c10
void AdjustAllBuildingProductionModifier::Construct() {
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
    ::xp2::unimplemented(0x2573c10);
}

// Linux XP2 RVA 0x2344910
const char* AdjustAllDistrictProductionModifier::GetTypeName() { return "EFFECT_ADJUST_ALL_DISTRICT_PRODUCTION_MODIFIER"; }

// Linux XP2 RVA 0x2344920
void AdjustAllDistrictProductionModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x246cb10
void AdjustAllDistrictProductionModifier::Construct() {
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
    ::xp2::unimplemented(0x246cb10);
}

// Linux XP2 RVA 0x23449f0
const char* AdjustAllDistrictsProduction::GetTypeName() { return "EFFECT_ADJUST_ALL_DISTRICTS_PRODUCTION"; }

// Linux XP2 RVA 0x2344a00
void AdjustAllDistrictsProduction::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x246d070
void AdjustAllDistrictsProduction::Construct() {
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
    ::xp2::unimplemented(0x246d070);
}

// Linux XP2 RVA 0x2344c00
const char* AdjustAllProjectsProduction::GetTypeName() { return "EFFECT_ADJUST_ALL_PROJECTS_PRODUCTION"; }

// Linux XP2 RVA 0x2344c10
void AdjustAllProjectsProduction::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x246d5d0
void AdjustAllProjectsProduction::Construct() {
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
    ::xp2::unimplemented(0x246d5d0);
}

// Linux XP2 RVA 0x23a1960
const char* AdjustAllUnitProductionModifier::GetTypeName() { return "EFFECT_ADJUST_ALL_UNIT_PRODUCTION_MODIFIER"; }

// Linux XP2 RVA 0x23a1970
void AdjustAllUnitProductionModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25746d0
void AdjustAllUnitProductionModifier::Construct() {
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
    ::xp2::unimplemented(0x25746d0);
}

// Linux XP2 RVA 0x2344f80
const char* AdjustBuildingProduction::GetTypeName() { return "EFFECT_ADJUST_BUILDING_PRODUCTION"; }

// Linux XP2 RVA 0x2344f90
void AdjustBuildingProduction::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23459d0
const char* AdjustCityAllMilitaryUnitsProduction::GetTypeName() { return "EFFECT_ADJUST_CITY_ALL_MILITARY_UNITS_PRODUCTION"; }

// Linux XP2 RVA 0x23459e0
void AdjustCityAllMilitaryUnitsProduction::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2470710
void AdjustCityAllMilitaryUnitsProduction::Construct() {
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
    ::xp2::unimplemented(0x2470710);
}

// Linux XP2 RVA 0x23463a0
const char* AdjustCityCorpsArmyProduction::GetTypeName() { return "EFFECT_ADJUST_CITY_CORPS_ARMY_PRODUCTION"; }

// Linux XP2 RVA 0x23463b0
void AdjustCityCorpsArmyProduction::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2472220
void AdjustCityCorpsArmyProduction::Construct() {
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
    ::xp2::unimplemented(0x2472220);
}

// Linux XP2 RVA 0x23468a0
const char* AdjustCityExtraDistricts::GetTypeName() { return "EFFECT_ADJUST_CITY_EXTRA_DISTRICTS"; }

// Linux XP2 RVA 0x23468b0
void AdjustCityExtraDistricts::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2472cf0
void AdjustCityExtraDistricts::Construct() {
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
    ::xp2::unimplemented(0x2472cf0);
}

// Linux XP2 RVA 0x2347410
const char* AdjustCityProductionBuilding::GetTypeName() { return "EFFECT_ADJUST_CITY_PRODUCTION_BUILDING"; }

// Linux XP2 RVA 0x23474a0
void AdjustCityProductionBuilding::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24762e0
void AdjustCityProductionBuilding::Construct() {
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
    ::xp2::unimplemented(0x24762e0);
}

// Linux XP2 RVA 0x23474f0
const char* AdjustCityProductionDistrict::GetTypeName() { return "EFFECT_ADJUST_CITY_PRODUCTION_DISTRICT"; }

// Linux XP2 RVA 0x2347500
void AdjustCityProductionDistrict::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2476840
void AdjustCityProductionDistrict::Construct() {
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
    ::xp2::unimplemented(0x2476840);
}

// Linux XP2 RVA 0x23475d0
const char* AdjustCityProductionUnit::GetTypeName() { return "EFFECT_ADJUST_CITY_PRODUCTION_UNIT"; }

// Linux XP2 RVA 0x23475e0
void AdjustCityProductionUnit::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2476da0
void AdjustCityProductionUnit::Construct() {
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
    ::xp2::unimplemented(0x2476da0);
}

// Linux XP2 RVA 0x23cf3c0
const char* AdjustCityStrategicResourceRequirementModifier::GetTypeName() { return "EFFECT_ADJUST_CITY_STRATEGIC_RESOURCE_REQUIREMENT_MODIFIER"; }

// Linux XP2 RVA 0x23cf3d0
void AdjustCityStrategicResourceRequirementModifier::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.CommonName("AdjustCityStrategicResourceRequirementModifier");
    info.SubjectInterface<GameEffects::IUnitInterface>();
    info.Description("Game Effect for adjusting the strategic resource cost modifier for units");
    info.Argument("Amount")
        .Description("The integer percent value of discount on strategic resources required for unit production")
        .ArgumentType("int")
        .DefaultValue(nullptr);
}

// XP2 pending 0x25eda60
void AdjustCityStrategicResourceRequirementModifier::Construct() {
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
    ::xp2::unimplemented(0x25eda60);
}

// Linux XP2 RVA 0x23cfcc0
const char* AdjustDistrictAdjacentNaturalWonderProduction::GetTypeName() { return "EFFECT_ADJUST_DISTRICT_ADJACENT_NATURAL_WONDER_PRODUCTION"; }

// Linux XP2 RVA 0x23cfcd0
void AdjustDistrictAdjacentNaturalWonderProduction::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25f0560
void AdjustDistrictAdjacentNaturalWonderProduction::Construct() {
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
    ::xp2::unimplemented(0x25f0560);
}

// Linux XP2 RVA 0x23cff10
const char* AdjustDistrictBuildingProduction::GetTypeName() { return "EFFECT_ADJUST_DISTRICT_BUILDING_PRODUCTION"; }

// Linux XP2 RVA 0x23cff20
void AdjustDistrictBuildingProduction::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25f1020
void AdjustDistrictBuildingProduction::Construct() {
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
    ::xp2::unimplemented(0x25f1020);
}

// Linux XP2 RVA 0x23d0050
const char* AdjustDistrictPrereq::GetTypeName() { return "EFFECT_ADJUST_DISTRICT_PREREQ"; }

// Linux XP2 RVA 0x23d0060
void AdjustDistrictPrereq::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25f1580
void AdjustDistrictPrereq::Construct() {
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
    ::xp2::unimplemented(0x25f1580);
}

// Linux XP2 RVA 0x234a880
const char* AdjustDistrictProduction::GetTypeName() { return "EFFECT_ADJUST_DISTRICT_PRODUCTION"; }

// Linux XP2 RVA 0x234a890
void AdjustDistrictProduction::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2483950
void AdjustDistrictProduction::Construct() {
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
    ::xp2::unimplemented(0x2483950);
}

// Linux XP2 RVA 0x234b890
const char* AdjustExtraUnitCopy::GetTypeName() { return "EFFECT_ADJUST_EXTRA_UNIT_COPY"; }

// Linux XP2 RVA 0x234b8a0
void AdjustExtraUnitCopy::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x234baf0
void AdjustExtraUnitCopy::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x234baf0: ret
    */
    ::xp2::unimplemented(0x234baf0);
}

// Linux XP2 RVA 0x234bb00
bool AdjustExtraUnitCopy::GetMetaDataValue(const std::string &, GameEffects::ModifierObjectReference, int, GameCore::FixedPoint &) const { return false; }

// Linux XP2 RVA 0x234bb10
bool AdjustExtraUnitCopy::GetMetaDataValue(const std::string &, GameEffects::ModifierObjectReference, int, std::string &) const { return false; }

// XP2 pending 0x2488490
void AdjustExtraUnitCopy::Construct() {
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
    ::xp2::unimplemented(0x2488490);
}

// Linux XP2 RVA 0x234bb20
const char* AdjustExtraUnitCopyTag::GetTypeName() { return "EFFECT_ADJUST_EXTRA_UNIT_COPY_TAG"; }

// Linux XP2 RVA 0x234bb30
void AdjustExtraUnitCopyTag::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x234bf40
void AdjustExtraUnitCopyTag::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x234bf40: ret
    */
    ::xp2::unimplemented(0x234bf40);
}

// Linux XP2 RVA 0x234bf50
bool AdjustExtraUnitCopyTag::GetMetaDataValue(const std::string &, GameEffects::ModifierObjectReference, int, GameCore::FixedPoint &) const { return false; }

// Linux XP2 RVA 0x234bf60
bool AdjustExtraUnitCopyTag::GetMetaDataValue(const std::string &, GameEffects::ModifierObjectReference, int, std::string &) const { return false; }

// XP2 pending 0x2488a10
void AdjustExtraUnitCopyTag::Construct() {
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
    ::xp2::unimplemented(0x2488a10);
}

// Linux XP2 RVA 0x23d2800
const char* AdjustPlayerBanCityProduction::GetTypeName() { return "EFFECT_ADJUST_PLAYER_BAN_CITY_PRODUCTION"; }

// Linux XP2 RVA 0x23d2810
void AdjustPlayerBanCityProduction::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25fb430
void AdjustPlayerBanCityProduction::Construct() {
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
    ::xp2::unimplemented(0x25fb430);
}

// Linux XP2 RVA 0x23d2e10
const char* AdjustPlayerBuffUnitProductionYield::GetTypeName() { return "EFFECT_ADJUST_PLAYER_BUFF_UNIT_PRODUCTION_YIELD"; }

// Linux XP2 RVA 0x23d2e20
void AdjustPlayerBuffUnitProductionYield::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.CommonName("AdjustPlayerBuffUnitProductionYield");
    info.Description("Game Effect for reducing the cost when producing units with the specified production yield type (Production, Gold, or Faith)");
    info.Argument("YieldType")
        .Description("A text value indicating the YieldType to be banned from player use.")
        .ArgumentType("text")
        .DefaultValue("NO_YIELD");
    info.Argument("Amount")
        .Description("An integer value indicating the cost discount for the specified yield type.")
        .ArgumentType("int")
        .DefaultValue(nullptr);
}

// XP2 pending 0x25fcf10
void AdjustPlayerBuffUnitProductionYield::Construct() {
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
    ::xp2::unimplemented(0x25fcf10);
}

// Linux XP2 RVA 0x23a82e0
const char* AdjustPlayerUnitProjectPercent::GetTypeName() { return "EFFECT_ADJUST_PLAYER_UNIT_PROJECT_PERCENT"; }

// Linux XP2 RVA 0x23a82f0
void AdjustPlayerUnitProjectPercent::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2590c50
void AdjustPlayerUnitProjectPercent::Construct() {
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
    ::xp2::unimplemented(0x2590c50);
}

// Linux XP2 RVA 0x2351f60
const char* AdjustPlayerUnitWonderPercent::GetTypeName() { return "EFFECT_ADJUST_PLAYER_UNIT_WONDER_PERCENT"; }

// Linux XP2 RVA 0x2351f70
void AdjustPlayerUnitWonderPercent::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24a2ce0
void AdjustPlayerUnitWonderPercent::Construct() {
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
    ::xp2::unimplemented(0x24a2ce0);
}

// Linux XP2 RVA 0x23a84d0
const char* AdjustProjectProduction::GetTypeName() { return "EFFECT_ADJUST_PROJECT_PRODUCTION"; }

// Linux XP2 RVA 0x23a84e0
void AdjustProjectProduction::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2591750
void AdjustProjectProduction::Construct() {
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
    ::xp2::unimplemented(0x2591750);
}

// Linux XP2 RVA 0x2353ec0
const char* AdjustRiverDistrictProduction::GetTypeName() { return "EFFECT_ADJUST_RIVER_DISTRICT_PRODUCTION"; }

// Linux XP2 RVA 0x2353ed0
void AdjustRiverDistrictProduction::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24aaf20
void AdjustRiverDistrictProduction::Construct() {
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
    ::xp2::unimplemented(0x24aaf20);
}

// Linux XP2 RVA 0x2353fa0
const char* AdjustRiverWonderProduction::GetTypeName() { return "EFFECT_ADJUST_RIVER_WONDER_PRODUCTION"; }

// Linux XP2 RVA 0x2353fb0
void AdjustRiverWonderProduction::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24ab480
void AdjustRiverWonderProduction::Construct() {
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
    ::xp2::unimplemented(0x24ab480);
}

// Linux XP2 RVA 0x2354080
const char* AdjustSpaceRaceProjectsProduction::GetTypeName() { return "EFFECT_ADJUST_SPACE_RACE_PROJECTS_PRODUCTION"; }

// Linux XP2 RVA 0x2354090
void AdjustSpaceRaceProjectsProduction::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24ab9e0
void AdjustSpaceRaceProjectsProduction::Construct() {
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
    ::xp2::unimplemented(0x24ab9e0);
}

// Linux XP2 RVA 0x2356aa0
const char* AdjustUnitDomainProduction::GetTypeName() { return "EFFECT_ADJUST_UNIT_DOMAIN_PRODUCTION"; }

// Linux XP2 RVA 0x2356ab0
void AdjustUnitDomainProduction::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24b51f0
void AdjustUnitDomainProduction::Construct() {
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
    ::xp2::unimplemented(0x24b51f0);
}

// Linux XP2 RVA 0x235a210
const char* AdjustUnitProduction::GetTypeName() { return "EFFECT_ADJUST_UNIT_PRODUCTION"; }

// Linux XP2 RVA 0x235a220
void AdjustUnitProduction::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x235a810
void AdjustUnitProduction::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x235a810: ret
    */
    ::xp2::unimplemented(0x235a810);
}

// Linux XP2 RVA 0x235a820
bool AdjustUnitProduction::GetMetaDataValue(const std::string &, GameEffects::ModifierObjectReference, int, GameCore::FixedPoint &) const { return false; }

// Linux XP2 RVA 0x235a830
bool AdjustUnitProduction::GetMetaDataValue(const std::string &, GameEffects::ModifierObjectReference, int, std::string &) const { return false; }

// XP2 pending 0x24c59c0
void AdjustUnitProduction::Construct() {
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
    ::xp2::unimplemented(0x24c59c0);
}

// Linux XP2 RVA 0x235b940
const char* AdjustUnitTagEraProduction::GetTypeName() { return "EFFECT_ADJUST_UNIT_TAG_ERA_PRODUCTION"; }

// Linux XP2 RVA 0x235b950
void AdjustUnitTagEraProduction::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24ca5f0
void AdjustUnitTagEraProduction::Construct() {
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
    ::xp2::unimplemented(0x24ca5f0);
}

// Linux XP2 RVA 0x235c260
const char* AdjustValidFeaturesDistricts::GetTypeName() { return "EFFECT_ADJUST_VALID_FEATURES_DISTRICTS"; }

// Linux XP2 RVA 0x235c270
void AdjustValidFeaturesDistricts::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24cc0e0
void AdjustValidFeaturesDistricts::Construct() {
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
    ::xp2::unimplemented(0x24cc0e0);
}

// Linux XP2 RVA 0x23d8860
const char* AdjustWonderAdjacentNaturalWonderProduction::GetTypeName() { return "EFFECT_ADJUST_WONDER_ADJACENT_NATURAL_WONDER_PRODUCTION"; }

// Linux XP2 RVA 0x23d8870
void AdjustWonderAdjacentNaturalWonderProduction::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2615e60
void AdjustWonderAdjacentNaturalWonderProduction::Construct() {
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
    ::xp2::unimplemented(0x2615e60);
}

// Linux XP2 RVA 0x235c700
const char* AdjustWonderEraProduction::GetTypeName() { return "EFFECT_ADJUST_WONDER_ERA_PRODUCTION"; }

// Linux XP2 RVA 0x235c710
void AdjustWonderEraProduction::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24cd660
void AdjustWonderEraProduction::Construct() {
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
    ::xp2::unimplemented(0x24cd660);
}

// Linux XP2 RVA 0x235cbb0
const char* AdjustWonderProduction::GetTypeName() { return "EFFECT_ADJUST_WONDER_PRODUCTION"; }

// Linux XP2 RVA 0x235cbc0
void AdjustWonderProduction::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24cdbc0
void AdjustWonderProduction::Construct() {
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
    ::xp2::unimplemented(0x24cdbc0);
}

// Linux XP2 RVA 0x2369de0
const char* GrantCityYieldBuildingCreated::GetTypeName() { return "EFFECT_GRANT_CITY_YIELD_PERCENT_BUILDING_CREATED_COST"; }

// Linux XP2 RVA 0x2369df0
void GrantCityYieldBuildingCreated::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24e39a0
void GrantCityYieldBuildingCreated::Construct() {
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
    ::xp2::unimplemented(0x24e39a0);
}

// Linux XP2 RVA 0x2369f70
const char* GrantCityYieldUnitCreated::GetTypeName() { return "EFFECT_GRANT_CITY_YIELD_PERCENT_UNIT_CREATED_COST"; }

// Linux XP2 RVA 0x2369f80
void GrantCityYieldUnitCreated::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24e3f00
void GrantCityYieldUnitCreated::Construct() {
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
    ::xp2::unimplemented(0x24e3f00);
}

// Linux XP2 RVA 0x236a150
const char* GrantFreeBuilding::GetTypeName() { return "EFFECT_GRANT_BUILDING_IN_CITY"; }

// Linux XP2 RVA 0x236a160
void GrantFreeBuilding::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24e49c0
void GrantFreeBuilding::Construct() {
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
    ::xp2::unimplemented(0x24e49c0);
}

// Linux XP2 RVA 0x236a2d0
const char* GrantFreeBuildingIgnore::GetTypeName() { return "EFFECT_GRANT_BUILDING_IN_CITY_IGNORE"; }

// Linux XP2 RVA 0x236a2e0
void GrantFreeBuildingIgnore::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24e4f20
void GrantFreeBuildingIgnore::Construct() {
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
    ::xp2::unimplemented(0x24e4f20);
}

// Linux XP2 RVA 0x236a420
const char* GrantFreeCheapestBuilding::GetTypeName() { return "EFFECT_GRANT_CHEAPEST_BUILDING_IN_CITY"; }

// Linux XP2 RVA 0x236a430
void GrantFreeCheapestBuilding::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24e5480
void GrantFreeCheapestBuilding::Construct() {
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
    ::xp2::unimplemented(0x24e5480);
}

// Linux XP2 RVA 0x236c620
const char* GrantProductionInCity::GetTypeName() { return "EFFECT_GRANT_PRODUCTION_IN_CITY"; }

// Linux XP2 RVA 0x236c630
void GrantProductionInCity::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24ec770
void GrantProductionInCity::Construct() {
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
    ::xp2::unimplemented(0x24ec770);
}

// Linux XP2 RVA 0x236fdb0
const char* PlayerAdjustEnvoysNonSpecialty::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ADJUST_ENVOYS_NON_SPECIALTY"; }

// Linux XP2 RVA 0x236fdc0
void PlayerAdjustEnvoysNonSpecialty::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24f5670
void PlayerAdjustEnvoysNonSpecialty::Construct() {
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
    ::xp2::unimplemented(0x24f5670);
}

// Linux XP2 RVA 0x236ff90
const char* PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed::GetTypeName() { return "EFFECT_ADJUST_PLAYER_FREE_BUILDING_WHEN_SPECIALTY_DISTRICT_CONSTRUCTED"; }

// Linux XP2 RVA 0x236ffa0
void PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24f6120
void PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed::Construct() {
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
    ::xp2::unimplemented(0x24f6120);
}

// Linux XP2 RVA 0x2370010
const char* PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept::GetTypeName() { return "EFFECT_ADJUST_PLAYER_FREE_BUILDING_WHEN_SPECIALTY_DISTRICT_CONSTRUCTED_EXCEPT"; }

// Linux XP2 RVA 0x2370020
void PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24f6680
void PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept::Construct() {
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
    ::xp2::unimplemented(0x24f6680);
}

// Linux XP2 RVA 0x2370220
const char* PlayerAdjustSpecificDistrictGrantEnvoys::GetTypeName() { return "EFFECT_ADJUST_PLAYER_SPECIFIC_DISTRICT_GRANT_ENVOYS"; }

// Linux XP2 RVA 0x2370230
void PlayerAdjustSpecificDistrictGrantEnvoys::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24f7130
void PlayerAdjustSpecificDistrictGrantEnvoys::Construct() {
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
    ::xp2::unimplemented(0x24f7130);
}

// Linux XP2 RVA 0x23707f0
const char* PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass::GetTypeName() { return "EFFECT_ADJUST_PLAYER_DISTRICT_AND_BUILDINGS_CREATE_UNIT_WITH_ABILITY_BY_CLASS"; }

// Linux XP2 RVA 0x2370800
void PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Argument("DistrictType")
        .IsRequired();
    info.Argument("UnitPromotionClass")
        .IsRequired();
    info.Argument("UnitAbilityType");
}

// XP2 pending 0x24f86b0
void PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass::Construct() {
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
    ::xp2::unimplemented(0x24f86b0);
}

// Linux XP2 RVA 0x2370990
const char* PlayerDistrictCreateUnit::GetTypeName() { return "EFFECT_ADJUST_PLAYER_DISTRICT_CREATE_UNIT"; }

// Linux XP2 RVA 0x23709a0
void PlayerDistrictCreateUnit::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Argument("DistrictType")
        .ArgumentType("database")
        .DatabaseKind("KIND_DISTRICT")
        .IsRequired();
    info.Argument("UnitType")
        .ArgumentType("database")
        .DatabaseKind("KIND_UNIT")
        .IsRequired();
}

// XP2 pending 0x24f8c10
void PlayerDistrictCreateUnit::Construct() {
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
    ::xp2::unimplemented(0x24f8c10);
}

// Linux XP2 RVA 0x2370b40
const char* PlayerDistrictCreateYield::GetTypeName() { return "EFFECT_ADJUST_PLAYER_DISTRICT_CREATE_YIELD"; }

// Linux XP2 RVA 0x2370b50
void PlayerDistrictCreateYield::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Argument("Amount")
        .IsRequired();
    info.Argument("YieldType")
        .IsRequired();
    info.Argument("DistrictType");
    info.Argument("YieldBasedOnAppeal");
    info.Argument("MustReplaceImprovement");
    info.Argument("ImprovementType");
}

// XP2 pending 0x24f9160
void PlayerDistrictCreateYield::Construct() {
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
    ::xp2::unimplemented(0x24f9160);
}

// Linux XP2 RVA 0x23aec80
const char* PlayerUnitBuildDisabled::GetTypeName() { return "EFFECT_ADJUST_PLAYER_UNIT_BUILD_DISABLED"; }

// Linux XP2 RVA 0x23aec90
void PlayerUnitBuildDisabled::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Argument("UnitType")
        .ArgumentType("database")
        .DatabaseKind("KIND_UNIT")
        .IsRequired();
}

// XP2 pending 0x25a24d0
void PlayerUnitBuildDisabled::Construct() {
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
    ::xp2::unimplemented(0x25a24d0);
}

} // namespace GameEffects::Effects
