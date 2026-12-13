#include "c6/monopolies.hpp"

#include "c6/builder.hpp"
#include "c6/city_transfer.hpp"
#include "c6/effect_owners.hpp"
#include "c6/map_instance.hpp"
#include "c6/player_events.hpp"
#include "c6/relations.hpp"

#include <algorithm>
#include <cmath>
#include <ranges>
#include <utility>
#include <stdexcept>

namespace c6::monopolies {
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

const initialization::Initializer& game(const Manager& manager) {
    if (!manager.world) throw std::logic_error("missing economic world");
    return manager.world->game.grants.game;
}

const plot_yield::Plot* site(const builder::World& world, Int player, PlotCoord location) {
    const auto* plot = world.yields.map.GetPlot(location);
    if (player == -1 || !location.IsValid() || !plot) return nullptr;
    const auto& data = world.yields.plots.at(plot->index);
    return data.resource == -1 ? nullptr : &data;
}

void remove_business(auto& businesses, Int player, const plot_yield::Plot* plot) {
    if (!plot) return;
    const auto match = std::ranges::find_if(businesses, [&](const Business& item) {
        return item.player == player && item.resource == plot->resource;
    });
    if (match != businesses.end()) businesses.erase(match);
}

// The native loops work on a copy. Even a matching record stays unchanged.
void toggle_copy(const auto& businesses, Int player,
                 const plot_yield::Plot* plot, bool deactivated) {
    if (!plot || plot->improvement == -1) return;
    for (auto item : businesses) {
        if (item.player == player && item.resource == plot->resource) {
            item.deactivated = deactivated;
            break;
        }
    }
}

} // namespace

// Linux XP2 RVA 0x264f800
ResourceMonopolySummary::ResourceMonopolySummary() : player(-1), count(0) {}

// Linux XP2 RVA 0x264cb80
Business::Business() : player(-1), resource(-1) {}

// Linux XP2 RVA 0x264cc20
PlayerCorporation::PlayerCorporation() = default;

// Linux XP2 RVA 0x264cbe0
PlayerCorporation::PlayerCorporation(const PlayerCorporation&) = default;

// Linux XP2 RVA 0x2646460
const Manager* Manager::Get(const components::Game& game) {
    return dynamic_cast<const Manager*>(game.GetComponentByIndex(game.economic_index));
}

// Linux XP2 RVA 0x2646480
Manager* Manager::Edit(components::Game& game) {
    return dynamic_cast<Manager*>(game.EditComponentByIndex(game.economic_index));
}

// Linux XP2 RVA 0x26464a0
void Manager::RegisterComponent(components::Game& game, const char* name, components::Factory factory) {
    game.economic_index = game.RegisterComponent(name, std::move(factory));
    game.economic_hash = initialization::MakeHash(name);
}

// Linux XP2 RVA 0x2646520
std::unique_ptr<Manager> Manager::CreateComponent() { return std::make_unique<Manager>(); }

// Linux XP2 RVA 0x2646590
Manager::Manager() : archive_id(NotificationTarget{-1, 0x56, 0}.GetBits()) {}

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
    auto connect = [this](Signal event) -> Release {
        if (subscribe) return subscribe(event, *this);
        auto& signals = world->game.grants.game.GetSignals();
        switch (event) {
        case Signal::constructed:
            return signals.improvement_constructed.Subscribe(
                [this](const auto* plot, const auto& params) { OnImprovementConstructed(plot, params); });
        case Signal::technology_researched:
            return signals.tech_researched.Subscribe([this](Int player, Int tech) {
                const auto& live = game(*this);
                OnTechResearched(valid(live.players, player) ? live.GetPlayer(player) : nullptr, tech);
            });
        case Signal::pillaged:
            return signals.improvement_pillaged.Subscribe(
                [this](const auto* plot, Int type) { OnImprovementPillaged(plot, type); });
        case Signal::repaired:
            return signals.improvement_repaired.Subscribe(
                [this](const auto* plot, Int type) { OnImprovementRepaired(plot, type); });
        case Signal::destroyed:
            return signals.improvement_destroyed.Subscribe(
                [this](const auto* plot, Int owner, Int type, bool pillaged) {
                    OnImprovementDestroyed(plot, owner, type, pillaged);
                });
        case Signal::destroyed_by_unit:
            return signals.improvement_destroyed_by_unit.Subscribe(
                [this](Int type, const auto* unit) { OnImprovementDestroyedByUnit(type, unit); });
        case Signal::city_transferred:
            return signals.city_transferred.Subscribe(
                [this](const auto* city, Int player, Hash) { OnCityTransferred(city, player); });
        case Signal::tile_resource_visibility_changed:
            return signals.tile_resource_visibility_changed.Subscribe(
                [this](const auto* player, Int resource) { OnResourceVisibilityChanged(player, resource); });
        }
        return {};
    };
    for (Signal event : {Signal::constructed, Signal::pillaged, Signal::repaired, Signal::destroyed,
                         Signal::destroyed_by_unit, Signal::technology_researched,
                         Signal::city_transferred, Signal::tile_resource_visibility_changed}) {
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
void Manager::GetPlayerIndustries(std::vector<Business>& result) const {
    result.clear();
    for (const auto& industry : industries) result.push_back(industry);
}

// Linux XP2 RVA 0x264a0c0
void Manager::GetPlayerCorporations(std::vector<PlayerCorporation>& result) const {
    result.clear();
    for (const auto& entry : corporations) result.push_back(entry);
}

// Linux XP2 RVA 0x264bbe0
std::string Manager::GetCorporationName(Int player, Int resource) const {
    for (const auto& entry : corporations)
        if (entry.player == player && entry.resource == resource && !entry.name.empty())
            return entry.name;
    return {};
}

// Linux XP2 RVA 0x264bcd0
void Manager::SetCorporationName(Int player, Int resource, std::string name) {
    for (auto& entry : corporations) {
        if (entry.player != player || entry.resource != resource) continue;
        entry.name = std::move(name);
        if (rename_report) rename_report(0xd924d25e, entry.location, player, resource);
        return;
    }
}

// Linux XP2 RVA 0x2647070
bool Manager::InitializeVisualState(Int sequence) { return RestoreVisualState(sequence); }

// Linux XP2 RVA 0x2647080
bool Manager::RestoreVisualState(Int sequence) {
    if (!IsActive()) return false;
    if (sequence != 1 || map_resources.empty()) return true;
    const auto* map = game(*this).map_instance;
    if (!map || &map->build != world) throw std::logic_error("missing matching economic map");
    for (Int resource = 0; valid(map_resources, resource); ++resource)
        map_resources[resource] = map->GetResourceCount(resource);
    return true;
}

// Linux XP2 RVA 0x2648440
void Manager::OnImprovementDestroyedByUnit(Int type, const initialization::StartingUnit* unit) {
    RecalculateValues();
    if (!unit || !valid(world->definitions, type)) return;
    const auto player = unit->GetOwner();
    const auto* plot = world->yields.map.GetPlot(unit->GetLocation());
    if (!plot) return;
    const auto resource = world->yields.plots.at(plot->index).resource;
    const auto mode = world->definitions[type].mode;
    if (mode == builder::Mode::industry && !world->CanHaveIndustry(player, resource, nullptr))
        RemoveIndustry(player, plot->location);
    else if (mode == builder::Mode::corporation && !world->CanHaveCorporation(player, resource, nullptr))
        RemoveCorporation(player, plot->location);
}

namespace {
void remove_duplicate(Manager& manager, Int player, const Map::Plot& plot) {
    auto& world = *manager.world;
    const auto& tile = world.yields.plots.at(plot.index);
    if (tile.GetOwner() == player || !valid(world.definitions, tile.improvement) ||
        world.definitions[tile.improvement].mode != builder::Mode::industry ||
        !manager.HasIndustryOf(player, tile.resource)) return;
    world.SetImprovementType(&plot, -1, player, -1, false);
}
} // namespace

// Linux XP2 RVA 0x2649e50
void Manager::OnPlotAnnexed(Int player, const Map::Plot* plot) {
    if (player != -1 && plot) remove_duplicate(*this, player, *plot);
}

// Linux XP2 RVA 0x2648a80
void Manager::OnCityTransferred(const found_city::Record* city, Int player) {
    if (!city || player == -1) return;
    const auto count = static_cast<Int>(found_city::CityHexspace::GetNumPlots());
    for (Int index = 0; index < count; ++index)
        if (const auto* plot = found_city::CityHexspace::GetPlotFromCityIndex(world->yields.map, *city, index))
            remove_duplicate(*this, player, *plot);
}

// Linux XP2 RVA 0x264acc0
bool Manager::CityHasImprovementType(const found_city::Record* city, Int type) const {
    if (!city) return false;
    const auto count = static_cast<Int>(found_city::CityHexspace::GetNumPlots());
    for (Int index = 0; index < count; ++index) {
        const auto* plot = found_city::CityHexspace::GetPlotFromCityIndex(world->yields.map, *city, index);
        if (!plot) continue;
        const Int actual = world->yields.plots.at(plot->index).GetImprovementType();
        if (actual == type && actual != -1) return true;
    }
    return false;
}

// Linux XP2 RVA 0x264be80
bool Manager::IndustryTechMatches(const research::Technology& row, Hash hash) {
    return row.GetTypeHash() == hash;
}

// Linux XP2 RVA 0x264bea0
bool Manager::CorporationTechMatches(const research::Technology& row, Hash hash) {
    return row.GetTypeHash() == hash;
}

void Manager::BindBusinessRules(Int industry_required, Int corporation_required) {
    const auto& definitions = world->game.grants.techs.definitions;
    const auto resolve = [&](const char* name, auto matches) -> Int {
        const auto hash = initialization::MakeHash(name);
        for (Int index = 0; valid(definitions, index); ++index)
            if (definitions[index].present && matches(definitions[index], hash)) return index;
        return -1;
    };
    world->economy.emplace(builder::BusinessRules{
        *this, resolve("TECH_CURRENCY", IndustryTechMatches),
        resolve("TECH_ECONOMICS", CorporationTechMatches), industry_required, corporation_required});
}

// Linux XP2 RVA 0x264a1b0
bool Manager::CityHasResourceCorporation(const found_city::Record* city, Int resource,
                                         bool final_check, ProductionDiagnostics* diagnostics) const {
    if (!city) return false;
    std::vector<Int> plots;
    cities->GetPurchasedPlots(city->key, plots);
    for (Int index : plots) {
        if (!world->yields.map.GetPlot(index)) continue;
        const auto& plot = world->yields.plots.at(index);
        const auto improvement = plot.GetImprovement();
        if (improvement.GetType() != corporation_improvement || resource == -1 || plot.resource != resource)
            continue;
        if (!final_check || !improvement.IsPillaged()) return true;
        if (diagnostics) diagnostics->AddString(ProductionDiagnostics::failure,
                                                {"LOC_PROJECT_FAILED_PRODUCT_CORPORATION_PILLAGED"});
        return false;
    }
    return false;
}

std::vector<Int> Manager::products(Int resource) const {
    const auto hash = world->yields.defs.resources.at(resource).hash;
    const auto& culture = *cities->culture;
    std::vector<Int> result;
    const auto& definitions = culture.rules.definitions;
    for (Int type = 0; type < std::ssize(definitions); ++type) {
        if (definitions[type].object != culture.objects.value().product ||
            culture.HasGreatWorkBeenCreated(type)) continue;
        const auto found = product_resources.find(type);
        if (found != product_resources.end() && found->second == hash) result.push_back(type);
    }
    return result;
}

// Linux XP2 RVA 0x264ad20
bool Manager::CanCreateNewProduct(Int, Int resource) const {
    return !products(resource).empty();
}

// Linux XP2 RVA 0x264b5d0
bool Manager::HasAvailableBuildingForProduct(Int player) const {
    if (player == -1) return false;
    for (Int id : game(*this).players.at(player).city_order) {
        auto* city = cities->Find({player, static_cast<Hash>(id)});
        if (city && cities->GreatWorks(*city).GetNumFreeSlots(cities->culture->slots.value().product) > 0)
            return true;
    }
    return false;
}

// Linux XP2 RVA 0x264ae20
bool Manager::GrantRandomProduct(Int player, found_city::Record* origin, Int resource) {
    if (!origin) return false;
    const auto candidates = products(resource);
    if (candidates.empty()) return false;
    auto& culture = *cities->culture;
    const Int type = relics::ChooseAtRandom(candidates, culture.gameplay);
    const Int work = culture.FindOrAddGreatWork(type);
    Int building = -1;
    auto announce = [&](found_city::Record& city, Int index) {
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
    for (Int id : game(*this).players.at(owner).city_order) {
        auto* city = cities->Find({owner, static_cast<Hash>(id)});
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

void Manager::BindProducts(found_city::Record& city, ProjectProduction& projects) const {
    projects.products_allowed = [this, &city] { return IsAllowedToUse(city.GetOwner()); };
    projects.can_create_product = [this, &city](Int resource) {
        return CanCreateNewProduct(city.GetOwner(), resource);
    };
    projects.product_slot = [this, &city] { return HasAvailableBuildingForProduct(city.GetOwner()); };
    projects.corporation = [this, &city](Int resource, bool final_check, ProductionDiagnostics* diagnostics) {
        return CityHasResourceCorporation(&city, resource, final_check, diagnostics);
    };
}

// Linux XP2 RVA 0x235eda0
std::string_view CityGrantRandomResourceProduct::GetTypeName() {
    return "EFFECT_CITY_GRANT_RANDOM_RESOURCE_PRODUCT";
}

// Linux XP2 RVA 0x20dfe20
Int CityGrantRandomResourceProduct::GetDefinitionIndex(const modifiers::ArgumentProcessor& args,
                                                        std::string_view key, Int fallback) const {
    std::string type;
    if (!args.TryGetValue(key, type)) return fallback;
    const auto& resources = manager.world->yields.defs.resources;
    for (Int i = 0; i < std::ssize(resources); ++i)
        if (resources[i].name == type) return i;
    return fallback;
}

// Linux XP2 RVA 0x235edf0
bool CityGrantRandomResourceProduct::Initialize(const modifiers::Definition& definition) {
    resource = GetDefinitionIndex(modifiers::ArgumentProcessor(definition, context), "ResourceType", -1);
    return true;
}

bool CityGrantRandomResourceProduct::Apply(const modifiers::Object& object) {
    const auto* subject = dynamic_cast<const modifiers::events::CityObject*>(object.get());
    const auto* city = subject ? subject->GetCity() : nullptr;
    return Apply(city ? manager.cities->Find(city->key) : nullptr);
}

// Linux XP2 RVA 0x235ee60
bool CityGrantRandomResourceProduct::Apply(found_city::Record* city) {
    if (city && resource != -1) manager.GrantRandomProduct(city->GetOwner(), city, resource);
    return false;
}

// Linux XP2 RVA 0x235eea0
bool CityGrantRandomResourceProduct::Remove(const modifiers::Object&) { return false; }

// Linux XP2 RVA 0x235eeb0
bool CityGrantRandomResourceProduct::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x2646f40
void Manager::Reset() {
    if (!world) throw std::logic_error("missing economic world");
    const auto size = world->yields.defs.resources.size();
    summaries_.clear();
    summaries_.resize(size);
    map_resources.assign(size, 0);
    controlled_.assign(64, std::vector<Int>(size));
    industries.clear();
    corporations.clear();
}

// Linux XP2 RVA 0x26471c0
bool Manager::IsActive() const {
    return capability && capability(economic_mode);
}

// Linux XP2 RVA 0x264a3e0
bool Manager::IsAllowedToUse(Int player) const {
    if (!IsActive()) return false;
    const auto& live = game(*this);
    if (live.config.IsAnyMultiplayer()) {
        if (!valid(live.processor.players, player) || !live.processor.players[player].valid ||
            !live.config.slots[player].IsHuman()) return true;
        const auto value = allowance(player, economic_mode);
        return value == 1 || value == 2;
    }
    const auto local = live.processor.local_player;
    return local == -1 || allowance(local, economic_mode) == 1;
}

// Linux XP2 RVA 0x26472c0
void Manager::RecalculateValues() {
    if (!IsActive()) return;
    CalculatePlayerControlledResources();
    CalculateResourceMonopolies();
}

// Linux XP2 RVA 0x2b6cc40
bool IsResourceExtractableAt(const builder::World& world, Int player, const Map::Plot* plot) {
    return world.GetResourceExtractableAt(player, plot) != -1;
}

// Linux XP2 RVA 0x26472e0
void Manager::CalculatePlayerControlledResources() {
    const auto& live = game(*this);
    const auto& yields = world->yields;
    auto visit = [&](Int owner, auto apply) {
        for (Int id : live.players.at(owner).city_order) {
            if (!cities || &cities->cities != &world->game)
                throw std::logic_error("missing matching city plots");
            std::vector<Int> purchased;
            cities->GetPurchasedPlots({owner, static_cast<Hash>(id)}, purchased);
            for (Int index : purchased) {
                if (const auto* plot = yields.map.GetPlot(index))
                    apply(plot, yields.plots.at(index).resource);
            }
        }
    };
    for (Int player : live.lists.majors) {
        if (player == -1 || !IsAllowedToUse(player) || !valid(controlled_, player)) continue;
        auto& counts = controlled_[player];
        std::ranges::fill(counts, 0);
        visit(player, [&](const Map::Plot* plot, Int type) {
            if (type != -1 && IsResourceExtractableAt(*world, player, plot) && valid(counts, type))
                counts[type] = add(counts[type], 1);
        });
        for (Int minor : live.lists.minors) {
            const auto* viewer = yields.players.GetValidPlayer(minor);
            if (!viewer || viewer->suzerain == -1 || viewer->suzerain != player) continue;
            visit(minor, [&](const Map::Plot*, Int type) {
                const auto visible = yields.GetPlayerVisibleResource(*viewer, type);
                if (valid(counts, visible) && counts[visible] > 0)
                    counts[visible] = add(counts[visible], 1);
            });
        }
    }
}

// Linux XP2 RVA 0x2647770
void Manager::CalculateResourceMonopolies() {
    const auto emit_gain = [&](Int player, Int type) {
        world->game.grants.game.GetSignals().resource_monopoly_gained.Emit(player, type);
        if (gained) gained(player, type);
    };
    for (Int type = 0; valid(summaries_, type); ++type) {
        auto& summary = summaries_[type];
        for (Int player : game(*this).lists.majors) {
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
void Manager::OnResourceVisibilityChanged(const initialization::Player* player, Int resource) {
    if (player && resource != -1) RecalculateValues();
}

// Linux XP2 RVA 0x2649920
Int Manager::GetNumControlledResources(Int player, Int resource) const {
    return controlled_.at(player).at(resource);
}

// Linux XP2 RVA 0x264ccc0
Int Manager::GetNumResourceType(Int resource) const {
    return map_resources.at(resource);
}

// Linux XP2 RVA 0x264a470
bool Manager::HasResourceMonopoly(Int player) const {
    if (!valid(controlled_, player)) return false;
    const auto& row = controlled_[player];
    for (Int type = 0; valid(row, type); ++type)
        if (valid(map_resources, type) && qualifies(map_resources[type], row[type], parameters.required, false))
            return true;
    return false;
}

// Linux XP2 RVA 0x264a5c0
bool Manager::HasResourceMonopolyOf(Int player, Int resource) const {
    if (player == -1 || !valid(summaries_, resource)) return false;
    const auto& defs = world->yields.defs.resources;
    if (valid(defs, resource) && defs[resource].class_hash != luxury) return false;
    return valid(controlled_, player) && valid(controlled_[player], resource) &&
           qualifies(map_resources.at(resource), controlled_[player][resource], parameters.required, true);
}

// Linux XP2 RVA 0x264b860
bool Manager::IsResourceMonopoly(Int resource) const {
    return valid(summaries_, resource) && summaries_[resource].player != -1;
}

// Linux XP2 RVA 0x264b8a0
Int Manager::GetResourceMonopolyPlayer(Int resource) const {
    return valid(summaries_, resource) ? summaries_[resource].player : -1;
}

// Linux XP2 RVA 0x2649f70
void Manager::GetMapResources(std::vector<Int>& result) const {
    for (Int type = 0; valid(summaries_, type); ++type) result.push_back(map_resources.at(type));
}

// Linux XP2 RVA 0x2649fe0
void Manager::GetResourceMonopolies(std::vector<ResourceMonopolySummary>& result) const {
    result.insert(result.end(), summaries_.begin(), summaries_.end());
}

// Linux XP2 RVA 0x264b680
void Manager::GetPlayerControlledResources(std::vector<std::vector<Int>>& result) const {
    result = controlled_;
}

// Linux XP2 RVA 0x2647b60
void Manager::OnImprovementConstructed(const Map::Plot* plot, const builder::Parameters& params) {
    RecalculateValues();
    if (!plot || !valid(world->definitions, params.type)) return;
    const auto mode = world->definitions[params.type].mode;
    if (mode == builder::Mode::industry) return EstablishIndustry(params.owner, plot->location);
    if (mode == builder::Mode::corporation) return FoundCorporation(params.owner, plot->location);

    const auto& tile = world->yields.plots.at(plot->index);
    const Int resource = tile.resource;
    if (resource == -1) return;
    if (world->CanHaveIndustry(params.owner, resource, nullptr) && business_notice)
        business_notice(0xa31cad92, tile.owner, resource, plot->location);
    if (!world->CanHaveCorporation(params.owner, resource, nullptr)) return;
    const Int rival = GetCorporationPlayer(resource);
    if (rival == -1) {
        if (business_notice) business_notice(0x9f2162f6, tile.owner, resource, plot->location);
    } else if (GetNumControlledResources(rival, resource) <
               GetNumControlledResources(params.owner, resource) && business_notice) {
        business_notice(0x013eb5b8, params.owner, resource, PlotCoord::Default());
    }
}

// Linux XP2 RVA 0x2648580
void Manager::OnTechResearched(const initialization::Player* player, Int tech) {
    if (!player) return;
    const auto& definitions = world->game.grants.techs.definitions;
    if (!valid(definitions, tech) || !definitions[tech].present) return;
    const auto& resources = world->yields.defs.resources;
    // Both passes hash the same literal in XP2. The second still checks the
    // Economics prerequisite inside CanHaveCorporation.
    const auto currency = initialization::MakeHash("TECH_CURRENCY");
    if (definitions[tech].GetTypeHash() == currency) {
        for (Int i = 0; valid(resources, i); ++i)
            if (resources[i].class_hash == luxury &&
                world->CanHaveIndustry(player->GetID(), i, nullptr) && business_notice)
                business_notice(0xa31cad92, player->GetID(), i, PlotCoord::Default());
    }
    if (definitions[tech].GetTypeHash() == currency) {
        for (Int i = 0; valid(resources, i); ++i)
            if (resources[i].class_hash == luxury &&
                world->CanHaveCorporation(player->GetID(), i, nullptr) && business_notice)
                business_notice(0x9f2162f6, player->GetID(), i, PlotCoord::Default());
    }
}

// Linux XP2 RVA 0x26481c0
void Manager::OnImprovementPillaged(const Map::Plot* plot, Int type) {
    RecalculateValues();
    if (!plot || !valid(world->definitions, type)) return;
    const auto owner = world->yields.plots.at(plot->index).owner;
    const auto mode = world->definitions[type].mode;
    if (mode == builder::Mode::industry) DeactivateIndustry(owner, plot->location);
    else if (mode == builder::Mode::corporation) DeactivateCorporation(owner, plot->location);
}

// Linux XP2 RVA 0x2648290
void Manager::OnImprovementRepaired(const Map::Plot* plot, Int type) {
    RecalculateValues();
    if (!plot || !valid(world->definitions, type)) return;
    const auto owner = world->yields.plots.at(plot->index).owner;
    const auto mode = world->definitions[type].mode;
    if (mode == builder::Mode::industry) ReactivateIndustry(owner, plot->location);
    else if (mode == builder::Mode::corporation) ReactivateCorporation(owner, plot->location);
}

// Linux XP2 RVA 0x2648360
void Manager::OnImprovementDestroyed(const Map::Plot* plot, Int, Int type, bool) {
    RecalculateValues();
    if (!plot || !valid(world->definitions, type)) return;
    const auto owner = world->yields.plots.at(plot->index).owner;
    const auto mode = world->definitions[type].mode;
    if (mode == builder::Mode::industry) RemoveIndustry(owner, plot->location);
    else if (mode == builder::Mode::corporation) RemoveCorporation(owner, plot->location);
}

// Linux XP2 RVA 0x2648c10
void Manager::EstablishIndustry(Int player, PlotCoord location) {
    if (const auto* plot = site(*world, player, location))
        industries.push_back({player, plot->resource});
}

// Linux XP2 RVA 0x2648ce0
void Manager::FoundCorporation(Int player, PlotCoord location) {
    const auto* tile = site(*world, player, location);
    if (!tile) return;
    const Int resource = tile->resource;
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
        if (valid(world->yields.defs.resources, resource) && business_notice)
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
void Manager::DeactivateIndustry(Int player, PlotCoord location) {
    toggle_copy(industries, player, site(*world, player, location), true);
}

// Linux XP2 RVA 0x26499e0
void Manager::DeactivateCorporation(Int player, PlotCoord location) {
    toggle_copy(corporations, player, site(*world, player, location), true);
}

// Linux XP2 RVA 0x2649ad0
void Manager::ReactivateIndustry(Int player, PlotCoord location) {
    toggle_copy(industries, player, site(*world, player, location), false);
}

// Linux XP2 RVA 0x2649b70
void Manager::ReactivateCorporation(Int player, PlotCoord location) {
    toggle_copy(corporations, player, site(*world, player, location), false);
}

// Linux XP2 RVA 0x2649c60
void Manager::RemoveIndustry(Int player, PlotCoord location) {
    remove_business(industries, player, site(*world, player, location));
}

// Linux XP2 RVA 0x2649d20
void Manager::RemoveCorporation(Int player, PlotCoord location) {
    remove_business(corporations, player, site(*world, player, location));
}

// Linux XP2 RVA 0x264abb0
bool Manager::HasIndustry(Int player) const {
    return player != -1 && std::ranges::find(industries, player, &Business::player) != industries.end();
}

// Linux XP2 RVA 0x2649de0
bool Manager::HasIndustryOf(Int player, Int resource) const {
    return player != -1 && std::ranges::any_of(industries, [&](const Business& entry) {
        return entry.player == player && entry.resource == resource;
    });
}

// Linux XP2 RVA 0x264ac00
bool Manager::HasCorporation(Int player) const {
    return player != -1 && std::ranges::find(corporations, player, &Business::player) != corporations.end();
}

// Linux XP2 RVA 0x264ac50
bool Manager::HasCorporationOf(Int player, Int resource) const {
    return player != -1 && std::ranges::any_of(corporations, [&](const Business& entry) {
        return entry.player == player && entry.resource == resource;
    });
}

// Linux XP2 RVA 0x26498a0
Int Manager::GetCorporationPlayer(Int resource) const {
    Int owner = -1;
    for (const auto& item : corporations)
        if (item.resource == resource) owner = item.player;
    return owner;
}

// Linux XP2 RVA 0x264b790
Int Manager::GetNumIndustries(Int player, bool) const {
    return static_cast<Int>(std::ranges::count(industries, player, &Business::player));
}

// Linux XP2 RVA 0x264b7e0
Int Manager::GetNumCorporations(Int player, bool) const {
    return static_cast<Int>(std::ranges::count(corporations, player, &Business::player));
}

// Linux XP2 RVA 0x2c0b8f0
bool HasRouteTo(const trade::Manager& trade, Int player, Int other) {
    return diplomacy::CountOutgoingRoutesTo(trade, player, other) > 0;
}

// Linux XP2 RVA 0x264b8e0
Int Manager::GetGoldFromMonopolies(Int player) const {
    if (player == -1) return 0;
    Int total = 0;
    for (Int type = 0; valid(summaries_, type); ++type) {
        const auto& summary = summaries_[type];
        if (summary.player != player) continue;
        const auto count = GetNumResourceType(type);
        if (count <= 0) continue;
        const auto percent = multiply(summary.count, 100) / count;
        Int gold = parameters.base_gold;
        if (percent >= parameters.medium) gold = parameters.medium_gold;
        if (percent >= parameters.maximum) gold = parameters.maximum_gold;
        total = add(total, gold);
    }
    Int partners = 0;
    for (Int other : game(*this).lists.majors)
        if (other != player && trade && HasRouteTo(*trade, player, other)) ++partners;
    return total > 0 ? add(total, multiply(partners, parameters.foreign_trade_gold)) : total;
}

// Linux XP2 RVA 0x264ba80
Int Manager::GetTourismFromMonopolies(Int player) const {
    if (player == -1) return 0;
    Int total = 0;
    for (Int type = 0; valid(summaries_, type); ++type) {
        const auto& summary = summaries_[type];
        if (summary.player != player) continue;
        Int factor = 1;
        if (HasIndustryOf(player, type)) factor += 2;
        if (HasCorporationOf(player, type)) factor += 2;
        Int without = 0;
        for (Int other : game(*this).lists.majors)
            if (other != player && GetNumControlledResources(other, type) == 0) ++without;
        total = add(total, multiply(multiply(factor, summary.count), without));
    }
    return total;
}

} // namespace c6::monopolies

#if 0 // XP2 scaffold
// GameCore::Game::Economic::Manager
// XP2 pending 0x2646990
c6::monopolies::Manager::~Manager() {
    throw "TODO: reconstruct 0x2646990";
}
// XP2 pending 0x26471e0
void c6::monopolies::Manager::HandleLogging(String::Basic sEventType, GameCore::ResourceTypes eResource, int iAmount, GameCore::PlayerTypes ePlayer) {
    throw "TODO: reconstruct 0x26471e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Economic::PlayerCorporation
// XP2 pending 0x264cc80
c6::monopolies::PlayerCorporation::~PlayerCorporation() {
    throw "TODO: reconstruct 0x264cc80";
}
// XP2 pending 0x2651ea0
c6::monopolies::PlayerCorporation::PlayerCorporation(GameCore::Game::Economic::PlayerCorporation &&) {
    throw "TODO: reconstruct 0x2651ea0";
}
// XP2 pending 0x2652010
GameCore::Game::Economic::PlayerCorporation & c6::monopolies::PlayerCorporation::operator=(GameCore::Game::Economic::PlayerCorporation &&) {
    throw "TODO: reconstruct 0x2652010";
}
// XP2 pending 0x2654610
GameCore::Game::Economic::PlayerCorporation & c6::monopolies::PlayerCorporation::operator=(const GameCore::Game::Economic::PlayerCorporation &) {
    throw "TODO: reconstruct 0x2654610";
}
// XP2 pending 0x264d140
AutoVariableString c6::monopolies::PlayerCorporation::toString() const {
    throw "TODO: reconstruct 0x264d140";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Economic::PlayerIndustry
// XP2 pending 0x264d0c0
AutoVariableString c6::monopolies::Business::toString() const {
    throw "TODO: reconstruct 0x264d0c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Economic::ResourceMonopolySummary
// XP2 pending 0x264d060
AutoVariableString c6::monopolies::ResourceMonopolySummary::toString() const {
    throw "TODO: reconstruct 0x264d060";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::CityGrantRandomResourceProduct
// XP2 pending 0x2433bc0
c6::monopolies::CityGrantRandomResourceProduct::~CityGrantRandomResourceProduct() {
    throw "TODO: reconstruct 0x2433bc0";
}
// XP2 pending 0x24d2510
c6::monopolies::CityGrantRandomResourceProduct::CityGrantRandomResourceProduct() {
    throw "TODO: reconstruct 0x24d2510";
}
// XP2 pending 0x235edb0
void c6::monopolies::CityGrantRandomResourceProduct::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x235edb0";
}
#endif // XP2 scaffold
