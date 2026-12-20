#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameEffects/Effects/Plot.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/ObjectInterfaces.hpp"
#include "GameEffects/TypeInfo.hpp"

#include <algorithm>

namespace Simulation {
namespace {

std::int32_t negate_amount(std::int32_t amount) {
    return static_cast<std::int32_t>(0u - static_cast<std::uint32_t>(amount));
}

// Each native loop clears the list, then copies entries until the first match.
// Its matched flag also suppresses copying all subsequent entries.
template<class Row, class Match>
void retain_prefix(std::vector<Row>& rows, Match matches) {
    rows.erase(std::ranges::find_if(rows, matches), rows.end());
}

} // namespace

namespace PlotYield {

// Linux XP2 RVA 0x2897f90
void CityState::AddCityTerrainModifier(Index terrain, Index improvement, Index yield, Index amount) {
    if (improvement != -1 && amount > 0) {
        terrain_modifiers.push_back({terrain, improvement, {yield, amount}});
    }
}

// Linux XP2 RVA 0x2897fd0
void CityState::RemoveCityTerrainModifier(Index terrain, Index improvement, Index, Index amount) {
    if (improvement == -1 || amount <= 0) return;
    // At 0x2898058 any one of these three comparisons stops the copy. Yield is unused.
    retain_prefix(terrain_modifiers, [&](const TerrainModifier& row) {
        return row.terrain == terrain || row.improvement == improvement || row.change.amount == amount;
    });
}

// Linux XP2 RVA 0x2898350
void CityState::AddYieldPerTerrainClassCitiesImprovement(Index yield, Index improvement, Index amount) {
    if (yield != -1 && improvement != -1) class_modifiers.push_back({improvement, {yield, amount}});
}

// Linux XP2 RVA 0x2898390
void CityState::RemoveYieldPerTerrainClassCitiesImprovement(Index yield, Index improvement, Index amount) {
    if (yield == -1 || improvement == -1) return;
    retain_prefix(class_modifiers, [&](const TerrainClassModifier& row) {
        return row.change.yield == yield || row.improvement == improvement || row.change.amount == amount;
    });
}

// Linux XP2 RVA 0x28981d0
void CityState::AddCityValidTerrainImprovement(Index improvement, Index terrain) {
    if (improvement != -1 && terrain != -1) valid_terrains.push_back({terrain, improvement});
}

// Linux XP2 RVA 0x2898200
void CityState::RemoveCityValidTerrainImprovement(Index improvement, Index terrain) {
    if (improvement == -1 || terrain == -1) return;
    retain_prefix(valid_terrains, [&](const ValidTerrain& row) {
        return row.terrain == terrain || row.improvement == improvement;
    });
}

// Linux XP2 RVA 0x28982f0
bool CityState::HasCityValidTerrainImprovement(Index improvement, Index terrain) const {
    const auto& rows = buildings && buildings->parent
        ? buildings->GetCity().plot_state.valid_terrains : valid_terrains;
    return std::ranges::any_of(rows, [&](const ValidTerrain& row) {
        return row.terrain == terrain && row.improvement == improvement;
    });
}

// Linux XP2 RVA 0x2b12ef0
void Player::ChangeChangeYieldChangePerEarnedGreatPersonClassOnResource(
    Index yield, Index person_class, Index resource, Index amount) {
    if (auto rows = resource_source.lock()) {
        if (amount < 0) {
            auto first = std::ranges::find_if(*rows, [&](const auto& row) {
                return int(row.m_eYield) == yield && int(row.m_eGreatPersonClass) == person_class &&
                       int(row.m_eResource) == resource && row.m_iAmount == negate_amount(amount);
            });
            rows->erase(first, rows->end());
        } else if (yield != -1 && person_class != -1 && resource != -1) {
            auto& row = rows->emplace_back();
            row.m_eYield = GameCore::YieldTypes(yield);
            row.m_eGreatPersonClass = GameCore::GreatPersonClassTypes(person_class);
            row.m_eResource = GameCore::ResourceTypes(resource);
            row.m_iAmount = amount;
        }
        return;
    }
    if (amount < 0) {
        retain_prefix(resource_modifiers, [&](const ResourceModifier& row) {
            return row.yield == yield && row.person_class == person_class && row.resource == resource
                && row.amount == negate_amount(amount);
        });
    } else if (yield != -1 && person_class != -1 && resource != -1) {
        resource_modifiers.push_back({yield, person_class, resource, amount});
    }
}

} // namespace PlotYield

namespace PlotEffects {
namespace {

using namespace PlotYield;

struct Target {
    GameEffects::IPlotInterface* subject{};
    GameCore::Map::Improvement::Yields* rules{};
    Plot* plot{};
};

Target resolve(const GameEffects::ModifierObjectReference& object) {
    auto* subject = object ? object->QueryInterface<GameEffects::IPlotInterface>() : nullptr;
    auto* map = GameCore::Context::Globals::EditMap();
    if (!subject || !map || !subject->GetPlotLocation().IsValid()) return {};
    auto& rules = map->GetImprovementYields();
    const auto* plot = rules.map.GetPlot(subject->GetPlotLocation());
    if (!plot) return {};
    return {subject, &rules, &rules.plots.at(plot->index)};
}

bool adjust(const GameEffects::ModifierObjectReference& object, Hash key, Index amount) {
    auto* plot = resolve(object).plot;
    if (!plot) return false;
    const auto* value = plot->GetDynamicProperties(PlotYield::improvement_properties).FindVariant(key);
    const auto previous = value ? value->AsInt() : 0;
    auto* values = plot->EditDynamicProperties(PlotYield::improvement_properties);
    if (!values) return false;
    (*values)[key].Set(static_cast<Index>(static_cast<Hash>(previous) + amount));
    return true;
}

} // namespace

} // namespace PlotEffects
} // namespace Simulation

namespace GameCore::City {

// Linux XP2 RVA 0x2898eb0
void Instance::AddCityAllowedImprovement(ImprovementTypes improvement) {
    MarkEdited(&plot_state.allowed_improvements);
    plot_state.allowed_improvements.push_back(int(improvement));
}

// Linux XP2 RVA 0x2898ed0
void Instance::RemoveCityAllowedImprovement(ImprovementTypes improvement) {
    auto& allowed = plot_state.allowed_improvements;
    const auto found = std::ranges::find(allowed, int(improvement));
    MarkEdited(&allowed);
    if (found != allowed.end()) allowed.erase(found);
}

// Linux XP2 RVA 0x2898fb0
bool Instance::GetCityAllowedImprovement(ImprovementTypes improvement) const {
    const auto& allowed = plot_state.allowed_improvements;
    return std::ranges::find(allowed, int(improvement)) != allowed.end();
}

} // namespace GameCore::City

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2490b80
AdjustImprovementProperty::AdjustImprovementProperty() = default;

// Linux XP2 RVA 0x234d830
bool AdjustImprovementProperty::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_Key = GameCore::Utilities::MakeHash(args.GetStringValue("Key", "").c_str());
    return true;
}

// Linux XP2 RVA 0x234d920
bool AdjustImprovementProperty::Apply(const ModifierObjectReference& object, int) {
    return Simulation::PlotEffects::adjust(object, m_Key, m_Amount);
}

// Linux XP2 RVA 0x234da10
bool AdjustImprovementProperty::Remove(const ModifierObjectReference& object, int) {
    return Simulation::PlotEffects::adjust(object, m_Key, Simulation::negate_amount(m_Amount));
}

// Linux XP2 RVA 0x25a14b0
GrantImprovementAdjacentYields::GrantImprovementAdjacentYields() = default;

// Linux XP2 RVA 0x23ae210
bool GrantImprovementAdjacentYields::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iScalingFactor = GameCore::FixedPoint::AsInt(args.GetNumericValue("ScalingFactor", 100 * 256));
    return true;
}

// Linux XP2 RVA 0x23ae2a0
bool GrantImprovementAdjacentYields::Apply(const ModifierObjectReference& object, int) {
    const auto target = Simulation::PlotEffects::resolve(object);
    auto* plot = target.plot;
    if (!plot || !plot->EditDynamicProperties(Simulation::PlotYield::improvement_properties)) return false;
    Simulation::PlotYield::Property changes{10, 0, 0, std::make_shared<Simulation::PlotYield::PropertyMap>()};
    const auto& rules = *target.rules;
    for (int direction = 0; direction < 6; ++direction) {
        const auto* neighbor = rules.map.GetAdjacentPlot(target.subject->GetPlotLocation(), direction);
        if (!neighbor) continue;
        for (const auto& yield : GameCore::Definitions::GetYieldDefinitions()) {
            const auto hash = yield->GetYieldTypeHash();
            const auto found = changes.entries->find(hash);
            const auto previous = found == changes.entries->end() ? 0 : found->second.AsInt();
            const auto value = rules.GetPlotYield(*neighbor, int(yield->GetCollectionIndex()));
            const auto delta = std::int64_t{value} * m_iScalingFactor / 100;
            (*changes.entries)[hash].Set(int(previous + delta));
        }
    }
    // Commit only after the entire scan. Neighbor queries can still see the old grant.
    auto* properties = plot->EditDynamicProperties(Simulation::PlotYield::improvement_properties);
    if (!properties) return false;
    (*properties)[Simulation::PlotYield::yield_changes] = std::move(changes);
    return true;
}

// Linux XP2 RVA 0x23ae500
bool GrantImprovementAdjacentYields::Remove(const ModifierObjectReference& object, int) {
    auto* plot = Simulation::PlotEffects::resolve(object).plot;
    if (!plot) return false;
    auto* properties = plot->EditDynamicProperties(Simulation::PlotYield::improvement_properties);
    if (!properties) return false;
    const auto found = properties->find(Simulation::PlotYield::yield_changes);
    if (found != properties->end()) found->second.Clear();
    return true;
}

// Linux XP2 RVA 0x25eea80
AdjustCityYieldPerFlood::AdjustCityYieldPerFlood() = default;

// Linux XP2 RVA 0x23cf710
bool AdjustCityYieldPerFlood::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_Yield = GameCore::YieldTypes(args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x23cf7d0
bool AdjustCityYieldPerFlood::Apply(CityReference city) {
    city->ChangeYieldPerFlood(m_Yield, m_Amount);
    return true;
}

// Linux XP2 RVA 0x23cf7f0
bool AdjustCityYieldPerFlood::Remove(CityReference city) {
    city->ChangeYieldPerFlood(m_Yield, int(0u - unsigned(m_Amount)));
    return true;
}

// Linux XP2 RVA 0x260d7e0
AdjustTerrainYieldFromAdjacentImprovements::AdjustTerrainYieldFromAdjacentImprovements() = default;

// Linux XP2 RVA 0x23d6e30
bool AdjustTerrainYieldFromAdjacentImprovements::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_Terrain = GameCore::TerrainTypes(
        args.GetDefinitionIndex("TerrainType", GameCore::Definitions::GetTerrainDefinitions(), UINT32_MAX));
    m_Improvement = GameCore::ImprovementTypes(
        args.GetDefinitionIndex("ImprovementType", GameCore::Definitions::GetImprovementDefinitions(), UINT32_MAX));
    m_Yield = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x23d6f60
bool AdjustTerrainYieldFromAdjacentImprovements::Apply(CityReference city) {
    if (int(m_Improvement) != -1 && m_Amount > 0)
        city->MarkEdited(&city->plot_state.terrain_modifiers);
    city->plot_state.AddCityTerrainModifier(int(m_Terrain), int(m_Improvement), int(m_Yield), m_Amount);
    return true;
}

// Linux XP2 RVA 0x23d6f80
bool AdjustTerrainYieldFromAdjacentImprovements::Remove(CityReference city) {
    if (int(m_Improvement) != -1 && m_Amount > 0)
        city->MarkEdited(&city->plot_state.terrain_modifiers);
    city->plot_state.RemoveCityTerrainModifier(int(m_Terrain), int(m_Improvement), int(m_Yield), m_Amount);
    return true;
}

// Linux XP2 RVA 0x25ef540
AdjustCityYieldPerTerrainClassCitiesImprovement::AdjustCityYieldPerTerrainClassCitiesImprovement() = default;

// Linux XP2 RVA 0x23cf950
bool AdjustCityYieldPerTerrainClassCitiesImprovement::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_Yield = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), UINT32_MAX));
    m_Improvement = GameCore::ImprovementTypes(
        args.GetDefinitionIndex("ImprovementType", GameCore::Definitions::GetImprovementDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x23cfa40
bool AdjustCityYieldPerTerrainClassCitiesImprovement::Apply(CityReference city) {
    if (int(m_Yield) != -1 && int(m_Improvement) != -1)
        city->MarkEdited(&city->plot_state.class_modifiers);
    city->plot_state.AddYieldPerTerrainClassCitiesImprovement(int(m_Yield), int(m_Improvement), m_Amount);
    return true;
}

// Linux XP2 RVA 0x23cfa60
bool AdjustCityYieldPerTerrainClassCitiesImprovement::Remove(CityReference city) {
    if (int(m_Yield) != -1 && int(m_Improvement) != -1)
        city->MarkEdited(&city->plot_state.class_modifiers);
    city->plot_state.RemoveYieldPerTerrainClassCitiesImprovement(int(m_Yield), int(m_Improvement), Simulation::negate_amount(m_Amount));
    return true;
}

// Linux XP2 RVA 0x24a50b0
AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource::AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource() = default;

// Linux XP2 RVA 0x2352660
bool AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_GreatPersonClass = GameCore::GreatPersonClassTypes(
        args.GetDefinitionIndex("GreatPersonClassType", GameCore::Definitions::GetGreatPersonClassDefinitions(), UINT32_MAX));
    m_Resource = GameCore::ResourceTypes(
        args.GetDefinitionIndex("ResourceType", GameCore::Definitions::GetResourceDefinitions(), UINT32_MAX));
    m_Yield = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x2352790
bool AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource::Apply(PlayerReference player) {
    auto* points = player->EditGreatPeoplePoints();
    if (!points || !points->GetPlayer() || !points->EditPlayer().plot_player) return false;
    points->EditPlayer().plot_player->ChangeChangeYieldChangePerEarnedGreatPersonClassOnResource(
        int(m_Yield), int(m_GreatPersonClass), int(m_Resource), m_Amount);
    return true;
}

// Linux XP2 RVA 0x23527c0
bool AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource::Remove(PlayerReference player) {
    // XP2 reloads the same signed amount on removal.
    auto* points = player->EditGreatPeoplePoints();
    if (!points || !points->GetPlayer() || !points->EditPlayer().plot_player) return false;
    points->EditPlayer().plot_player->ChangeChangeYieldChangePerEarnedGreatPersonClassOnResource(
        int(m_Yield), int(m_GreatPersonClass), int(m_Resource), m_Amount);
    return true;
}

// Linux XP2 RVA 0x25f7930
AdjustImprovementValidTerrain::AdjustImprovementValidTerrain() = default;

// Linux XP2 RVA 0x23d1bf0
bool AdjustImprovementValidTerrain::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_ImprovementType = GameCore::ImprovementTypes(
        args.GetDefinitionIndex("ImprovementType", GameCore::Definitions::GetImprovementDefinitions(), UINT32_MAX));
    m_TerrainType = GameCore::TerrainTypes(
        args.GetDefinitionIndex("TerrainType", GameCore::Definitions::GetTerrainDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x23d1ca0
bool AdjustImprovementValidTerrain::Apply(CityReference city) {
    if (int(m_ImprovementType) != -1 && int(m_TerrainType) != -1)
        city->MarkEdited(&city->plot_state.valid_terrains);
    city->plot_state.AddCityValidTerrainImprovement(int(m_ImprovementType), int(m_TerrainType));
    return true;
}

// Linux XP2 RVA 0x23d1cc0
bool AdjustImprovementValidTerrain::Remove(CityReference city) {
    if (int(m_ImprovementType) != -1 && int(m_TerrainType) != -1)
        city->MarkEdited(&city->plot_state.valid_terrains);
    city->plot_state.RemoveCityValidTerrainImprovement(int(m_ImprovementType), int(m_TerrainType));
    return true;
}

// Linux XP2 RVA 0x23a2760
bool AdjustCityAllowedImprovement::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_eImprovement = GameCore::ImprovementTypes(
        args.GetDefinitionIndex("ImprovementType", GameCore::Definitions::GetImprovementDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x23a27d0
bool AdjustCityAllowedImprovement::Apply(CityReference city) {
    city->AddCityAllowedImprovement(m_eImprovement);
    return true;
}

// Linux XP2 RVA 0x23a27f0
bool AdjustCityAllowedImprovement::Remove(CityReference city) {
    city->RemoveCityAllowedImprovement(m_eImprovement);
    return true;
}

// Linux XP2 RVA 0x24f4630
ImprovementAdjacency::ImprovementAdjacency() = default;

// Linux XP2 RVA 0x236f6b0
bool ImprovementAdjacency::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_TilesRequired = GameCore::FixedPoint::AsInt(args.GetNumericValue("TilesRequired", 256));
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_Description = args.GetStringValue("Description", "").c_str();
    m_Improvement = GameCore::ImprovementTypes(
        args.GetDefinitionIndex("ImprovementType", GameCore::Definitions::GetImprovementDefinitions(), UINT32_MAX));
    m_District = GameCore::DistrictTypes(
        args.GetDefinitionIndex("DistrictType", GameCore::Definitions::GetDistrictDefinitions(), UINT32_MAX));
    m_Yield = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x236f8a0
bool ImprovementAdjacency::Apply(CityReference city) {
    city->AddImprovementAdjacencyBonus(m_District, m_Improvement, m_Yield, m_TilesRequired, m_Amount, m_Description);
    return true;
}

// Linux XP2 RVA 0x236f920
bool ImprovementAdjacency::Remove(CityReference city) {
    city->RemoveImprovementAdjacencyBonus(m_District, m_Improvement, m_Yield);
    return true;
}

// Linux XP2 RVA 0x259e900
DistrictAdjacency::DistrictAdjacency() = default;

// Linux XP2 RVA 0x23ad470
bool DistrictAdjacency::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_TilesRequired = GameCore::FixedPoint::AsInt(args.GetNumericValue("TilesRequired", 256));
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_Description = args.GetStringValue("Description", "").c_str();
    m_District = GameCore::DistrictTypes(
        args.GetDefinitionIndex("DistrictType", GameCore::Definitions::GetDistrictDefinitions(), UINT32_MAX));
    m_Yield = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x23ad620
bool DistrictAdjacency::Apply(CityReference city) {
    city->AddDynamicAdjacencyBonus(m_District, GameCore::TerrainTypes(-1), GameCore::FeatureTypes(-1), false, -1, true,
        m_Yield, m_TilesRequired, m_Amount, m_Description);
    return true;
}

// Linux XP2 RVA 0x23ad6b0
bool DistrictAdjacency::Remove(CityReference city) {
    city->RemoveDynamicAdjacencyBonus(m_District, GameCore::TerrainTypes(-1), GameCore::FeatureTypes(-1), false, -1, true, m_Yield);
    return true;
}

// Linux XP2 RVA 0x259eed0
FeatureAdjacency::FeatureAdjacency() = default;

// Linux XP2 RVA 0x23ad710
bool FeatureAdjacency::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_TilesRequired = GameCore::FixedPoint::AsInt(args.GetNumericValue("TilesRequired", 256));
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_Description = args.GetStringValue("Description", "").c_str();
    m_Feature = GameCore::FeatureTypes(
        args.GetDefinitionIndex("FeatureType", GameCore::Definitions::GetFeatureDefinitions(), UINT32_MAX));
    m_District = GameCore::DistrictTypes(
        args.GetDefinitionIndex("DistrictType", GameCore::Definitions::GetDistrictDefinitions(), UINT32_MAX));
    m_Yield = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x23ad900
bool FeatureAdjacency::Apply(CityReference city) {
    city->AddDynamicAdjacencyBonus(m_District, GameCore::TerrainTypes(-1), m_Feature, false, -1, false,
        m_Yield, m_TilesRequired, m_Amount, m_Description);
    return true;
}

// Linux XP2 RVA 0x23ad990
bool FeatureAdjacency::Remove(CityReference city) {
    city->RemoveDynamicAdjacencyBonus(m_District, GameCore::TerrainTypes(-1), m_Feature, false, -1, false, m_Yield);
    return true;
}

// Linux XP2 RVA 0x25a2fd0
RiverAdjacency::RiverAdjacency() = default;

// Linux XP2 RVA 0x23af010
bool RiverAdjacency::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_Description = args.GetStringValue("Description", "").c_str();
    m_District = GameCore::DistrictTypes(
        args.GetDefinitionIndex("DistrictType", GameCore::Definitions::GetDistrictDefinitions(), UINT32_MAX));
    m_Yield = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x23af170
bool RiverAdjacency::Apply(CityReference city) {
    city->AddDynamicAdjacencyBonus(m_District, GameCore::TerrainTypes(-1), GameCore::FeatureTypes(-1),
        true, -1, false, m_Yield, 1, m_Amount, m_Description);
    return true;
}

// Linux XP2 RVA 0x23af200
bool RiverAdjacency::Remove(CityReference city) {
    city->RemoveDynamicAdjacencyBonus(m_District, GameCore::TerrainTypes(-1), GameCore::FeatureTypes(-1),
        true, -1, false, m_Yield);
    return true;
}

// Linux XP2 RVA 0x25a35a0
TerrainAdjacency::TerrainAdjacency() = default;

// Linux XP2 RVA 0x23af350
bool TerrainAdjacency::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_TilesRequired = GameCore::FixedPoint::AsInt(args.GetNumericValue("TilesRequired", 256));
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_Description = args.GetStringValue("Description", "").c_str();
    m_District = GameCore::DistrictTypes(
        args.GetDefinitionIndex("DistrictType", GameCore::Definitions::GetDistrictDefinitions(), UINT32_MAX));
    m_Terrain = GameCore::TerrainTypes(
        args.GetDefinitionIndex("TerrainType", GameCore::Definitions::GetTerrainDefinitions(), UINT32_MAX));
    m_Yield = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x23af540
bool TerrainAdjacency::Apply(CityReference city) {
    city->AddDynamicAdjacencyBonus(m_District, m_Terrain, GameCore::FeatureTypes(-1), false, -1, false,
        m_Yield, m_TilesRequired, m_Amount, m_Description);
    return true;
}

// Linux XP2 RVA 0x23af5d0
bool TerrainAdjacency::Remove(CityReference city) {
    city->RemoveDynamicAdjacencyBonus(m_District, m_Terrain, GameCore::FeatureTypes(-1), false, -1, false, m_Yield);
    return true;
}

// Linux XP2 RVA 0x23a2740
const char* AdjustCityAllowedImprovement::GetTypeName() { return "EFFECT_ADJUST_CITY_ALLOWED_IMPROVEMENT"; }

// Linux XP2 RVA 0x23a2750
void AdjustCityAllowedImprovement::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23cf6f0
const char* AdjustCityYieldPerFlood::GetTypeName() { return "EFFECT_ADJUST_CITY_YIELD_PER_FLOOD"; }

// Linux XP2 RVA 0x23cf700
void AdjustCityYieldPerFlood::GetTypeInfo(GameEffects::TypeInfo&) {}


// Linux XP2 RVA 0x23cf930
const char* AdjustCityYieldPerTerrainClassCitiesImprovement::GetTypeName() { return "EFFECT_ADJUST_CITY_YIELD_PER_TERRAIN_CLASS_CITIES_IMPROVEMENT"; }

// Linux XP2 RVA 0x23cf940
void AdjustCityYieldPerTerrainClassCitiesImprovement::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x234d810
const char* AdjustImprovementProperty::GetTypeName() { return "EFFECT_ADJUST_IMPROVEMENT_PROPERTY"; }

// Linux XP2 RVA 0x234d820
void AdjustImprovementProperty::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d1bd0
const char* AdjustImprovementValidTerrain::GetTypeName() { return "EFFECT_ADJUST_IMPROVEMENT_VALID_TERRAIN"; }

// Linux XP2 RVA 0x23d1be0
void AdjustImprovementValidTerrain::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2352640
const char* AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource::GetTypeName() { return "EFFECT_ADJUST_PLAYER_YIELD_CHANGE_PER_GREAT_PERSON_CLASS_ON_RESOURCE"; }

// Linux XP2 RVA 0x2352650
void AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d6e10
const char* AdjustTerrainYieldFromAdjacentImprovements::GetTypeName() { return "EFFECT_ADJUST_TERRAIN_YIELD_FROM_ADJACENT_IMPROVEMENTS"; }

// Linux XP2 RVA 0x23d6e20
void AdjustTerrainYieldFromAdjacentImprovements::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23ad3a0
const char* DistrictAdjacency::GetTypeName() { return "EFFECT_DISTRICT_ADJACENCY"; }

// Linux XP2 RVA 0x23ad3b0
void DistrictAdjacency::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Argument("Amount")
        .ArgumentType("int")
        .IsRequired();
    info.Argument("Description")
        .ArgumentType("text")
        .IsRequired();
    info.Argument("YieldType")
        .ArgumentType("database")
        .DatabaseKind("KIND_YIELD")
        .IsRequired();
    info.Argument("DistrictType")
        .ArgumentType("database")
        .DatabaseKind("KIND_DISTRICT")
        .IsRequired();
}

// Linux XP2 RVA 0x23ad6f0
const char* FeatureAdjacency::GetTypeName() { return "EFFECT_FEATURE_ADJACENCY"; }

// Linux XP2 RVA 0x23ad700
void FeatureAdjacency::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23ae1f0
const char* GrantImprovementAdjacentYields::GetTypeName() { return "EFFECT_GRANT_IMPROVEMENT_ADJACENT_YIELDS"; }

// Linux XP2 RVA 0x23ae200
void GrantImprovementAdjacentYields::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x236f690
const char* ImprovementAdjacency::GetTypeName() { return "EFFECT_IMPROVEMENT_ADJACENCY"; }

// Linux XP2 RVA 0x236f6a0
void ImprovementAdjacency::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23aef40
const char* RiverAdjacency::GetTypeName() { return "EFFECT_RIVER_ADJACENCY"; }

// Linux XP2 RVA 0x23aef50
void RiverAdjacency::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Argument("Amount")
        .ArgumentType("int")
        .IsRequired();
    info.Argument("Description")
        .ArgumentType("text")
        .IsRequired();
    info.Argument("DistrictType")
        .ArgumentType("database")
        .DatabaseKind("KIND_DISTRICT")
        .IsRequired();
    info.Argument("YieldType")
        .ArgumentType("database")
        .DatabaseKind("KIND_YIELD")
        .IsRequired();
}

// Linux XP2 RVA 0x23af240
const char* TerrainAdjacency::GetTypeName() { return "EFFECT_TERRAIN_ADJACENCY"; }

// Linux XP2 RVA 0x23af250
void TerrainAdjacency::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Argument("Amount")
        .ArgumentType("int")
        .IsRequired();
    info.Argument("Description")
        .ArgumentType("text")
        .IsRequired();
    info.Argument("DistrictType")
        .ArgumentType("database")
        .DatabaseKind("KIND_DISTRICT")
        .IsRequired();
    info.Argument("TerrainType")
        .ArgumentType("database")
        .DatabaseKind("KIND_TERRAIN")
        .IsRequired();
    info.Argument("YieldType")
        .ArgumentType("database")
        .DatabaseKind("KIND_YIELD")
        .IsRequired();
}

} // namespace GameEffects::Effects
