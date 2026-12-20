#include "GameCore/Player/Culture/Policies.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/City/BuildingProduction.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/City/Districts/Production.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Game/Initialization.hpp"

#include "GameCore/Player/Influence/EnvoyOrders.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"
#include "GameCore/Quests/Upkeep.hpp"

#include <algorithm>
#include <stdexcept>

namespace GameCore::Game {

// Linux XP2 RVA 0x2662470
Signals::Signals() = default;

// Linux XP2 RVA 0x2695140
Signals::~Signals() = default;

} // namespace GameCore::Game

namespace Simulation::Initialization {

std::shared_ptr<GameCore::Game::Signals> make_signals() { return std::make_shared<GameCore::Game::Signals>(); }

// Linux XP2 RVA 0x1fe3900
GameCore::Game::Signals& Initializer::GetSignals() { return *signals; }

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
const PlotYield::PropertyMap& Initializer::GetDynamicProperties() const { return properties; }

// Linux XP2 RVA 0x24212c0
PlotYield::PropertyMap& Initializer::EditDynamicProperties() { return properties; }

// Linux XP2 RVA 0x2661d30
GameEffects::ModifierSystem* Initializer::GetGameEffects() { return game_effects; }

// Linux XP2 RVA 0x2661d40
const GameEffects::ModifierSystem* Initializer::GetGameEffects() const { return game_effects; }

// Linux XP2 RVA 0x1fe2220
GameCore::Map::Instance* Initializer::GetMap() { return map_instance; }

// Linux XP2 RVA 0x2425350
const GameCore::Map::Instance* Initializer::GetMap() const { return map_instance; }

// Linux XP2 RVA 0x214f390
GameCore::Map::Instance* Initializer::EditMap() { return map_instance; }

// Linux XP2 RVA 0x2003820
GameCore::Game::VictoryManager* Initializer::GetVictoryManager() { return victory; }

// Linux XP2 RVA 0x242a320
const GameCore::Game::VictoryManager* Initializer::GetVictoryManager() const { return victory; }

// Linux XP2 RVA 0x26677f0
GameCore::Game::VictoryManager* Initializer::EditVictoryManager() { return victory; }

// Linux XP2 RVA 0x20e0670
Initializer& Initializer::GetPlayerManager() { return *this; }

// Linux XP2 RVA 0x24251c0
const Initializer& Initializer::GetPlayerManager() const { return *this; }

// Linux XP2 RVA 0x2667730
Initializer& Initializer::EditPlayerManager() { return *this; }

// Linux XP2 RVA 0x2661ae0
GameCore::Player::Instance* Initializer::GameGetPlayer(Id id) { return GetPlayerManager().GetPlayer(id); }

// Linux XP2 RVA 0x2661b30
const GameCore::Player::Instance* Initializer::GameGetPlayer(Id id) const { return GetPlayerManager().GetPlayer(id); }

// Linux XP2 RVA 0x2661b20
GameCore::Player::Instance* Initializer::EditPlayer(Id id) { return EditPlayerManager().GetPlayer(id); }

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

}

namespace GameCore::Player {

// Linux XP2 RVA 0x2b34bb0
Simulation::Initialization::EventManager* Instance::EditEvents() { return events.get(); }

} // namespace GameCore::Player

namespace Simulation::Initialization {

GameCore::Game::Signals& EventManager::signals() const { return game->GetSignals(); }
ResourceEvents EventManager::resources() const { return {signals(), owner->GetID()}; }

GameCore::Trade::Manager* EventManager::trades() const {
    auto* active = owner->active_upkeep();
    if (active && active->trade) return &active->trade->manager;
    return signals().trade;
}

Influence::EnvoyOrders* EventManager::envoys() const {
    auto* orders = signals().envoys;
    return orders && orders->players.contains(owner->GetID()) ? orders : nullptr;
}

// Linux XP2 RVA 0x2afff60
EventManager::EventManager(GameCore::Player::Instance* player) : owner(player) {}

// Each outstanding message handle releases its subscription on destruction.
// Linux XP2 RVA 0x2b003d0
EventManager::~EventManager() {
    for (auto it = handles.rbegin(); it != handles.rend(); ++it)
        if (*it) (*it)();
}

// Linux XP2 RVA 0x2b00540
void EventManager::Initialize(GameCore::Player::Instance* player) { owner = player; }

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
    // A raw allocated player may not have initialized its local signals yet.
    if (owner && owner->player_signals)
        listen(owner->player_signals->era_changed, &EventManager::OnPlayerEraChanged);
    else ++index;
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
    if (owner && owner->player_signals)
        listen(owner->player_signals->project_advanced, &EventManager::OnProjectAdvanced);
    else ++index;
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
GameCore::Player::Trade* trader(GameCore::Trade::Manager& manager, Id id) {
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
void TechEraChanged(PlayerUpkeep& active, Id owner, Id source, Id era, GameCore::Random& rng) {
    const auto count = active.techs.free_boosts_on_new_era;
    if (owner == source && count > 0)
        active.techs.GrantRandomBoostsByEra(active.tech_rules, count, era, era, rng, active.research_effects);
}

// Linux XP2 RVA 0x2a79490
void CivicEraChanged(PlayerUpkeep& active, Id owner, Id source, Id era, GameCore::Random& rng) {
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
        using Kind = Research::PlayerKind;
        active->techs.OnPlayerTechResearched(active->tech_rules, tech, kind<Kind>(*game, player),
                                            kind<Kind>(*game, owner->GetID()), {}, game);
    }
    if (auto* active = owner->active_upkeep(); active && active->research_effects.resources)
        active->research_effects.resources->OnPlayerTechResearched(player, tech);
}

// Linux XP2 RVA 0x2b016f0
void EventManager::OnPlayerCivicCulturevated(Id player, Id civic) {
    if (auto* active = owner->active_upkeep()) {
        using Kind = Simulation::Civics::PlayerKind;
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
void EventManager::OnCityLiberated(Id liberator, const GameCore::City::Instance* city) {
    if (auto* orders = envoys()) orders->OnCityLiberated(owner->GetID(), liberator, city);
}

// Linux XP2 RVA 0x2b6cee0
Id ResourceEvents::GetResourceExtractableAt(const GameCore::Map::IInstance::Plot* plot, Id district) const {
    if (!plot) return -1;
    auto& build = *world.build;
    const auto& tile = build.yields.plots.at(plot->index);
    // XP2's district overload retains an improvement only when pillaged.
    return build.GetResourceExtractableAt(owner, plot, tile.pillaged ? tile.improvement : -1, district);
}

const GameCore::Map::IInstance::Plot* ResourceEvents::district_plot(const DistrictWork* district) const {
    if (!district || !world.build) return nullptr;
    const auto& map = world.build->yields;
    const auto* plot = district->GetPlot(map.map);
    if (!plot) return nullptr;
    const auto* definition = district->GetDefinition(world.districts);
    if (!definition || district->GetOwner(map) != owner || definition->internal) return nullptr;
    return plot;
}

void ResourceEvents::change(const GameCore::Map::IInstance::Plot& plot, Id before_district, Id after_district) {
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
    if (Hash(after) < defs.size() && defs[after].class_hash == PlotYield::artifact_class) {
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

const GameCore::Map::IInstance::Plot* ResourceEvents::building_plot(const GameCore::City::Instance* city, Id type, Id plot) const {
    if (!world.build || !city || city->GetOwner() != owner || Hash(type) >= world.buildings.size() ||
        !world.buildings[type].requires_placement) return nullptr;
    return world.build->yields.map.GetPlot(plot);
}

// Linux XP2 RVA 0x2b70f10
void ResourceEvents::OnBuildingConstructed(const GameCore::City::Instance* city, Id type, Id plot, bool) {
    if (auto* tile = building_plot(city, type, plot)) change(*tile, -1, 0x62f1b509);
}

// Linux XP2 RVA 0x2b70fe0
void ResourceEvents::OnBuildingDestroyed(const GameCore::City::Instance* city, Id type, Id plot, bool) {
    if (auto* tile = building_plot(city, type, plot)) change(*tile, 0x62f1b509, -1);
}

// Linux XP2 RVA 0x2b707b0
void ResourceEvents::OnResourceTraded(GameCore::Player::Resources& stock, const ResourceEffects& effects, Id type,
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

}

namespace GameCore::Game {

// Linux XP2 RVA 0x26ae080
Simulation::Initialization::Id Signals::GetEraOfPrereqs(Simulation::Initialization::Id type, const GameCore::Configuration::Game::Instance& config) const {
    if (Simulation::Initialization::Hash(type) >= buildings.size()) return -1;
    Simulation::Initialization::Id result = -1, latest = INT32_MIN;
    const auto& building = buildings[type];
    for (const auto era : {building.tech_era, building.civic_era}) {
        if (Simulation::Initialization::Hash(era) < config.eras.size() && config.eras[era].chronology > latest) {
            result = era;
            latest = config.eras[era].chronology;
        }
    }
    return result;
}

} // namespace GameCore::Game

namespace Simulation::Initialization {

// Linux XP2 RVA 0x2a796c0
void UnlockBuildingPolicy(PlayerUpkeep& active, Id city_owner, Id type) {
    auto& turn = active.culture_turn;
    if (city_owner != active.culture.owner || !turn.policies || !turn.context) return;
    const auto policy = turn.policies->GetPolicyToUnlock(turn.context->rules, type);
    if (policy == -1) return;
    if (turn.report) turn.report(Simulation::Civics::Report::policy_unlocked, policy);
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
void EventManager::OnBuildingConstructed(GameCore::City::Instance* city, Id type, Id plot, bool constructed) {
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
void EventManager::OnBuildingDestroyed(GameCore::City::Instance* city, Id type, Id plot, bool constructed) {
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
void EventManager::OnCityBuilt(GameCore::City::Instance* city, bool) {
    if (!city || city->GetOwner() != owner->GetID()) return;
    if (auto* active = owner->active_upkeep(); active && active->governors)
        active->governors->HandleGovernorTitleMessaging();
}

// Linux XP2 RVA 0x2b01a50
void EventManager::OnPlayerResourcesChanged(Id player, Id resource, ResourceOwnership kind, Id delta) {
    if (auto* orders = envoys()) orders->OnPlayerResourcesChanged(owner->GetID(), player, resource, kind, delta);
}

// Linux XP2 RVA 0x2b01a90
void EventManager::OnImprovementConstructed(const GameCore::Map::IInstance::Plot* plot, const GameCore::ImprovementInitializationParameters& params) {
    if (auto* build = signals().build) build->OnImprovementConstructed(owner->GetID(), plot, params);
}

// Linux XP2 RVA 0x2b01ac0
void EventManager::OnImprovementPillaged(const GameCore::Map::IInstance::Plot* plot, Id type) {
    if (auto* pillage = signals().pillage) pillage->OnImprovementPillaged(owner->GetID(), plot, type);
}

// Linux XP2 RVA 0x2b01af0
void EventManager::OnImprovementRepaired(const GameCore::Map::IInstance::Plot* plot, Id type) {
    if (auto* pillage = signals().pillage) pillage->OnImprovementRepaired(owner->GetID(), plot, type);
}

// Linux XP2 RVA 0x2b01b20
void EventManager::OnImprovementDestroyed(const GameCore::Map::IInstance::Plot* plot, Id previous, Id type, bool pillaged) {
    if (auto* build = signals().build)
        build->OnImprovementDestroyed(owner->GetID(), plot, previous, type, pillaged);
}

// Linux XP2 RVA 0x2b01b60
void EventManager::OnImprovementDestroyedByUnit(Id improvement, const GameCore::Unit::Instance* unit) {
    if (auto* stats = owner->EditStats(); stats && unit)
        stats->OnPlayerClearedBanditCamp(improvement, unit->health, signals().camp);
}

// Linux XP2 RVA 0x2b01b90
void EventManager::OnResourceTraded(Id resource, WorkerCityID from, WorkerCityID to) {
    if (auto* active = owner->active_upkeep())
        resources().OnResourceTraded(active->resources, active->resource_effects, resource, from, to);
}

// Linux XP2 RVA 0x2b01bc0
void EventManager::OnTradePostToBeCreated(const GameCore::City::Trade* city, Id builder) {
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
void EventManager::OnFeatureRemoved(const GameCore::Map::IInstance::Plot* plot, Id feature) {
    if (auto* stats = owner->EditStats(); stats && signals().build && plot)
        stats->OnPlayerRemovedPlotFeature(signals().build->yields.plots.at(plot->index).owner, feature);
}

// Linux XP2 RVA 0x2b01d50
void EventManager::OnNationalParkConstructed(Id player, PlotCoord plot) {
    if (auto* stats = owner->EditStats()) stats->OnNationalParkConstructed(player, plot);
}

// Linux XP2 RVA 0x2b01d90
void EventManager::OnFeaturePlaced(const GameCore::Map::IInstance::Plot* plot, Id feature) {
    if (!plot || !signals().build) return;
    const auto& tile = signals().build->yields.plots.at(plot->index);
    if (auto* stats = owner->EditStats()) stats->OnPlayerPlacedFeature(tile.owner, feature);
    constexpr Id forest = 0x0a220944;
    if (feature == forest) {
        if (auto* stats = owner->EditStats()) stats->OnPlayerPlacedForest(tile.owner, feature, forest);
    }
}

// Linux XP2 RVA 0x2b01de0
void EventManager::OnGreatPersonCreated(GameCore::Unit::Instance* unit, Id person, Id yield, Id cost) {
    if (auto* points = owner->EditGreatPeoplePoints(); points && unit)
        points->OnGreatPersonCreated(*unit, person, yield, cost, *owner->active_upkeep(), game->gameplay);
    else if (signals().person_points) signals().person_points(*owner, unit, person, yield, cost);
}

} // namespace Simulation::Initialization
