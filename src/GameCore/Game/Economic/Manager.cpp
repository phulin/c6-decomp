#include "GameCore/Game/Economic/Manager.hpp"
#include "GameEffects/TypeInfo.hpp"

#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"

#include <algorithm>
#include <cmath>
#include <ranges>
#include <utility>
#include <stdexcept>

namespace Simulation::Monopolies {
namespace {

constexpr Hash economic_mode = 0x10c40410;
constexpr Hash luxury = 0xa9f06a65;

bool valid(const auto& rows, Int index) {
    return static_cast<Hash>(index) < rows.size();
}

Int add(Int a, Int b) {
    return static_cast<Int>(static_cast<Hash>(a) + static_cast<Hash>(b));
}

Int multiply(Int a, Int b) {
    return static_cast<Int>(static_cast<Hash>(a) * static_cast<Hash>(b));
}

// XP2 first converts the floating ratio to Q8, then multiplies by the map count.
bool qualifies(Int total, Int controlled, Int percent, bool round_up) {
    const Int total_q8 = multiply(total, 256);
    if (total_q8 <= 0) return false;
    if (total_q8 == 256) return controlled >= 1;
    const float ratio = static_cast<float>(percent) * 0.01f;
    const float whole = std::floor(ratio);
    const Int fraction = static_cast<Int>((ratio - whole) * 256.0f) & 255;
    const Int ratio_q8 = multiply(static_cast<Int>(whole), 256) | fraction;
    const Int needed_q8 = static_cast<Int>((std::int64_t{total_q8} * ratio_q8) >> 8);
    const Int needed = (needed_q8 >> 8) + (round_up && (needed_q8 & 255));
    return controlled >= needed;
}

const Initialization::Initializer& game(const GameCore::Game::Economic::Manager& manager) {
    if (!manager.world) throw std::logic_error("missing economic world");
    return manager.world->game.grants.game;
}

const PlotYield::Plot* site(const GameCore::Map::Improvement::Builder& world, Int player, PlotCoord location) {
    const auto* plot = world.yields.map.GetPlot(location);
    if (player == -1 || !location.IsValid() || !plot) return nullptr;
    const auto& data = world.yields.plots.at(plot->index);
    return data.resource == -1 ? nullptr : &data;
}

void remove_business(auto& businesses, Int player, const PlotYield::Plot* plot) {
    if (!plot) return;
    const auto match = std::ranges::find_if(businesses, [&](const GameCore::Game::Economic::PlayerIndustry& item) {
        return item.player == player && item.resource == plot->resource;
    });
    if (match != businesses.end()) businesses.erase(match);
}

// The native loops work on a copy. Even a matching record stays unchanged.
void toggle_copy(const auto& businesses, Int player,
                 const PlotYield::Plot* plot, bool deactivated) {
    if (!plot || plot->improvement == -1) return;
    for (auto item : businesses) {
        if (item.player == player && item.resource == plot->resource) {
            item.deactivated = deactivated;
            break;
        }
    }
}

} // namespace

}

namespace GameCore::Game::Economic {

// Linux XP2 RVA 0x264f800
ResourceMonopolySummary::ResourceMonopolySummary() : player(-1), count(0) {}

// Linux XP2 RVA 0x264cb80
PlayerIndustry::PlayerIndustry() : player(-1), resource(-1) {}

// Linux XP2 RVA 0x264cc20
PlayerCorporation::PlayerCorporation() = default;

// Linux XP2 RVA 0x264cbe0
PlayerCorporation::PlayerCorporation(const PlayerCorporation&) = default;

// Linux XP2 RVA 0x2646460
const Manager* Manager::Get(const Simulation::Components::Game& game) {
    return dynamic_cast<const Manager*>(game.GetComponentByIndex(game.economic_index));
}

// Linux XP2 RVA 0x2646480
Manager* Manager::Edit(Simulation::Components::Game& game) {
    return dynamic_cast<Manager*>(game.EditComponentByIndex(game.economic_index));
}

// Linux XP2 RVA 0x26464a0
void Manager::RegisterComponent(Simulation::Components::Game& game, const char* name, Simulation::Components::Factory factory) {
    game.economic_index = game.RegisterComponent(name, std::move(factory));
    game.economic_hash = GameCore::Utilities::MakeHash(name);
}

// Linux XP2 RVA 0x2646520
std::unique_ptr<Manager> Manager::CreateComponent() { return std::make_unique<Manager>(); }

// Linux XP2 RVA 0x2646590
Manager::Manager() : archive_id(GameCore::Player::ComponentID{-1, 0x56, 0}.GetBits()) {}

// Linux XP2 RVA 0x26468d0
Manager::~Manager() {
    for (auto& release : subscriptions_ | std::views::reverse)
        if (release) release();
}

// Linux XP2 RVA 0x26469b0
void Manager::Initialize() {
    SubscribeToSignals();
    Reset();
}

// Linux XP2 RVA 0x2646a50
void Manager::SubscribeToSignals() {
    if (!IsActive()) return;
    auto connect = [this](Simulation::Monopolies::Signal event) -> Release {
        if (subscribe) return subscribe(event, *this);
        auto& signals = world->game.grants.game.GetSignals();
        switch (event) {
        case Simulation::Monopolies::Signal::constructed:
            return signals.improvement_constructed.Subscribe(
                [this](const auto* plot, const auto& params) { OnImprovementConstructed(plot, params); });
        case Simulation::Monopolies::Signal::technology_researched:
            return signals.tech_researched.Subscribe([this](Simulation::Monopolies::Int player, Simulation::Monopolies::Int tech) {
                const auto& live = Simulation::Monopolies::game(*this);
                OnTechResearched(Simulation::Monopolies::valid(live.players, player) ? live.GetPlayer(player) : nullptr, tech);
            });
        case Simulation::Monopolies::Signal::pillaged:
            return signals.improvement_pillaged.Subscribe(
                [this](const auto* plot, Simulation::Monopolies::Int type) { OnImprovementPillaged(plot, type); });
        case Simulation::Monopolies::Signal::repaired:
            return signals.improvement_repaired.Subscribe(
                [this](const auto* plot, Simulation::Monopolies::Int type) { OnImprovementRepaired(plot, type); });
        case Simulation::Monopolies::Signal::destroyed:
            return signals.improvement_destroyed.Subscribe(
                [this](const auto* plot, Simulation::Monopolies::Int owner, Simulation::Monopolies::Int type, bool pillaged) {
                    OnImprovementDestroyed(plot, owner, type, pillaged);
                });
        case Simulation::Monopolies::Signal::destroyed_by_unit:
            return signals.improvement_destroyed_by_unit.Subscribe(
                [this](Simulation::Monopolies::Int type, const auto* unit) { OnImprovementDestroyedByUnit(type, unit); });
        case Simulation::Monopolies::Signal::city_transferred:
            return signals.city_transferred.Subscribe(
                [this](const auto* city, Simulation::Monopolies::Int player, Simulation::Monopolies::Hash) { OnCityTransferred(city, player); });
        case Simulation::Monopolies::Signal::tile_resource_visibility_changed:
            return signals.tile_resource_visibility_changed.Subscribe(
                [this](const auto* player, Simulation::Monopolies::Int resource) { OnResourceVisibilityChanged(player, resource); });
        }
        return {};
    };
    for (Simulation::Monopolies::Signal event : {Simulation::Monopolies::Signal::constructed, Simulation::Monopolies::Signal::pillaged, Simulation::Monopolies::Signal::repaired, Simulation::Monopolies::Signal::destroyed,
                         Simulation::Monopolies::Signal::destroyed_by_unit, Simulation::Monopolies::Signal::technology_researched,
                         Simulation::Monopolies::Signal::city_transferred, Simulation::Monopolies::Signal::tile_resource_visibility_changed}) {
        auto next = connect(event);
        auto& previous = subscriptions_[static_cast<unsigned>(event)];
        if (previous) previous();
        previous = std::move(next);
    }
}

// Linux XP2 RVA 0x2646ed0
void Manager::UnsubscribeFromSignals() {
    for (auto& release : subscriptions_)
        if (auto callback = std::exchange(release, {})) callback();
}

// Linux XP2 RVA 0x2646e50
void Manager::Uninitialize() {
    map_resources.clear();
    summaries_.clear();
    controlled_.clear();
    industries.clear();
    corporations.clear();
    UnsubscribeFromSignals();
}

// Linux XP2 RVA 0x264a030
void Manager::GetPlayerIndustries(std::vector<PlayerIndustry>& result) const {
    result.clear();
    for (const auto& industry : industries) result.push_back(industry);
}

// Linux XP2 RVA 0x264a0c0
void Manager::GetPlayerCorporations(std::vector<PlayerCorporation>& result) const {
    result.clear();
    for (const auto& entry : corporations) result.push_back(entry);
}

// Linux XP2 RVA 0x264bbe0
std::string Manager::GetCorporationName(Simulation::Monopolies::Int player, Simulation::Monopolies::Int resource) const {
    for (const auto& entry : corporations)
        if (entry.player == player && entry.resource == resource && !entry.name.empty())
            return entry.name;
    return {};
}

// Linux XP2 RVA 0x264bcd0
void Manager::SetCorporationName(Simulation::Monopolies::Int player, Simulation::Monopolies::Int resource, std::string name) {
    for (auto& entry : corporations) {
        if (entry.player != player || entry.resource != resource) continue;
        entry.name = std::move(name);
        if (rename_report) rename_report(0xd924d25e, entry.location, player, resource);
        return;
    }
}

// Linux XP2 RVA 0x2647070
bool Manager::InitializeVisualState(Simulation::Monopolies::Int sequence) { return RestoreVisualState(sequence); }

// Linux XP2 RVA 0x2647080
bool Manager::RestoreVisualState(Simulation::Monopolies::Int sequence) {
    if (!IsActive()) return false;
    if (sequence != 1 || map_resources.empty()) return true;
    const auto* map = Simulation::Monopolies::game(*this).map_instance;
    if (!map || &map->build != world) throw std::logic_error("missing matching economic map");
    for (Simulation::Monopolies::Int resource = 0; Simulation::Monopolies::valid(map_resources, resource); ++resource)
        map_resources[resource] = map->GetResourceCount(resource);
    return true;
}

// Linux XP2 RVA 0x2648440
void Manager::OnImprovementDestroyedByUnit(Simulation::Monopolies::Int type, const GameCore::Unit::Instance* unit) {
    RecalculateValues();
    if (!unit || !Simulation::Monopolies::valid(world->definitions, type)) return;
    const auto player = unit->GetOwner();
    const auto* plot = world->yields.map.GetPlot(unit->GetLocation());
    if (!plot) return;
    const auto resource = world->yields.plots.at(plot->index).resource;
    const auto mode = world->definitions[type].mode;
    if (mode == Simulation::Builder::Mode::industry && !world->CanHaveIndustry(player, resource, nullptr))
        RemoveIndustry(player, plot->location);
    else if (mode == Simulation::Builder::Mode::corporation && !world->CanHaveCorporation(player, resource, nullptr))
        RemoveCorporation(player, plot->location);
}

} // namespace GameCore::Game::Economic

namespace Simulation::Monopolies {

namespace {
void remove_duplicate(GameCore::Game::Economic::Manager& manager, Int player, const GameCore::Map::IInstance::Plot& plot) {
    auto& world = *manager.world;
    const auto& tile = world.yields.plots.at(plot.index);
    if (tile.GetOwner() == player || !valid(world.definitions, tile.improvement) ||
        world.definitions[tile.improvement].mode != Builder::Mode::industry ||
        !manager.HasIndustryOf(player, tile.resource)) return;
    world.SetImprovementType(&plot, -1, player, -1, false);
}
} // namespace

}

namespace GameCore::Game::Economic {

// Linux XP2 RVA 0x2649e50
void Manager::OnPlotAnnexed(Simulation::Monopolies::Int player, const GameCore::Map::IInstance::Plot* plot) {
    if (player != -1 && plot) Simulation::Monopolies::remove_duplicate(*this, player, *plot);
}

// Linux XP2 RVA 0x2648a80
void Manager::OnCityTransferred(const GameCore::City::Instance* city, Simulation::Monopolies::Int player) {
    if (!city || player == -1) return;
    const auto count = static_cast<Simulation::Monopolies::Int>(Simulation::FoundCity::CityHexspace::GetNumPlots());
    for (Simulation::Monopolies::Int index = 0; index < count; ++index)
        if (const auto* plot = Simulation::FoundCity::CityHexspace::GetPlotFromCityIndex(world->yields.map, *city, index))
            Simulation::Monopolies::remove_duplicate(*this, player, *plot);
}

// Linux XP2 RVA 0x264acc0
bool Manager::CityHasImprovementType(const GameCore::City::Instance* city, Simulation::Monopolies::Int type) const {
    if (!city) return false;
    const auto count = static_cast<Simulation::Monopolies::Int>(Simulation::FoundCity::CityHexspace::GetNumPlots());
    for (Simulation::Monopolies::Int index = 0; index < count; ++index) {
        const auto* plot = Simulation::FoundCity::CityHexspace::GetPlotFromCityIndex(world->yields.map, *city, index);
        if (!plot) continue;
        const Simulation::Monopolies::Int actual = world->yields.plots.at(plot->index).GetImprovementType();
        if (actual == type && actual != -1) return true;
    }
    return false;
}

// Linux XP2 RVA 0x264be80
bool Manager::IndustryTechMatches(const GameCore::Definition::Technology& row, Simulation::Monopolies::Hash hash) {
    return row.GetTypeHash() == hash;
}

// Linux XP2 RVA 0x264bea0
bool Manager::CorporationTechMatches(const GameCore::Definition::Technology& row, Simulation::Monopolies::Hash hash) {
    return row.GetTypeHash() == hash;
}

void Manager::BindBusinessRules(Simulation::Monopolies::Int industry_required, Simulation::Monopolies::Int corporation_required) {
    const auto& definitions = world->game.grants.techs.definitions;
    const auto resolve = [&](const char* name, auto matches) -> Simulation::Monopolies::Int {
        const auto hash = GameCore::Utilities::MakeHash(name);
        for (Simulation::Monopolies::Int index = 0; Simulation::Monopolies::valid(definitions, index); ++index)
            if (definitions[index].present && matches(definitions[index], hash)) return index;
        return -1;
    };
    world->economy.emplace(Simulation::Builder::BusinessRules{
        *this, resolve("TECH_CURRENCY", IndustryTechMatches),
        resolve("TECH_ECONOMICS", CorporationTechMatches), industry_required, corporation_required});
}

// Linux XP2 RVA 0x264a1b0
bool Manager::CityHasResourceCorporation(const GameCore::City::Instance* city, Simulation::Monopolies::Int resource,
                                         bool final_check, Simulation::ProductionDiagnostics* diagnostics) const {
    if (!city) return false;
    std::vector<Simulation::Monopolies::Int> plots;
    cities->GetPurchasedPlots(city->key, plots);
    for (Simulation::Monopolies::Int index : plots) {
        if (!world->yields.map.GetPlot(index)) continue;
        const auto& plot = world->yields.plots.at(index);
        const auto improvement = plot.GetImprovement();
        if (improvement.GetType() != corporation_improvement || resource == -1 || plot.resource != resource)
            continue;
        if (!final_check || !improvement.IsPillaged()) return true;
        if (diagnostics) diagnostics->AddString(Simulation::ProductionDiagnostics::failure,
                                                {"LOC_PROJECT_FAILED_PRODUCT_CORPORATION_PILLAGED"});
        return false;
    }
    return false;
}

std::vector<Simulation::Monopolies::Int> Manager::products(Simulation::Monopolies::Int resource) const {
    const auto hash = world->yields.defs.resources.at(resource).hash;
    const auto& culture = *cities->culture;
    std::vector<Simulation::Monopolies::Int> result;
    const auto& definitions = culture.rules.definitions;
    for (Simulation::Monopolies::Int type = 0; type < std::ssize(definitions); ++type) {
        if (definitions[type].object != culture.objects.value().product ||
            culture.HasGreatWorkBeenCreated(type)) continue;
        const auto found = product_resources.find(type);
        if (found != product_resources.end() && found->second == hash) result.push_back(type);
    }
    return result;
}

// Linux XP2 RVA 0x264ad20
bool Manager::CanCreateNewProduct(Simulation::Monopolies::Int, Simulation::Monopolies::Int resource) const {
    return !products(resource).empty();
}

// Linux XP2 RVA 0x264b5d0
bool Manager::HasAvailableBuildingForProduct(Simulation::Monopolies::Int player) const {
    if (player == -1) return false;
    for (Simulation::Monopolies::Int id : Simulation::Monopolies::game(*this).players.at(player).city_order) {
        auto* city = cities->Find({player, static_cast<Simulation::Monopolies::Hash>(id)});
        if (city && cities->GreatWorks(*city).GetNumFreeSlots(cities->culture->slots.value().product) > 0)
            return true;
    }
    return false;
}

// Linux XP2 RVA 0x264ae20
bool Manager::GrantRandomProduct(Simulation::Monopolies::Int player, GameCore::City::Instance* origin, Simulation::Monopolies::Int resource) {
    if (!origin) return false;
    const auto candidates = products(resource);
    if (candidates.empty()) return false;
    auto& culture = *cities->culture;
    const Simulation::Monopolies::Int type = Simulation::Relics::ChooseAtRandom(candidates, culture.gameplay);
    const Simulation::Monopolies::Int work = culture.FindOrAddGreatWork(type);
    Simulation::Monopolies::Int building = -1;
    auto announce = [&](GameCore::City::Instance& city, Simulation::Monopolies::Int index) {
        if (work_added) work_added(city, type);
        if (report) report(0x1a71e9f0, player, city, building, index);
        if (notify) notify(0x3fa86954, city, building, type);
    };
    auto& local = cities->GreatWorks(*origin);
    if (local.CanAddGreatWork(work, culture, &building)) {
        const auto slot = local.GetFreeSlot(building);
        if (slot >= 0) {
            const auto index = culture.FindOrAddGreatWork(type);
            culture.works.at(index).player = player;
            local.AddGreatWorkToSlot(index, building, slot, culture);
            if (building != -1) {
                announce(*origin, index);
                return true;
            }
        }
    }
    // The alternate-city branch reuses the first index without setting its owner.
    const auto owner = origin->GetOwner();
    for (Simulation::Monopolies::Int id : Simulation::Monopolies::game(*this).players.at(owner).city_order) {
        auto* city = cities->Find({owner, static_cast<Simulation::Monopolies::Hash>(id)});
        if (!city || city->GetID() == origin->GetID()) continue;
        auto& other = cities->GreatWorks(*city);
        if (!other.CanAddGreatWork(work, culture, &building)) continue;
        const auto slot = other.GetFreeSlot(building);
        if (slot < 0) return false;
        other.AddGreatWorkToSlot(work, building, slot, culture);
        if (building == -1) return false;
        announce(*city, work);
        return true;
    }
    return false;
}

void Manager::BindProducts(GameCore::City::Instance& city, Simulation::ProjectProduction& projects) const {
    projects.products_allowed = [this, &city] { return IsAllowedToUse(city.GetOwner()); };
    projects.can_create_product = [this, &city](Simulation::Monopolies::Int resource) {
        return CanCreateNewProduct(city.GetOwner(), resource);
    };
    projects.product_slot = [this, &city] { return HasAvailableBuildingForProduct(city.GetOwner()); };
    projects.corporation = [this, &city](Simulation::Monopolies::Int resource, bool final_check, Simulation::ProductionDiagnostics* diagnostics) {
        return CityHasResourceCorporation(&city, resource, final_check, diagnostics);
    };
}

} // namespace GameCore::Game::Economic

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235eda0
std::string_view CityGrantRandomResourceProduct::GetTypeName() {
    return "EFFECT_CITY_GRANT_RANDOM_RESOURCE_PRODUCT";
}

// Linux XP2 RVA 0x20dfe20
Simulation::Monopolies::Int CityGrantRandomResourceProduct::GetDefinitionIndex(const GameEffects::ArgumentProcessor& args,
                                                        std::string_view key, Simulation::Monopolies::Int fallback) const {
    std::string type;
    if (!args.TryGetValue(key, type)) return fallback;
    const auto& resources = manager.world->yields.defs.resources;
    for (Simulation::Monopolies::Int i = 0; i < std::ssize(resources); ++i)
        if (resources[i].name == type) return i;
    return fallback;
}

// Linux XP2 RVA 0x235edf0
bool CityGrantRandomResourceProduct::Initialize(const Simulation::Modifiers::Definition& definition) {
    resource = GetDefinitionIndex(GameEffects::ArgumentProcessor(definition, context), "ResourceType", -1);
    return true;
}

bool CityGrantRandomResourceProduct::Apply(const Simulation::Modifiers::Object& object) {
    const auto* subject = dynamic_cast<const GameEffects::Objects::City*>(object.get());
    const auto* city = subject ? subject->GetCity() : nullptr;
    return Apply(city ? manager.cities->Find(city->key) : nullptr);
}

// Linux XP2 RVA 0x235ee60
bool CityGrantRandomResourceProduct::Apply(GameCore::City::Instance* city) {
    if (city && resource != -1) manager.GrantRandomProduct(city->GetOwner(), city, resource);
    return false;
}

// Linux XP2 RVA 0x235eea0
bool CityGrantRandomResourceProduct::Remove(const Simulation::Modifiers::Object&) { return false; }

// Linux XP2 RVA 0x235eeb0
bool CityGrantRandomResourceProduct::SupportsRemove() const { return false; }

} // namespace GameEffects::Effects

namespace GameCore::Game::Economic {

// Linux XP2 RVA 0x2646f40
void Manager::Reset() {
    if (!world) throw std::logic_error("missing economic world");
    const auto size = world->yields.defs.resources.size();
    summaries_.clear();
    summaries_.resize(size);
    map_resources.assign(size, 0);
    controlled_.assign(64, std::vector<Simulation::Monopolies::Int>(size));
    industries.clear();
    corporations.clear();
}

// Linux XP2 RVA 0x26471c0
bool Manager::IsActive() const {
    return capability && capability(Simulation::Monopolies::economic_mode);
}

// Linux XP2 RVA 0x264a3e0
bool Manager::IsAllowedToUse(Simulation::Monopolies::Int player) const {
    if (!IsActive()) return false;
    const auto& live = Simulation::Monopolies::game(*this);
    if (live.config.IsAnyMultiplayer()) {
        if (!Simulation::Monopolies::valid(live.processor.players, player) || !live.processor.players[player].valid ||
            !live.config.slots[player].IsHuman()) return true;
        const auto value = allowance(player, Simulation::Monopolies::economic_mode);
        return value == 1 || value == 2;
    }
    const auto local = live.processor.local_player;
    return local == -1 || allowance(local, Simulation::Monopolies::economic_mode) == 1;
}

// Linux XP2 RVA 0x26472c0
void Manager::RecalculateValues() {
    if (!IsActive()) return;
    CalculatePlayerControlledResources();
    CalculateResourceMonopolies();
}

} // namespace GameCore::Game::Economic

namespace Simulation::Monopolies {

// Linux XP2 RVA 0x2b6cc40
bool IsResourceExtractableAt(const GameCore::Map::Improvement::Builder& world, Int player, const GameCore::Map::IInstance::Plot* plot) {
    return world.GetResourceExtractableAt(player, plot) != -1;
}

}

namespace GameCore::Game::Economic {

// Linux XP2 RVA 0x26472e0
void Manager::CalculatePlayerControlledResources() {
    const auto& live = Simulation::Monopolies::game(*this);
    const auto& yields = world->yields;
    auto visit = [&](Simulation::Monopolies::Int owner, auto apply) {
        for (Simulation::Monopolies::Int id : live.players.at(owner).city_order) {
            if (!cities || &cities->cities != &world->game)
                throw std::logic_error("missing matching city plots");
            std::vector<Simulation::Monopolies::Int> purchased;
            cities->GetPurchasedPlots({owner, static_cast<Simulation::Monopolies::Hash>(id)}, purchased);
            for (Simulation::Monopolies::Int index : purchased) {
                if (const auto* plot = yields.map.GetPlot(index))
                    apply(plot, yields.plots.at(index).resource);
            }
        }
    };
    for (Simulation::Monopolies::Int player : live.lists.majors) {
        if (player == -1 || !IsAllowedToUse(player) || !Simulation::Monopolies::valid(controlled_, player)) continue;
        auto& counts = controlled_[player];
        std::ranges::fill(counts, 0);
        visit(player, [&](const GameCore::Map::IInstance::Plot* plot, Simulation::Monopolies::Int type) {
            if (type != -1 && Simulation::Monopolies::IsResourceExtractableAt(*world, player, plot) && Simulation::Monopolies::valid(counts, type))
                counts[type] = Simulation::Monopolies::add(counts[type], 1);
        });
        for (Simulation::Monopolies::Int minor : live.lists.minors) {
            const auto* viewer = yields.players.GetValidPlayer(minor);
            if (!viewer || viewer->suzerain == -1 || viewer->suzerain != player) continue;
            visit(minor, [&](const GameCore::Map::IInstance::Plot*, Simulation::Monopolies::Int type) {
                const auto visible = yields.GetPlayerVisibleResource(*viewer, type);
                if (Simulation::Monopolies::valid(counts, visible) && counts[visible] > 0)
                    counts[visible] = Simulation::Monopolies::add(counts[visible], 1);
            });
        }
    }
}

// Linux XP2 RVA 0x2647770
void Manager::CalculateResourceMonopolies() {
    const auto emit_gain = [&](Simulation::Monopolies::Int player, Simulation::Monopolies::Int type) {
        world->game.grants.game.GetSignals().resource_monopoly_gained.Emit(player, type);
        if (gained) gained(player, type);
    };
    for (Simulation::Monopolies::Int type = 0; Simulation::Monopolies::valid(summaries_, type); ++type) {
        auto& summary = summaries_[type];
        for (Simulation::Monopolies::Int player : Simulation::Monopolies::game(*this).lists.majors) {
            if (player == -1) continue;
            const auto count = controlled_.at(player).at(type);
            if (HasResourceMonopolyOf(player, type)) {
                const auto prior = summary.player;
                if (prior != -1 && prior != player && lost) lost(prior, type);
                summary.player = player;
                summary.count = count;
                if (prior != player) emit_gain(player, type);
            } else if (summary.player == player) {
                summary.player = -1;
                summary.count = 0;
                // The clear branch at 0x2647aab dispatches the same slot as a new gain.
                emit_gain(player, type);
            }
        }
    }
}

// Linux XP2 RVA 0x2648c00
void Manager::OnResourceVisibilityChanged(const GameCore::Player::Instance* player, Simulation::Monopolies::Int resource) {
    if (player && resource != -1) RecalculateValues();
}

// Linux XP2 RVA 0x2649920
Simulation::Monopolies::Int Manager::GetNumControlledResources(Simulation::Monopolies::Int player, Simulation::Monopolies::Int resource) const {
    return controlled_.at(player).at(resource);
}

// Linux XP2 RVA 0x264ccc0
Simulation::Monopolies::Int Manager::GetNumResourceType(Simulation::Monopolies::Int resource) const {
    return map_resources.at(resource);
}

// Linux XP2 RVA 0x264a470
bool Manager::HasResourceMonopoly(Simulation::Monopolies::Int player) const {
    if (!Simulation::Monopolies::valid(controlled_, player)) return false;
    const auto& row = controlled_[player];
    for (Simulation::Monopolies::Int type = 0; Simulation::Monopolies::valid(row, type); ++type)
        if (Simulation::Monopolies::valid(map_resources, type) && Simulation::Monopolies::qualifies(map_resources[type], row[type], parameters.required, false))
            return true;
    return false;
}

// Linux XP2 RVA 0x264a5c0
bool Manager::HasResourceMonopolyOf(Simulation::Monopolies::Int player, Simulation::Monopolies::Int resource) const {
    if (player == -1 || !Simulation::Monopolies::valid(summaries_, resource)) return false;
    const auto& defs = world->yields.defs.resources;
    if (Simulation::Monopolies::valid(defs, resource) && defs[resource].class_hash != Simulation::Monopolies::luxury) return false;
    return Simulation::Monopolies::valid(controlled_, player) && Simulation::Monopolies::valid(controlled_[player], resource) &&
           Simulation::Monopolies::qualifies(map_resources.at(resource), controlled_[player][resource], parameters.required, true);
}

// Linux XP2 RVA 0x264b860
bool Manager::IsResourceMonopoly(Simulation::Monopolies::Int resource) const {
    return Simulation::Monopolies::valid(summaries_, resource) && summaries_[resource].player != -1;
}

// Linux XP2 RVA 0x264b8a0
Simulation::Monopolies::Int Manager::GetResourceMonopolyPlayer(Simulation::Monopolies::Int resource) const {
    return Simulation::Monopolies::valid(summaries_, resource) ? summaries_[resource].player : -1;
}

// Linux XP2 RVA 0x2649f70
void Manager::GetMapResources(std::vector<Simulation::Monopolies::Int>& result) const {
    for (Simulation::Monopolies::Int type = 0; Simulation::Monopolies::valid(summaries_, type); ++type) result.push_back(map_resources.at(type));
}

// Linux XP2 RVA 0x2649fe0
void Manager::GetResourceMonopolies(std::vector<ResourceMonopolySummary>& result) const {
    result.insert(result.end(), summaries_.begin(), summaries_.end());
}

// Linux XP2 RVA 0x264b680
void Manager::GetPlayerControlledResources(std::vector<std::vector<Simulation::Monopolies::Int>>& result) const {
    result = controlled_;
}

// Linux XP2 RVA 0x2647b60
void Manager::OnImprovementConstructed(const GameCore::Map::IInstance::Plot* plot, const GameCore::ImprovementInitializationParameters& params) {
    RecalculateValues();
    if (!plot || !Simulation::Monopolies::valid(world->definitions, params.type)) return;
    const auto mode = world->definitions[params.type].mode;
    if (mode == Simulation::Builder::Mode::industry) return EstablishIndustry(params.owner, plot->location);
    if (mode == Simulation::Builder::Mode::corporation) return FoundCorporation(params.owner, plot->location);

    const auto& tile = world->yields.plots.at(plot->index);
    const Simulation::Monopolies::Int resource = tile.resource;
    if (resource == -1) return;
    if (world->CanHaveIndustry(params.owner, resource, nullptr) && business_notice)
        business_notice(0xa31cad92, tile.owner, resource, plot->location);
    if (!world->CanHaveCorporation(params.owner, resource, nullptr)) return;
    const Simulation::Monopolies::Int rival = GetCorporationPlayer(resource);
    if (rival == -1) {
        if (business_notice) business_notice(0x9f2162f6, tile.owner, resource, plot->location);
    } else if (GetNumControlledResources(rival, resource) <
               GetNumControlledResources(params.owner, resource) && business_notice) {
        business_notice(0x013eb5b8, params.owner, resource, Simulation::PlotCoord::Default());
    }
}

// Linux XP2 RVA 0x2648580
void Manager::OnTechResearched(const GameCore::Player::Instance* player, Simulation::Monopolies::Int tech) {
    if (!player) return;
    const auto& definitions = world->game.grants.techs.definitions;
    if (!Simulation::Monopolies::valid(definitions, tech) || !definitions[tech].present) return;
    const auto& resources = world->yields.defs.resources;
    // Both passes hash the same literal in XP2. The second still checks the
    // Economics prerequisite inside CanHaveCorporation.
    const auto currency = GameCore::Utilities::MakeHash("TECH_CURRENCY");
    if (definitions[tech].GetTypeHash() == currency) {
        for (Simulation::Monopolies::Int i = 0; Simulation::Monopolies::valid(resources, i); ++i)
            if (resources[i].class_hash == Simulation::Monopolies::luxury &&
                world->CanHaveIndustry(player->GetID(), i, nullptr) && business_notice)
                business_notice(0xa31cad92, player->GetID(), i, Simulation::PlotCoord::Default());
    }
    if (definitions[tech].GetTypeHash() == currency) {
        for (Simulation::Monopolies::Int i = 0; Simulation::Monopolies::valid(resources, i); ++i)
            if (resources[i].class_hash == Simulation::Monopolies::luxury &&
                world->CanHaveCorporation(player->GetID(), i, nullptr) && business_notice)
                business_notice(0x9f2162f6, player->GetID(), i, Simulation::PlotCoord::Default());
    }
}

// Linux XP2 RVA 0x26481c0
void Manager::OnImprovementPillaged(const GameCore::Map::IInstance::Plot* plot, Simulation::Monopolies::Int type) {
    RecalculateValues();
    if (!plot || !Simulation::Monopolies::valid(world->definitions, type)) return;
    const auto owner = world->yields.plots.at(plot->index).owner;
    const auto mode = world->definitions[type].mode;
    if (mode == Simulation::Builder::Mode::industry) DeactivateIndustry(owner, plot->location);
    else if (mode == Simulation::Builder::Mode::corporation) DeactivateCorporation(owner, plot->location);
}

// Linux XP2 RVA 0x2648290
void Manager::OnImprovementRepaired(const GameCore::Map::IInstance::Plot* plot, Simulation::Monopolies::Int type) {
    RecalculateValues();
    if (!plot || !Simulation::Monopolies::valid(world->definitions, type)) return;
    const auto owner = world->yields.plots.at(plot->index).owner;
    const auto mode = world->definitions[type].mode;
    if (mode == Simulation::Builder::Mode::industry) ReactivateIndustry(owner, plot->location);
    else if (mode == Simulation::Builder::Mode::corporation) ReactivateCorporation(owner, plot->location);
}

// Linux XP2 RVA 0x2648360
void Manager::OnImprovementDestroyed(const GameCore::Map::IInstance::Plot* plot, Simulation::Monopolies::Int, Simulation::Monopolies::Int type, bool) {
    RecalculateValues();
    if (!plot || !Simulation::Monopolies::valid(world->definitions, type)) return;
    const auto owner = world->yields.plots.at(plot->index).owner;
    const auto mode = world->definitions[type].mode;
    if (mode == Simulation::Builder::Mode::industry) RemoveIndustry(owner, plot->location);
    else if (mode == Simulation::Builder::Mode::corporation) RemoveCorporation(owner, plot->location);
}

// Linux XP2 RVA 0x2648c10
void Manager::EstablishIndustry(Simulation::Monopolies::Int player, Simulation::PlotCoord location) {
    if (const auto* plot = Simulation::Monopolies::site(*world, player, location))
        industries.push_back({player, plot->resource});
}

// Linux XP2 RVA 0x2648ce0
void Manager::FoundCorporation(Simulation::Monopolies::Int player, Simulation::PlotCoord location) {
    const auto* tile = Simulation::Monopolies::site(*world, player, location);
    if (!tile) return;
    const Simulation::Monopolies::Int resource = tile->resource;
    for (std::size_t index = 0; index < corporations.size();) {
        const auto& current = corporations[index];
        if (current.resource != resource) {
            ++index;
            continue;
        }
        const PlayerCorporation old = current;
        const auto* previous = world->yields.map.GetPlot(old.location);
        if (!previous || world->yields.plots.at(previous->index).improvement == -1) {
            ++index;
            continue;
        }
        // Destruction synchronously removes the old record. XP2 checks the
        // same position again, now occupied by the next corporation.
        world->SetImprovementType(previous, -1, old.player, -1, false);
        if (corporation_report)
            corporation_report(0x92fe2b1f, old.location, old.player, resource,
                               GetNumControlledResources(old.player, resource));
        if (Simulation::Monopolies::valid(world->yields.defs.resources, resource) && business_notice)
            business_notice(0x4e8a93d6, old.player, resource, old.location);
    }
    PlayerCorporation entry;
    entry.player = player;
    entry.resource = resource;
    entry.location = location;
    corporations.push_back(entry);
    if (corporation_report)
        corporation_report(0xe5612b81, location, player, resource, GetNumControlledResources(player, resource));
}

// Linux XP2 RVA 0x2649940
void Manager::DeactivateIndustry(Simulation::Monopolies::Int player, Simulation::PlotCoord location) {
    Simulation::Monopolies::toggle_copy(industries, player, Simulation::Monopolies::site(*world, player, location), true);
}

// Linux XP2 RVA 0x26499e0
void Manager::DeactivateCorporation(Simulation::Monopolies::Int player, Simulation::PlotCoord location) {
    Simulation::Monopolies::toggle_copy(corporations, player, Simulation::Monopolies::site(*world, player, location), true);
}

// Linux XP2 RVA 0x2649ad0
void Manager::ReactivateIndustry(Simulation::Monopolies::Int player, Simulation::PlotCoord location) {
    Simulation::Monopolies::toggle_copy(industries, player, Simulation::Monopolies::site(*world, player, location), false);
}

// Linux XP2 RVA 0x2649b70
void Manager::ReactivateCorporation(Simulation::Monopolies::Int player, Simulation::PlotCoord location) {
    Simulation::Monopolies::toggle_copy(corporations, player, Simulation::Monopolies::site(*world, player, location), false);
}

// Linux XP2 RVA 0x2649c60
void Manager::RemoveIndustry(Simulation::Monopolies::Int player, Simulation::PlotCoord location) {
    Simulation::Monopolies::remove_business(industries, player, Simulation::Monopolies::site(*world, player, location));
}

// Linux XP2 RVA 0x2649d20
void Manager::RemoveCorporation(Simulation::Monopolies::Int player, Simulation::PlotCoord location) {
    Simulation::Monopolies::remove_business(corporations, player, Simulation::Monopolies::site(*world, player, location));
}

// Linux XP2 RVA 0x264abb0
bool Manager::HasIndustry(Simulation::Monopolies::Int player) const {
    return player != -1 && std::ranges::find(industries, player, &PlayerIndustry::player) != industries.end();
}

// Linux XP2 RVA 0x2649de0
bool Manager::HasIndustryOf(Simulation::Monopolies::Int player, Simulation::Monopolies::Int resource) const {
    return player != -1 && std::ranges::any_of(industries, [&](const PlayerIndustry& entry) {
        return entry.player == player && entry.resource == resource;
    });
}

// Linux XP2 RVA 0x264ac00
bool Manager::HasCorporation(Simulation::Monopolies::Int player) const {
    return player != -1 && std::ranges::find(corporations, player, &PlayerIndustry::player) != corporations.end();
}

// Linux XP2 RVA 0x264ac50
bool Manager::HasCorporationOf(Simulation::Monopolies::Int player, Simulation::Monopolies::Int resource) const {
    return player != -1 && std::ranges::any_of(corporations, [&](const PlayerIndustry& entry) {
        return entry.player == player && entry.resource == resource;
    });
}

// Linux XP2 RVA 0x26498a0
Simulation::Monopolies::Int Manager::GetCorporationPlayer(Simulation::Monopolies::Int resource) const {
    Simulation::Monopolies::Int owner = -1;
    for (const auto& item : corporations)
        if (item.resource == resource) owner = item.player;
    return owner;
}

// Linux XP2 RVA 0x264b790
Simulation::Monopolies::Int Manager::GetNumIndustries(Simulation::Monopolies::Int player, bool) const {
    return static_cast<Simulation::Monopolies::Int>(std::ranges::count(industries, player, &PlayerIndustry::player));
}

// Linux XP2 RVA 0x264b7e0
Simulation::Monopolies::Int Manager::GetNumCorporations(Simulation::Monopolies::Int player, bool) const {
    return static_cast<Simulation::Monopolies::Int>(std::ranges::count(corporations, player, &PlayerIndustry::player));
}

} // namespace GameCore::Game::Economic

namespace Simulation::Monopolies {

// Linux XP2 RVA 0x2c0b8f0
bool HasRouteTo(const GameCore::Trade::Manager& trade, Int player, Int other) {
    return Diplomacy::CountOutgoingRoutesTo(trade, player, other) > 0;
}

}

namespace GameCore::Game::Economic {

// Linux XP2 RVA 0x264b8e0
Simulation::Monopolies::Int Manager::GetGoldFromMonopolies(Simulation::Monopolies::Int player) const {
    if (player == -1) return 0;
    Simulation::Monopolies::Int total = 0;
    for (Simulation::Monopolies::Int type = 0; Simulation::Monopolies::valid(summaries_, type); ++type) {
        const auto& summary = summaries_[type];
        if (summary.player != player) continue;
        const auto count = GetNumResourceType(type);
        if (count <= 0) continue;
        const auto percent = Simulation::Monopolies::multiply(summary.count, 100) / count;
        Simulation::Monopolies::Int gold = parameters.base_gold;
        if (percent >= parameters.medium) gold = parameters.medium_gold;
        if (percent >= parameters.maximum) gold = parameters.maximum_gold;
        total = Simulation::Monopolies::add(total, gold);
    }
    Simulation::Monopolies::Int partners = 0;
    for (Simulation::Monopolies::Int other : Simulation::Monopolies::game(*this).lists.majors)
        if (other != player && trade && Simulation::Monopolies::HasRouteTo(*trade, player, other)) ++partners;
    return total > 0 ? Simulation::Monopolies::add(total, Simulation::Monopolies::multiply(partners, parameters.foreign_trade_gold)) : total;
}

// Linux XP2 RVA 0x264ba80
Simulation::Monopolies::Int Manager::GetTourismFromMonopolies(Simulation::Monopolies::Int player) const {
    if (player == -1) return 0;
    Simulation::Monopolies::Int total = 0;
    for (Simulation::Monopolies::Int type = 0; Simulation::Monopolies::valid(summaries_, type); ++type) {
        const auto& summary = summaries_[type];
        if (summary.player != player) continue;
        Simulation::Monopolies::Int factor = 1;
        if (HasIndustryOf(player, type)) factor += 2;
        if (HasCorporationOf(player, type)) factor += 2;
        Simulation::Monopolies::Int without = 0;
        for (Simulation::Monopolies::Int other : Simulation::Monopolies::game(*this).lists.majors)
            if (other != player && GetNumControlledResources(other, type) == 0) ++without;
        total = Simulation::Monopolies::add(total, Simulation::Monopolies::multiply(Simulation::Monopolies::multiply(factor, summary.count), without));
    }
    return total;
}

// XP2 pending 0x2646990
void Manager::Destruct() {
    /* XP2 assembly
    0x2646990: push   rbx
    0x2646991: mov    rbx,rdi
    0x2646994: call   1f594d0 <GameCore::Game::Economic::Manager::~Manager()@plt>
    0x2646999: mov    rdi,rbx
    0x264699c: pop    rbx
    0x264699d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2646990);
}

// XP2 pending 0x26471e0
void Manager::HandleLogging(String::Basic sEventType, GameCore::ResourceTypes eResource, int iAmount, GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x26471e0: push   rbp
    0x26471e1: push   r15
    0x26471e3: push   r14
    0x26471e5: push   r13
    0x26471e7: push   r12
    0x26471e9: push   rbx
    0x26471ea: sub    rsp,0x18
    0x26471ee: mov    r15d,r8d
    0x26471f1: mov    r14d,ecx
    0x26471f4: mov    ebp,edx
    0x26471f6: mov    r12,rsi
    0x26471f9: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x26471fe: mov    rcx,QWORD PTR [rax]
    0x2647201: mov    esi,0x3a65e180
    0x2647206: mov    rdi,rax
    0x2647209: call   QWORD PTR [rcx+0x48]
    0x264720c: mov    rbx,rax
    0x264720f: test   rbx,rbx
    0x2647212: je     264729e
    0x2647218: mov    rax,QWORD PTR [rbx]
    0x264721b: mov    rdi,rbx
    0x264721e: call   QWORD PTR [rax+0x38]
    0x2647221: cmp    ebp,0xffffffff
    0x2647224: je     264729e
    0x2647226: test   al,al
    0x2647228: je     264729e
    0x264722a: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x264722f: mov    rdi,rax
    0x2647232: mov    esi,ebp
    0x2647234: call   1e52a10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::At(unsigned int) const@plt>
    0x2647239: mov    rbp,rax
    0x264723c: mov    rax,QWORD PTR [rbx]
    0x264723f: mov    rax,QWORD PTR [rax+0x10]
    0x2647243: mov    QWORD PTR [rsp+0x10],rax
    0x2647248: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x264724d: mov    rdi,rax
    0x2647250: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2647255: mov    r13d,eax
    0x2647258: mov    rdi,r12
    0x264725b: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2647260: mov    r12,rax
    0x2647263: mov    rdi,rbp
    0x2647266: call   1ec56e0 <GameCore::Definition::Resource::GetName() const@plt>
    0x264726b: mov    rbp,rax
    0x264726e: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2647273: mov    rdi,rax
    0x2647276: mov    esi,r15d
    0x2647279: call   1ee6e10 <GameCore::Player::Manager::GetCivilizationName(GameCore::PlayerTypes) const@plt>
    0x264727e: mov    QWORD PTR [rsp],rax
    0x2647282: lea    rsi,[rip+0x8a8e87]        # 2ef0110 <typeinfo name for GameCore::Game::Economic::Manager+0x5f0>
    0x2647289: xor    eax,eax
    0x264728b: mov    rdi,rbx
    0x264728e: mov    edx,r13d
    0x2647291: mov    rcx,r12
    0x2647294: mov    r8,rbp
    0x2647297: mov    r9d,r14d
    0x264729a: call   QWORD PTR [rsp+0x10]
    0x264729e: add    rsp,0x18
    0x26472a2: pop    rbx
    0x26472a3: pop    r12
    0x26472a5: pop    r13
    0x26472a7: pop    r14
    0x26472a9: pop    r15
    0x26472ab: pop    rbp
    0x26472ac: ret
    */
    ::xp2::unimplemented(0x26471e0);
}

// XP2 pending 0x264cc80
void PlayerCorporation::Destruct() {
    /* XP2 assembly
    0x264cc80: add    rdi,0x18
    0x264cc84: jmp    1e07520 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::~BasicT()@plt>
    */
    ::xp2::unimplemented(0x264cc80);
}

// XP2 pending 0x264d140
AutoVariableString PlayerCorporation::toString() const {
    /* XP2 assembly
    0x264d140: push   r14
    0x264d142: push   rbx
    0x264d143: push   rax
    0x264d144: mov    r14,rsi
    0x264d147: mov    rbx,rdi
    0x264d14a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x264d14f: lea    rsi,[rip+0x8a2ff0]        # 2ef0146 <typeinfo name for GameCore::Game::Economic::Manager+0x626>
    0x264d156: mov    rdi,rbx
    0x264d159: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x264d15e: mov    rdi,rbx
    0x264d161: mov    rsi,r14
    0x264d164: call   1ee4e20 <operator<<(AutoVariableString&, GameCore::PlayerTypes const&)@plt>
    0x264d169: lea    rsi,[rip+0x8a2fe2]        # 2ef0152 <typeinfo name for GameCore::Game::Economic::Manager+0x632>
    0x264d170: mov    rdi,rbx
    0x264d173: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x264d178: lea    rsi,[r14+0x4]
    0x264d17c: mov    rdi,rbx
    0x264d17f: call   1f2ef60 <operator<<(AutoVariableString&, GameCore::ResourceTypes const&)@plt>
    0x264d184: lea    rsi,[rip+0x8a2fd5]        # 2ef0160 <typeinfo name for GameCore::Game::Economic::Manager+0x640>
    0x264d18b: mov    rdi,rbx
    0x264d18e: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x264d193: lea    rsi,[r14+0x8]
    0x264d197: mov    rdi,rbx
    0x264d19a: call   1f8c1b0 <operator<<(AutoVariableString&, bool const&)@plt>
    0x264d19f: lea    rsi,[rip+0x8a2fc8]        # 2ef016e <typeinfo name for GameCore::Game::Economic::Manager+0x64e>
    0x264d1a6: mov    rdi,rbx
    0x264d1a9: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x264d1ae: lea    rsi,[r14+0xc]
    0x264d1b2: mov    rdi,rbx
    0x264d1b5: call   1e65e20 <operator<<(AutoVariableString&, GameCore::PlotCoord const&)@plt>
    0x264d1ba: lea    rsi,[rip+0x8a2fbb]        # 2ef017c <typeinfo name for GameCore::Game::Economic::Manager+0x65c>
    0x264d1c1: mov    rdi,rbx
    0x264d1c4: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x264d1c9: add    r14,0x18
    0x264d1cd: mov    rdi,r14
    0x264d1d0: call   1f3d700 <String::Base<(String::Encoding)1>::c_str() const@plt>
    0x264d1d5: mov    rdi,rbx
    0x264d1d8: mov    rsi,rax
    0x264d1db: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x264d1e0: mov    rax,rbx
    0x264d1e3: add    rsp,0x8
    0x264d1e7: pop    rbx
    0x264d1e8: pop    r14
    0x264d1ea: ret
    0x264d1eb: mov    r14,rax
    0x264d1ee: mov    rdi,rbx
    0x264d1f1: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x264d1f6: mov    rdi,r14
    0x264d1f9: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x264d140);
}

// XP2 pending 0x2651ea0
void PlayerCorporation::Construct(GameCore::Game::Economic::PlayerCorporation &&) {
    /* XP2 assembly
    0x2651ea0: push   r14
    0x2651ea2: push   rbx
    0x2651ea3: push   rax
    0x2651ea4: mov    r14,rsi
    0x2651ea7: mov    rbx,rdi
    0x2651eaa: mov    al,BYTE PTR [r14+0x8]
    0x2651eae: mov    BYTE PTR [rbx+0x8],al
    0x2651eb1: mov    rax,QWORD PTR [r14]
    0x2651eb4: mov    QWORD PTR [rbx],rax
    0x2651eb7: lea    rdi,[rbx+0xc]
    0x2651ebb: lea    rsi,[r14+0xc]
    0x2651ebf: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2651ec4: add    rbx,0x18
    0x2651ec8: add    r14,0x18
    0x2651ecc: mov    rdi,rbx
    0x2651ecf: mov    rsi,r14
    0x2651ed2: add    rsp,0x8
    0x2651ed6: pop    rbx
    0x2651ed7: pop    r14
    0x2651ed9: jmp    1e3a4d0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>&&)@plt>
    */
    ::xp2::unimplemented(0x2651ea0);
}

// XP2 pending 0x2652010
GameCore::Game::Economic::PlayerCorporation & PlayerCorporation::Assign(GameCore::Game::Economic::PlayerCorporation &&) {
    /* XP2 assembly
    0x2652010: push   rbx
    0x2652011: mov    rbx,rdi
    0x2652014: mov    al,BYTE PTR [rsi+0x8]
    0x2652017: mov    BYTE PTR [rbx+0x8],al
    0x265201a: mov    rax,QWORD PTR [rsi]
    0x265201d: mov    QWORD PTR [rbx],rax
    0x2652020: mov    rax,QWORD PTR [rsi+0xc]
    0x2652024: mov    QWORD PTR [rbx+0xc],rax
    0x2652028: lea    rdi,[rbx+0x18]
    0x265202c: add    rsi,0x18
    0x2652030: call   1e800b0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>&&)@plt>
    0x2652035: mov    rax,rbx
    0x2652038: pop    rbx
    0x2652039: ret
    */
    ::xp2::unimplemented(0x2652010);
}

// XP2 pending 0x2654610
GameCore::Game::Economic::PlayerCorporation & PlayerCorporation::Assign(const GameCore::Game::Economic::PlayerCorporation &) {
    /* XP2 assembly
    0x2654610: push   rbx
    0x2654611: mov    rbx,rdi
    0x2654614: mov    eax,DWORD PTR [rsi+0x10]
    0x2654617: mov    DWORD PTR [rbx+0x10],eax
    0x265461a: movups xmm0,XMMWORD PTR [rsi]
    0x265461d: movups XMMWORD PTR [rbx],xmm0
    0x2654620: lea    rdi,[rbx+0x18]
    0x2654624: add    rsi,0x18
    0x2654628: call   1e67f40 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1> const&)@plt>
    0x265462d: mov    rax,rbx
    0x2654630: pop    rbx
    0x2654631: ret
    */
    ::xp2::unimplemented(0x2654610);
}

// XP2 pending 0x264d0c0
AutoVariableString PlayerIndustry::toString() const {
    /* XP2 assembly
    0x264d0c0: push   r14
    0x264d0c2: push   rbx
    0x264d0c3: push   rax
    0x264d0c4: mov    r14,rsi
    0x264d0c7: mov    rbx,rdi
    0x264d0ca: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x264d0cf: lea    rsi,[rip+0x8a3070]        # 2ef0146 <typeinfo name for GameCore::Game::Economic::Manager+0x626>
    0x264d0d6: mov    rdi,rbx
    0x264d0d9: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x264d0de: mov    rdi,rbx
    0x264d0e1: mov    rsi,r14
    0x264d0e4: call   1ee4e20 <operator<<(AutoVariableString&, GameCore::PlayerTypes const&)@plt>
    0x264d0e9: lea    rsi,[rip+0x8a3062]        # 2ef0152 <typeinfo name for GameCore::Game::Economic::Manager+0x632>
    0x264d0f0: mov    rdi,rbx
    0x264d0f3: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x264d0f8: lea    rsi,[r14+0x4]
    0x264d0fc: mov    rdi,rbx
    0x264d0ff: call   1f2ef60 <operator<<(AutoVariableString&, GameCore::ResourceTypes const&)@plt>
    0x264d104: lea    rsi,[rip+0x8a3055]        # 2ef0160 <typeinfo name for GameCore::Game::Economic::Manager+0x640>
    0x264d10b: mov    rdi,rbx
    0x264d10e: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x264d113: add    r14,0x8
    0x264d117: mov    rdi,rbx
    0x264d11a: mov    rsi,r14
    0x264d11d: call   1f8c1b0 <operator<<(AutoVariableString&, bool const&)@plt>
    0x264d122: mov    rax,rbx
    0x264d125: add    rsp,0x8
    0x264d129: pop    rbx
    0x264d12a: pop    r14
    0x264d12c: ret
    0x264d12d: mov    r14,rax
    0x264d130: mov    rdi,rbx
    0x264d133: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x264d138: mov    rdi,r14
    0x264d13b: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x264d0c0);
}

// XP2 pending 0x264d060
AutoVariableString ResourceMonopolySummary::toString() const {
    /* XP2 assembly
    0x264d060: push   r14
    0x264d062: push   rbx
    0x264d063: push   rax
    0x264d064: mov    r14,rsi
    0x264d067: mov    rbx,rdi
    0x264d06a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x264d06f: mov    esi,0x100
    0x264d074: mov    rdi,rbx
    0x264d077: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x264d07c: mov    edx,DWORD PTR [r14]
    0x264d07f: mov    ecx,DWORD PTR [r14+0x4]
    0x264d083: lea    rsi,[rip+0x8a3099]        # 2ef0123 <typeinfo name for GameCore::Game::Economic::Manager+0x603>
    0x264d08a: xor    eax,eax
    0x264d08c: mov    rdi,rbx
    0x264d08f: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x264d094: mov    rax,rbx
    0x264d097: add    rsp,0x8
    0x264d09b: pop    rbx
    0x264d09c: pop    r14
    0x264d09e: ret
    0x264d09f: mov    r14,rax
    0x264d0a2: mov    rdi,rbx
    0x264d0a5: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x264d0aa: mov    rdi,r14
    0x264d0ad: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x264d060);
}

} // namespace GameCore::Game::Economic

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235edb0
void CityGrantRandomResourceProduct::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Argument("ResourceType")
        .Description("The type of Resource the product is made from.")
        .ArgumentType("text")
        .IsRequired();
}

// XP2 pending 0x24d2510
void CityGrantRandomResourceProduct::Construct() {
    /* XP2 assembly
    0x24d2510: push   rbx
    0x24d2511: mov    rbx,rdi
    0x24d2514: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24d2519: mov    rax,QWORD PTR [rip+0x1635850]        # 3b07d70 <vtable for GameEffects::Effects::CityGrantRandomResourceProduct+0xc21b8>
    0x24d2520: add    rax,0x10
    0x24d2524: mov    QWORD PTR [rbx],rax
    0x24d2527: pop    rbx
    0x24d2528: ret
    */
    ::xp2::unimplemented(0x24d2510);
}

} // namespace GameEffects::Effects
