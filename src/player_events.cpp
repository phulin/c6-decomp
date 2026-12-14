#include "c6/player_events.hpp"

#include "c6/envoy_orders.hpp"
#include "c6/governors.hpp"
#include "c6/harvest.hpp"
#include "c6/stats.hpp"
#include "c6/trade.hpp"
#include "c6/unit_pillage.hpp"
#include "c6/upkeep.hpp"

#include <algorithm>
#include <stdexcept>

namespace c6::initialization {

// Linux XP2 RVA 0x2662470
GameSignals::GameSignals() = default;

std::shared_ptr<GameSignals> make_signals() { return std::make_shared<GameSignals>(); }

// Linux XP2 RVA 0x1fe3900
GameSignals& Initializer::GetSignals() { return *signals; }

// Linux XP2 RVA 0x2661e50
Hash Initializer::IncrementGameStateLock() {
    if (game_state_locks++ == 0) GetSignals().state_locked.Emit(true);
    return game_state_locks;
}

// Linux XP2 RVA 0x2661e90
Hash Initializer::DecrementGameStateLock() {
    if (game_state_locks && --game_state_locks == 0) GetSignals().state_locked.Emit(false);
    return game_state_locks;
}

// Linux XP2 RVA 0x2660640
bool Initializer::IsInstanced() const { return game_attached; }

// Linux XP2 RVA 0x2167500
bool Initializer::IsUninitializing() const { return uninitializing; }

// Linux XP2 RVA 0x2425200
Id Initializer::GetMaxGameTurns() const { return max_turns; }

// Linux XP2 RVA 0x2421a60
const plot_yield::PropertyMap& Initializer::GetDynamicProperties() const { return properties; }

// Linux XP2 RVA 0x24212c0
plot_yield::PropertyMap& Initializer::EditDynamicProperties() { return properties; }

// Linux XP2 RVA 0x2661d30
modifiers::ModifierSystem* Initializer::GetGameEffects() { return game_effects; }

// Linux XP2 RVA 0x2661d40
const modifiers::ModifierSystem* Initializer::GetGameEffects() const { return game_effects; }

// Linux XP2 RVA 0x1fe2220
map::Instance* Initializer::GetMap() { return map_instance; }

// Linux XP2 RVA 0x2425350
const map::Instance* Initializer::GetMap() const { return map_instance; }

// Linux XP2 RVA 0x214f390
map::Instance* Initializer::EditMap() { return map_instance; }

// Linux XP2 RVA 0x2003820
victory::VictoryManager* Initializer::GetVictoryManager() { return victory; }

// Linux XP2 RVA 0x242a320
const victory::VictoryManager* Initializer::GetVictoryManager() const { return victory; }

// Linux XP2 RVA 0x26677f0
victory::VictoryManager* Initializer::EditVictoryManager() { return victory; }

// Linux XP2 RVA 0x20e0670
Initializer& Initializer::GetPlayerManager() { return *this; }

// Linux XP2 RVA 0x24251c0
const Initializer& Initializer::GetPlayerManager() const { return *this; }

// Linux XP2 RVA 0x2667730
Initializer& Initializer::EditPlayerManager() { return *this; }

// Linux XP2 RVA 0x2661ae0
Player* Initializer::GameGetPlayer(Id id) { return GetPlayerManager().GetPlayer(id); }

// Linux XP2 RVA 0x2661b30
const Player* Initializer::GameGetPlayer(Id id) const { return GetPlayerManager().GetPlayer(id); }

// Linux XP2 RVA 0x2661b20
Player* Initializer::EditPlayer(Id id) { return EditPlayerManager().GetPlayer(id); }

// Linux XP2 RVA 0x2661af0
Id Initializer::GetLocalPlayer() const { return GetPlayerManager().processor.local_player; }

// Linux XP2 RVA 0x2661b00
Id Initializer::GetLocalObserver() const { return GetPlayerManager().local_observer; }

// Linux XP2 RVA 0x2661b10
bool Initializer::ObserverCanSeePlayer(Id player) const {
    return GetLocalObserver() == player || GetLocalObserver() == 1000;
}

// Linux XP2 RVA 0x2661b40
Hash Initializer::GetNumPlayersAlive() const {
    // Despite the name XP2 adds the result of IsBarbarian for each alive player.
    Hash count = 0;
    for (const Id player : GetPlayerManager().GetAlive()) count += IsBarbarian(player);
    return count;
}

// Linux XP2 RVA 0x2b34bb0
EventManager* Player::EditEvents() { return events.get(); }

GameSignals& EventManager::signals() const { return game->GetSignals(); }
ResourceEvents EventManager::resources() const { return {signals(), owner->GetID()}; }

trade::Manager* EventManager::trades() const {
    auto* active = owner->active_upkeep();
    if (active && active->trade) return &active->trade->manager;
    return signals().trade;
}

influence::EnvoyOrders* EventManager::envoys() const {
    auto* orders = signals().envoys;
    return orders && orders->players.contains(owner->GetID()) ? orders : nullptr;
}

// Linux XP2 RVA 0x2afff60
EventManager::EventManager(Player* player) : owner(player) {}

// Each outstanding message handle releases its subscription on destruction.
// Linux XP2 RVA 0x2b003d0
EventManager::~EventManager() {
    for (auto it = handles.rbegin(); it != handles.rend(); ++it)
        if (*it) (*it)();
}

// Linux XP2 RVA 0x2b00540
void EventManager::Initialize(Player* player) { owner = player; }

// Linux XP2 RVA 0x2b00550
void EventManager::Reset() {}

// Linux XP2 RVA 0x2b00560
void EventManager::InitializeListeners(Initializer* instance) {
    if (!instance) return;
    game = instance;
    auto& s = signals();
    std::size_t index = 0;
    const auto listen = [this, &index](auto& signal, auto member) {
        auto& handle = handles.at(index++);
        auto next = signal.Subscribe([this, member](auto&&... args) { (this->*member)(args...); });
        if (handle) handle();
        handle = std::move(next);
    };
    listen(s.government_enacted, &EventManager::OnGovernmentEnacted);
    listen(s.government_retracted, &EventManager::OnGovernmentRetracted);
    listen(local.era_changed, &EventManager::OnPlayerEraChanged);
    listen(s.tech_researched, &EventManager::OnPlayerTechResearched);
    listen(s.civic_culturevated, &EventManager::OnPlayerCivicCulturevated);
    listen(s.player_destroyed, &EventManager::OnPlayerDestroyed);
    listen(s.city_liberated, &EventManager::OnCityLiberated);
    listen(s.district_constructed, &EventManager::OnDistrictConstructed);
    listen(s.district_pillaged, &EventManager::OnDistrictPillaged);
    listen(s.district_repaired, &EventManager::OnDistrictRepaired);
    listen(s.district_destroyed, &EventManager::OnDistrictDestroyed);
    listen(s.building_constructed, &EventManager::OnBuildingConstructed);
    listen(s.building_destroyed, &EventManager::OnBuildingDestroyed);
    listen(local.project_advanced, &EventManager::OnProjectAdvanced);
    listen(s.city_built, &EventManager::OnCityBuilt);
    listen(s.resources_changed, &EventManager::OnPlayerResourcesChanged);
    listen(s.improvement_constructed, &EventManager::OnImprovementConstructed);
    listen(s.improvement_pillaged, &EventManager::OnImprovementPillaged);
    listen(s.improvement_repaired, &EventManager::OnImprovementRepaired);
    listen(s.improvement_destroyed, &EventManager::OnImprovementDestroyed);
    listen(s.improvement_destroyed_by_unit, &EventManager::OnImprovementDestroyedByUnit);
    listen(s.resource_traded, &EventManager::OnResourceTraded);
    listen(s.trade_post_creating, &EventManager::OnTradePostToBeCreated);
    listen(s.route_started, &EventManager::OnTradeRouteStarted);
    listen(s.players_met, &EventManager::OnPlayersMet);
    listen(s.war_declared, &EventManager::OnWarDeclared);
    listen(s.peace_declared, &EventManager::OnPeaceDeclared);
    listen(s.feature_removed, &EventManager::OnFeatureRemoved);
    listen(s.park_constructed, &EventManager::OnNationalParkConstructed);
    listen(s.feature_placed, &EventManager::OnFeaturePlaced);
    listen(s.great_person_created, &EventManager::OnGreatPersonCreated);
}

// Linux XP2 RVA 0x2b01e20
void EventManager::Uninitialize(bool game_present) {
    if (!game_present) return;
    for (auto& handle : handles) {
        if (handle) handle();
        handle = {};
    }
}

// Linux XP2 RVA 0x2b015f0
void EventManager::OnGovernmentEnacted(Id player, Id government) {
    if (auto* active = owner->active_upkeep())
        active->influence.OnGovernmentEnacted(active->influence_context, player, government,
                                             active->observe_influence);
}

// Linux XP2 RVA 0x2b01620
void EventManager::OnGovernmentRetracted(Id player, Id government) {
    if (auto* active = owner->active_upkeep())
        active->influence.OnGovernmentRetracted(active->influence_context, player, government,
                                               active->observe_influence);
}

namespace {
trade::Player* trader(trade::Manager& manager, Id id) {
    auto it = manager.players.find(id);
    return it == manager.players.end() ? nullptr : &it->second;
}

template<class Kind>
Kind kind(const Initializer& game, Id player) {
    if (game.IsMajor(player)) return Kind::Major;
    return game.IsBarbarian(player) ? Kind::Barbarian : Kind::Other;
}

} // namespace

// Linux XP2 RVA 0x2b8d9e0
void TechEraChanged(PlayerUpkeep& active, Id owner, Id source, Id era, Random& rng) {
    const auto count = active.techs.free_boosts_on_new_era;
    if (owner == source && count > 0)
        active.techs.GrantRandomBoostsByEra(active.tech_rules, count, era, era, rng, active.research_effects);
}

// Linux XP2 RVA 0x2a79490
void CivicEraChanged(PlayerUpkeep& active, Id owner, Id source, Id era, Random& rng) {
    const auto count = active.culture.free_boosts_on_new_era;
    if (owner == source && count > 0)
        active.culture.GrantRandomBoostsByEra(active.civic_rules, count, era, era, rng);
}

// Linux XP2 RVA 0x2b01650
void EventManager::OnPlayerEraChanged(Id player, Id era) {
    if (auto* active = owner->active_upkeep()) TechEraChanged(*active, owner->GetID(), player, era, game->gameplay);
    if (auto* active = owner->active_upkeep()) CivicEraChanged(*active, owner->GetID(), player, era, game->gameplay);
    if (auto* manager = trades()) {
        if (auto* listener = trader(*manager, owner->GetID()))
            listener->OnPlayerEraChanged(*manager, trader(*manager, player), era);
    }
}

// Linux XP2 RVA 0x2b016b0
void EventManager::OnPlayerTechResearched(Id player, Id tech) {
    if (auto* active = owner->active_upkeep()) {
        using Kind = research::PlayerKind;
        active->techs.OnPlayerTechResearched(active->tech_rules, tech, kind<Kind>(*game, player),
                                            kind<Kind>(*game, owner->GetID()), {}, game);
    }
    if (auto* active = owner->active_upkeep(); active && active->research_effects.resources)
        active->research_effects.resources->OnPlayerTechResearched(player, tech);
}

// Linux XP2 RVA 0x2b016f0
void EventManager::OnPlayerCivicCulturevated(Id player, Id civic) {
    if (auto* active = owner->active_upkeep()) {
        using Kind = civics::PlayerKind;
        active->culture.OnPlayerCivicCulturevated(active->civic_rules, civic, kind<Kind>(*game, player),
                                                 kind<Kind>(*game, owner->GetID()), {}, game);
    }
    if (auto* culture = owner->EditCulture(); culture && culture->resources)
        culture->resources->OnPlayerCivicCulturevated(player, civic);
    if (player != owner->GetID()) return;
    for (const auto& row : signals().agendas) {
        if (row.civic != civic) continue;
        if (game->agenda_rules)
            game->InitializePlayerRandomAgendas(row.count, row.tags, row.visibility, player);
        else
            game->effects.SelectRandomAgendas({-1, row.count, row.tags, row.visibility}, player);
    }
}

// Linux XP2 RVA 0x2b017e0
void EventManager::OnPlayerDestroyed(Id player) {
    if (auto* orders = envoys()) orders->OnPlayerDestroyed(owner->GetID(), player);
}

// Linux XP2 RVA 0x2b01800
void EventManager::OnCityLiberated(Id liberator, const found_city::Record* city) {
    if (auto* orders = envoys()) orders->OnCityLiberated(owner->GetID(), liberator, city);
}

// Linux XP2 RVA 0x2b6cee0
Id ResourceEvents::GetResourceExtractableAt(const Map::Plot* plot, Id district) const {
    if (!plot) return -1;
    auto& build = *world.build;
    const auto& tile = build.yields.plots.at(plot->index);
    // XP2's district overload retains an improvement only when pillaged.
    return build.GetResourceExtractableAt(owner, plot, tile.pillaged ? tile.improvement : -1, district);
}

const Map::Plot* ResourceEvents::district_plot(const DistrictWork* district) const {
    if (!district || !world.build) return nullptr;
    const auto& map = world.build->yields;
    const auto* plot = district->GetPlot(map.map);
    if (!plot) return nullptr;
    const auto* definition = district->GetDefinition(world.districts);
    if (!definition || district->GetOwner(map) != owner || definition->internal) return nullptr;
    return plot;
}

void ResourceEvents::change(const Map::Plot& plot, Id before_district, Id after_district) {
    const auto after = GetResourceExtractableAt(&plot, after_district);
    const auto before = GetResourceExtractableAt(&plot, before_district);
    world.build->HandleResourceChangeOnTile(owner, &plot, before, after);
}

// Linux XP2 RVA 0x2b70b40
void ResourceEvents::OnDistrictConstructed(const DistrictWork* district) {
    const auto* plot = district_plot(district);
    if (!plot) return;
    const auto after = GetResourceExtractableAt(plot, district->GetType());
    const auto before = GetResourceExtractableAt(plot, -1);
    const auto& defs = world.build->yields.defs.resources;
    if (Hash(after) < defs.size() && defs[after].class_hash == plot_yield::artifact_class) {
        if (!world.harvest) throw std::logic_error("artifact removal requires the map resource builder");
        world.harvest->SetResourceType(*plot, -1, 0);
        return;
    }
    world.build->HandleResourceChangeOnTile(owner, plot, before, after);
}

// Linux XP2 RVA 0x2b70d40
void ResourceEvents::OnDistrictPillaged(const DistrictWork* district) {
    if (auto* plot = district_plot(district)) change(*plot, district->GetType(), -1);
}

// Linux XP2 RVA 0x2b70c70
void ResourceEvents::OnDistrictRepaired(const DistrictWork* district) {
    if (auto* plot = district_plot(district)) change(*plot, -1, district->GetType());
}

// Linux XP2 RVA 0x2b70e10
void ResourceEvents::OnDistrictDestroyed(const DistrictWork* district) {
    const auto* plot = district_plot(district);
    if (!plot || district->IsPillaged() || !district->IsComplete()) return;
    change(*plot, district->GetType(), -1);
}

const Map::Plot* ResourceEvents::building_plot(const found_city::Record* city, Id type, Id plot) const {
    if (!world.build || !city || city->GetOwner() != owner || Hash(type) >= world.buildings.size() ||
        !world.buildings[type].requires_placement) return nullptr;
    return world.build->yields.map.GetPlot(plot);
}

// Linux XP2 RVA 0x2b70f10
void ResourceEvents::OnBuildingConstructed(const found_city::Record* city, Id type, Id plot, bool) {
    if (auto* tile = building_plot(city, type, plot)) change(*tile, -1, 0x62f1b509);
}

// Linux XP2 RVA 0x2b70fe0
void ResourceEvents::OnBuildingDestroyed(const found_city::Record* city, Id type, Id plot, bool) {
    if (auto* tile = building_plot(city, type, plot)) change(*tile, 0x62f1b509, -1);
}

// Linux XP2 RVA 0x2b707b0
void ResourceEvents::OnResourceTraded(PlayerResources& stock, const ResourceEffects& effects, Id type,
                                      WorkerCityID from, WorkerCityID to) {
    if (type == -1) return;
    if (from.owner == owner) stock.ChangeResourceAmount(type, ResourceOwnership::Owned, -1, effects);
    if (to.owner == owner) stock.ChangeResourceAmount(type, ResourceOwnership::Owned, 1, effects);
}

// Linux XP2 RVA 0x2b01830
void EventManager::OnDistrictConstructed(DistrictWork* district, bool constructed) {
    resources().OnDistrictConstructed(district);
    if (auto* districts = owner->EditDistricts(); districts && districts->sites)
        districts->OnDistrictConstructed(district, constructed);
    else if (signals().district_grants) signals().district_grants(*owner, district, constructed);
}

// Linux XP2 RVA 0x2b01870
void EventManager::OnDistrictPillaged(const DistrictWork* district) {
    resources().OnDistrictPillaged(district);
}

// Linux XP2 RVA 0x2b01890
void EventManager::OnDistrictRepaired(const DistrictWork* district) {
    resources().OnDistrictRepaired(district);
}

// Linux XP2 RVA 0x2b018b0
void EventManager::OnDistrictDestroyed(const DistrictWork* district) {
    resources().OnDistrictDestroyed(district);
}

// Linux XP2 RVA 0x26ae080
Id GameSignals::GetEraOfPrereqs(Id type, const Configuration& config) const {
    if (Hash(type) >= buildings.size()) return -1;
    Id result = -1, latest = INT32_MIN;
    const auto& building = buildings[type];
    for (const auto era : {building.tech_era, building.civic_era}) {
        if (Hash(era) < config.eras.size() && config.eras[era].chronology > latest) {
            result = era;
            latest = config.eras[era].chronology;
        }
    }
    return result;
}

// Linux XP2 RVA 0x2a796c0
void UnlockBuildingPolicy(PlayerUpkeep& active, Id city_owner, Id type) {
    auto& turn = active.culture_turn;
    if (city_owner != active.culture.owner || !turn.policies || !turn.context) return;
    const auto policy = turn.policies->GetPolicyToUnlock(turn.context->rules, type);
    if (policy == -1) return;
    if (turn.report) turn.report(civics::Report::policy_unlocked, policy);
    turn.policies->UnlockPolicy(policy);
    turn.policies->SetPolicyChangeMade(false, turn.context->turn);
    active.culture.SetCivicCompletedThisTurn(true, turn.report);
}

// Linux XP2 RVA 0x2b8db60
void TechBuildingConstructed(PlayerUpkeep& active, Initializer& game, Id owner, Id city_owner,
                             Id type, bool constructed) {
    auto& s = game.GetSignals();
    if (owner != city_owner || !constructed || active.techs.GetFreeTechBoostWonderEra() <= 0 ||
        Hash(type) >= s.buildings.size() || !s.buildings[type].rules.wonder) return;
    const auto era = s.GetEraOfPrereqs(type, game.config);
    if (era != -1) active.techs.GrantRandomBoostsByEra(active.tech_rules, active.techs.GetFreeTechBoostWonderEra(),
                                                       era, era, game.gameplay, active.research_effects);
}

// Linux XP2 RVA 0x2a79610
void CivicBuildingConstructed(PlayerUpkeep& active, Initializer& game, Id owner, Id city_owner,
                              Id type, bool constructed) {
    auto& s = game.GetSignals();
    if (owner != city_owner || !constructed || active.culture.free_civic_boost_wonder_era <= 0 ||
        Hash(type) >= s.buildings.size() || !s.buildings[type].rules.wonder) return;
    const auto era = s.GetEraOfPrereqs(type, game.config);
    if (era != -1) active.culture.GrantRandomBoostsByEra(active.civic_rules, active.culture.free_civic_boost_wonder_era,
                                                         era, era, game.gameplay);
}

// Linux XP2 RVA 0x2b018d0
void EventManager::OnBuildingConstructed(found_city::Record* city, Id type, Id plot, bool constructed) {
    resources().OnBuildingConstructed(city, type, plot, constructed);
    if (auto* active = owner->active_upkeep(); active && city)
        UnlockBuildingPolicy(*active, city->GetOwner(), type);
    if (auto* districts = owner->EditDistricts(); districts && districts->sites)
        districts->OnBuildingConstructed(city, type, plot, constructed);
    else if (signals().building_grants) signals().building_grants(*owner, city, type, plot, constructed);
    if (auto* active = owner->active_upkeep(); active && city)
        TechBuildingConstructed(*active, *game, owner->GetID(), city->GetOwner(), type, constructed);
    if (auto* active = owner->active_upkeep(); active && city)
        CivicBuildingConstructed(*active, *game, owner->GetID(), city->GetOwner(), type, constructed);
}

// Linux XP2 RVA 0x2b01980
void EventManager::OnBuildingDestroyed(found_city::Record* city, Id type, Id plot, bool constructed) {
    resources().OnBuildingDestroyed(city, type, plot, constructed);
    if (auto* active = owner->active_upkeep(); active && city) {
        auto& turn = active->culture_turn;
        if (turn.policies && turn.context)
            turn.policies->OnPlayerBuildingDestroyed(*turn.context, city->GetOwner(), type, turn.policy_signal, turn.report);
    }
}

// Linux XP2 RVA 0x2b019e0
void EventManager::OnProjectAdvanced(Id project, Hash city) {
    if (auto* points = owner->EditGreatPeoplePoints()) points->OnProjectAdvanced(project, city, *owner);
    else if (signals().project_points) signals().project_points(*owner, project, city);
}

// Linux XP2 RVA 0x2b01a10
void EventManager::OnCityBuilt(found_city::Record* city, bool) {
    if (!city || city->GetOwner() != owner->GetID()) return;
    if (auto* active = owner->active_upkeep(); active && active->governors)
        active->governors->HandleGovernorTitleMessaging();
}

// Linux XP2 RVA 0x2b01a50
void EventManager::OnPlayerResourcesChanged(Id player, Id resource, ResourceOwnership kind, Id delta) {
    if (auto* orders = envoys()) orders->OnPlayerResourcesChanged(owner->GetID(), player, resource, kind, delta);
}

// Linux XP2 RVA 0x2b01a90
void EventManager::OnImprovementConstructed(const Map::Plot* plot, const builder::Parameters& params) {
    if (auto* build = signals().build) build->OnImprovementConstructed(owner->GetID(), plot, params);
}

// Linux XP2 RVA 0x2b01ac0
void EventManager::OnImprovementPillaged(const Map::Plot* plot, Id type) {
    if (auto* pillage = signals().pillage) pillage->OnImprovementPillaged(owner->GetID(), plot, type);
}

// Linux XP2 RVA 0x2b01af0
void EventManager::OnImprovementRepaired(const Map::Plot* plot, Id type) {
    if (auto* pillage = signals().pillage) pillage->OnImprovementRepaired(owner->GetID(), plot, type);
}

// Linux XP2 RVA 0x2b01b20
void EventManager::OnImprovementDestroyed(const Map::Plot* plot, Id previous, Id type, bool pillaged) {
    if (auto* build = signals().build)
        build->OnImprovementDestroyed(owner->GetID(), plot, previous, type, pillaged);
}

// Linux XP2 RVA 0x2b01b60
void EventManager::OnImprovementDestroyedByUnit(Id improvement, const StartingUnit* unit) {
    if (auto* stats = owner->EditStats(); stats && unit)
        stats->OnPlayerClearedBanditCamp(improvement, unit->health, signals().camp);
}

// Linux XP2 RVA 0x2b01b90
void EventManager::OnResourceTraded(Id resource, WorkerCityID from, WorkerCityID to) {
    if (auto* active = owner->active_upkeep())
        resources().OnResourceTraded(active->resources, active->resource_effects, resource, from, to);
}

// Linux XP2 RVA 0x2b01bc0
void EventManager::OnTradePostToBeCreated(const trade::CityTrade* city, Id builder) {
    if (auto* manager = trades()) {
        if (auto* listener = trader(*manager, owner->GetID()))
            listener->OnTradePostToBeCreated(*manager, city, builder);
    }
}

// Linux XP2 RVA 0x2b01bf0
void EventManager::OnTradeRouteStarted(WorkerCityID from, WorkerCityID to) {
    if (auto* orders = envoys()) orders->OnTradeRouteStarted(owner->GetID(), from, to);
}

// Linux XP2 RVA 0x2b01c50
void EventManager::OnPlayersMet(Id first, Id second) {
    if (auto* orders = envoys()) orders->OnPlayersMet(owner->GetID(), first, second);
    if (auto* manager = trades()) {
        if (auto* listener = trader(*manager, owner->GetID()))
            listener->OnPlayersMet(*manager, trader(*manager, first), trader(*manager, second));
    }
}

// Linux XP2 RVA 0x2b01c90
void EventManager::OnWarDeclared(Id first, Id second, Hash war, bool joint) {
    if (signals().diplomacy_war) signals().diplomacy_war(*owner, first, second, war, joint);
    if (auto* orders = envoys()) orders->OnWarDeclared(owner->GetID(), first, second, war);
}

// Linux XP2 RVA 0x2b01cf0
void EventManager::OnPeaceDeclared(Id first, Id second) {
    if (auto* orders = envoys()) orders->OnPeaceDeclared(owner->GetID(), first, second);
}

// Linux XP2 RVA 0x2b01d20
void EventManager::OnFeatureRemoved(const Map::Plot* plot, Id feature) {
    if (auto* stats = owner->EditStats(); stats && signals().build && plot)
        stats->OnPlayerRemovedPlotFeature(signals().build->yields.plots.at(plot->index).owner, feature);
}

// Linux XP2 RVA 0x2b01d50
void EventManager::OnNationalParkConstructed(Id player, PlotCoord plot) {
    if (auto* stats = owner->EditStats()) stats->OnNationalParkConstructed(player, plot);
}

// Linux XP2 RVA 0x2b01d90
void EventManager::OnFeaturePlaced(const Map::Plot* plot, Id feature) {
    if (!plot || !signals().build) return;
    const auto& tile = signals().build->yields.plots.at(plot->index);
    if (auto* stats = owner->EditStats()) stats->OnPlayerPlacedFeature(tile.owner, feature);
    constexpr Id forest = 0x0a220944;
    if (feature == forest) {
        if (auto* stats = owner->EditStats()) stats->OnPlayerPlacedForest(tile.owner, feature, forest);
    }
}

// Linux XP2 RVA 0x2b01de0
void EventManager::OnGreatPersonCreated(StartingUnit* unit, Id person, Id yield, Id cost) {
    if (auto* points = owner->EditGreatPeoplePoints(); points && unit)
        points->OnGreatPersonCreated(*unit, person, yield, cost, *owner->active_upkeep(), game->gameplay);
    else if (signals().person_points) signals().person_points(*owner, unit, person, yield, cost);
}

} // namespace c6::initialization

#if 0 // XP2 scaffold
// GameCore::Game::Instance::ComponentEntry
// XP2 pending 0x2662420
GameCore::Game::Instance::ComponentEntry::ComponentEntry() {
    /* XP2 assembly
    0x2662420: push   rbx
    0x2662421: mov    rbx,rdi
    0x2662424: lea    rdi,[rbx+0x8]
    0x2662428: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x266242d: mov    QWORD PTR [rbx+0x30],0x0
    0x2662435: pop    rbx
    0x2662436: ret
    */
    throw "TODO: reconstruct 0x2662420";
}
// XP2 pending 0x2662440
GameCore::Game::Instance::ComponentEntry::~ComponentEntry() {
    /* XP2 assembly
    0x2662440: push   rbx
    0x2662441: mov    rbx,rdi
    0x2662444: lea    rdi,[rbx+0x10]
    0x2662448: call   1ebae00 <std::__1::function<GameCore::Game::Component::IInstance* ()>::~function()@plt>
    0x266244d: add    rbx,0x8
    0x2662451: mov    rdi,rbx
    0x2662454: pop    rbx
    0x2662455: jmp    1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    */
    throw "TODO: reconstruct 0x2662440";
}
// XP2 pending 0x2694ec0
GameCore::Game::Instance::ComponentEntry::ComponentEntry(GameCore::Game::Instance::ComponentEntry &&) {
    /* XP2 assembly
    0x2694ec0: push   r14
    0x2694ec2: push   rbx
    0x2694ec3: push   rax
    0x2694ec4: mov    r14,rsi
    0x2694ec7: mov    rbx,rdi
    0x2694eca: mov    eax,DWORD PTR [r14]
    0x2694ecd: mov    DWORD PTR [rbx],eax
    0x2694ecf: lea    rdi,[rbx+0x8]
    0x2694ed3: lea    rsi,[r14+0x8]
    0x2694ed7: call   1ebedb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2694edc: add    rbx,0x10
    0x2694ee0: add    r14,0x10
    0x2694ee4: mov    rdi,rbx
    0x2694ee7: mov    rsi,r14
    0x2694eea: add    rsp,0x8
    0x2694eee: pop    rbx
    0x2694eef: pop    r14
    0x2694ef1: jmp    1f88990 <std::__1::function<GameCore::Game::Component::IInstance* ()>::function(std::__1::function<GameCore::Game::Component::IInstance* ()>&&)@plt>
    */
    throw "TODO: reconstruct 0x2694ec0";
}
#endif // XP2 scaffold
