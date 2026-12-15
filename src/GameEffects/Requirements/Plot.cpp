#include "GameCore/City/BuildingProduction.hpp"
#include "GameEffects/Requirements/PlotWonderEra.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/Requirements/Plot.hpp"
#include "GameEffects/Requirements/PlotUnit.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/TerrainClass.hpp"
#include "GameEffects/Requirements/PlotNearCapital.hpp"
#include "GameEffects/Requirements/PlotImprovementTagMatches.hpp"
#include "GameEffects/Requirements/PlotAnyAdjacentResource.hpp"
#include "GameEffects/Requirements/PlotAdjacentTerrainTypeMatches.hpp"
#include "GameCore/Game/NationalParks.hpp"
#include "GameCore/Player/Elimination.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definitions/Functions.hpp"

#include "GameEffects/Requirements/City.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameEffects/Effects/CityFounding.hpp"
#include "GameEffects/Effects/Player.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"

namespace Simulation::Requirements {

PlotBindings::PlotBindings(PlotConditions& data) : data_(data) {}

PlotLeaf::PlotLeaf(PlotConditions& data)
    : GameEffects::Requirements::PlotRequirement(data.subject), PlotBindings(data) {}

namespace {
template<class T>
const T* Interface(const Object& object) {
    auto* target = const_cast<GameEffects::IModifierObject*>(object.get());
    return target ? target->TryQueryInterface<T>() : nullptr;
}
} // namespace

void PlotConditions::RegisterPlotYieldRequirements(GameEffects::RequirementSystem& system) {
    using namespace GameEffects::Requirements;
    if (!subject.plot) {
        subject.plot = [this](const Object& object) -> const Plot* {
            const auto* view = Interface<GameEffects::IPlotInterface>(object);
            if (!view) return nullptr;
            if (const auto* plot = view->GetPlot()) return &plot->plot;
            return terrain.world.build.yields.map.GetPlot(view->GetPlotIndex());
        };
        subject.plot_index = [](const Object& object) {
            const auto* view = Interface<GameEffects::IPlotInterface>(object);
            return view ? view->GetPlotIndex() : -1;
        };
        has_plot = [](const Object& object) { return Interface<GameEffects::IPlotInterface>(object) != nullptr; };
        fixed_location = [](const Object& object) {
            const auto* view = Interface<GameEffects::IPlotInterface>(object);
            return view && view->IsFixedLocation();
        };
    }
    if (!unit) unit = [](const Object& object) {
        const auto* view = Interface<GameEffects::IUnitInterface>(object);
        return view ? view->GetUnit() : nullptr;
    };
    if (!subject.unit_moves) {
        // The game broadcasts movement for every unit. Plot requirements
        // subscribe to a single component, including its slot generation.
        struct Movement {
            std::map<std::uint64_t, Signal<>> units;
            PlotSubscriptions events;
        };
        auto movement = std::make_shared<Movement>();
        movement->events.handles.push_back(GetSignals().unit_moved.Subscribe(
            [weak = std::weak_ptr(movement)](Unit* moved, const PlotCoord&, const PlotCoord&) {
                auto live = weak.lock();
                if (!live || !moved) return;
                const auto key = UnitLifetime::GetComponentID(*moved).GetBits();
                if (auto it = live->units.find(key); it != live->units.end()) it->second.Emit();
            }));
        subject.unit_moves = [movement](const Object& object) -> Signal<>* {
            const auto* view = Interface<GameEffects::IUnitInterface>(object);
            return view ? &movement->units[view->GetUnitComponentId().GetBits()] : nullptr;
        };
    }
    if (!player) player = [](const Object& object) {
        const auto* view = Interface<GameEffects::IPlayerInterface>(object);
        return view ? int(view->GetPlayerId()) : -1;
    };
    if (!city_owner) city_owner = [](const Object& object) {
        const auto* view = Interface<GameEffects::ICityInterface>(object);
        return view ? int(view->GetCityComponentId().GetOwner()) : -1;
    };

    for (const auto name : {
        PlotAdjacentBuildingTypeMatches::GetTypeName(), PlotAdjacentDistrictTypeMatches::GetTypeName(),
        PlotAdjacentFeatureTypeMatches::GetTypeName(), PlotAdjacentImprovementTypeMatches::GetTypeName(),
        PlotAdjacentToCoast::GetTypeName(), PlotAdjacentToOwner::GetTypeName(), PlotAdjacentToRiver::GetTypeName(),
        PlotAdjacentToWonder::GetTypeName(), PlotFeatureTagMatches::GetTypeName(), PlotFeatureTypeMatches::GetTypeName(),
        PlotHasAnyFeature::GetTypeName(), PlotHasAnyImprovement::GetTypeName(), PlotHasAnyResource::GetTypeName(),
        PlotImprovementTypeMatches::GetTypeName(), PlotImprovedResourceClassTypeMatches::GetTypeName(),
        PlotIsCoast::GetTypeName(), PlotIsFreshWater::GetTypeName(), PlotIsHills::GetTypeName(),
        PlotIsImpassable::GetTypeName(), PlotIsMountain::GetTypeName(), PlotIsOwnerCapitalContinent::GetTypeName(),
        PlotResourceClassTypeMatches::GetTypeName(), PlotResourceTypeMatches::GetTypeName(),
        PlotResourceVisible::GetTypeName(), PlotTerrainClassMatches::GetTypeName(), PlotTerrainTypeMatches::GetTypeName(),
        PlotUnitCityHasDistrictSameOwner::GetTypeName()
    }) {
        const auto type = GameCore::Utilities::MakeHash(name.data());
        if (!system.GetRequirementFactoryByType(type)) Register(system, type, name);
    }
}

GameCore::Game::Signals& PlotConditions::GetSignals() const {
    return terrain.world.build.game.grants.game.GetSignals();
}

PlotLeaf::~PlotLeaf() { DisconnectFeature(); }

void PlotBindings::DisconnectFeature() {
    if (placed_) placed_();
    if (removed_) removed_();
}

PlotArguments PlotBindings::Arguments(const Parameters& p) const {
    return data_.arguments ? data_.arguments(p) : PlotArguments{};
}

const PlotYield::Plot& PlotBindings::Tile(const Plot& plot) const {
    return data_.terrain.world.build.yields.plots.at(plot.index);
}

const GameCore::AI::ValueManager& PlotBindings::Definitions() const {
    return data_.terrain.world.build.yields.defs;
}

bool PlotBindings::Shallow(const Plot& plot) const {
    const auto& tile = Tile(plot);
    return tile.IsWater(Definitions()) && data_.terrain.land.shallow_terrains.contains(tile.GetTerrainType());
}

bool PlotBindings::MutableFeature(Int feature) const {
    const auto& rows = Definitions().features;
    return Hash(feature) >= rows.size() || !rows[feature].natural_wonder;
}

static GameEffects::RequirementState AdjacentState(bool fixed, bool match) {
    return fixed ? (match ? GameEffects::RequirementState::AlwaysMet : GameEffects::RequirementState::NeverMet) : (match ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet);
}

void PlotBindings::WatchFeature(Signal<const Plot*, Int>::Callback callback) {
    DisconnectFeature();
    placed_ = data_.GetSignals().feature_placed.Subscribe(callback);
    removed_ = data_.GetSignals().feature_removed.Subscribe(std::move(callback));
}

}

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x253a360
PlotAdjacentFeatureTypeMatches::PlotAdjacentFeatureTypeMatches(Simulation::Requirements::PlotConditions& data)
    : AdjacentPlotRequirement(data) {}

// Linux XP2 RVA 0x2541d10
PlotFeatureTagMatches::PlotFeatureTagMatches(Simulation::Requirements::PlotConditions& data)
    : Simulation::Requirements::PlotLeaf(data) {}

// Linux XP2 RVA 0x2542570
PlotFeatureTypeMatches::PlotFeatureTypeMatches(Simulation::Requirements::PlotConditions& data)
    : Simulation::Requirements::PlotLeaf(data) {}

// Linux XP2 RVA 0x25d7820
PlotHasAnyFeature::PlotHasAnyFeature(Simulation::Requirements::PlotConditions& data)
    : Simulation::Requirements::PlotLeaf(data) {}

// Linux XP2 RVA 0x253c220
PlotAdjacentImprovementTypeMatches::PlotAdjacentImprovementTypeMatches(Simulation::Requirements::PlotConditions& data)
    : AdjacentPlotRequirement(data) {}

// Linux XP2 RVA 0x253caa0
PlotAdjacentResourceClassTypeMatches::PlotAdjacentResourceClassTypeMatches(
    Simulation::Requirements::PlotConditions& data)
    : AdjacentPlotRequirement(data) {}

// Linux XP2 RVA 0x2542db0
PlotHasAnyImprovement::PlotHasAnyImprovement(Simulation::Requirements::PlotConditions& data)
    : Simulation::Requirements::PlotLeaf(data) {}

// Linux XP2 RVA 0x25448d0
PlotImprovementTypeMatches::PlotImprovementTypeMatches(Simulation::Requirements::PlotConditions& data) : data_(data) {}

// Linux XP2 RVA 0x2549d10
PlotResourceClassTypeMatches::PlotResourceClassTypeMatches(Simulation::Requirements::PlotConditions& data)
    : Simulation::Requirements::PlotLeaf(data) {}

// Linux XP2 RVA 0x254ad60
PlotResourceTypeMatches::PlotResourceTypeMatches(Simulation::Requirements::PlotConditions& data)
    : Simulation::Requirements::PlotLeaf(data) {}

// Linux XP2 RVA 0x254b5c0
PlotResourceVisible::PlotResourceVisible(Simulation::Requirements::PlotConditions& data)
    : Simulation::Requirements::PlotLeaf(data) {}

// Linux XP2 RVA 0x25d8060
PlotHasAnyResource::PlotHasAnyResource(Simulation::Requirements::PlotConditions& data)
    : Simulation::Requirements::PlotLeaf(data) {}

// Linux XP2 RVA 0x2642a80
PlotImprovedResourceClassTypeMatches::PlotImprovedResourceClassTypeMatches(
    Simulation::Requirements::PlotConditions& data)
    : Simulation::Requirements::PlotLeaf(data) {}

// Linux XP2 RVA 0x2539a90
PlotAdjacentBuildingTypeMatches::PlotAdjacentBuildingTypeMatches(Simulation::Requirements::PlotConditions& data)
    : AdjacentPlotRequirement(data) {}

// Linux XP2 RVA 0x25404b0
PlotAdjacentToWonder::PlotAdjacentToWonder(Simulation::Requirements::PlotConditions& data)
    : AdjacentPlotRequirement(data) {}

// Linux XP2 RVA 0x25d2a90
PlotAdjacentDistrictTypeMatches::PlotAdjacentDistrictTypeMatches(Simulation::Requirements::PlotConditions& data)
    : AdjacentPlotRequirement(data) {}

// Linux XP2 RVA 0x25d5610
PlotDistrictIsFunctioning::PlotDistrictIsFunctioning(Simulation::Requirements::PlotConditions& data)
    : Simulation::Requirements::PlotLeaf(data) {}

// Linux XP2 RVA 0x25d5ea0
PlotDistrictTagMatches::PlotDistrictTagMatches(Simulation::Requirements::PlotConditions& data)
    : Simulation::Requirements::PlotLeaf(data) {}

// Linux XP2 RVA 0x25d6750
PlotDistrictTypeMatches::PlotDistrictTypeMatches(Simulation::Requirements::PlotConditions& data)
    : Simulation::Requirements::PlotLeaf(data) {}

// Linux XP2 RVA 0x25d6fe0
PlotHasAnyDistrict::PlotHasAnyDistrict(Simulation::Requirements::PlotConditions& data)
    : Simulation::Requirements::PlotLeaf(data) {}

// Linux XP2 RVA 0x238e9b0
bool PlotNearCapital::PlotRequirement_OnInitialize(const Simulation::Requirements::Parameters& p) {
    GameEffects::ArgumentProcessor args(p.definition->GetArguments(), {});
    m_iMinDistance = std::max(0, args.GetNumericValue("MinDistance", 0) >> 8);
    m_iMaxDistance = std::min(999, args.GetNumericValue("MaxDistance", 999 * 256) >> 8);
    events_.Clear();
    if (!data_.player || data_.player(GetSubject()) == -1 || !data_.city_signals) return false;
    events_.handles.push_back(data_.city_signals->capital_changed.Subscribe(
        // Linux XP2 RVA 0x2407030
        [this](const Simulation::Requirements::CityView& city) { OnCapitalCityChanged(city.identity.owner); }));
    return true;
}

// Linux XP2 RVA 0x238eb90
GameEffects::RequirementState PlotNearCapital::TestPlot(const Plot* plot) {
    if (!plot || !data_.player) return GameEffects::RequirementState::NotMet;
    const auto owner = data_.player(GetSubject());
    const auto& build = data_.terrain.world.build;
    const auto& players = build.game.grants.game.players;
    if (Hash(owner) >= players.size()) return GameEffects::RequirementState::NotMet;
    const auto* capital = Simulation::Elimination::World::GetCapitalCity(players[owner], build.game, owner);
    if (!capital) return GameEffects::RequirementState::NotMet;
    const auto& map = build.yields.map;
    const auto* origin = capital->GetPlot(map);
    if (!origin) return GameEffects::RequirementState::NotMet;
    const auto distance = map.GetPlotDistance(origin->index, plot->index);
    return distance >= m_iMinDistance && distance <= m_iMaxDistance ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x238ec40
void PlotNearCapital::OnCapitalCityChanged(Int owner) {
    if (data_.player && data_.player(GetSubject()) == owner) Invalidate();
}

// Linux XP2 RVA 0x23c4c50
bool PlotAdjacentTerrainTypeMatches::AdjacentPlotRequirement_OnInitialize(const Simulation::Requirements::Parameters& p) {
    m_eTerrainType = Arguments(p).terrain;
    events_.Clear();
    events_.handles.push_back(data_.GetSignals().plot_annexed.Subscribe(
        [weak = weak_from_this()](Int, GameCore::City::Instance*, const Plot* plot, Simulation::WorkerCityID) {
            if (auto ptr = weak.lock()) static_cast<PlotAdjacentTerrainTypeMatches&>(*ptr).OnPlotChanged(plot);
        }));
    return true;
}

// Linux XP2 RVA 0x23c4f10
GameEffects::RequirementState PlotAdjacentTerrainTypeMatches::TestAdjacentPlot(const Plot*, const Plot* neighbor) {
    return Tile(*neighbor).GetTerrainType() == m_eTerrainType ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23c4f30
void PlotAdjacentTerrainTypeMatches::OnPlotChanged(const Plot* plot) {
    if (data_.SubjectAt(GetSubject(), plot)) SetState(true);
}

// Linux XP2 RVA 0x23c5690
bool PlotAnyAdjacentResource::AdjacentPlotRequirement_OnInitialize(const Simulation::Requirements::Parameters&) {
    events_.Clear();
    auto weak = weak_from_this();
    auto& signals = data_.GetSignals();
    events_.handles.push_back(signals.plot_annexed.Subscribe(
        [weak](Int, GameCore::City::Instance*, const Plot* plot, Simulation::WorkerCityID) {
            if (auto ptr = weak.lock()) static_cast<PlotAnyAdjacentResource&>(*ptr).OnResourceChanged(plot);
        }));
    events_.handles.push_back(signals.resource_harvested.Subscribe([weak](const Plot* plot, Int) {
        if (auto ptr = weak.lock()) static_cast<PlotAnyAdjacentResource&>(*ptr).OnResourceChangedConst(plot);
    }));
    events_.handles.push_back(signals.player_resources_plot_visibility_changed.Subscribe(
        [weak](GameCore::Player::Instance*, Int, const Plot* plot) {
            if (auto ptr = weak.lock()) static_cast<PlotAnyAdjacentResource&>(*ptr).OnResourceChangedConst(plot);
        }));
    return true;
}

// Linux XP2 RVA 0x23c5b80
GameEffects::RequirementState PlotAnyAdjacentResource::TestAdjacentPlot(const Plot* center, const Plot* neighbor) {
    if (!neighbor || Simulation::GrowthPlots::GetResourceType(Tile(*neighbor)) == -1) return GameEffects::RequirementState::NotMet;
    const auto id = Tile(*neighbor).GetOwner();
    if (id == -1) return GameEffects::RequirementState::NotMet;
    const auto& rules = data_.terrain.world.build.yields;
    const auto* owner = rules.players.GetValidPlayer(id);
    // XP2 asks the neighbor's owner about the center tile's resource.
    return owner && rules.IsResourceVisible(*owner, Simulation::GrowthPlots::GetResourceType(Tile(*center))) ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23c5bf0
void PlotAnyAdjacentResource::OnResourceChanged(const Plot* plot) {
    if (data_.SubjectAt(GetSubject(), plot)) SetState(true);
}

// Linux XP2 RVA 0x23c5c40
void PlotAnyAdjacentResource::OnResourceChangedConst(const Plot* plot) {
    if (data_.SubjectAt(GetSubject(), plot)) SetState(true);
}

// Linux XP2 RVA 0x238da00
bool PlotImprovementTagMatches::PlotRequirement_OnInitialize(const Simulation::Requirements::Parameters& p) {
    m_Tag = Arguments(p).tag;
    events_.Clear();
    events_.handles.push_back(data_.GetSignals().improvement_constructed.Subscribe(
        [this](const Plot* plot, const GameCore::ImprovementInitializationParameters&) { OnImprovementConstructedOrDestroyed(plot); }));
    events_.handles.push_back(data_.GetSignals().improvement_destroyed.Subscribe(
        [this](const Plot* plot, Int, Int, bool) { OnImprovementConstructedOrDestroyed(plot); }));
    return true;
}

// Linux XP2 RVA 0x238dce0
GameEffects::RequirementState PlotImprovementTagMatches::TestPlot(const Plot* plot) {
    const auto& tile = Tile(*plot);
    const auto type = Hash(tile.GetImprovementType());
    const auto& rows = Definitions().improvements;
    if (type >= rows.size() || tile.IsImprovementPillaged()) return GameEffects::RequirementState::NotMet;
    return data_.tags && data_.tags->HasTag(rows[type].hash, m_Tag) ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x238dd60
void PlotImprovementTagMatches::OnImprovementConstructedOrDestroyed(const Plot* plot) {
    const auto* current = data_.subject.plot(GetSubject());
    if (current && current->index == plot->index) SetState(true);
}

// Linux XP2 RVA 0x2373b90
bool AdjacentPlotRequirement::AdjacentPlotRequirement_OnInitialize(const Simulation::Requirements::Parameters&) { return true; }

// Linux XP2 RVA 0x2373ba0
bool AdjacentPlotRequirement::PlotRequirement_OnInitialize(const Simulation::Requirements::Parameters& parameters) {
    const auto defaults = Arguments(parameters);
    ArgumentProcessor args(parameters.definition->GetArguments(), {});
    minimum_ = static_cast<std::uint8_t>(Simulation::PlayerEffects::AsInt(args.GetNumericValue("MinRange", defaults.min_range_q8)));
    maximum_ = static_cast<std::uint8_t>(Simulation::PlayerEffects::AsInt(args.GetNumericValue("MaxRange", defaults.max_range_q8)));
    return AdjacentPlotRequirement_OnInitialize(parameters);
}

// Linux XP2 RVA 0x2373ca0
GameEffects::RequirementState AdjacentPlotRequirement::TestPlot(const Plot* center) {
    if (!center) return GameEffects::RequirementState::NotMet;
    const auto& map = data_.terrain.world.build.yields.map;
    bool any = false;
    if (IsFixedPlot()) {
        bool all_always = true, all_never = true;
        map.IterateNeighbors(center, maximum_,
            // Linux XP2 RVA 0x23fd010
            [&](const Plot* plot) {
                if (!all_always && !all_never && any) return;
                if (map.GetPlotDistance(center->index, plot->index) < minimum_) return;
                switch (TestAdjacentPlot(center, plot)) {
                case GameEffects::RequirementState::Met: all_never = all_always = false; any = true; break;
                case GameEffects::RequirementState::NotMet: all_never = all_always = false; break;
                case GameEffects::RequirementState::AlwaysMet: all_never = false; any = true; break;
                case GameEffects::RequirementState::NeverMet: all_always = false; break;
                default: break;
                }
            });
        if (all_never) return GameEffects::RequirementState::NeverMet;
        if (all_always) return GameEffects::RequirementState::AlwaysMet;
    } else {
        map.IterateNeighbors(center, maximum_,
            // Linux XP2 RVA 0x23fd1b0
            [&](const Plot* plot) {
                if (any || map.GetPlotDistance(center->index, plot->index) < minimum_) return;
                const auto result = TestAdjacentPlot(center, plot);
                any = result == GameEffects::RequirementState::Met || result == GameEffects::RequirementState::AlwaysMet;
            });
    }
    return any ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x238a270
std::string_view PlotAdjacentFeatureTypeMatches::GetTypeName() { return "REQUIREMENT_PLOT_ADJACENT_FEATURE_TYPE_MATCHES"; }

// Linux XP2 RVA 0x238a290
bool PlotAdjacentFeatureTypeMatches::AdjacentPlotRequirement_OnInitialize(const Simulation::Requirements::Parameters& p) {
    ArgumentProcessor args(p.definition->GetArguments(), {});
    feature_ = args.FindArgument("FeatureType")
        ? Int(args.GetDefinitionIndex("FeatureType", GameCore::Definitions::GetFeatureDefinitions(), UINT32_MAX))
        : Arguments(p).feature;
    mutable_ = MutableFeature(feature_);
    WatchFeature(
        // Linux XP2 RVA 0x2405780
        [this](const Plot*, Int feature) { OnFeaturePlacedOrRemoved(feature); });
    return true;
}

// Linux XP2 RVA 0x238a510
void PlotAdjacentFeatureTypeMatches::OnFeaturePlacedOrRemoved(Int feature) {
    if (feature == feature_) SetState(true);
}

// Linux XP2 RVA 0x238a4e0
GameEffects::RequirementState PlotAdjacentFeatureTypeMatches::TestAdjacentPlot(const Plot*, const Plot* plot) {
    if (plot && Simulation::TeleportOperations::GetFeatureType(Tile(*plot)) == feature_) return GameEffects::RequirementState::Met;
    return mutable_ ? GameEffects::RequirementState::NotMet : GameEffects::RequirementState::NeverMet;
}

// Linux XP2 RVA 0x238bc50
std::string_view PlotAdjacentToCoast::GetTypeName() { return "REQUIREMENT_PLOT_ADJACENT_TO_COAST"; }

// Linux XP2 RVA 0x238bc70
GameEffects::RequirementState PlotAdjacentToCoast::TestAdjacentPlot(const Plot*, const Plot* plot) {
    return Simulation::Requirements::AdjacentState(IsFixedPlot(), plot && Shallow(*plot));
}

// Linux XP2 RVA 0x238bcb0
std::string_view PlotAdjacentToLake::GetTypeName() { return "REQUIREMENT_PLOT_ADJACENT_TO_LAKE"; }

// Linux XP2 RVA 0x238bcd0
GameEffects::RequirementState PlotAdjacentToLake::TestAdjacentPlot(const Plot*, const Plot* plot) {
    return Simulation::Requirements::AdjacentState(IsFixedPlot(), plot && data_.terrain.land.IsLake(*plot));
}

// Linux XP2 RVA 0x238bd10
std::string_view PlotAdjacentToMountain::GetTypeName() { return "REQUIREMENT_PLOT_ADJACENT_TO_MOUNTAIN"; }

// Linux XP2 RVA 0x238bd30
GameEffects::RequirementState PlotAdjacentToMountain::TestAdjacentPlot(const Plot*, const Plot* plot) {
    return Simulation::Requirements::AdjacentState(IsFixedPlot(), plot && Simulation::Stats::IsMountain(Tile(*plot)));
}

// Linux XP2 RVA 0x238bd70
std::string_view PlotAdjacentToNaturalWonder::GetTypeName() { return "REQUIREMENT_PLOT_ADJACENT_TO_NATURAL_WONDER"; }

// Linux XP2 RVA 0x238bd90
GameEffects::RequirementState PlotAdjacentToNaturalWonder::TestAdjacentPlot(const Plot*, const Plot* plot) {
    return Simulation::Requirements::AdjacentState(IsFixedPlot(), plot && Tile(*plot).IsNaturalWonder(Definitions()));
}

// Linux XP2 RVA 0x238c2f0
std::string_view PlotAdjacentToRiver::GetTypeName() { return "REQUIREMENT_PLOT_ADJACENT_TO_RIVER"; }

// Linux XP2 RVA 0x238c310
GameEffects::RequirementState PlotAdjacentToRiver::TestPlot(const Plot* plot) {
    return Simulation::Requirements::AdjacentState(IsFixedPlot(), plot && GameCore::Map::Plot::Instance{data_.terrain, *plot}.IsRiver());
}

// Linux XP2 RVA 0x238cc50
std::string_view PlotFeatureTagMatches::GetTypeName() { return "REQUIREMENT_PLOT_FEATURE_TAG_MATCHES"; }

// Linux XP2 RVA 0x238cc70
bool PlotFeatureTagMatches::PlotRequirement_OnInitialize(const Simulation::Requirements::Parameters& p) {
    ArgumentProcessor args(p.definition->GetArguments(), {});
    tag_ = args.FindArgument("Tag") ? args.GetStringValue("Tag", "") : Arguments(p).tag;
    WatchFeature(
        // Linux XP2 RVA 0x24062c0
        [this](const Plot*, Int) { OnFeaturePlacedOrRemoved(); });
    return true;
}

// Linux XP2 RVA 0x238cf80
void PlotFeatureTagMatches::OnFeaturePlacedOrRemoved() {
    Invalidate();
}

// Linux XP2 RVA 0x238cf20
GameEffects::RequirementState PlotFeatureTagMatches::TestPlot(const Plot* plot) {
    if (!plot) return GameEffects::RequirementState::NotMet;
    const auto feature = Hash(Simulation::TeleportOperations::GetFeatureType(Tile(*plot)));
    const auto& rows = Definitions().features;
    if (feature >= rows.size() || !data_.tags) return GameEffects::RequirementState::NotMet;
    return data_.tags->HasTag(rows[feature].hash, tag_) ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x238cf90
std::string_view PlotFeatureTypeMatches::GetTypeName() { return "REQUIREMENT_PLOT_FEATURE_TYPE_MATCHES"; }

// Linux XP2 RVA 0x238cfe0
bool PlotFeatureTypeMatches::PlotRequirement_OnInitialize(const Simulation::Requirements::Parameters& p) {
    ArgumentProcessor args(p.definition->GetArguments(), {});
    feature_ = args.FindArgument("FeatureType")
        ? Int(args.GetDefinitionIndex("FeatureType", GameCore::Definitions::GetFeatureDefinitions(), UINT32_MAX))
        : Arguments(p).feature;
    mutable_ = MutableFeature(feature_);
    WatchFeature(
        // Linux XP2 RVA 0x24063a0
        [this](const Plot*, Int feature) { OnFeaturePlacedOrRemoved(feature); });
    return true;
}

// Linux XP2 RVA 0x238d260
void PlotFeatureTypeMatches::OnFeaturePlacedOrRemoved(Int feature) {
    if (feature == feature_) Invalidate();
}

// Linux XP2 RVA 0x238d230
GameEffects::RequirementState PlotFeatureTypeMatches::TestPlot(const Plot* plot) {
    if (plot && Simulation::TeleportOperations::GetFeatureType(Tile(*plot)) == feature_) return GameEffects::RequirementState::Met;
    return mutable_ ? GameEffects::RequirementState::NotMet : GameEffects::RequirementState::NeverMet;
}

// Linux XP2 RVA 0x238e6b0
std::string_view PlotIsCoast::GetTypeName() { return "REQUIREMENT_PLOT_IS_COAST"; }

// Linux XP2 RVA 0x238e6d0
GameEffects::RequirementState PlotIsCoast::TestPlot(const Plot* plot) {
    return plot && Shallow(*plot) ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x238e6f0
std::string_view PlotIsCoastalLand::GetTypeName() { return "REQUIREMENT_PLOT_IS_COASTAL_LAND"; }

// Linux XP2 RVA 0x238e710
GameEffects::RequirementState PlotIsCoastalLand::TestPlot(const Plot* plot) {
    return plot && data_.terrain.world.build.game.IsCoastalLand(*plot, -1) ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x238e730
std::string_view PlotIsFreshWater::GetTypeName() { return "REQUIREMENT_PLOT_IS_FRESH_WATER"; }

// Linux XP2 RVA 0x238e750
GameEffects::RequirementState PlotIsFreshWater::TestPlot(const Plot* plot) {
    return plot && GameCore::Map::Plot::Instance{data_.terrain, *plot}.IsFreshWater() ? GameEffects::RequirementState::AlwaysMet : GameEffects::RequirementState::NeverMet;
}

// Linux XP2 RVA 0x238e770
std::string_view PlotIsHills::GetTypeName() { return "REQUIREMENT_PLOT_IS_HILLS"; }

// Linux XP2 RVA 0x238e790
GameEffects::RequirementState PlotIsHills::TestPlot(const Plot* plot) {
    return plot && Tile(*plot).IsHills(Definitions()) ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x238e7b0
std::string_view PlotIsLake::GetTypeName() { return "REQUIREMENT_PLOT_IS_LAKE"; }

// Linux XP2 RVA 0x238e7d0
GameEffects::RequirementState PlotIsLake::TestPlot(const Plot* plot) {
    return plot && data_.terrain.land.IsLake(*plot) ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x238e7f0
std::string_view PlotIsOwnerCapitalContinent::GetTypeName() { return "REQUIREMENT_PLOT_IS_OWNER_CAPITAL_CONTINENT"; }

// Linux XP2 RVA 0x238e810
GameEffects::RequirementState PlotIsOwnerCapitalContinent::TestPlot(const Plot* plot) {
    if (!plot || Tile(*plot).GetOwner() == -1) return GameEffects::RequirementState::NotMet;
    const auto& player = data_.terrain.world.build.game.players.at(Tile(*plot).GetOwner());
    const bool has_capital = std::ranges::any_of(player.cities, [](const auto& entry) {
        return entry.second.identity.capital;
    });
    return has_capital && Tile(*plot).GetContinentType() != player.home_continent ? GameEffects::RequirementState::NotMet : GameEffects::RequirementState::Met;
}

// Linux XP2 RVA 0x238fe10
std::string_view PlotTerrainClassMatches::GetTypeName() { return "REQUIREMENT_PLOT_TERRAIN_CLASS_MATCHES"; }

// Linux XP2 RVA 0x238fe90
bool PlotTerrainClassMatches::PlotRequirement_OnInitialize(const Simulation::Requirements::Parameters& p) {
    ArgumentProcessor args(p.definition->GetArguments(), {});
    hash_ = args.FindArgument("TerrainClass")
        ? Hash(args.GetDefinitionHash("TerrainClass", GameCore::Definitions::GetTerrainClassDefinitions(), 0))
        : Arguments(p).terrain_class;
    return true;
}

// Linux XP2 RVA 0x238ff00
GameEffects::RequirementState PlotTerrainClassMatches::TestPlot(const Plot* plot) {
    if (!plot || !hash_) return GameEffects::RequirementState::NeverMet;
    const auto type = Hash(Tile(*plot).GetTerrainType());
    const auto& rows = Definitions().terrains;
    if (type >= rows.size()) return GameEffects::RequirementState::NeverMet;
    for (auto index : rows[type].classes) {
        if (Hash(index) < data_.terrain_classes.size() && data_.terrain_classes[index] == hash_)
            return GameEffects::RequirementState::AlwaysMet;
    }
    return GameEffects::RequirementState::NeverMet;
}

// Linux XP2 RVA 0x238ffb0
std::string_view PlotTerrainTypeMatches::GetTypeName() { return "REQUIREMENT_PLOT_TERRAIN_TYPE_MATCHES"; }

// Linux XP2 RVA 0x238ffd0
bool PlotTerrainTypeMatches::PlotRequirement_OnInitialize(const Simulation::Requirements::Parameters& p) {
    ArgumentProcessor args(p.definition->GetArguments(), {});
    terrain_ = args.FindArgument("TerrainType")
        ? Int(args.GetDefinitionIndex("TerrainType", GameCore::Definitions::GetTerrainDefinitions(), UINT32_MAX))
        : Arguments(p).terrain;
    return true;
}

// Linux XP2 RVA 0x2390040
GameEffects::RequirementState PlotTerrainTypeMatches::TestPlot(const Plot* plot) {
    return plot && Tile(*plot).GetTerrainType() == terrain_ ? GameEffects::RequirementState::AlwaysMet : GameEffects::RequirementState::NeverMet;
}

// Linux XP2 RVA 0x23c70f0
std::string_view PlotHasAnyFeature::GetTypeName() { return "REQUIREMENT_PLOT_HAS_ANY_FEATURE"; }

// Linux XP2 RVA 0x23c7110
bool PlotHasAnyFeature::PlotRequirement_OnInitialize(const Simulation::Requirements::Parameters&) {
    DisconnectFeature();
    auto& signals = data_.GetSignals();
    const std::weak_ptr weak = std::static_pointer_cast<PlotHasAnyFeature>(shared_from_this());
    // Linux XP2 RVA 0x23c7350
    // Linux XP2 RVA 0x24182d0
    // Linux XP2 RVA 0x23c73a0
    // Linux XP2 RVA 0x2418310
    auto placed = [weak](const Plot* plot, Int feature) {
        if (auto self = weak.lock()) self->OnFeatureChanged(plot, feature);
    };
    placed_ = signals.feature_placed.Subscribe(std::move(placed));
    // Linux XP2 RVA 0x23c73b0
    // Linux XP2 RVA 0x2418470
    // Linux XP2 RVA 0x23c7400
    // Linux XP2 RVA 0x24184b0
    auto removed = [weak](const Plot* plot, Int feature) {
        if (auto self = weak.lock()) self->OnFeatureChanged(plot, feature);
    };
    removed_ = signals.feature_removed.Subscribe(std::move(removed));
    return true;
}

// Linux XP2 RVA 0x23c74e0
void PlotHasAnyFeature::OnFeatureChanged(const Plot* plot, Int) {
    if (!plot) return;
    if (queries_.plot_index) {
        if (queries_.plot_index(GetSubject()) != plot->index) return;
    } else {
        const auto* current = queries_.plot(GetSubject());
        if (!current || current->index != plot->index) return;
    }
    SetState(true);
}

// Linux XP2 RVA 0x23c74b0
GameEffects::RequirementState PlotHasAnyFeature::TestPlot(const Plot* plot) {
    return plot && Simulation::TeleportOperations::GetFeatureType(Tile(*plot)) != -1 ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23c7b50
std::string_view PlotIsImpassable::GetTypeName() { return "REQUIREMENT_PLOT_IS_IMPASSABLE"; }

// Linux XP2 RVA 0x23c7b70
GameEffects::RequirementState PlotIsImpassable::TestPlot(const Plot* plot) {
    return plot && Simulation::TeleportOperations::IsImpassable(Tile(*plot)) ? GameEffects::RequirementState::AlwaysMet : GameEffects::RequirementState::NeverMet;
}

// Linux XP2 RVA 0x23c7ba0
std::string_view PlotIsMountain::GetTypeName() { return "REQUIREMENT_PLOT_IS_MOUNTAIN"; }

// Linux XP2 RVA 0x23c7bc0
GameEffects::RequirementState PlotIsMountain::TestPlot(const Plot* plot) {
    return plot && Simulation::Stats::IsMountain(Tile(*plot)) ? GameEffects::RequirementState::AlwaysMet : GameEffects::RequirementState::NeverMet;
}

} // namespace GameEffects::Requirements

namespace Simulation::Requirements {

bool PlotConditions::SubjectAt(const Object& object, const Plot* p) const {
    if (!p || (has_plot && !has_plot(object))) return false;
    if (subject.plot_index) return subject.plot_index(object) == p->index;
    const auto* current = subject.plot(object);
    return current && current->index == p->index;
}

PlotSubscriptions::~PlotSubscriptions() { Clear(); }

void PlotSubscriptions::Clear() {
    for (auto& unsub : handles) unsub();
    handles.clear();
}

void PlotSubscriptions::Improvements(PlotConditions& data,
    Signal<const GameCore::Map::IInstance::Plot*, std::int32_t>::Callback constructed,
    Signal<const GameCore::Map::IInstance::Plot*, std::int32_t, std::int32_t>::Callback destroyed,
    Signal<const GameCore::Map::IInstance::Plot*, std::int32_t>::Callback pillaged,
    Signal<const GameCore::Map::IInstance::Plot*, std::int32_t>::Callback repaired) {
    handles.push_back(data.constructed.Subscribe(std::move(constructed)));
    handles.push_back(data.destroyed.Subscribe(std::move(destroyed)));
    handles.push_back(data.pillaged.Subscribe(pillaged));
    handles.push_back(data.repaired.Subscribe(repaired ? std::move(repaired) : std::move(pillaged)));
}

const GameCore::Definition::Resource* PlotBindings::ResourceAt(const Plot* plot) const {
    if (!plot) return nullptr;
    const auto resource = Hash(GrowthPlots::GetResourceType(Tile(*plot)));
    const auto& rows = Definitions().resources;
    return resource < rows.size() ? &rows[resource] : nullptr;
}

void PlotLeaf::RefreshPlot(const Plot* plot) {
    if (data_.SubjectAt(GetSubject(), plot)) SetState(true);
}

void PlotLeaf::RefreshPlayer(Int player) {
    if (player != -1 && data_.player && data_.player(GetContext()) == player) SetState(true);
}

}

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x238b590
std::string_view PlotAdjacentImprovementTypeMatches::GetTypeName() { return "REQUIREMENT_PLOT_ADJACENT_IMPROVEMENT_TYPE_MATCHES"; }

// Linux XP2 RVA 0x238b5b0
bool PlotAdjacentImprovementTypeMatches::AdjacentPlotRequirement_OnInitialize(const Simulation::Requirements::Parameters& p) {
    ArgumentProcessor args(p.definition->GetArguments(), {});
    improvement_ = args.FindArgument("ImprovementType")
        ? Int(args.GetDefinitionIndex("ImprovementType", GameCore::Definitions::GetImprovementDefinitions(), UINT32_MAX))
        : Arguments(p).improvement;
    events_.Clear();
    // The destruction callback passes the player argument in edx to the type filter.
    auto& signals = data_.GetSignals();
    events_.handles.push_back(signals.improvement_constructed.Subscribe(
        // Linux XP2 RVA 0x2405a20
        [this](const Plot*, const GameCore::ImprovementInitializationParameters& params) { OnImprovementConstructedOrDestroyed(params.type); }));
    events_.handles.push_back(signals.improvement_destroyed.Subscribe(
        // Linux XP2 RVA 0x2405b40
        [this](const Plot*, Int player, Int, bool) { OnImprovementConstructedOrDestroyed(player); }));
    // Linux XP2 RVA 0x2405c60
    const auto changed = [this](const Plot*, Int type) { OnImprovementConstructedOrDestroyed(type); };
    events_.handles.push_back(signals.improvement_pillaged.Subscribe(changed));
    events_.handles.push_back(signals.improvement_repaired.Subscribe(changed));
    return true;
}

// Linux XP2 RVA 0x238b920
GameEffects::RequirementState PlotAdjacentImprovementTypeMatches::TestAdjacentPlot(const Plot*, const Plot* plot) {
    return plot && Tile(*plot).GetImprovementType() == improvement_ &&
           !Tile(*plot).IsImprovementPillaged() ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x238b960
void PlotAdjacentImprovementTypeMatches::OnImprovementConstructedOrDestroyed(Int type) {
    if (type == improvement_) SetState(true);
}

// Linux XP2 RVA 0x238b980
std::string_view PlotAdjacentResourceClassTypeMatches::GetTypeName() { return "REQUIREMENT_PLOT_ADJACENT_RESOURCE_CLASS_TYPE_MATCHES"; }

// Linux XP2 RVA 0x238b9a0
bool PlotAdjacentResourceClassTypeMatches::AdjacentPlotRequirement_OnInitialize(const Simulation::Requirements::Parameters& p) {
    class_ = Arguments(p).resource_class;
    events_.Clear();
    events_.handles.push_back(data_.GetSignals().resource_harvested.Subscribe(
        // Linux XP2 RVA 0x2405d80
        [this](const Plot*, Int) { OnResourceHarvested(); }));
    return true;
}

// Linux XP2 RVA 0x238bbd0
GameEffects::RequirementState PlotAdjacentResourceClassTypeMatches::TestAdjacentPlot(const Plot*, const Plot* plot) {
    const auto* row = ResourceAt(plot);
    return row && row->class_name == class_ ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x238bc40
void PlotAdjacentResourceClassTypeMatches::OnResourceHarvested() {
    Invalidate();
}

// Linux XP2 RVA 0x238d270
std::string_view PlotHasAnyImprovement::GetTypeName() { return "REQUIREMENT_PLOT_HAS_ANY_IMPROVEMENT"; }

// Linux XP2 RVA 0x238d290
bool PlotHasAnyImprovement::PlotRequirement_OnInitialize(const Simulation::Requirements::Parameters&) {
    events_.Clear();
    auto& signals = data_.GetSignals();
    events_.handles.push_back(signals.improvement_constructed.Subscribe(
        // Linux XP2 RVA 0x2406480
        [this](const Plot* p, const GameCore::ImprovementInitializationParameters&) { OnImprovementConstructedOrDestroyed(p); }));
    events_.handles.push_back(signals.improvement_destroyed.Subscribe(
        // Linux XP2 RVA 0x2406560
        [this](const Plot* p, Int, Int, bool) { OnImprovementConstructedOrDestroyed(p); }));
    events_.handles.push_back(signals.improvement_pillaged.Subscribe(
        // Linux XP2 RVA 0x2406640
        [this](const Plot* p, Int) { OnImprovementConstructedOrDestroyed(p); }));
    events_.handles.push_back(signals.improvement_repaired.Subscribe(
        // Linux XP2 RVA 0x2406720
        [this](const Plot* p, Int) { OnImprovementConstructedOrDestroyed(p); }));
    return true;
}

// Linux XP2 RVA 0x238d5d0
GameEffects::RequirementState PlotHasAnyImprovement::TestPlot(const Plot* plot) {
    return plot && Tile(*plot).GetImprovementType() != -1 ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x238d600
void PlotHasAnyImprovement::OnImprovementConstructedOrDestroyed(const Plot* plot) {
    RefreshPlot(plot);
}

// Linux XP2 RVA 0x238ddc0
std::string_view PlotImprovementTypeMatches::GetTypeName() { return "REQUIREMENT_PLOT_IMPROVEMENT_TYPE_MATCHES"; }

// Linux XP2 RVA 0x238dde0
bool PlotImprovementTypeMatches::OnInitialize(const Simulation::Requirements::Parameters& p) {
    if (!data_.subject.plot || (data_.has_plot && !data_.has_plot(GetSubject()))) return false;
    ArgumentProcessor args(p.definition->GetArguments(), {});
    if (args.FindArgument("ImprovementType"))
        improvement_ = int(args.GetDefinitionIndex("ImprovementType", GameCore::Definitions::GetImprovementDefinitions(), UINT32_MAX));
    else
        improvement_ = data_.arguments ? data_.arguments(p).improvement : -1;
    fixed_ = !data_.fixed_location || data_.fixed_location(GetSubject());
    player_ = data_.player ? data_.player(GetSubject()) : -1;
    events_.Clear();
    auto& signals = data_.GetSignals();
    events_.handles.push_back(signals.improvement_constructed.Subscribe(
        // Linux XP2 RVA 0x2406bd0
        [this](const Plot* p, const GameCore::ImprovementInitializationParameters&) { OnImprovementConstructedOrDestroyed(p); }));
    events_.handles.push_back(signals.improvement_destroyed.Subscribe(
        // Linux XP2 RVA 0x2406cb0
        [this](const Plot* p, Int, Int, bool) { OnImprovementConstructedOrDestroyed(p); }));
    // Linux XP2 RVA 0x2406d90
    const auto changed = [this](const Plot* p, Int) { OnImprovementConstructedOrDestroyed(p); };
    events_.handles.push_back(signals.improvement_pillaged.Subscribe(changed));
    events_.handles.push_back(signals.improvement_repaired.Subscribe(changed));
    if (data_.subject.unit_moves) {
        if (auto* moves = data_.subject.unit_moves(GetSubject()))
            events_.handles.push_back(moves->Subscribe(
                // Linux XP2 RVA 0x2406e70
                [this] { Invalidate(); }));
    }
    return true;
}

// Linux XP2 RVA 0x238e2d0
GameEffects::RequirementState PlotImprovementTypeMatches::Test() {
    if (!data_.subject.plot || (data_.has_plot && !data_.has_plot(GetSubject()))) return GameEffects::RequirementState::NeverMet;
    const auto* plot = data_.subject.plot(GetSubject());
    if (!plot) return GameEffects::RequirementState::NotMet;
    const IPlotYieldsInterface* yields = data_.plot_yields ? data_.plot_yields(GetSubject())
        : Simulation::Requirements::Interface<IPlotYieldsInterface>(GetSubject());
    if (yields) {
        const auto type = int(yields->GetPlotYields().GetImprovementOverride());
        if (type != -1 && type == improvement_) return GameEffects::RequirementState::Met;
    }
    const auto& builder = data_.terrain.world.build;
    const auto& tile = builder.yields.plots.at(plot->index);
    if (tile.GetImprovementType() == improvement_ && !tile.IsImprovementPillaged()) return GameEffects::RequirementState::Met;
    return builder.CanEverHave(improvement_, player_) ? GameEffects::RequirementState::NotMet : GameEffects::RequirementState::NeverMet;
}

// Linux XP2 RVA 0x238e3b0
void PlotImprovementTypeMatches::OnImprovementConstructedOrDestroyed(const Plot* plot) {
    if (data_.SubjectAt(GetSubject(), plot)) SetState(true);
}

// Linux XP2 RVA 0x238f240
std::string_view PlotResourceClassTypeMatches::GetTypeName() { return "REQUIREMENT_PLOT_RESOURCE_CLASS_TYPE_MATCHES"; }

// Linux XP2 RVA 0x238f260
bool PlotResourceClassTypeMatches::PlotRequirement_OnInitialize(const Simulation::Requirements::Parameters& p) {
    ArgumentProcessor args(p.definition->GetArguments(), {});
    class_ = args.FindArgument("ResourceClassType") ? args.GetStringValue("ResourceClassType", "") : Arguments(p).resource_class;
    events_.Clear();
    const std::weak_ptr weak = std::static_pointer_cast<PlotResourceClassTypeMatches>(shared_from_this());
    // Linux XP2 RVA 0x238f4c0
    // Linux XP2 RVA 0x2407440
    // Linux XP2 RVA 0x238f510
    // Linux XP2 RVA 0x2407480
    auto harvested = [weak](const Plot* plot, Int) {
        if (auto self = weak.lock()) self->OnResourceChangedConst(plot);
    };
    events_.handles.push_back(data_.GetSignals().resource_harvested.Subscribe(std::move(harvested)));
    return true;
}

// Linux XP2 RVA 0x238f5b0
GameEffects::RequirementState PlotResourceClassTypeMatches::TestPlot(const Plot* plot) {
    const auto* row = ResourceAt(plot);
    return row && row->class_name == class_ ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x238f630
void PlotResourceClassTypeMatches::OnResourceChangedConst(const Plot* plot) {
    RefreshPlot(plot);
}

// Linux XP2 RVA 0x238f680
std::string_view PlotResourceTagMatches::GetTypeName() { return "REQUIREMENT_PLOT_RESOURCE_TAG_MATCHES"; }

// Linux XP2 RVA 0x238f6a0
bool PlotResourceTagMatches::PlotRequirement_OnInitialize(const Simulation::Requirements::Parameters& p) {
    tag_ = Arguments(p).tag;
    return true;
}

// Linux XP2 RVA 0x238f7a0
GameEffects::RequirementState PlotResourceTagMatches::TestPlot(const Plot* plot) {
    const auto* row = ResourceAt(plot);
    return row && data_.tags && data_.tags->HasTag(row->hash, tag_) ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x238f800
std::string_view PlotResourceTypeMatches::GetTypeName() { return "REQUIREMENT_PLOT_RESOURCE_TYPE_MATCHES"; }

// Linux XP2 RVA 0x238f8b0
bool PlotResourceTypeMatches::PlotRequirement_OnInitialize(const Simulation::Requirements::Parameters& p) {
    ArgumentProcessor args(p.definition->GetArguments(), {});
    if (args.FindArgument("ResourceType")) {
        ArgumentProcessor::ArgumentIndexList indices;
        const auto end = args.GetDefinitionIndices("ResourceType", GameCore::Definitions::GetResourceDefinitions(), indices);
        resources_.assign(indices.begin(), end);
    } else {
        resources_ = Arguments(p).resources;
    }
    events_.Clear();
    const std::weak_ptr weak = std::static_pointer_cast<PlotResourceTypeMatches>(shared_from_this());
    // Linux XP2 RVA 0x238fad0
    // Linux XP2 RVA 0x24075e0
    // Linux XP2 RVA 0x238fb20
    // Linux XP2 RVA 0x2407620
    auto harvested = [weak](const Plot* plot, Int) {
        if (auto self = weak.lock()) self->OnResourceChangedConst(plot);
    };
    events_.handles.push_back(data_.GetSignals().resource_harvested.Subscribe(std::move(harvested)));
    return true;
}

// Linux XP2 RVA 0x238fb30
GameEffects::RequirementState PlotResourceTypeMatches::TestPlot(const Plot* plot) {
    for (const auto type : resources_)
        if (plot && type == Simulation::GrowthPlots::GetResourceType(Tile(*plot))) return GameEffects::RequirementState::Met;
    return GameEffects::RequirementState::NeverMet;
}

// Linux XP2 RVA 0x238fba0
void PlotResourceTypeMatches::OnResourceChangedConst(const Plot* plot) {
    RefreshPlot(plot);
}

// Linux XP2 RVA 0x238fc70
std::string_view PlotResourceVisible::GetTypeName() { return "REQUIREMENT_PLOT_RESOURCE_VISIBLE"; }

// Linux XP2 RVA 0x238fc90
bool PlotResourceVisible::PlotRequirement_OnInitialize(const Simulation::Requirements::Parameters&) {
    events_.Clear();
    events_.handles.push_back(data_.GetSignals().tile_resource_visibility_changed.Subscribe(
        // Linux XP2 RVA 0x2407740
        [this](const GameCore::Player::Instance* player, Int) {
            if (player) OnTileResourceVisiblityChanged(player->GetID());
        }));
    return true;
}

// Linux XP2 RVA 0x238fd40
GameEffects::RequirementState PlotResourceVisible::TestPlot(const Plot* plot) {
    const auto player = data_.player ? data_.player(GetContext()) : -1;
    if (!plot || player == -1) return GameEffects::RequirementState::NotMet;
    return data_.terrain.world.build.yields.ReadRevealedResource(player, plot->index) != -1 ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x238fdb0
void PlotResourceVisible::OnTileResourceVisiblityChanged(Int player) {
    RefreshPlayer(player);
}

// Linux XP2 RVA 0x23c7530
std::string_view PlotHasAnyResource::GetTypeName() { return "REQUIREMENT_PLOT_HAS_ANY_RESOURCE"; }

// Linux XP2 RVA 0x23c7550
bool PlotHasAnyResource::PlotRequirement_OnInitialize(const Simulation::Requirements::Parameters&) {
    events_.Clear();
    auto& signals = data_.GetSignals();
    const std::weak_ptr weak = std::static_pointer_cast<PlotHasAnyResource>(shared_from_this());
    // Linux XP2 RVA 0x23c7850
    // Linux XP2 RVA 0x2418610
    // Linux XP2 RVA 0x23c78a0
    // Linux XP2 RVA 0x2418670
    auto annexed = [weak](Int, GameCore::City::Instance*, const Plot* plot, Simulation::WorkerCityID) {
        if (auto self = weak.lock()) self->OnResourceChanged(plot);
    };
    events_.handles.push_back(signals.plot_annexed.Subscribe(std::move(annexed)));
    // Linux XP2 RVA 0x23c78b0
    // Linux XP2 RVA 0x24187d0
    // Linux XP2 RVA 0x23c7900
    // Linux XP2 RVA 0x2418810
    auto harvested = [weak](const Plot* plot, Int) {
        if (auto self = weak.lock()) self->OnResourceChangedConst(plot);
    };
    events_.handles.push_back(signals.resource_harvested.Subscribe(std::move(harvested)));
    // Linux XP2 RVA 0x23c7910
    // Linux XP2 RVA 0x2418970
    // Linux XP2 RVA 0x23c7960
    // Linux XP2 RVA 0x24189b0
    auto owner_visibility = [weak](GameCore::Player::Instance*, Int, const Plot* plot) {
        if (auto self = weak.lock()) self->OnResourceChangedConst(plot);
    };
    events_.handles.push_back(signals.player_resources_plot_visibility_changed.Subscribe(std::move(owner_visibility)));
    return true;
}

// Linux XP2 RVA 0x23c7a40
GameEffects::RequirementState PlotHasAnyResource::TestPlot(const Plot* plot) {
    if (!plot) return GameEffects::RequirementState::NotMet;
    const auto& tile = Tile(*plot);
    const auto type = Simulation::GrowthPlots::GetResourceType(tile);
    if (type == -1) return GameEffects::RequirementState::NotMet;
    if (tile.GetOwner() == -1) return GameEffects::RequirementState::Met;
    const auto& rules = data_.terrain.world.build.yields;
    const auto* owner = rules.players.GetValidPlayer(tile.GetOwner());
    return owner && rules.IsResourceVisible(*owner, type) ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23c7ab0
void PlotHasAnyResource::OnResourceChanged(const Plot* plot) {
    RefreshPlot(plot);
}

// Linux XP2 RVA 0x23c7b00
void PlotHasAnyResource::OnResourceChangedConst(const Plot* plot) {
    RefreshPlot(plot);
}

// Linux XP2 RVA 0x2641520
std::string_view PlotImprovedResourceClassTypeMatches::GetTypeName() { return "REQUIREMENT_PLOT_IMPROVED_RESOURCE_CLASS_TYPE_MATCHES"; }

// Linux XP2 RVA 0x2641540
bool PlotImprovedResourceClassTypeMatches::PlotRequirement_OnInitialize(const Simulation::Requirements::Parameters& p) {
    ArgumentProcessor args(p.definition->GetArguments(), {});
    class_ = args.FindArgument("ResourceClassType") ? args.GetStringValue("ResourceClassType", "") : Arguments(p).resource_class;
    events_.Clear();
    auto& signals = data_.GetSignals();
    const std::weak_ptr weak = std::static_pointer_cast<PlotImprovedResourceClassTypeMatches>(shared_from_this());
    // Linux XP2 RVA 0x26419b0
    // Linux XP2 RVA 0x2641f60
    // Linux XP2 RVA 0x2641a00
    // Linux XP2 RVA 0x2641fa0
    auto harvested = [weak](const Plot* plot, Int) {
        if (auto self = weak.lock()) self->OnResourceChangedConst(plot);
    };
    events_.handles.push_back(signals.resource_harvested.Subscribe(std::move(harvested)));
    events_.handles.push_back(signals.tile_resource_visibility_changed.Subscribe(
        // Linux XP2 RVA 0x26420c0
        [this](const GameCore::Player::Instance* player, Int) {
            if (player) OnTileResourceVisiblityChanged(player->GetID());
        }));
    events_.handles.push_back(signals.improvement_constructed.Subscribe(
        // Linux XP2 RVA 0x26421a0
        [this](const Plot* p, const GameCore::ImprovementInitializationParameters&) { OnImprovementConstructedOrDestroyed(p); }));
    events_.handles.push_back(signals.improvement_destroyed.Subscribe(
        // Linux XP2 RVA 0x2642280
        [this](const Plot* p, Int, Int, bool) { OnImprovementConstructedOrDestroyed(p); }));
    // Linux XP2 RVA 0x2642360
    const auto changed = [this](const Plot* p, Int) { OnImprovementConstructedOrDestroyed(p); };
    events_.handles.push_back(signals.improvement_pillaged.Subscribe(changed));
    events_.handles.push_back(signals.improvement_repaired.Subscribe(changed));
    return true;
}

// Linux XP2 RVA 0x2641be0
GameEffects::RequirementState PlotImprovedResourceClassTypeMatches::TestPlot(const Plot* plot) {
    if (!plot) return GameEffects::RequirementState::NotMet;
    const auto& tile = Tile(*plot);
    if (tile.GetOwner() == -1) return GameEffects::RequirementState::NotMet;
    const auto& builder = data_.terrain.world.build;
    const auto visible = Hash(builder.yields.GetVisibleResource(tile.GetOwner(), Simulation::GrowthPlots::GetResourceType(tile)));
    const auto& rows = Definitions().resources;
    if (visible >= rows.size() || rows[visible].class_name != class_) return GameEffects::RequirementState::NotMet;
    const auto improvement = Hash(tile.GetImprovementType());
    if (improvement >= builder.definitions.size() || tile.IsImprovementPillaged()) return GameEffects::RequirementState::NotMet;
    GameEffects::RequirementState result = GameEffects::RequirementState::NotMet;
    for (const auto& ref : builder.definitions[improvement].resources)
        if (Hash(ref.type) < rows.size() && rows[ref.type].hash == rows[visible].hash) result = GameEffects::RequirementState::Met;
    return result;
}

// Linux XP2 RVA 0x2641d50
void PlotImprovedResourceClassTypeMatches::OnResourceChangedConst(const Plot* plot) {
    RefreshPlot(plot);
}

// Linux XP2 RVA 0x2641da0
void PlotImprovedResourceClassTypeMatches::OnImprovementConstructedOrDestroyed(const Plot* plot) {
    RefreshPlot(plot);
}

// Linux XP2 RVA 0x2641df0
void PlotImprovedResourceClassTypeMatches::OnTileResourceVisiblityChanged(Int player) {
    RefreshPlayer(player);
}

} // namespace GameEffects::Requirements

namespace Simulation::Requirements {

const DistrictWork* PlotBindings::DistrictAt(const Plot* plot) const {
    const auto* state = plot ? Tile(*plot).district : nullptr;
    return state ? state->instance : nullptr;
}

const GameCore::Rules::Districts::Shared::Instance& PlotBindings::Districts() const {
    static const GameCore::Rules::Districts::Shared::Instance defaults{};
    return data_.district_rules ? *data_.district_rules : defaults;
}

void PlotBindings::WatchDistricts(bool functioning, Signal<const DistrictWork&>::Callback constructed,
                              Signal<const DistrictWork&>::Callback changed) {
    events_.Clear();
    events_.handles.push_back(data_.district_constructed.Subscribe(std::move(constructed)));
    events_.handles.push_back(data_.district_destroyed.Subscribe(changed));
    if (functioning) {
        events_.handles.push_back(data_.district_pillaged.Subscribe(changed));
        events_.handles.push_back(data_.district_repaired.Subscribe(std::move(changed)));
    }
}

void PlotLeaf::RefreshDistrict(const DistrictWork& district) {
    if (data_.has_plot && !data_.has_plot(GetSubject())) return;
    const auto location = district.GetLocation(data_.terrain.world.build.yields.map);
    if (data_.location) {
        if (data_.location(GetSubject()) == location) Invalidate();
    } else if (const auto* subject = queries_.plot(GetSubject()); subject && subject->location == location) {
        Invalidate();
    }
}

void PlotBindings::RefreshWonder(GameEffects::Requirements::SimpleRequirement& leaf, Int owner, Int building) {
    if (data_.terrain.land.definitions.contains(building) && data_.city_owner &&
        owner != -1 && data_.city_owner(leaf.GetSubject()) == owner) leaf.Invalidate();
}

}

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2389e60
std::string_view PlotAdjacentBuildingTypeMatches::GetTypeName() { return "REQUIREMENT_PLOT_ADJACENT_BUILDING_TYPE_MATCHES"; }

// Linux XP2 RVA 0x2389ec0
bool PlotAdjacentBuildingTypeMatches::AdjacentPlotRequirement_OnInitialize(const Simulation::Requirements::Parameters& p) {
    ArgumentProcessor args(p.definition->GetArguments(), {});
    building_ = args.FindArgument("BuildingType")
        ? Int(args.GetDefinitionIndex("BuildingType", GameCore::Definitions::GetBuildingDefinitions(), UINT32_MAX))
        : Arguments(p).building;
    if (building_ == -1) return false;
    events_.Clear();
    auto& signals = data_.GetSignals();
    // Linux XP2 RVA 0x24055c0
    const auto change = [this](const GameCore::City::Instance*, Int building, Int, bool) { OnBuildingChanged(building); };
    events_.handles.push_back(signals.building_constructed.Subscribe(change));
    events_.handles.push_back(signals.building_destroyed.Subscribe(change));
    events_.handles.push_back(signals.building_pillage_changed.Subscribe(
        // Linux XP2 RVA 0x24056a0
        [this](const GameCore::City::Instance*, Int building, bool) { OnBuildingChanged(building); }));
    return true;
}

// Linux XP2 RVA 0x238a1a0
GameEffects::RequirementState PlotAdjacentBuildingTypeMatches::TestAdjacentPlot(const Plot*, const Plot* plot) {
    if (!plot) return GameEffects::RequirementState::NotMet;
    const auto& tile = Tile(*plot);
    const auto* city = data_.terrain.world.Find(tile.owner, tile.city_id);
    if (!city) return GameEffects::RequirementState::NotMet;
    const bool pillaged = city->buildings.IsPillaged(building_);
    const auto location = city->buildings.GetBuildingLocation(building_);
    return !pillaged && location == plot->index ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x238a250
void PlotAdjacentBuildingTypeMatches::OnBuildingChanged(Int building) {
    if (building == building_) SetState(true);
}

// Linux XP2 RVA 0x238c350
std::string_view PlotAdjacentToWonder::GetTypeName() { return "REQUIREMENT_PLOT_ADJACENT_TO_WONDER"; }

// Linux XP2 RVA 0x238c370
bool PlotAdjacentToWonder::AdjacentPlotRequirement_OnInitialize(const Simulation::Requirements::Parameters&) {
    events_.Clear();
    auto& signals = data_.GetSignals();
    events_.handles.push_back(signals.building_constructed.Subscribe(
        // Linux XP2 RVA 0x2405f40
        [this](const GameCore::City::Instance* city, Int building, Int, bool) {
            OnBuildingConstructed(city, GameCore::BuildingTypes(building));
        }));
    events_.handles.push_back(signals.building_destroyed.Subscribe(
        // Linux XP2 RVA 0x2406020
        [this](const GameCore::City::Instance* city, Int building, Int, bool) {
            OnBuildingDestroyed(city, GameCore::BuildingTypes(building));
        }));
    events_.handles.push_back(signals.building_pillage_changed.Subscribe(
        // Linux XP2 RVA 0x2406100
        [this](const GameCore::City::Instance* city, Int building, bool) {
            OnBuildingPillageChanged(city, GameCore::BuildingTypes(building));
        }));
    return true;
}

// Linux XP2 RVA 0x238c610
GameEffects::RequirementState PlotAdjacentToWonder::TestAdjacentPlot(const Plot* center, const Plot* plot) {
    if (!plot) return GameEffects::RequirementState::NeverMet;
    const auto& tile = Tile(*plot);
    if (!center || Tile(*center).GetOwner() != tile.GetOwner() || tile.IsDistrictPillaged()) return GameEffects::RequirementState::NotMet;
    return data_.terrain.world.build.yields.IsWonderComplete(tile) ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x238c680
void PlotAdjacentToWonder::OnBuildingConstructed(const GameCore::City::Instance* city, GameCore::BuildingTypes building) {
    if (city) RefreshWonder(*this, city->GetOwner(), int(building));
}

// Linux XP2 RVA 0x238c700
void PlotAdjacentToWonder::OnBuildingDestroyed(const GameCore::City::Instance* city, GameCore::BuildingTypes building) {
    if (city) RefreshWonder(*this, city->GetOwner(), int(building));
}

// Linux XP2 RVA 0x238c780
void PlotAdjacentToWonder::OnBuildingPillageChanged(const GameCore::City::Instance* city, GameCore::BuildingTypes building) {
    if (city) RefreshWonder(*this, city->GetOwner(), int(building));
}

// Linux XP2 RVA 0x238cbe0
std::string_view PlotDistrictIsDefended::GetTypeName() { return "REQUIREMENT_PLOT_DISTRICT_IS_DEFENDED"; }

// Linux XP2 RVA 0x238cc00
GameEffects::RequirementState PlotDistrictIsDefended::TestPlot(const Plot* plot) {
    const auto* district = DistrictAt(plot);
    return district && district->combat && Simulation::DistrictConstruction::IsDefensible(*district) ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23c4760
std::string_view PlotAdjacentDistrictTypeMatches::GetTypeName() { return "REQUIREMENT_PLOT_ADJACENT_DISTRICT_TYPE_MATCHES"; }

// Linux XP2 RVA 0x23c4780
bool PlotAdjacentDistrictTypeMatches::AdjacentPlotRequirement_OnInitialize(const Simulation::Requirements::Parameters& p) {
    ArgumentProcessor args(p.definition->GetArguments(), {});
    district_ = args.FindArgument("DistrictType")
        ? Int(args.GetDefinitionIndex("DistrictType", GameCore::Definitions::GetDistrictDefinitions(), UINT32_MAX))
        : Arguments(p).district;
    events_.Clear();
    auto& signals = data_.GetSignals();
    events_.handles.push_back(signals.district_constructed.Subscribe(
        // Linux XP2 RVA 0x2416f70
        [this](Simulation::DistrictWork* district, bool) {
            if (district) OnDistrictBuiltOrDestroyed(*district);
        }));
    events_.handles.push_back(signals.district_destroyed.Subscribe(
        // Linux XP2 RVA 0x2417050
        [this](const Simulation::DistrictWork* district) {
            if (district) OnDistrictBuiltOrDestroyed(*district);
        }));
    return true;
}

// Linux XP2 RVA 0x23c49b0
GameEffects::RequirementState PlotAdjacentDistrictTypeMatches::TestAdjacentPlot(const Plot*, const Plot* plot) {
    if (!plot) return GameEffects::RequirementState::NotMet;
    const auto& tile = Tile(*plot);
    return Definitions().AreSameOrReplacement(tile.GetDistrictType(), district_) &&
           tile.IsDistrictComplete() && !tile.IsDistrictPillaged() ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23c4a30
void PlotAdjacentDistrictTypeMatches::OnDistrictBuiltOrDestroyed(const Simulation::DistrictWork& district) {
    if (district.GetType() == district_) SetState(true);
}

// Linux XP2 RVA 0x23c5c90
std::string_view PlotDistrictIsFunctioning::GetTypeName() { return "REQUIREMENT_PLOT_DISTRICT_IS_FUNCTIONING"; }

// Linux XP2 RVA 0x23c5cc0
bool PlotDistrictIsFunctioning::PlotRequirement_OnInitialize(const Simulation::Requirements::Parameters&) {
    WatchDistricts(true,
        // Linux XP2 RVA 0x2417b90
        [this](const Simulation::DistrictWork& district) { OnDistrictUpdated(district); },
        // Linux XP2 RVA 0x2417c70
        [this](const Simulation::DistrictWork& district) { OnDistrictUpdated(district); });
    return true;
}

// Linux XP2 RVA 0x23c5fc0
GameEffects::RequirementState PlotDistrictIsFunctioning::TestPlot(const Plot* plot) {
    const auto* district = DistrictAt(plot);
    if (!Districts().IsFunctioning(district)) return GameEffects::RequirementState::NotMet;
    const auto type = Hash(district->GetType());
    const auto& rows = Definitions().districts;
    return type < rows.size() && !rows[type].internal_only ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23c6030
void PlotDistrictIsFunctioning::OnDistrictUpdated(const Simulation::DistrictWork& district) {
    RefreshDistrict(district);
}

// Linux XP2 RVA 0x23c6090
std::string_view PlotDistrictTagMatches::GetTypeName() { return "REQUIREMENT_PLOT_DISTRICT_TAG_MATCHES"; }

// Linux XP2 RVA 0x23c6130
bool PlotDistrictTagMatches::PlotRequirement_OnInitialize(const Simulation::Requirements::Parameters& p) {
    tag_ = Arguments(p).tag;
    if (tag_.empty()) return false;
    functioning_ = data_.district_tag_functioning;
    WatchDistricts(functioning_,
        // Linux XP2 RVA 0x2417d50
        [this](const Simulation::DistrictWork& district) { OnDistrictUpdated(district); },
        // Linux XP2 RVA 0x2417e30
        [this](const Simulation::DistrictWork& district) { OnDistrictUpdated(district); });
    return true;
}

// Linux XP2 RVA 0x23c6580
GameEffects::RequirementState PlotDistrictTagMatches::TestPlot(const Plot* plot) {
    const auto* district = DistrictAt(plot);
    if (!Districts().IsActive(district) || (functioning_ && !Districts().IsFunctioning(district))) return GameEffects::RequirementState::NotMet;
    const auto type = Hash(district->GetType());
    const auto& rows = Definitions().districts;
    return type < rows.size() && data_.tags && data_.tags->HasTag(rows[type].hash, tag_) ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23c6620
void PlotDistrictTagMatches::OnDistrictUpdated(const Simulation::DistrictWork& district) {
    RefreshDistrict(district);
}

// Linux XP2 RVA 0x23c6680
std::string_view PlotDistrictTypeMatches::GetTypeName() { return "REQUIREMENT_PLOT_DISTRICT_TYPE_MATCHES"; }

// Linux XP2 RVA 0x23c6770
bool PlotDistrictTypeMatches::PlotRequirement_OnInitialize(const Simulation::Requirements::Parameters& p) {
    const auto args = Arguments(p);
    district_ = args.district;
    exact_ = args.exact_match;
    functioning_ = args.must_be_functioning;
    if (district_ == -1) return false;
    WatchDistricts(functioning_,
        // Linux XP2 RVA 0x2417f10
        [this](const Simulation::DistrictWork& district) { OnDistrictUpdated(district); },
        // Linux XP2 RVA 0x2417ff0
        [this](const Simulation::DistrictWork& district) { OnDistrictUpdated(district); });
    return true;
}

// Linux XP2 RVA 0x23c6b50
GameEffects::RequirementState PlotDistrictTypeMatches::TestPlot(const Plot* plot) {
    const auto* district = DistrictAt(plot);
    if (!Districts().IsActive(district) || !Districts().DistrictsMatch(district, district_, exact_)) return GameEffects::RequirementState::NotMet;
    return !functioning_ || Districts().IsFunctioning(district) ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23c6be0
void PlotDistrictTypeMatches::OnDistrictUpdated(const Simulation::DistrictWork& district) {
    RefreshDistrict(district);
}

// Linux XP2 RVA 0x23c6c40
std::string_view PlotHasAnyDistrict::GetTypeName() { return "REQUIREMENT_PLOT_HAS_ANY_DISTRICT"; }

// Linux XP2 RVA 0x23c6cb0
bool PlotHasAnyDistrict::PlotRequirement_OnInitialize(const Simulation::Requirements::Parameters& p) {
    functioning_ = Arguments(p).must_be_functioning;
    WatchDistricts(functioning_,
        // Linux XP2 RVA 0x24180d0
        [this](const Simulation::DistrictWork& district) { OnDistrictUpdated(district); },
        // Linux XP2 RVA 0x24181b0
        [this](const Simulation::DistrictWork& district) { OnDistrictUpdated(district); });
    return true;
}

// Linux XP2 RVA 0x23c7000
GameEffects::RequirementState PlotHasAnyDistrict::TestPlot(const Plot* plot) {
    const auto* district = DistrictAt(plot);
    if (!Districts().IsActive(district)) return GameEffects::RequirementState::NotMet;
    const auto type = Hash(district->GetType());
    const auto& rows = Definitions().districts;
    if (type >= rows.size() || rows[type].internal_only) return GameEffects::RequirementState::NotMet;
    return !functioning_ || Districts().IsFunctioning(district) ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23c70a0
void PlotHasAnyDistrict::OnDistrictUpdated(const Simulation::DistrictWork& district) {
    RefreshPlot(district.GetPlot(data_.terrain.world.build.yields.map));
}

} // namespace GameEffects::Requirements

namespace Simulation::Requirements {

bool PlotConditions::Register(GameEffects::RequirementSystem& system, std::uint32_t type, std::string_view name) {
    GameEffects::RequirementSystem::Factory factory;
    if (name == GameEffects::Requirements::PlotAdjacentFeatureTypeMatches::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::PlotAdjacentFeatureTypeMatches>(*this); };
    else if (name == GameEffects::Requirements::PlotAdjacentToCoast::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::PlotAdjacentToCoast>(*this); };
    else if (name == GameEffects::Requirements::PlotAdjacentToLake::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::PlotAdjacentToLake>(*this); };
    else if (name == GameEffects::Requirements::PlotAdjacentToMountain::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::PlotAdjacentToMountain>(*this); };
    else if (name == GameEffects::Requirements::PlotAdjacentToNaturalWonder::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::PlotAdjacentToNaturalWonder>(*this); };
    else if (name == GameEffects::Requirements::PlotAdjacentToRiver::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::PlotAdjacentToRiver>(*this); };
    else if (name == GameEffects::Requirements::PlotAdjacentTerrainTypeMatches::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::PlotAdjacentTerrainTypeMatches>(*this); };
    else if (name == GameEffects::Requirements::PlotAnyAdjacentResource::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::PlotAnyAdjacentResource>(*this); };
    else if (name == GameEffects::Requirements::PlotImprovementTagMatches::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::PlotImprovementTagMatches>(*this); };
    else if (name == GameEffects::Requirements::PlotWonderEra::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::PlotWonderEra>(*this); };
    else if (name == GameEffects::Requirements::PlotNearCapital::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::PlotNearCapital>(*this); };
    else if (name == GameEffects::Requirements::PlotFeatureTagMatches::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::PlotFeatureTagMatches>(*this); };
    else if (name == GameEffects::Requirements::PlotFeatureTypeMatches::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::PlotFeatureTypeMatches>(*this); };
    else if (name == GameEffects::Requirements::PlotIsCoast::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::PlotIsCoast>(*this); };
    else if (name == GameEffects::Requirements::PlotIsCoastalLand::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::PlotIsCoastalLand>(*this); };
    else if (name == GameEffects::Requirements::PlotIsFreshWater::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::PlotIsFreshWater>(*this); };
    else if (name == GameEffects::Requirements::PlotIsHills::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::PlotIsHills>(*this); };
    else if (name == GameEffects::Requirements::PlotIsLake::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::PlotIsLake>(*this); };
    else if (name == GameEffects::Requirements::PlotIsOwnerCapitalContinent::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::PlotIsOwnerCapitalContinent>(*this); };
    else if (name == GameEffects::Requirements::PlotTerrainClassMatches::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::PlotTerrainClassMatches>(*this); };
    else if (name == GameEffects::Requirements::PlotTerrainTypeMatches::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::PlotTerrainTypeMatches>(*this); };
    else if (name == GameEffects::Requirements::PlotHasAnyFeature::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::PlotHasAnyFeature>(*this); };
    else if (name == GameEffects::Requirements::PlotIsImpassable::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::PlotIsImpassable>(*this); };
    else if (name == GameEffects::Requirements::PlotIsMountain::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::PlotIsMountain>(*this); };
    else if (name == GameEffects::Requirements::PlotAdjacentImprovementTypeMatches::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::PlotAdjacentImprovementTypeMatches>(*this); };
    else if (name == GameEffects::Requirements::PlotAdjacentResourceClassTypeMatches::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::PlotAdjacentResourceClassTypeMatches>(*this); };
    else if (name == GameEffects::Requirements::PlotHasAnyImprovement::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::PlotHasAnyImprovement>(*this); };
    else if (name == GameEffects::Requirements::PlotImprovementTypeMatches::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::PlotImprovementTypeMatches>(*this); };
    else if (name == GameEffects::Requirements::PlotResourceClassTypeMatches::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::PlotResourceClassTypeMatches>(*this); };
    else if (name == GameEffects::Requirements::PlotResourceTagMatches::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::PlotResourceTagMatches>(*this); };
    else if (name == GameEffects::Requirements::PlotResourceTypeMatches::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::PlotResourceTypeMatches>(*this); };
    else if (name == GameEffects::Requirements::PlotResourceVisible::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::PlotResourceVisible>(*this); };
    else if (name == GameEffects::Requirements::PlotHasAnyResource::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::PlotHasAnyResource>(*this); };
    else if (name == GameEffects::Requirements::PlotImprovedResourceClassTypeMatches::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::PlotImprovedResourceClassTypeMatches>(*this); };
    else if (name == GameEffects::Requirements::PlotAdjacentBuildingTypeMatches::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::PlotAdjacentBuildingTypeMatches>(*this); };
    else if (name == GameEffects::Requirements::PlotAdjacentToWonder::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::PlotAdjacentToWonder>(*this); };
    else if (name == GameEffects::Requirements::PlotDistrictIsDefended::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::PlotDistrictIsDefended>(*this); };
    else if (name == GameEffects::Requirements::PlotAdjacentDistrictTypeMatches::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::PlotAdjacentDistrictTypeMatches>(*this); };
    else if (name == GameEffects::Requirements::PlotDistrictIsFunctioning::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::PlotDistrictIsFunctioning>(*this); };
    else if (name == GameEffects::Requirements::PlotDistrictTagMatches::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::PlotDistrictTagMatches>(*this); };
    else if (name == GameEffects::Requirements::PlotDistrictTypeMatches::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::PlotDistrictTypeMatches>(*this); };
    else if (name == GameEffects::Requirements::PlotHasAnyDistrict::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::PlotHasAnyDistrict>(*this); };
    else if (name == GameEffects::Requirements::UnitPlotHasNationalPark::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::UnitPlotHasNationalPark>(*this); };
    else return RegisterUnitPlot(system, type, name);
    system.leaf_types[type] = std::move(factory);
    return true;
}

}

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2390850
bool PlotWonderEra::PlotRequirement_OnInitialize(const Simulation::Requirements::Parameters& p) {
    const auto args = Arguments(p);
    const auto& eras = data_.terrain.world.build.game.grants.game.config.eras;
    auto chronology = [&](Int index) {
        return Hash(index) < eras.size() ? eras[index].chronology : index;
    };
    m_EraAtLeastIndex = chronology(args.earliest_era);
    m_EraAtMostIndex = chronology(args.latest_era);
    events_.Clear();
    events_.handles.push_back(data_.building_constructed.Subscribe(
        // Linux XP2 RVA 0x24079e0
        [this](Int owner, Int type) { OnBuildingConstructed(owner, type); }));
    events_.handles.push_back(data_.building_destroyed.Subscribe(
        // Linux XP2 RVA 0x2407ac0
        [this](Int owner, Int type) { OnBuildingDestroyed(owner, type); }));
    events_.handles.push_back(data_.building_pillage.Subscribe(
        // Linux XP2 RVA 0x2407ba0
        [this](Int owner, Int type) { OnBuildingPillageChanged(owner, type); }));
    return true;
}

// Linux XP2 RVA 0x2390be0
GameEffects::RequirementState PlotWonderEra::TestPlot(const Plot* plot) {
    if (!plot) return GameEffects::RequirementState::NeverMet;
    const auto type = Tile(*plot).GetWonderType();
    if (Hash(type) >= data_.buildings.size()) return GameEffects::RequirementState::NotMet;
    const auto& building = data_.buildings[type];
    const auto& eras = data_.terrain.world.build.game.grants.game.config.eras;
    Int era = -1;
    if (Hash(building.tech_era) < eras.size()) era = eras[building.tech_era].chronology;
    if (Hash(building.civic_era) < eras.size()) era = eras[building.civic_era].chronology;
    if (era == -1 || (m_EraAtLeastIndex != -1 && era < m_EraAtLeastIndex)) return GameEffects::RequirementState::NotMet;
    return m_EraAtMostIndex != -1 && era > m_EraAtMostIndex ? GameEffects::RequirementState::NotMet : GameEffects::RequirementState::Met;
}

// Linux XP2 RVA 0x2390d00
void PlotWonderEra::OnBuildingConstructed(Int owner, Int building) {
    RefreshWonder(*this, owner, building);
}

// Linux XP2 RVA 0x2390d80
void PlotWonderEra::OnBuildingDestroyed(Int owner, Int building) {
    RefreshWonder(*this, owner, building);
}

// Linux XP2 RVA 0x2390e00
void PlotWonderEra::OnBuildingPillageChanged(Int owner, Int building) {
    RefreshWonder(*this, owner, building);
}

// Linux XP2 RVA 0x2434f90
AdjacentPlotRequirement::~AdjacentPlotRequirement() = default;

// Linux XP2 RVA 0x2539b20
AdjacentPlotRequirement::AdjacentPlotRequirement(Simulation::Requirements::PlotConditions& data) : PlotRequirement(data.subject), Simulation::Requirements::PlotBindings(data) {
    /* XP2 assembly
    0x2539b20: push   rbx
    0x2539b21: mov    rbx,rdi
    0x2539b24: call   1e05bb0 <GameEffects::Requirements::PlotRequirement::PlotRequirement()@plt>
    0x2539b29: mov    rax,QWORD PTR [rip+0x15d6dd8]        # 3b10908 <vtable for GameEffects::Requirements::AdjacentPlotRequirement+0xc5c20>
    0x2539b30: add    rax,0x10
    0x2539b34: mov    QWORD PTR [rbx],rax
    0x2539b37: pop    rbx
    0x2539b38: ret
    */
}

// Linux XP2 RVA 0x2389e70
void PlotAdjacentBuildingTypeMatches::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Description("Is there an adjacent plot that contains the specified building?");
    info.Argument("BuildingType")
        .ArgumentType("database")
        .DatabaseKind("KIND_BUILDING")
        .IsRequired();
}

// Linux XP2 RVA 0x238a180
// Linux XP2 RVA 0x238a0d0
PlotAdjacentBuildingTypeMatches::~PlotAdjacentBuildingTypeMatches() {
    /* XP2 assembly
    0x238a0d0: push   r15
    0x238a0d2: push   r14
    0x238a0d4: push   r12
    0x238a0d6: push   rbx
    0x238a0d7: push   rax
    0x238a0d8: mov    r12,rdi
    0x238a0db: mov    rax,QWORD PTR [rip+0x178a0ee]        # 3b141d0 <vtable for GameEffects::Requirements::PlotAdjacentBuildingTypeMatches+0xe6160>
    0x238a0e2: add    rax,0x10
    0x238a0e6: mov    QWORD PTR [r12],rax
    0x238a0ea: lea    r14,[r12+0xa8]
    0x238a0f2: mov    rdi,r14
    0x238a0f5: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238a0fa: lea    r15,[r12+0xb8]
    0x238a102: mov    rdi,r15
    0x238a105: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238a10a: lea    rbx,[r12+0xc8]
    0x238a112: mov    rdi,rbx
    0x238a115: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238a11a: mov    rdi,rbx
    0x238a11d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238a122: mov    rdi,r15
    0x238a125: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238a12a: mov    rdi,r14
    0x238a12d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238a132: mov    rdi,r12
    0x238a135: add    rsp,0x8
    0x238a139: pop    rbx
    0x238a13a: pop    r12
    0x238a13c: pop    r14
    0x238a13e: pop    r15
    0x238a140: jmp    1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x238a145: mov    rbx,rax
    0x238a148: lea    rdi,[r12+0xc8]
    0x238a150: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238a155: lea    rdi,[r12+0xb8]
    0x238a15d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238a162: mov    rdi,r14
    0x238a165: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238a16a: mov    rdi,r12
    0x238a16d: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x238a172: mov    rdi,rbx
    0x238a175: call   1fcd1f0 <__clang_call_terminate>
    */
    events_.Clear();
}

// Linux XP2 RVA 0x23c4770
void PlotAdjacentDistrictTypeMatches::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23c4990
// Linux XP2 RVA 0x23c4910
PlotAdjacentDistrictTypeMatches::~PlotAdjacentDistrictTypeMatches() {
    /* XP2 assembly
    0x23c4910: push   r15
    0x23c4912: push   r14
    0x23c4914: push   rbx
    0x23c4915: mov    r15,rdi
    0x23c4918: mov    rax,QWORD PTR [rip+0x1755e01]        # 3b1a720 <vtable for GameEffects::Requirements::PlotAdjacentDistrictTypeMatches+0xe5630>
    0x23c491f: add    rax,0x10
    0x23c4923: mov    QWORD PTR [r15],rax
    0x23c4926: lea    r14,[r15+0xa8]
    0x23c492d: mov    rdi,r14
    0x23c4930: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c4935: lea    rbx,[r15+0xb8]
    0x23c493c: mov    rdi,rbx
    0x23c493f: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c4944: mov    rdi,rbx
    0x23c4947: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c494c: mov    rdi,r14
    0x23c494f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c4954: mov    rdi,r15
    0x23c4957: pop    rbx
    0x23c4958: pop    r14
    0x23c495a: pop    r15
    0x23c495c: jmp    1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x23c4961: mov    rbx,rax
    0x23c4964: lea    rdi,[r15+0xb8]
    0x23c496b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c4970: mov    rdi,r14
    0x23c4973: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c4978: mov    rdi,r15
    0x23c497b: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x23c4980: mov    rdi,rbx
    0x23c4983: call   1fcd1f0 <__clang_call_terminate>
    */
    events_.Clear();
}

// Linux XP2 RVA 0x238a280
void PlotAdjacentFeatureTypeMatches::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x238a4c0
// Linux XP2 RVA 0x238a440
PlotAdjacentFeatureTypeMatches::~PlotAdjacentFeatureTypeMatches() {
    /* XP2 assembly
    0x238a440: push   r15
    0x238a442: push   r14
    0x238a444: push   rbx
    0x238a445: mov    r15,rdi
    0x238a448: mov    rax,QWORD PTR [rip+0x1783859]        # 3b0dca8 <vtable for GameEffects::Requirements::PlotAdjacentFeatureTypeMatches+0xdfb48>
    0x238a44f: add    rax,0x10
    0x238a453: mov    QWORD PTR [r15],rax
    0x238a456: lea    r14,[r15+0xb0]
    0x238a45d: mov    rdi,r14
    0x238a460: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238a465: lea    rbx,[r15+0xc0]
    0x238a46c: mov    rdi,rbx
    0x238a46f: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238a474: mov    rdi,rbx
    0x238a477: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238a47c: mov    rdi,r14
    0x238a47f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238a484: mov    rdi,r15
    0x238a487: pop    rbx
    0x238a488: pop    r14
    0x238a48a: pop    r15
    0x238a48c: jmp    1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x238a491: mov    rbx,rax
    0x238a494: lea    rdi,[r15+0xc0]
    0x238a49b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238a4a0: mov    rdi,r14
    0x238a4a3: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238a4a8: mov    rdi,r15
    0x238a4ab: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x238a4b0: mov    rdi,rbx
    0x238a4b3: call   1fcd1f0 <__clang_call_terminate>
    */
    DisconnectFeature();
}

// Linux XP2 RVA 0x238b5a0
void PlotAdjacentImprovementTypeMatches::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x238b900
// Linux XP2 RVA 0x238b830
PlotAdjacentImprovementTypeMatches::~PlotAdjacentImprovementTypeMatches() {
    /* XP2 assembly
    0x238b830: push   r15
    0x238b832: push   r14
    0x238b834: push   r13
    0x238b836: push   r12
    0x238b838: push   rbx
    0x238b839: mov    r13,rdi
    0x238b83c: mov    rax,QWORD PTR [rip+0x1786605]        # 3b11e48 <vtable for GameEffects::Requirements::PlotAdjacentImprovementTypeMatches+0xe3a58>
    0x238b843: add    rax,0x10
    0x238b847: mov    QWORD PTR [r13+0x0],rax
    0x238b84b: lea    r14,[r13+0xa8]
    0x238b852: mov    rdi,r14
    0x238b855: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238b85a: lea    r15,[r13+0xb8]
    0x238b861: mov    rdi,r15
    0x238b864: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238b869: lea    r12,[r13+0xc8]
    0x238b870: mov    rdi,r12
    0x238b873: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238b878: lea    rbx,[r13+0xd8]
    0x238b87f: mov    rdi,rbx
    0x238b882: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238b887: mov    rdi,rbx
    0x238b88a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238b88f: mov    rdi,r12
    0x238b892: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238b897: mov    rdi,r15
    0x238b89a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238b89f: mov    rdi,r14
    0x238b8a2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238b8a7: mov    rdi,r13
    0x238b8aa: pop    rbx
    0x238b8ab: pop    r12
    0x238b8ad: pop    r13
    0x238b8af: pop    r14
    0x238b8b1: pop    r15
    0x238b8b3: jmp    1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x238b8b8: mov    rbx,rax
    0x238b8bb: lea    rdi,[r13+0xd8]
    0x238b8c2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238b8c7: lea    rdi,[r13+0xc8]
    0x238b8ce: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238b8d3: lea    rdi,[r13+0xb8]
    0x238b8da: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238b8df: mov    rdi,r14
    0x238b8e2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238b8e7: mov    rdi,r13
    0x238b8ea: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x238b8ef: mov    rdi,rbx
    0x238b8f2: call   1fcd1f0 <__clang_call_terminate>
    */
    events_.Clear();
}

// Linux XP2 RVA 0x238b990
void PlotAdjacentResourceClassTypeMatches::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x238bbb0
// Linux XP2 RVA 0x238bb40
PlotAdjacentResourceClassTypeMatches::~PlotAdjacentResourceClassTypeMatches() {
    /* XP2 assembly
    0x238bb40: push   r15
    0x238bb42: push   r14
    0x238bb44: push   rbx
    0x238bb45: mov    rbx,rdi
    0x238bb48: mov    rax,QWORD PTR [rip+0x1789d31]        # 3b15880 <vtable for GameEffects::Requirements::PlotAdjacentResourceClassTypeMatches+0xe73a0>
    0x238bb4f: add    rax,0x10
    0x238bb53: mov    QWORD PTR [rbx],rax
    0x238bb56: lea    r14,[rbx+0xa8]
    0x238bb5d: mov    rdi,r14
    0x238bb60: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238bb65: lea    rdi,[rbx+0xb8]
    0x238bb6c: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x238bb71: mov    rdi,r14
    0x238bb74: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238bb79: mov    rdi,rbx
    0x238bb7c: pop    rbx
    0x238bb7d: pop    r14
    0x238bb7f: pop    r15
    0x238bb81: jmp    1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x238bb86: mov    r15,rax
    0x238bb89: lea    rdi,[rbx+0xb8]
    0x238bb90: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x238bb95: mov    rdi,r14
    0x238bb98: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238bb9d: mov    rdi,rbx
    0x238bba0: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x238bba5: mov    rdi,r15
    0x238bba8: call   1fcd1f0 <__clang_call_terminate>
    */
    events_.Clear();
}

// Linux XP2 RVA 0x238bc60
void PlotAdjacentToCoast::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2435380
PlotAdjacentToCoast::~PlotAdjacentToCoast() = default;

// Linux XP2 RVA 0x253d4e0
PlotAdjacentToCoast::PlotAdjacentToCoast(Simulation::Requirements::PlotConditions& data) : AdjacentPlotRequirement(data) {}

// Linux XP2 RVA 0x238bcc0
void PlotAdjacentToLake::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x24353a0
PlotAdjacentToLake::~PlotAdjacentToLake() = default;

// Linux XP2 RVA 0x253dcd0
PlotAdjacentToLake::PlotAdjacentToLake(Simulation::Requirements::PlotConditions& data) : AdjacentPlotRequirement(data) {}

// Linux XP2 RVA 0x238bd20
void PlotAdjacentToMountain::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x24353c0
PlotAdjacentToMountain::~PlotAdjacentToMountain() = default;

// Linux XP2 RVA 0x253e4c0
PlotAdjacentToMountain::PlotAdjacentToMountain(Simulation::Requirements::PlotConditions& data) : AdjacentPlotRequirement(data) {}

// Linux XP2 RVA 0x238bd80
void PlotAdjacentToNaturalWonder::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x24353e0
PlotAdjacentToNaturalWonder::~PlotAdjacentToNaturalWonder() = default;

// Linux XP2 RVA 0x253ecb0
PlotAdjacentToNaturalWonder::PlotAdjacentToNaturalWonder(Simulation::Requirements::PlotConditions& data) : AdjacentPlotRequirement(data) {}

// Linux XP2 RVA 0x238c300
void PlotAdjacentToRiver::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x253fcb0
PlotAdjacentToRiver::PlotAdjacentToRiver(Simulation::Requirements::PlotConditions& data) : PlotLeaf(data) {}

// Linux XP2 RVA 0x238c360
void PlotAdjacentToWonder::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x238c5f0
// Linux XP2 RVA 0x238c540
PlotAdjacentToWonder::~PlotAdjacentToWonder() {
    /* XP2 assembly
    0x238c540: push   r15
    0x238c542: push   r14
    0x238c544: push   r12
    0x238c546: push   rbx
    0x238c547: push   rax
    0x238c548: mov    r12,rdi
    0x238c54b: mov    rax,QWORD PTR [rip+0x17955c6]        # 3b21b18 <vtable for GameEffects::Requirements::PlotAdjacentToWonder+0xf3478>
    0x238c552: add    rax,0x10
    0x238c556: mov    QWORD PTR [r12],rax
    0x238c55a: lea    r14,[r12+0xa8]
    0x238c562: mov    rdi,r14
    0x238c565: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238c56a: lea    r15,[r12+0xb8]
    0x238c572: mov    rdi,r15
    0x238c575: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238c57a: lea    rbx,[r12+0xc8]
    0x238c582: mov    rdi,rbx
    0x238c585: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238c58a: mov    rdi,rbx
    0x238c58d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238c592: mov    rdi,r15
    0x238c595: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238c59a: mov    rdi,r14
    0x238c59d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238c5a2: mov    rdi,r12
    0x238c5a5: add    rsp,0x8
    0x238c5a9: pop    rbx
    0x238c5aa: pop    r12
    0x238c5ac: pop    r14
    0x238c5ae: pop    r15
    0x238c5b0: jmp    1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x238c5b5: mov    rbx,rax
    0x238c5b8: lea    rdi,[r12+0xc8]
    0x238c5c0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238c5c5: lea    rdi,[r12+0xb8]
    0x238c5cd: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238c5d2: mov    rdi,r14
    0x238c5d5: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238c5da: mov    rdi,r12
    0x238c5dd: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x238c5e2: mov    rdi,rbx
    0x238c5e5: call   1fcd1f0 <__clang_call_terminate>
    */
    events_.Clear();
}

// Linux XP2 RVA 0x238cbf0
void PlotDistrictIsDefended::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2541510
void PlotDistrictIsDefended::Construct() {
    /* XP2 assembly
    0x2541510: push   rbx
    0x2541511: mov    rbx,rdi
    0x2541514: call   1e05bb0 <GameEffects::Requirements::PlotRequirement::PlotRequirement()@plt>
    0x2541519: mov    rax,QWORD PTR [rip+0x15cbec8]        # 3b0d3e8 <vtable for GameEffects::Requirements::PlotDistrictIsDefended+0xbf790>
    0x2541520: add    rax,0x10
    0x2541524: mov    QWORD PTR [rbx],rax
    0x2541527: pop    rbx
    0x2541528: ret
    */
    ::xp2::unimplemented(0x2541510);
}

// Linux XP2 RVA 0x23c5ca0
void PlotDistrictIsFunctioning::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Description("Test if a plot contains a functioning district.");
    info.SubjectInterface<GameEffects::IPlotInterface>();
}

// Linux XP2 RVA 0x23c60a0
void PlotDistrictTagMatches::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Description("Test if a plot contains a District with the provided tag.");
    info.SubjectInterface<GameEffects::IPlotInterface>();
    info.Argument("Tag")
        .Description("The tag to check that the district contains.")
        .ArgumentType("text")
        .IsRequired();
    info.Argument("MustBeFunctioning")
        .Description("Require the district be functioning (not pillaged).")
        .ArgumentType("bool")
        .DefaultValue("false");
}

// Linux XP2 RVA 0x23c6690
void PlotDistrictTypeMatches::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Description("Test if a plot contains the specified District or a comparable match.");
    info.SubjectInterface<GameEffects::IPlotInterface>();
    info.Argument("DistrictType")
        .Description("The type of the district to check for.")
        .ArgumentType("database")
        .DatabaseKind("KIND_DISTRICT")
        .IsRequired();
    info.Argument("ExactMatch")
        .Description("Whether or not the district must be an exact match or if it can be a replacement district.")
        .ArgumentType("bool")
        .DefaultValue("false");
    info.Argument("MustBeFunctioning")
        .Description("Require the district be functioning (not pillaged).")
        .ArgumentType("bool")
        .DefaultValue("true");
}

// Linux XP2 RVA 0x238cc60
void PlotFeatureTagMatches::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x238cfa0
void PlotFeatureTypeMatches::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Argument("FeatureType")
        .ArgumentType("database")
        .DatabaseKind("KIND_FEATURE")
        .IsRequired();
}

// Linux XP2 RVA 0x23c6c50
void PlotHasAnyDistrict::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Description("Test if a plot has any active district.");
    info.SubjectInterface<GameEffects::IPlotInterface>();
    info.Argument("MustBeFunctioning")
        .Description("Require that the district be functioning (not pillaged).")
        .ArgumentType("bool")
        .DefaultValue("true");
}

// Linux XP2 RVA 0x23c7100
void PlotHasAnyFeature::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x238d280
void PlotHasAnyImprovement::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23c7540
void PlotHasAnyResource::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2641530
void PlotImprovedResourceClassTypeMatches::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x238ddd0
void PlotImprovementTypeMatches::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x238e6c0
void PlotIsCoast::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2545b80
PlotIsCoast::PlotIsCoast(Simulation::Requirements::PlotConditions& data) : PlotLeaf(data) {}

// Linux XP2 RVA 0x238e700
void PlotIsCoastalLand::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2546360
void PlotIsCoastalLand::Construct() {
    /* XP2 assembly
    0x2546360: push   rbx
    0x2546361: mov    rbx,rdi
    0x2546364: call   1e05bb0 <GameEffects::Requirements::PlotRequirement::PlotRequirement()@plt>
    0x2546369: mov    rax,QWORD PTR [rip+0x15d9538]        # 3b1f8a8 <vtable for GameEffects::Requirements::PlotIsCoastalLand+0xd1970>
    0x2546370: add    rax,0x10
    0x2546374: mov    QWORD PTR [rbx],rax
    0x2546377: pop    rbx
    0x2546378: ret
    */
    ::xp2::unimplemented(0x2546360);
}

// Linux XP2 RVA 0x238e740
void PlotIsFreshWater::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2546b40
PlotIsFreshWater::PlotIsFreshWater(Simulation::Requirements::PlotConditions& data) : PlotLeaf(data) {}

// Linux XP2 RVA 0x238e780
void PlotIsHills::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2547320
PlotIsHills::PlotIsHills(Simulation::Requirements::PlotConditions& data) : PlotLeaf(data) {}

// Linux XP2 RVA 0x23c7b60
void PlotIsImpassable::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x25d88f0
PlotIsImpassable::PlotIsImpassable(Simulation::Requirements::PlotConditions& data) : PlotLeaf(data) {}

// Linux XP2 RVA 0x238e7c0
void PlotIsLake::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2547b00
void PlotIsLake::Construct() {
    /* XP2 assembly
    0x2547b00: push   rbx
    0x2547b01: mov    rbx,rdi
    0x2547b04: call   1e05bb0 <GameEffects::Requirements::PlotRequirement::PlotRequirement()@plt>
    0x2547b09: mov    rax,QWORD PTR [rip+0x15c7f78]        # 3b0fa88 <vtable for GameEffects::Requirements::PlotIsLake+0xc1850>
    0x2547b10: add    rax,0x10
    0x2547b14: mov    QWORD PTR [rbx],rax
    0x2547b17: pop    rbx
    0x2547b18: ret
    */
    ::xp2::unimplemented(0x2547b00);
}

// Linux XP2 RVA 0x23c7bb0
void PlotIsMountain::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x25d90d0
PlotIsMountain::PlotIsMountain(Simulation::Requirements::PlotConditions& data) : PlotLeaf(data) {}

// Linux XP2 RVA 0x238e800
void PlotIsOwnerCapitalContinent::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x25482e0
PlotIsOwnerCapitalContinent::PlotIsOwnerCapitalContinent(Simulation::Requirements::PlotConditions& data) : PlotLeaf(data) {}

// Linux XP2 RVA 0x238f250
void PlotResourceClassTypeMatches::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x238f690
void PlotResourceTagMatches::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x254a590
void PlotResourceTagMatches::Construct() {
    /* XP2 assembly
    0x254a590: push   rbx
    0x254a591: mov    rbx,rdi
    0x254a594: call   1e05bb0 <GameEffects::Requirements::PlotRequirement::PlotRequirement()@plt>
    0x254a599: mov    rax,QWORD PTR [rip+0x15d2c18]        # 3b1d1b8 <vtable for GameEffects::Requirements::PlotResourceTagMatches+0xced20>
    0x254a5a0: add    rax,0x10
    0x254a5a4: mov    QWORD PTR [rbx],rax
    0x254a5a7: xorps  xmm0,xmm0
    0x254a5aa: movups XMMWORD PTR [rbx+0xa0],xmm0
    0x254a5b1: mov    QWORD PTR [rbx+0xb0],0x0
    0x254a5bc: pop    rbx
    0x254a5bd: ret
    */
    ::xp2::unimplemented(0x254a590);
}

// Linux XP2 RVA 0x238f810
void PlotResourceTypeMatches::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x238fc80
void PlotResourceVisible::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x238fe20
void PlotTerrainClassMatches::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.CommonName("PlotTerrainClassMatches");
    info.Description("Determine if the terrain type of the subject plot is a member of the specified terrain class.");
    info.Argument("TerrainClass")
        .Description("The terrain class expected.")
        .ArgumentType("database")
        .DatabaseKind("KIND_TERRAIN_CLASS")
        .IsRequired();
}

// Linux XP2 RVA 0x254bdf0
PlotTerrainClassMatches::PlotTerrainClassMatches(Simulation::Requirements::PlotConditions& data) : PlotLeaf(data) {}

// Linux XP2 RVA 0x238ffc0
void PlotTerrainTypeMatches::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x254c600
PlotTerrainTypeMatches::PlotTerrainTypeMatches(Simulation::Requirements::PlotConditions& data) : PlotLeaf(data) {}

} // namespace GameEffects::Requirements
