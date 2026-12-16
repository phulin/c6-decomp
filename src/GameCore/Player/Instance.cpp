#include "GameCore/Player/WMDs.hpp"
#include "Serialization/Hash.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/City/Founding.hpp"
#include "XP2/Types.hpp"
#include "FAutoArchive.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/City/UnitTraining.hpp"
#include "Serialization/PlayerID.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/AI/Governors.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/AI/InfluenceMap.hpp"
#include "GameCore/AI/Homeland.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/Tactical.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/AI/Planning/Manager.hpp"
#include "GameCore/AI/Research.hpp"
#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Rules/Appeal/Instance.hpp"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameCore/Map/Improvement/Entry.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Techs/Costs.hpp"
#include "Simulation/Components/Game.hpp"
#include "GameCore/Player/Discovery.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Player/Influence/EnvoyOrders.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Bonuses.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/Quests/Manager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "GameCore/District/Research.hpp"
#include "GameCore/Player/Yields.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Unit/Promotions.hpp"
#include "GameCore/City/Training.hpp"
#include "Serialization/MessageStream.hpp"
#include "Serialization/GameStream.hpp"
#include "GameCore/Context/Globals.hpp"
#include "Serialization/PlayerManagerStream.hpp"
#include "Serialization/PlayerPropertyStream.hpp"

#include "GameCore/AI/Religious.hpp"
#include <algorithm>
#include <cmath>
#include <memory>
#include <stdexcept>
#include <utility>

namespace Simulation {

// Linux XP2 RVA 0x2003cb0
bool PlayerTurn::IsAlive() const noexcept {
    return alive;
}

}

namespace GameCore::Player {

// Linux XP2 RVA 0x2b31a80
void TurnManager::UpdateInfluenceMap() {
    if (city_transfers) {
        auto& owner = city_transfers->world.cities.grants.game.players.at(city_transfers->owner);
        if (owner.influence_map && owner.influence_map->generatesFor(owner))
            return owner.influence_map->UpdateInfluenceMap();
    }
    effects.Run(Simulation::ActivationStep::update_influence_map);
}

} // namespace GameCore::Player

namespace Simulation::PlotYield {

// The simulator uses the dense yield collection with unique type hashes.
// XP2 also keeps a separate hash-sorted index.
// Linux XP2 RVA 0x1ff7290
const Yield* FindYield(const GameCore::AI::ValueManager& defs, Hash key) {
    if (key < defs.yields.size()) return &defs.yields[key];
    const auto it = std::ranges::find(defs.yields, key, &Yield::hash);
    return it == defs.yields.end() ? nullptr : &*it;
}

// Linux XP2 RVA 0x2b35520
Index FindYieldIndex(const GameCore::AI::ValueManager& defs, Hash key) {
    const auto* row = FindYield(defs, key);
    return row ? static_cast<Index>(row - defs.yields.data()) : -1;
}

} // namespace Simulation::PlotYield

namespace GameCore::Player {

// Linux XP2 RVA 0x2421bf0
void Instance::EditUnitModifiedDistrictPercent(int delta) {
    modifiers.district_percent = int(unsigned(modifiers.district_percent) + unsigned(delta));
}

// Linux XP2 RVA 0x2428e10
void Instance::EditUnitModifiedProjectPercent(int delta) {
    modifiers.project_percent = int(unsigned(modifiers.project_percent) + unsigned(delta));
}

// Linux XP2 RVA 0x2421c40
void Instance::EditUnitModifiedWonderPercent(int delta) {
    modifiers.wonder_percent = int(unsigned(modifiers.wonder_percent) + unsigned(delta));
}

// Linux XP2 RVA 0x26d4560
int Instance::GetUnitModifiedDistrictPercent() const { return modifiers.district_percent; }

// Linux XP2 RVA 0x2d8f8d0
int Instance::GetUnitModifiedProjectPercent() const { return modifiers.project_percent; }

// Linux XP2 RVA 0x26d4550
int Instance::GetUnitModifiedWonderPercent() const { return modifiers.wonder_percent; }

// Linux XP2 RVA 0x1fcc140
Simulation::Initialization::Id Instance::GetID() const noexcept { return id; }

// Linux XP2 RVA 0x2b315a0
Simulation::Initialization::Hash Instance::GetLevel(const GameCore::Configuration::Game::Instance& config) const noexcept {
    return config.GetPlayerConfiguration(GetID()).level;
}

// Linux XP2 RVA 0x2b315b0
bool Instance::IsFreeCities(const GameCore::Configuration::Game::Instance& config) const noexcept {
    return GetLevel(config) == Simulation::Initialization::free_cities;
}

// Linux XP2 RVA 0x2b31610
Simulation::Initialization::Id Instance::GetMinorCivBonus(const GameCore::Configuration::Game::Instance& config, const Simulation::Initialization::MinorCivBonuses& definitions) const {
    const auto key = config.GetPlayerConfiguration(GetID()).leader;
    if (key == Simulation::Initialization::none) return -1;
    const auto leader = key < config.leaders.size()
        ? std::ranges::find(config.leaders, static_cast<Simulation::Initialization::Id>(key), &std::pair<const Simulation::Initialization::Hash, Simulation::Initialization::Id>::second)
        : config.leaders.find(key);
    if (leader == config.leaders.end()) return -1;
    const auto xp2 = definitions.leader_bonus.find(leader->first);
    if (xp2 == definitions.leader_bonus.end()) return -1;
    const auto bonus = definitions.indices.find(xp2->second);
    return bonus == definitions.indices.end() ? -1 : bonus->second;
}

// Linux XP2 RVA 0x2be2330
bool Instance::HasCombatAdjacency() const noexcept { return military_combat_adjacency; }

// Linux XP2 RVA 0x2b31d70
bool Instance::HasFoundAnyNewContinent() const noexcept {
    return std::ranges::count(found_continents, true) > 1;
}

// Linux XP2 RVA 0x21de240
const std::vector<Simulation::Initialization::Id>& Instance::GetAgendas() const noexcept { return agendas; }

// Linux XP2 RVA 0x2b31a00
Simulation::Initialization::Id Instance::GetVisibilityForAgenda(Simulation::Initialization::Id agenda) const {
    for (std::size_t i = 0; i < agendas.size(); ++i)
        if (agendas[i] == agenda) return agenda_visibility.at(i);
    return -1;
}

// Linux XP2 RVA 0x2b31ef0
const GameCore::Map::Player::Visibility::Instance& Instance::GetVisibility(const GameCore::Map::Player::Visibility::Manager& manager) const {
    return manager.GetVisibility(GetID());
}

// Linux XP2 RVA 0x2b31f00
GameCore::Map::Player::Visibility::Instance& Instance::EditVisibility(GameCore::Map::Player::Visibility::Manager& manager) {
    return manager.EditVisibility(GetID());
}

// Linux XP2 RVA 0x2421a10
const Simulation::PlotYield::PropertyMap& Instance::GetDynamicProperties() const { return properties; }

// Linux XP2 RVA 0x2421870
Simulation::PlotYield::PropertyMap& Instance::EditDynamicProperties() { return Simulation::Initialization::PlayerPropertyStream{*this}.Edit(); }

// Linux XP2 RVA 0x2b32de0
std::shared_ptr<GameEffects::Objects::ModifierObject> Instance::GetModifierObject() const {
    return modifier;
}

// Linux XP2 RVA 0x2b2f450
void Instance::SetModifierObject(std::shared_ptr<GameEffects::Objects::ModifierObject> object) const {
    modifier = std::move(object);
}

// These adapters only borrow existing storage. A roster can be installed
// before upkeep is attached, and the host may rebind upkeep between turns.
Simulation::PlayerUpkeep* Instance::active_upkeep() const {
    return roster ? roster->manager.upkeep : upkeep;
}

} // namespace GameCore::Player

namespace Simulation::Initialization {

namespace {

// A grant state can predate allocation, survive teardown or be installed
// through a city roster. Never create a new one during cleanup.
StartingGrants* grants_for(const GameCore::Player::Instance& player) {
    return player.roster ? &player.roster->player.world.cities.grants : player.game ? player.game->grants : nullptr;
}

GrantPlayer* grant_state(const GameCore::Player::Instance& player) {
    // A roster binds its owner's slot even before player initialization sets the ID.
    if (player.roster) return &player.roster->grants;
    auto* grants = grants_for(player);
    if (!grants) return nullptr;
    auto it = grants->players.find(player.GetID());
    return it == grants->players.end() ? nullptr : &it->second;
}

UnitManager* units_for(GameCore::Player::Instance& player) {
    auto* state = grant_state(player);
    auto* manager = state ? state->unit_manager : nullptr;
    if (manager && &manager->owner != state)
        throw std::invalid_argument("unit manager bound to another roster");
    return manager;
}

FoundCity::Player* city_manager(CityTransfer::Roster* roster) {
    if (!roster) return nullptr;
    auto& cities = roster->player.world.cities.players;
    const auto it = cities.find(roster->player.owner);
    return it == cities.end() ? nullptr : &it->second;
}

GameCore::Player::Trade* trade_manager(PlayerUpkeep* active) {
    if (!active || !active->trade) return nullptr;
    auto& players = active->trade->manager.players;
    const auto it = players.find(active->trade->player);
    return it == players.end() ? nullptr : &it->second;
}

GameCore::Player::Goody_Hut* village_for(const GameCore::Player::Instance& player) {
    const auto* grants = grants_for(player);
    if (!grants || !grants->entry) return nullptr;
    auto& villages = grants->entry->villages;
    const auto owner = player.roster ? player.roster->player.owner : player.GetID();
    return static_cast<Hash>(owner) < villages.size() ? villages[owner] : nullptr;
}
} // namespace

void RecomputeUnitCosts(GameCore::Player::Instance& player) {
    if (auto* units = units_for(player)) units->RecomputeAllCosts();
}

void UpdateUnitTechs(GameCore::Player::Instance& player) {
    if (auto* units = units_for(player)) units->DoTechUpdates(grants_for(player)->reports);
}

void RecomputeDistrictCosts(GameCore::Player::Instance& player) {
    if (auto* districts = player.EditDistricts()) GameCore::City::Placement::RecomputeAllCosts(*districts);
}

}

namespace GameCore::Player {

// Linux XP2 RVA 0x2020310
GameCore::AI::Targets* Instance::EditTargets() { return external_targets; }

// Linux XP2 RVA 0x263d320
Goody_Hut* Instance::EditGoodyHut() { return Simulation::Initialization::village_for(*this); }

// Linux XP2 RVA 0x2b502f0
const Goody_Hut* Instance::GetGoodyHut() const { return Simulation::Initialization::village_for(*this); }

// Linux XP2 RVA 0x2428ac0
CulturalIdentity* Instance::EditCulturalIdentity() {
    if (!roster) return nullptr;
    auto& world = roster->player.world;
    for (auto* list : {&world.loyalty, &world.inactive}) {
        auto it = std::ranges::find(*list, roster->player.owner, &CulturalIdentity::id);
        if (it != list->end()) return &*it;
    }
    return nullptr;
}

// Linux XP2 RVA 0x27e3600
const CulturalIdentity* Instance::GetCulturalIdentity() const {
    if (!roster) return nullptr;
    const auto& pressure = roster->player.world.pressure;
    const auto owner = roster->player.owner;
    if (const auto* active = pressure.find(owner)) return active;
    const auto it = std::ranges::find(pressure.inactive, owner, &CulturalIdentity::id);
    return it == pressure.inactive.end() ? nullptr : &*it;
}

// Linux XP2 RVA 0x1fd0e40
GameCore::AI::CityManager* Instance::GetCityManager() {
    // Standalone scenarios can supply an already configured manager.
    return roster && roster->city_manager ? roster->city_manager : m_pkCityAIManager;
}

void Instance::DeleteWMDs::operator()(WMDs* state) const noexcept {
    delete state;
}

void Instance::DeleteCityManager::operator()(AI::CityManager* manager) const noexcept {
    delete manager;
}

} // namespace GameCore::Player

namespace GameCore::Configuration::Player {

// Linux XP2 RVA 0x28eb270
std::string_view Instance::GetCivilizationAdjective() const { return civilization_adjective; }

} // namespace GameCore::Configuration::Player

namespace Simulation::Initialization {

void InitializePlayerAIPostLoad(GameCore::Player::Instance& player) {
    using enum PlayerPostLoad;
    auto& game = player.roster->player.world.cities.grants.game;
    const auto& post_load = game.player_lifecycle.post_load;
    auto* active = GameCore::Context::Globals::GetGame();
    auto* context = GameCore::Context::Globals::GetContext();
    const GameCore::PlayerTypes owner{player.GetID()};
    for (auto step : {targets, behavior_trees, culture, diplomatic, economic, grand_strategic,
                      religious, research, control}) {
        if (step == targets && player.EditTargets() && player.EditTargets()->boundTo(player))
            player.EditTargets()->InitializePostLoad();
        else if (step == behavior_trees && player.behavior_trees && player.behavior_trees->GetOwner() == &player)
            player.behavior_trees->InitializePostLoad();
        else if (step == culture && player.culture_ai && player.culture_ai->boundTo(player))
            player.culture_ai->InitializePostLoad();
        else if (step == diplomatic && player.m_pkDiplomaticAi && player.GetDiplomaticAI().GetPlayer() == &player)
            player.GetDiplomaticAI().InitializePostLoad();
        else if (step == economic && player.GetCityManager() && player.GetEconomicAI().IsInitialized() &&
                 player.GetEconomicAI().m_player == &player)
            player.GetEconomicAI().InitializePostLoad();
        else if (step == grand_strategic && player.grand_strategic_ai && player.grand_strategic_ai->boundTo(player))
            player.grand_strategic_ai->InitializePostLoad();
        else if (step == religious && active && active->HasGlobalAi() && context &&
                 &context->GetStream().game == &game && !active->GetGlobalAi().GetReligiousManager().empty() &&
                 player.GetReligiousAI().GetOwner() == owner)
            player.GetReligiousAI().InitializePostLoad();
        else if (step == research && player.research_ai && player.research_ai->IsInitialized() &&
                 player.research_ai->GetOwner() == owner)
            player.research_ai->InitializePostLoad();
        else if (step == control && player.ai_control && player.ai_control->owner == &player && player.ai_control->IsInitialized())
            player.ai_control->InitializePostLoad();
        else if (post_load)
            post_load(step, player.GetID());
    }
}

} // namespace Simulation::Initialization

namespace GameCore::Player {

// Linux XP2 RVA 0x2b31ad0
std::string_view Instance::GetCivilizationAdjective(const GameCore::Configuration::Game::Instance& config) const {
    return config.GetPlayerConfiguration(GetID()).GetCivilizationAdjective();
}

// Linux XP2 RVA 0x1fccc20
const Simulation::FoundCity::Player* Instance::GetCities() const { return Simulation::Initialization::city_manager(roster); }

// Linux XP2 RVA 0x20a8cb0
Simulation::FoundCity::Player* Instance::EditCities() { return Simulation::Initialization::city_manager(roster); }

// Linux XP2 RVA 0x1fccc70
const Simulation::Initialization::GrantPlayer* Instance::GetUnits() const { return roster ? &roster->grants : nullptr; }

// Linux XP2 RVA 0x1fe4d90
Simulation::Initialization::GrantPlayer* Instance::EditUnits() { return roster ? &roster->grants : nullptr; }

// Linux XP2 RVA 0x2b32be0
void Instance::InitializePostLoad() {
    if (!roster) throw std::logic_error("player post-load requires a live roster");
    auto& world = roster->player.world;
    auto& grants = world.cities.grants;
    Simulation::Initialization::InitializePlayerAIPostLoad(*this);
    auto& units = *EditUnits();
    for (auto& unit : units.units.Native()) {
        if (unit.health.IsDead() || !unit.GetLocation().IsValid() || !unit.GetSightPlots().empty()) continue;
        if (!grants.unit_sight) throw std::logic_error("missing post-load unit sight manager");
        grants.unit_sight->PolulateSight(unit, unit.GetLocation());
    }
    auto* cities = EditCities();
    if (!cities) throw std::logic_error("missing post-load city roster");
    for (auto& city : cities->cities.Native()) {
        city.EditBuildings().InitializePostLoad(world.GreatWorks(city), world.culture);
        city.EditCitizens().InitializePostLoad(GameCore::Rules::Appeal::Instance::Get(world.cities));
    }
}

// Linux XP2 RVA 0x27ffd10
const Instance::Formations* Instance::GetFormations() const {
    return roster ? &roster->manager.player.formations : nullptr;
}

// Linux XP2 RVA 0x26b0d20
Instance::Formations* Instance::EditFormations() {
    return roster ? &roster->manager.player.formations : nullptr;
}

// Linux XP2 RVA 0x1fcccd0
const Districts* Instance::GetDistricts() const { return districts; }

// Linux XP2 RVA 0x24243d0
Districts* Instance::EditDistricts() { return districts; }

// Linux XP2 RVA 0x20e0980
const Simulation::ImprovementCapture* Instance::GetImprovements() const {
    return roster ? roster->manager.improvements : nullptr;
}

// Linux XP2 RVA 0x2b34bd0
Simulation::ImprovementCapture* Instance::EditImprovements() {
    return roster ? roster->manager.improvements : nullptr;
}

// Linux XP2 RVA 0x299e450
TurnManager* Instance::EditTurnManager() { return roster ? &roster->manager : nullptr; }

// Linux XP2 RVA 0x2036930
const Eras* Instance::GetEras() const { return roster ? roster->manager.player_eras : nullptr; }

// Linux XP2 RVA 0x263d8e0
Eras* Instance::EditEras() { return roster ? roster->manager.player_eras : nullptr; }

// Linux XP2 RVA 0x2b31770
Simulation::Initialization::Id Instance::GetEra() const {
    // PlayerEras references this same field when the turn manager is installed.
    const auto* component = GetEras();
    return component ? component->GetEra() : era;
}

// Linux XP2 RVA 0x1fcd0f0
const Trade* Instance::GetTrade() const { return Simulation::Initialization::trade_manager(active_upkeep()); }

// Linux XP2 RVA 0x24204c0
Trade* Instance::EditTrade() {
    auto* active = active_upkeep();
    auto* trade = Simulation::Initialization::trade_manager(active);
    if (trade) trade->manager = &active->trade->manager;
    return trade;
}

// Linux XP2 RVA 0x1fcd110
const Techs* Instance::GetTechs() const {
    if (auto* active = active_upkeep()) return &active->techs;
    auto* state = Simulation::Initialization::grant_state(*this);
    return state ? &state->techs : nullptr;
}

// Linux XP2 RVA 0x2189e70
Techs* Instance::EditTechs() {
    if (auto* active = active_upkeep()) return &active->techs;
    auto* state = Simulation::Initialization::grant_state(*this);
    return state ? &state->techs : nullptr;
}

// Linux XP2 RVA 0x1fcd190
const Resources* Instance::GetResources() const {
    auto* active = active_upkeep();
    return active ? &active->resources : nullptr;
}

// Linux XP2 RVA 0x2421650
Resources* Instance::EditResources() {
    auto* active = active_upkeep();
    if (!active) return nullptr;
    active->resources.player_ = this;
    return &active->resources;
}

// Linux XP2 RVA 0x1fe27b0
const Stats* Instance::GetStats() const {
    if (auto* active = active_upkeep(); active && active->stats) return active->stats;
    return roster ? roster->grants.statistics : nullptr;
}

// Linux XP2 RVA 0x2423e20
Stats* Instance::EditStats() {
    if (auto* active = active_upkeep(); active && active->stats) return active->stats;
    return roster ? roster->grants.statistics : nullptr;
}

// Linux XP2 RVA 0x1fe28b0
const Culture* Instance::GetCulture() const {
    if (auto* active = active_upkeep()) return &active->culture;
    auto* state = Simulation::Initialization::grant_state(*this);
    return state ? &state->culture : nullptr;
}

// Linux XP2 RVA 0x2037910
Culture* Instance::EditCulture() {
    if (auto* active = active_upkeep()) return &active->culture;
    auto* state = Simulation::Initialization::grant_state(*this);
    return state ? &state->culture : nullptr;
}

// Linux XP2 RVA 0x1fe51f0
const Religion* Instance::GetReligion() const {
    if (auto* active = active_upkeep(); active && active->faith) return &active->faith->player;
    return roster ? &roster->grants.religion : nullptr;
}

// Linux XP2 RVA 0x241f780
Religion* Instance::EditReligion() {
    if (auto* active = active_upkeep(); active && active->faith) return &active->faith->player;
    return roster ? &roster->grants.religion : nullptr;
}

// Linux XP2 RVA 0x1fe5670
const Diplomacy* Instance::GetDiplomacy() const {
    auto* active = active_upkeep();
    if (active && active->diplomacy) return active->diplomacy;
    auto* state = game ? game->player_lifecycle.diplomacy : nullptr;
    if (!state) return nullptr;
    if (id == Simulation::Initialization::Initializer::scratch_id) return &state->scratch;
    return state->contacts.relations.valid(id) ? &state->contacts.relations.player(id) : nullptr;
}

// Linux XP2 RVA 0x206da80
Diplomacy* Instance::EditDiplomacy() {
    if (auto* active = active_upkeep(); active && active->diplomacy) return active->diplomacy;
    auto* state = game ? game->player_lifecycle.diplomacy : nullptr;
    if (!state) return nullptr;
    if (id == Simulation::Initialization::Initializer::scratch_id) return &state->scratch;
    return state->contacts.relations.valid(id) ? &state->contacts.relations.player(id) : nullptr;
}

// Linux XP2 RVA 0x206f260
const Espionage* Instance::GetEspionage() const {
    auto* active = active_upkeep();
    return active ? active->espionage : nullptr;
}

// Linux XP2 RVA 0x24215d0
Espionage* Instance::EditEspionage() {
    auto* active = active_upkeep();
    return active ? active->espionage : nullptr;
}

// Linux XP2 RVA 0x206f340
const Treasury* Instance::GetTreasury() const {
    if (auto* active = active_upkeep()) return &active->treasury;
    return roster ? &roster->grants.treasury : nullptr;
}

// Linux XP2 RVA 0x24212e0
Treasury* Instance::EditTreasury() {
    if (auto* active = active_upkeep()) return &active->treasury;
    return roster ? &roster->grants.treasury : nullptr;
}

namespace {
Influence* bound_influence(const Instance& player) {
    if (auto* active = player.active_upkeep()) return &active->influence;
    if (!player.game || !player.game->signals) return nullptr;
    auto* orders = player.game->signals->envoys;
    if (!orders) return nullptr;
    auto row = orders->players.find(player.GetID());
    return row == orders->players.end() ? nullptr : &row->second.influence;
}
} // namespace

// Linux XP2 RVA 0x208ec20
const Influence* Instance::GetInfluence() const {
    return bound_influence(*this);
}

// Linux XP2 RVA 0x208ec80
Influence* Instance::EditInfluence() {
    auto* influence = bound_influence(*this);
    if (influence) influence->parent = this;
    return influence;
}

// Linux XP2 RVA 0x20a1090
const GreatPeoplePoints* Instance::GetGreatPeoplePoints() const {
    auto* active = active_upkeep();
    return active && active->great_people ? &active->great_people->points : nullptr;
}

// Linux XP2 RVA 0x2421350
GreatPeoplePoints* Instance::EditGreatPeoplePoints() {
    auto* active = active_upkeep();
    return active && active->great_people ? &active->great_people->points : nullptr;
}

// Linux XP2 RVA 0x2b50300
const Quests* Instance::GetQuests() const {
    auto* active = active_upkeep();
    return active ? active->quests : nullptr;
}

// Linux XP2 RVA 0x2b34bc0
Quests* Instance::EditQuests() {
    auto* active = active_upkeep();
    return active ? active->quests : nullptr;
}

// Linux XP2 RVA 0x2907230
Scoring* Instance::EditScoring() {
    auto* active = active_upkeep();
    return active ? active->scoring : nullptr;
}

// Linux XP2 RVA 0x2b32e10
Simulation::Initialization::Id Instance::GetFavor(const GameCore::Congress::Manager& manager) const {
    return Simulation::Stats::GetDiplomaticFavor(manager.players.at(GetID()));
}

} // namespace GameCore::Player

namespace Simulation::Initialization {

namespace {
bool player_yield(Id index, const PlotYield::YieldTypes& types) {
    return index == types.culture || index == types.gold || index == types.science || index == types.faith;
}

PlayerUpkeep& yield_sources(PlayerUpkeep* active) {
    if (!active) throw std::logic_error("missing player yield sources");
    return *active;
}
} // namespace

}

namespace GameCore::Player {

// Linux XP2 RVA 0x2b31be0
Simulation::Initialization::Id Instance::GetYieldRate(Simulation::Initialization::Hash key, const GameCore::AI::ValueManager& defs) const {
    const auto index = Simulation::PlotYield::FindYieldIndex(defs, key);
    if (!Simulation::Initialization::player_yield(index, defs.types)) return 0;
    const auto& active = Simulation::Initialization::yield_sources(active_upkeep());
    if (index == defs.types.culture) return GetCulture()->GetCultureYield(active.culture_turn.yield);
    if (index == defs.types.gold) return GetTreasury()->GetGoldYield(active.gold);
    if (index == defs.types.science) return GetTechs()->GetScienceYield(active.science);
    const auto& faith = active.faith.value();
    return GetReligion()->GetFaithYield(faith.game, faith.inputs);
}

// Linux XP2 RVA 0x2b31c90
void Instance::ChangeYieldRate(GameCore::YieldTypes type, int delta) {
    const int yield = int(type);
    if (yield < 0) return;
    // Resolve XP2's four global yield indices from the current rules.
    const auto& definitions = Definitions::GetYieldDefinitions();
    const auto amount = static_cast<int>(static_cast<unsigned>(delta) << 8);
    if (yield == definitions.FindIndex("YIELD_CULTURE")) {
        auto& active = Simulation::Initialization::yield_sources(active_upkeep());
        EditCulture()->ChangeCultureRateChange(amount, active.culture_turn.report);
    } else if (yield == definitions.FindIndex("YIELD_GOLD")) {
        EditTreasury()->ChangeGoldRateChange(amount);
    } else if (yield == definitions.FindIndex("YIELD_SCIENCE")) {
        auto& active = Simulation::Initialization::yield_sources(active_upkeep());
        EditTechs()->ChangeScienceRateChange(amount, active.research_effects.report);
    } else if (yield == definitions.FindIndex("YIELD_FAITH")) {
        auto& active = Simulation::Initialization::yield_sources(active_upkeep());
        EditReligion()->ChangeFaithRateChange(amount, active.faith.value().effects);
    }
}

} // namespace GameCore::Player

namespace Simulation::Initialization {

PlayerTurn& Initializer::turn_state(Id id) {
    return id == scratch_id ? scratch_turn : processor.players.at(id);
}

const PlayerTurn& Initializer::turn_state(Id id) const {
    return id == scratch_id ? scratch_turn : processor.players.at(id);
}

// The valid bit represents an occupied pointer slot, independent of life state.
// Linux XP2 RVA 0x1fcc1b0
GameCore::Player::Instance* Initializer::GetPlayer(Id id) {
    if (!turn_state(id).valid) return nullptr;
    return id == scratch_id ? &scratch_player : &players[id];
}

// Linux XP2 RVA 0x256d6a0
const GameCore::Player::Instance* Initializer::GetPlayer(Id id) const {
    if (!turn_state(id).valid) return nullptr;
    return id == scratch_id ? &scratch_player : &players[id];
}

// Linux XP2 RVA 0x2423430
GameCore::Player::Instance* Initializer::ManagerEditPlayer(Id id) { return GetPlayer(id); }

// Linux XP2 RVA 0x2427d30
GameCore::Player::Instance* Initializer::EditValidPlayer(Id id) {
    return static_cast<Hash>(id) <= scratch_id && GetPlayerToIndex()[id] != -1
        ? ManagerEditPlayer(id) : nullptr;
}

// Linux XP2 RVA 0x2b52d90
Id Initializer::GetFirstTurnActiveHuman() const {
    for (const auto id : GetAliveMajors()) {
        if (IsHuman(id) && turn_state(id).IsTurnActive()) return GetPlayer(id)->GetID();
    }
    return -1;
}

// Linux XP2 RVA 0x2c9aba0
std::ostream& WritePlayerID(std::ostream& out, Id id) {
    return MessageStream::Write(out, id);
}

// Linux XP2 RVA 0x2c9abd0
std::istream& ReadPlayerID(std::istream& in, Id& id) {
    return MessageStream::Read(in, id);
}

// Linux XP2 RVA 0x20e92e0
Hash PlayerStream::DifficultyHash(Id index) const {
    const auto& rows = config.difficulties;
    if (Hash(index) >= rows.size()) return rows.contains(Hash(index)) ? Hash(index) : none;
    const auto it = std::ranges::find(rows, index, &std::pair<const Hash, Id>::second);
    return it == rows.end() ? none : it->first;
}

// Linux XP2 RVA 0x20e9e80
Id PlayerStream::DifficultyIndex(Hash hash) const {
    if (hash < config.difficulties.size()) return static_cast<Id>(hash);
    auto it = config.difficulties.find(hash);
    return it == config.difficulties.end() ? -1 : it->second;
}

// Linux XP2 RVA 0x2d4f570
std::ostream& PlayerStream::WriteDifficulty(std::ostream& out, Id difficulty) const {
    return MessageStream::Write(out, DifficultyHash(difficulty));
}

// Linux XP2 RVA 0x2d4f5a0
std::istream& PlayerStream::ReadDifficulty(std::istream& in, Id& difficulty) const {
    Hash hash;
    MessageStream::Read(in, hash);
    difficulty = DifficultyIndex(hash);
    return in;
}

// Linux XP2 RVA 0x2c9af80
std::ostream& PlayerStream::WriteBlocking(std::ostream& out, Id state) {
    return MessageStream::Write(out, state);
}

// Linux XP2 RVA 0x2c9afb0
std::istream& PlayerStream::ReadBlocking(std::istream& in, Id& state) {
    return MessageStream::Read(in, state);
}

// Prefix of WritePlayer, also available for inspecting partial records.
// Linux XP2 RVA 0x2b4ee00
std::ostream& PlayerStream::WritePrefix(std::ostream& out, const GameCore::Player::Instance& player) const {
    using MessageStream::Write;
    if (!player.game) throw std::logic_error("unbound player in archive writer");
    const auto& turn = player.game->turn_state(player.id);
    Write(out, Id{47});
    WritePlayerID(out, player.id);
    Write(out, player.GetLocation());
    Write(out, player.score);
    const auto& m = player.modifiers;
    Write(out, m.pillage_district);
    Write(out, m.pillage_improvement);
    Write(out, m.district_percent);
    Write(out, m.project_percent);
    Write(out, m.wonder_percent);
    for (Id score : m.scenario_scores) Write(out, score);
    Write(out, m.levy_tokens);
    Write(out, m.golden_age_routes);
    Write(out, m.foreign_continent_routes);
    Write(out, m.ignore_strategic_resource_levied);
    Write(out, m.healing_from_dispersal);
    WriteBlocking(out, turn.blocking_state);
    Write(out, turn.alive);
    Write(out, player.ever_alive);
    Write(out, turn.active);
    Write(out, turn.simultaneous);
    Write(out, player.circumnavigated);
    Write(out, player.military_combat_adjacency);
    WriteDifficulty(out, player.difficulty);
    Serialization::WriteIndexToHash(out, player.move_capital_district, districts);
    Serialization::WriteIndexToHash(out, player.move_capital_project, projects);
    return Write(out, m.tiles);
}

// Linux XP2 RVA 0x2b4f490
Id PlayerStream::ReadPrefix(std::istream& in, GameCore::Player::Instance& player) const {
    using MessageStream::Read;
    if (!player.game) throw std::logic_error("unbound player in archive reader");
    if (initialize_influence_map) initialize_influence_map(player);
    Id version, owner;
    Read(in, version);
    if (version != 47) throw std::invalid_argument("unsupported player version");
    ReadPlayerID(in, owner);
    if (owner != player.id) throw std::invalid_argument("player ID differs from manager entry");
    Read(in, player.location);
    Read(in, player.score);
    auto& m = player.modifiers;
    Read(in, m.pillage_district);
    Read(in, m.pillage_improvement);
    Read(in, m.district_percent);
    Read(in, m.project_percent);
    Read(in, m.wonder_percent);
    for (auto& score : m.scenario_scores) Read(in, score);
    Read(in, m.levy_tokens);
    Read(in, m.golden_age_routes);
    Read(in, m.foreign_continent_routes);
    Read(in, m.ignore_strategic_resource_levied);
    Read(in, m.healing_from_dispersal);
    auto& turn = player.game->turn_state(player.id);
    ReadBlocking(in, turn.blocking_state);
    Read(in, turn.alive);
    Read(in, player.ever_alive);
    Read(in, turn.active);
    Read(in, turn.simultaneous);
    Read(in, player.circumnavigated);
    Read(in, player.military_combat_adjacency);
    ReadDifficulty(in, player.difficulty);
    player.move_capital_district = Serialization::ReadHashToIndex(in, districts);
    player.move_capital_project = Serialization::ReadHashToIndex(in, projects);
    Read(in, m.tiles);
    player.game->InitializeLists();
    return version;
}

// The component registry owns the count when installed. A standalone
// initializer keeps the same counter even without a component registry.
Hash& Initializer::PlayerCount() {
    auto* manager = components ? components->ActiveManager() : nullptr;
    return manager ? manager->allocated : standalone_player_count;
}

const Hash& Initializer::PlayerCount() const {
    const auto* manager = components ? components->ActiveManager() : nullptr;
    return manager ? manager->allocated : standalone_player_count;
}

// Linux XP2 RVA 0x2b51060
std::ostream& Initializer::WritePlayerManager(std::ostream& out, const PlayerWriter& write) const {
    MessageStream::Write(out, Id{1});
    MessageStream::Write(out, PlayerCount());
    // The writer walks the first count allocation slots, without compacting holes.
    for (Hash i = 0; i < PlayerCount(); ++i) {
        const auto id = allocation.at(i);
        const auto* player = id == -1 ? nullptr : GetPlayer(id);
        if (!player) throw std::logic_error("empty player slot in serialized allocation prefix");
        WritePlayerID(out, player->GetID());
        write(out, *player);
    }
    return out;
}

// Linux XP2 RVA 0x2b510f0
std::istream& Initializer::ReadPlayerManager(std::istream& in, const PlayerReader& read) {
    Id version;
    Hash count;
    MessageStream::Read(in, version);
    MessageStream::Read(in, count);
    PlayerCount() = 0;
    for (Hash i = 0; i < count; ++i) {
        PlayerParameters params;
        params.serialization = true;
        ReadPlayerID(in, params.id);
        if (static_cast<Hash>(params.id) > scratch_id) throw std::out_of_range("invalid saved player ID");
        auto* player = ManagerInitializePlayer(params);
        if (!player) throw std::logic_error("player manager must be initialized before reading");
        read(in, *player);
    }
    return in;
}

// Linux XP2 RVA 0x263d8b0
PlayerParameters::PlayerParameters()
    : id(-1), difficulty(-1), alive(true), scratch(false), observer(false), candidate(false),
      serialization(false) {}

// Linux XP2 RVA 0x2b335b0
StartingValues::StartingValues() : location(PlotCoord::Default()) {}

// Linux XP2 RVA 0x2b2c8e0
void StartingValues::Initialize() { Uninitialize(); }

// Linux XP2 RVA 0x2b2c8f0
void StartingValues::Uninitialize() { location.SetInvalid(); }

// Linux XP2 RVA 0x2103f10
PlotCoord StartingValues::GetLocation() const noexcept { return location; }

}

namespace GameCore::Player {

// Linux XP2 RVA 0x2103f00
const Simulation::Initialization::StartingValues& Instance::GetStartingValues() const noexcept { return *this; }

// Linux XP2 RVA 0x263d8d0
Simulation::Initialization::StartingValues& Instance::EditStartingValues() noexcept { return *this; }

// Linux XP2 RVA 0x2020890
bool Instance::IsParticipant() const noexcept { return ever_alive; }

// Linux XP2 RVA 0x2b30480
bool Instance::IsInitialized() const noexcept { return initialized; }

// Linux XP2 RVA 0x21e3b30
bool Instance::IsObserver() const noexcept { return observer; }

// Linux XP2 RVA 0x2b30a70
void Instance::SharedClears(Simulation::PlayerTurn& turn) {
    turn.alive = ever_alive = scratch = observer = false;
    score = 0;
    turn.active = false;
    turn.simultaneous = true;
    circumnavigated = military_combat_adjacency = false;
    turn.blocking_state = 0;
    difficulty = move_capital_district = -1;
    modifiers = {};
}

} // namespace GameCore::Player

namespace Simulation::Initialization {

namespace {
PlayerParameters new_player(Id id, Id difficulty) {
    PlayerParameters result;
    result.id = id;
    result.difficulty = difficulty;
    result.scratch = id == Initializer::scratch_id;
    return result;
}

constexpr PlayerSignal player_signals[] = {
    PlayerSignal::city_destroyed, PlayerSignal::city_liberated, PlayerSignal::city_loyalty_changed,
    PlayerSignal::player_defeated, PlayerSignal::levy_military, PlayerSignal::golden_age_changed,
    PlayerSignal::city_founded_new_continent, PlayerSignal::district_constructed,
    PlayerSignal::great_person_created
};

using Kind = PlayerManagerKind;
// XP2 deletes these managers explicitly in the same order as construction.
// Registered components have a separate lifetime in the base class.
constexpr Kind manager_order[] = {
    Kind::trade, Kind::units, Kind::cities, Kind::names, Kind::diplomacy, Kind::districts,
    Kind::culture, Kind::espionage, Kind::resources, Kind::scoring, Kind::stats, Kind::techs,
    Kind::religion, Kind::formations, Kind::goody_hut, Kind::eras, Kind::great_people_points,
    Kind::influence, Kind::quests, Kind::wmds, Kind::improvements, Kind::heroes, Kind::cultural_identity,
    Kind::treasury, Kind::turns, Kind::events
};
constexpr Kind startup_order[] = {
    Kind::resources, Kind::stats, Kind::techs, Kind::treasury, Kind::eras, Kind::turns,
    Kind::events, Kind::bonuses, Kind::espionage, Kind::culture, Kind::diplomacy, Kind::religion,
    Kind::districts, Kind::cities, Kind::names, Kind::units, Kind::formations, Kind::goody_hut,
    Kind::trade, Kind::great_people_points, Kind::influence, Kind::quests, Kind::wmds, Kind::heroes
};

// This order is independent of registration order. XP2 visits events twice
// and does not call the Congress component during this pass.
constexpr Kind shutdown_order[] = {
    Kind::formations, Kind::cities, Kind::names, Kind::districts, Kind::units, Kind::diplomacy,
    Kind::culture, Kind::religion, Kind::resources, Kind::stats, Kind::techs, Kind::treasury,
    Kind::eras, Kind::turns, Kind::events, Kind::goody_hut, Kind::trade, Kind::great_people_points,
    Kind::influence, Kind::quests, Kind::wmds, Kind::heroes, Kind::improvements, Kind::governors,
    Kind::cultural_identity, Kind::bonuses, Kind::espionage, Kind::events
};

PlayerDefinitions definition_counts(const Initializer& game) {
    auto* visibility = game.visibility;
    auto counts = game.player_lifecycle.definitions;
    if (visibility && visibility->discovery) {
        const auto& discovery = *visibility->discovery;
        counts.units = static_cast<Hash>(discovery.units.types.size());
        counts.features = static_cast<Hash>(discovery.tiles.defs.features.size());
        counts.continents = discovery.continent_count;
        counts.terrain = static_cast<Hash>(discovery.tiles.defs.terrains.size());
    }
    return counts;
}

void reset_discovery(GameCore::Player::Instance& player) {
    const auto counts = definition_counts(*player.game);
    player.encountered_units.assign(counts.units, false);
    player.revealed_features.assign(counts.features, false);
    player.found_continents.assign(counts.continents, false);
}

void clear_permissions(GameCore::Player::Instance& player) {
    const auto& counts = player.game->player_lifecycle.definitions;
    player.allowed_improvements.clear();
    player.hut_replacements.assign(counts.improvements, -1);
    player.avoided_events.clear();
    player.foreign_continent_units.clear();
    player.naval_districts.clear();
    player.allowed_project_fallback = 0;
    player.allowed_projects.assign(counts.projects, 0);
    player.chop_behaviors.clear();
}

GameCore::Player::Stats* stats_for(GameCore::Player::Instance& player) {
    if (auto* stats = player.EditStats()) return stats;
    if (auto* state = grant_state(player)) return state->statistics;
    return nullptr;
}

Influence::EnvoyPlayer* envoys_for(GameCore::Player::Instance& player) {
    auto* orders = player.game->signals ? player.game->signals->envoys : nullptr;
    if (!orders) return nullptr;
    auto it = orders->players.find(player.GetID());
    return it == orders->players.end() ? nullptr : &it->second;
}

GameCore::Player::Formations* formations_for(GameCore::Player::Instance& player) {
    if (auto* formations = player.EditFormations()) return formations;
    if (auto* state = grant_state(player)) return &state->movement.formations;
    return nullptr;
}

GameCore::Player::Treasury* treasury_for(GameCore::Player::Instance& player) {
    if (auto* treasury = player.EditTreasury()) return treasury;
    if (auto* state = grant_state(player)) return &state->treasury;
    return nullptr;
}

template<class F>
bool with_techs(GameCore::Player::Instance& player, F visit) {
    if (auto* active = player.active_upkeep()) visit(active->techs, active->tech_rules);
    else if (auto* state = grant_state(player)) visit(state->techs, grants_for(player)->techs);
    else return false;
    return true;
}

template<class F>
bool with_culture(GameCore::Player::Instance& player, F visit) {
    auto* active = player.active_upkeep();
    if (active && active->culture_turn.policies && active->culture_turn.context) {
        const auto& turn = active->culture_turn;
        visit(active->culture, active->civic_rules, *turn.policies, turn.context->rules);
    } else if (auto* state = grant_state(player); state && (!active || &active->culture == &state->culture)) {
        auto* grants = grants_for(player);
        visit(state->culture, grants->civics, state->policies, grants->policies);
    } else return false;
    return true;
}

GameCore::Player::Component::IInstance* attached_component(Components::Game* game, Id id, Kind kind) {
    auto* manager = game ? game->ActiveManager() : nullptr;
    if (!manager) return nullptr;
    auto& player = manager->roster.at(id);
    switch (kind) {
    case Kind::bonuses: return player.EditComponentByIndex(manager->bonuses_index);
    case Kind::governors: return player.EditComponentByIndex(manager->governors_index);
    case Kind::congress: return player.EditComponentByIndex(manager->congress_index);
    default: return nullptr;
    }
}
} // namespace

}

namespace GameCore::Player {

// The host may attach a roster, district production and upkeep before
// allocation. Only those borrowed views survive placement in a fresh slot.
// Linux XP2 RVA 0x2b2c900
void Instance::Construct(Simulation::Initialization::Initializer& owner, Simulation::Initialization::Id slot) {
    if (culture_ai && culture_ai->boundTo(*this)) culture_ai->Uninitialize();
    if (m_pkDiplomaticAi && GetDiplomaticAI().GetPlayer() == this) GetDiplomaticAI().Uninitialize();
    if (GetCityManager()) GetEconomicAI().Uninitialize();
    if (auto* ai = AI::Governors::Find(*this); ai && ai->boundTo(*this)) ai->Uninitialize();
    if (grand_strategic_ai && grand_strategic_ai->boundTo(*this)) GetGrandStrategicAI().Uninitialize();
    if (m_pkHomelandAI && m_pkHomelandAI->boundTo(*this)) GetHomelandAI().Uninitialize();
    if (research_ai) research_ai->Uninitialize();
    if (m_pkTacticalAI && m_pkTacticalAI->boundTo(*this)) GetTacticalAI().Uninitialize();
    if (external_targets && external_targets->boundTo(*this)) external_targets->Uninitialize();
    if (unit_planning) unit_planning->Uninitialize();
    if (influence_map && influence_map->boundTo(*this)) influence_map->Uninitialize();
    // Move assignment replaces player signals before the AI members.
    owned_city_ai.reset();
    m_pkCityAIManager = nullptr;
    Instance fresh;
    fresh.roster = roster;
    if (roster) fresh.m_pkDiplomaticAi = &roster->player.world.diplomacy.at(slot);
    fresh.districts = districts;
    fresh.upkeep = upkeep;
    *this = std::move(fresh);
    game = &owner;
    id = slot;
    auto& turn = game->turn_state(id);
    // Activation flags and counters belong to the processor, which may have
    // already restored them from the game stream.
    turn.alive = turn.active = false;
    turn.simultaneous = true;
    turn.blocking_state = 0;
    for (Simulation::Initialization::Kind kind : Simulation::Initialization::manager_order) {
        if (kind == Simulation::Initialization::Kind::events) events = std::make_shared<Simulation::Initialization::EventManager>(this);
        else if (kind == Simulation::Initialization::Kind::wmds) {
            owned_wmds.reset(new WMDs(this));
            m_pkWMDs = owned_wmds.get();
        } else {
            if (game->player_lifecycle.construct) game->player_lifecycle.construct(kind, *this);
            if (kind == Simulation::Initialization::Kind::units)
                if (auto* units = Simulation::Initialization::units_for(*this)) units->Construct();
            if (kind == Simulation::Initialization::Kind::heroes) {
                const auto* grants = Simulation::Initialization::grants_for(*this);
                if (auto* manager = grants ? grants->hero_manager : nullptr) {
                    const auto component = manager->players.find(slot);
                    if (component != manager->players.end() && component->second.m_pkParent == this)
                        m_pkHeroes = &component->second;
                }
            }
        }
    }
    owned_city_ai.reset(new AI::CityManager(this));
    m_pkCityAIManager = owned_city_ai.get();
}

// The native modifier reference check only logs diagnostics.
// Linux XP2 RVA 0x2b2e9f0
void Instance::Destroy() {
    if (culture_ai && culture_ai->boundTo(*this)) culture_ai->Uninitialize();
    if (m_pkDiplomaticAi && GetDiplomaticAI().GetPlayer() == this) GetDiplomaticAI().Uninitialize();
    if (GetCityManager()) GetEconomicAI().Uninitialize();
    if (auto* ai = AI::Governors::Find(*this); ai && ai->boundTo(*this)) ai->Uninitialize();
    if (grand_strategic_ai && grand_strategic_ai->boundTo(*this)) GetGrandStrategicAI().Uninitialize();
    if (m_pkHomelandAI && m_pkHomelandAI->boundTo(*this)) GetHomelandAI().Uninitialize();
    if (research_ai) research_ai->Uninitialize();
    if (m_pkTacticalAI && m_pkTacticalAI->boundTo(*this)) GetTacticalAI().Uninitialize();
    if (external_targets && external_targets->boundTo(*this)) external_targets->Uninitialize();
    if (unit_planning) unit_planning->Uninitialize();
    if (influence_map && influence_map->boundTo(*this)) influence_map->Uninitialize();
    SetModifierObject(nullptr);
    for (Simulation::Initialization::Kind kind : Simulation::Initialization::manager_order) {
        if (kind == Simulation::Initialization::Kind::events) {
            if (events.use_count() > 1) events->Uninitialize(true);
            events.reset();
        } else if (kind == Simulation::Initialization::Kind::wmds) {
            owned_wmds.reset();
            m_pkWMDs = nullptr;
        } else {
            if (kind == Simulation::Initialization::Kind::units) {
                if (auto* units = Simulation::Initialization::units_for(*this)) units->Destroy();
                else if (auto* state = Simulation::Initialization::grant_state(*this)) state->ReleaseUnitSlots();
            }
            if (game && game->player_lifecycle.destroy) game->player_lifecycle.destroy(kind, *this);
        }
    }
    owned_city_ai.reset();
    m_pkCityAIManager = nullptr;
    auto* manager = game && game->components ? game->components->ActiveManager() : nullptr;
    const auto slot = id;
    *this = {};
    if (manager) manager->roster.at(slot).Clear();
}

} // namespace GameCore::Player

namespace Simulation::Initialization {

GameCore::Player::Instance* Initializer::ManagerInitializePlayer(Id id, Id difficulty) {
    return ManagerInitializePlayer(new_player(id, difficulty));
}

bool Initializer::InitializePlayerInstance(Id id, Id difficulty) {
    return InitializePlayerInstance(new_player(id, difficulty));
}

// Linux XP2 RVA 0x2b2f4c0
bool Initializer::InitializePlayerInstance(const PlayerParameters& params) {
    const Id id = params.id;
    auto& player = id == scratch_id ? scratch_player : players.at(id);
    if (player.IsInitialized()) return true;
    player.game = this;
    player.in_use = true;
    player.id = id;
    player.difficulty = params.difficulty;
    player.scratch = params.scratch;
    player.observer = params.observer;
    auto& turn = turn_state(id);
    turn.human = GetConfiguration(id).IsHuman();
    turn.major = GetConfiguration(id).IsMajor();
    if (!params.scratch && !params.observer) {
        if (!params.serialization && !params.candidate) InitializeAliveState(id, params.alive);
        player.ever_alive = true;
    }
    player.archive_id = player.IsParticipant() && !player.IsScratch()
        ? GameCore::Player::ComponentID{GameCore::PlayerTypes(id), 0, GameCore::Player::ComponentID::PLAYER}.GetBits() : none;
    reset_discovery(player);
    if (auto* ai = GameCore::AI::Governors::Find(player); ai && ai->boundTo(player)) ai->Uninitialize();
    player.player_signals = std::make_unique<GameCore::Player::Signals>();
    auto initialize = [&](Kind kind) {
        switch (kind) {
        case Kind::stats:
            if (auto* stats = stats_for(player))
                if (auto* state = grant_state(player)) stats->Initialize(*state, params.scratch);
            break;
        case Kind::techs:
            with_techs(player, [&](auto& techs, const auto& rules) { techs.Initialize(rules, player); });
            break;
        case Kind::treasury:
            if (auto* treasury = treasury_for(player)) treasury->Initialize(id, player.IsParticipant());
            break;
        case Kind::eras:
            if (auto* eras = player.EditEras()) eras->Initialize(player);
            break;
        case Kind::events:
            if (!player.events) player.events = std::make_shared<EventManager>(&player);
            player.EditEvents()->Initialize(&player);
            break;
        case Kind::culture:
            with_culture(player, [&](auto& culture, const auto& civics, auto& policies, const auto& rules) {
                culture.Initialize(player, civics, policies, rules);
            });
            break;
        case Kind::diplomacy:
            if (auto* state = player_lifecycle.diplomacy) {
                Diplomacy::PlayerDiploInitParameters init;
                init.scratch = params.scratch;
                init.serialization = params.serialization;
                auto& diplomacy = id == scratch_id ? state->scratch : state->contacts.relations.player(id);
                diplomacy.Initialize(id, *state, init);
            }
            break;
        case Kind::units:
            if (auto* units = units_for(player); units && units->rules) {
                const auto& rules = *units->rules;
                units->Initialize(player, rules.traits, rules.era, rules.resources, rules.promotion_classes,
                                  rules.corps, rules.army);
            }
            break;
        case Kind::formations:
            if (auto* formations = formations_for(player)) formations->Initialize(id);
            break;
        case Kind::trade:
            if (auto* trade = player.EditTrade()) trade->Initialize(id, player.IsParticipant(), trade->definitions);
            break;
        case Kind::great_people_points:
            if (auto* points = player.EditGreatPeoplePoints(); points && points->GetPlayer())
                points->Initialize(points->EditPlayer());
            break;
        case Kind::influence:
            if (auto* envoys = envoys_for(player)) {
                envoys->influence.parent = &player;
                envoys->Initialize(id, static_cast<Hash>(envoys->yield_per_given_token.size()));
            }
            break;
        case Kind::heroes:
            if (player.m_pkHeroes) player.EditHeroes().Initialize(player);
            break;
        case Kind::wmds: {
            const auto* context = GameCore::Context::Globals::GetContext();
            if (player.m_pkWMDs && context && &context->GetStream().game == this && context->GetDefinitions())
                player.EditWMDs().Initialize(&player);
            break;
        }
        case Kind::quests:
            if (auto* quests = player.EditQuests()) quests->Initialize(&player);
            break;
        case Kind::improvements:
            if (auto* view = player.EditImprovements(); view && view->improvements)
                view->improvements->Initialize(&player);
            break;
        case Kind::cultural_identity:
            if (auto* identity = player.EditCulturalIdentity()) identity->Initialize(&player);
            break;
        default: break;
        }
        if (auto* component = attached_component(components, id, kind)) {
            if (auto* bonuses = dynamic_cast<GameCore::Player::Bonuses*>(component)) {
                bonuses->Initialize(player);
                bonuses->policies = nullptr;
                if (auto* active = player.active_upkeep()) bonuses->policies = active->culture_turn.policies;
                else if (auto* state = grant_state(player)) bonuses->policies = &state->policies;
            } else if (auto* governors = dynamic_cast<GameCore::Player::Governors*>(component))
                governors->Initialize(player);
            else if (auto* congress = dynamic_cast<GameCore::Player::Congress*>(component))
                congress->Initialize(player);
            else
                component->InitializePlayer(id);
        } else if (player_lifecycle.initialize)
            player_lifecycle.initialize(kind, params);
    };
    if (!player_lifecycle.initialize) effects.Run(Step::player_instance_managers, id);
    for (auto kind : startup_order) initialize(kind);
    if (!params.scratch) {
        for (auto kind : {Kind::improvements, Kind::governors, Kind::cultural_identity, Kind::congress})
            initialize(kind);
    }
    const auto counts = definition_counts(*this);
    player.terrain_work_impassable.assign(counts.terrain, 0);
    player.random_event_no_unit_damage.assign(counts.random_events, 0);
    player.opposing_damage.assign(counts.random_events, 0);
    const auto agendas = counts.random_agendas + counts.historical_agendas;
    player.agendas.assign(agendas, -1);
    player.agenda_visibility.assign(agendas, -1);
    player.allowed_project_fallback = 0;
    player.allowed_projects.assign(counts.projects, 0);
    player.chop_behaviors.clear();
    player.additional_pillage.clear();
    player.co2_reductions.fill(0);
    player.hut_replacements.assign(counts.improvements, -1);
    if (player_lifecycle.signal)
        for (auto signal : player_signals) player_lifecycle.signal(signal, id, true);
    player.EditStartingValues().Initialize();
    player.initialized = true;
    return true;
}

// Linux XP2 RVA 0x2b305f0
void Initializer::UninitializePlayerInstance(Id id) {
    auto& player = id == scratch_id ? scratch_player : players.at(id);
    if (!player.IsInitialized()) return;
    player.initialized = false;
    if (player_lifecycle.signal)
        for (auto signal : player_signals) player_lifecycle.signal(signal, id, false);
    player.archive_id = none;
    player.SharedClears(turn_state(id));
    auto uninitialize = [&](Kind kind) {
        switch (kind) {
        case Kind::formations:
            if (auto* formations = formations_for(player)) formations->Uninitialize();
            break;
        case Kind::cities:
            // XP2 clears the city container here. The host owns the records
            // separately, but their AI must unsubscribe before player signals die.
            if (auto* cities = player.EditCities())
                for (auto& city : cities->cities.Native()) city.ReleaseCityBuildAI();
            break;
        case Kind::units:
            if (auto* units = units_for(player)) units->Uninitialize();
            else if (!player_lifecycle.uninitialize)
                if (auto* state = grant_state(player)) UnitManager::Clear(*state);
            break;
        case Kind::diplomacy:
            if (auto* state = player_lifecycle.diplomacy)
                (id == scratch_id ? state->scratch : state->contacts.relations.player(id)).Uninitialize();
            break;
        case Kind::culture:
            with_culture(player, [](auto& culture, const auto&, auto&, const auto&) { culture.Uninitialize(); });
            break;
        case Kind::stats:
            if (auto* stats = stats_for(player)) stats->Uninitialize();
            break;
        case Kind::techs:
            with_techs(player, [](auto& techs, const auto&) { techs.Uninitialize(); });
            break;
        case Kind::treasury:
            if (auto* treasury = treasury_for(player)) treasury->Uninitialize();
            break;
        case Kind::eras:
            if (auto* eras = player.EditEras()) eras->Uninitialize();
            break;
        case Kind::events:
            if (auto* manager = player.EditEvents()) manager->Uninitialize(game_attached);
            break;
        case Kind::trade:
            if (auto* trade = player.EditTrade()) trade->Uninitialize();
            break;
        case Kind::great_people_points:
            if (auto* points = player.EditGreatPeoplePoints()) points->Uninitialize();
            break;
        case Kind::influence:
            if (auto* envoys = envoys_for(player)) envoys->Uninitialize();
            break;
        case Kind::heroes:
            if (player.m_pkHeroes) player.EditHeroes().Uninitialize();
            break;
        case Kind::wmds:
            if (player.m_pkWMDs) player.EditWMDs().Uninitialize();
            break;
        case Kind::quests:
            if (auto* quests = player.EditQuests()) quests->Uninitialize();
            break;
        case Kind::improvements:
            if (auto* view = player.EditImprovements(); view && view->improvements)
                view->improvements->Uninitialize();
            break;
        case Kind::cultural_identity:
            if (auto* identity = player.EditCulturalIdentity()) identity->Uninitialize();
            break;
        default: break;
        }
        if (auto* component = attached_component(components, id, kind))
            component->Uninitialize();
        else if (player_lifecycle.uninitialize)
            player_lifecycle.uninitialize(kind, id);
    };
    if (!player_lifecycle.uninitialize) effects.Run(Step::uninitialize_player, id);
    // Disconnect AI listeners before clearing the unit roster and player signals.
    if (player.behavior_trees && player.behavior_trees->GetOwner() == &player)
        player.behavior_trees->Uninitialize();
    if (player.culture_ai && player.culture_ai->boundTo(player)) player.GetCultureAI().Uninitialize();
    if (player.m_pkDiplomaticAi) player.GetDiplomaticAI().Uninitialize();
    if (player.GetCityManager()) player.GetEconomicAI().Uninitialize();
    if (player.owned_governors_ai) player.owned_governors_ai->Uninitialize();
    auto* manager = components ? components->ActiveManager() : nullptr;
    auto* ai = manager ? manager->roster.at(id).EditAIComponentByIndex(manager->ai_governors_index) : nullptr;
    if (ai) ai->Uninitialize();
    else uninitialize(Kind::ai_governors);
    if (player.grand_strategic_ai && player.grand_strategic_ai->boundTo(player)) player.GetGrandStrategicAI().Uninitialize();
    if (player.m_pkHomelandAI && player.m_pkHomelandAI->boundTo(player)) player.GetHomelandAI().Uninitialize();
    if (player.military_ai && player.military_ai->boundTo(player)) player.GetMilitaryAI().Uninitialize();
    if (player.research_ai) player.GetResearchAI().Uninitialize();
    if (player.m_pkTacticalAI && player.m_pkTacticalAI->boundTo(player)) player.GetTacticalAI().Uninitialize();
    if (player.external_targets && player.external_targets->boundTo(player)) player.EditTargets()->Uninitialize();
    if (player.unit_planning) player.EditUnitPlanning().Uninitialize();
    if (player.influence_map && player.influence_map->boundTo(player)) player.influence_map->Uninitialize();
    if (player.ai_control && player.ai_control->owner == &player && player.ai_control->IsInitialized())
        player.GetAiControlManager().Uninitialize();
    if (auto* manager = player.GetCityManager()) manager->Uninitialize();
    player.encountered_units.clear();
    player.revealed_features.clear();
    player.found_continents.clear();
    for (auto kind : shutdown_order) uninitialize(kind);
    clear_permissions(player);
    player.additional_pillage.clear();
    player.agendas.clear();
    player.agenda_visibility.clear();
    player.player_signals.reset();
    player.EditStartingValues().Uninitialize();
}

}

namespace GameCore::Player {

// Linux XP2 RVA 0x2b30eb0
void Instance::InitializeCivilization() {}

// Linux XP2 RVA 0x2b30ec0
void Instance::InitializeListeners(Simulation::Initialization::Effects& effects) {
    if (auto* manager = EditEvents()) manager->InitializeListeners(game && game->IsInstanced() ? game : nullptr);
    effects.Run(Simulation::Initialization::Step::listeners, GetID());
}

// Reset retains the subscriptions, archive and initialized flag. Managers
// needing external rules or world state use the lifecycle binding in place.
// Linux XP2 RVA 0x2b30ef0
bool Instance::Reset() {
    if (!game) throw std::logic_error("reset requires a bound player");
    SharedClears(game->turn_state(GetID()));
    Simulation::Initialization::reset_discovery(*this);

    const auto external = [&](Simulation::Initialization::Kind kind) {
        if (game->player_lifecycle.reset) game->player_lifecycle.reset(kind, *this);
    };
    if (auto* formations = Simulation::Initialization::formations_for(*this)) formations->Reset();
    else external(Simulation::Initialization::Kind::formations);
    external(Simulation::Initialization::Kind::cities);
    external(Simulation::Initialization::Kind::districts);
    if (auto* units = Simulation::Initialization::units_for(*this); units && units->rules) {
        const auto& rules = *units->rules;
        units->Reset(rules.traits, rules.era, rules.resources, rules.promotion_classes, rules.corps, rules.army);
    } else if (game->player_lifecycle.reset) external(Simulation::Initialization::Kind::units);
    else if (auto* state = Simulation::Initialization::grant_state(*this)) Simulation::Initialization::UnitManager::Clear(*state);
    Simulation::Diplomacy::PlayerDiploInitParameters params;
    params.scratch = IsScratch(); // Read after SharedClears, including for slot 64.
    if (auto* diplomacy = EditDiplomacy(); diplomacy && diplomacy->state) diplomacy->Reset(params);
    else external(Simulation::Initialization::Kind::diplomacy);
    if (!Simulation::Initialization::with_culture(*this, [](auto& culture, const auto& civics, auto& policies, const auto& rules) {
        culture.Reset(civics, policies, rules);
    })) external(Simulation::Initialization::Kind::culture);
    external(Simulation::Initialization::Kind::religion);
    if (auto* bonuses = Simulation::Initialization::attached_component(game->components, id, Simulation::Initialization::Kind::bonuses)) bonuses->ResetPlayer();
    else external(Simulation::Initialization::Kind::bonuses);
    external(Simulation::Initialization::Kind::espionage);
    if (auto* resources = EditResources()) resources->Reset();
    else external(Simulation::Initialization::Kind::resources);
    if (auto* stats = Simulation::Initialization::stats_for(*this)) stats->Reset();
    else external(Simulation::Initialization::Kind::stats);
    if (!Simulation::Initialization::with_techs(*this, [](auto& techs, const auto& rules) { techs.Reset(rules); }))
        external(Simulation::Initialization::Kind::techs);
    if (auto* treasury = Simulation::Initialization::treasury_for(*this)) treasury->Reset();
    else external(Simulation::Initialization::Kind::treasury);
    if (auto* eras = EditEras()) eras->Reset();
    else {
        era = -1;
        external(Simulation::Initialization::Kind::eras);
    }
    if (auto* turns = EditTurnManager()) turns->Reset();
    else external(Simulation::Initialization::Kind::turns);
    if (auto* manager = EditEvents()) manager->Reset();
    external(Simulation::Initialization::Kind::goody_hut);
    if (auto* trade = EditTrade()) trade->Reset(trade->definitions);
    else external(Simulation::Initialization::Kind::trade);
    if (auto* points = EditGreatPeoplePoints()) points->Reset();
    else external(Simulation::Initialization::Kind::great_people_points);
    if (auto* envoys = Simulation::Initialization::envoys_for(*this))
        envoys->Reset(static_cast<Simulation::Initialization::Hash>(envoys->yield_per_given_token.size()));
    else external(Simulation::Initialization::Kind::influence);
    if (auto* quests = EditQuests()) quests->Reset();
    else external(Simulation::Initialization::Kind::quests);
    if (m_pkHeroes) EditHeroes().Reset();
    else external(Simulation::Initialization::Kind::heroes);
    if (auto* view = EditImprovements(); view && view->improvements) view->improvements->Reset();
    else external(Simulation::Initialization::Kind::improvements);
    if (auto* governors = Simulation::Initialization::attached_component(game->components, id, Simulation::Initialization::Kind::governors)) governors->ResetPlayer();
    else if (auto* active = active_upkeep(); active && active->governors) active->governors->Reset();
    else external(Simulation::Initialization::Kind::governors);
    if (auto* identity = EditCulturalIdentity()) identity->Reset();
    else external(Simulation::Initialization::Kind::cultural_identity);

    Simulation::Initialization::clear_permissions(*this);
    terrain_work_impassable.assign(Simulation::Initialization::definition_counts(*game).terrain, 0);
    return true;
}

// Linux XP2 RVA 0x2103ff0
bool Instance::WasEverAlive() const noexcept {
    return ever_alive;
}

// Linux XP2 RVA 0x21e3b40
bool Instance::IsScratch() const noexcept {
    return scratch;
}

} // namespace GameCore::Player

namespace GameCore::Configuration::Game {

// Linux XP2 RVA 0x28e4ea0
const GameCore::Configuration::Player::Instance& Instance::GetPlayerConfiguration(Simulation::Initialization::Hash index) const noexcept {
    return index < slots.size() ? slots[index] : fallback;
}

} // namespace GameCore::Configuration::Game

namespace GameCore::Configuration::Player {

// Linux XP2 RVA 0x28ebce0
Simulation::Initialization::Id Instance::GetTeam() const noexcept {
    return team; // Decoded signed variant, -1 for an absent key.
}

} // namespace GameCore::Configuration::Player

namespace Simulation::Initialization {

// Linux XP2 RVA 0x2b315e0
const GameCore::Configuration::Player::Instance& Initializer::GetConfiguration(Id id) const noexcept {
    return config.GetPlayerConfiguration(static_cast<Hash>(id));
}

// Linux XP2 RVA 0x2b31af0
Id Initializer::GetTeam(Id id) const noexcept {
    return GetConfiguration(id).GetTeam();
}

// Linux XP2 RVA 0x206d900
const std::vector<Id>& Initializer::GetAlive() const noexcept {
    return lists.alive;
}

// Linux XP2 RVA 0x206deb0
const std::vector<Id>& Initializer::GetAliveMajors() const noexcept {
    return lists.majors;
}

// Linux XP2 RVA 0x206e200
Hash Initializer::GetAliveMajorsCount() const noexcept {
    return static_cast<Hash>(lists.majors.size());
}

// Linux XP2 RVA 0x1fe5640
const std::vector<Id>& Initializer::GetAliveIDs() const noexcept {
    return lists.alive;
}

// Linux XP2 RVA 0x2004210
const std::vector<Id>& Initializer::GetAliveMajorIDs() const noexcept {
    return lists.majors;
}

// Linux XP2 RVA 0x208ea10
const std::vector<Id>& Initializer::GetAliveMinorIDs() const noexcept {
    return lists.minors;
}

// Linux XP2 RVA 0x20dfd50
const std::vector<Id>& Initializer::GetAliveBarbarianIDs() const noexcept {
    return lists.barbarians;
}

// Linux XP2 RVA 0x28205f0
const std::vector<Id>& Initializer::GetAliveFreeCityIDs() const noexcept {
    return lists.free;
}

// Linux XP2 RVA 0x20a0d40
const std::vector<Id>& Initializer::GetAliveMinors() const noexcept {
    return lists.minors;
}

// Linux XP2 RVA 0x20b9e20
const std::vector<Id>& Initializer::GetAliveFreeCities() const noexcept {
    return lists.free;
}

// Linux XP2 RVA 0x20b9e30
const std::vector<Id>& Initializer::GetAliveBarbarians() const noexcept {
    return lists.barbarians;
}

// Linux XP2 RVA 0x20e0680
Hash Initializer::GetAliveMinorsCount() const noexcept {
    return static_cast<Hash>(lists.minors.size());
}

// Linux XP2 RVA 0x2cdbbf0
Hash Initializer::GetAliveBarbariansCount() const noexcept {
    return static_cast<Hash>(lists.barbarians.size());
}

// Linux XP2 RVA 0x24273f0
const std::vector<Id>& Initializer::GetWasEverAlive() const noexcept {
    return lists.ever_alive;
}

// Linux XP2 RVA 0x263d5d0
const std::vector<Id>& Initializer::GetWasEverAliveMajors() const noexcept {
    return lists.ever_majors;
}

// Linux XP2 RVA 0x242d200
const std::vector<Id>& Initializer::GetWasEverAliveMinors() const noexcept {
    return lists.ever_minors;
}

// Linux XP2 RVA 0x26a8ed0
const std::vector<Id>& Initializer::GetWasEverAliveIDs() const noexcept {
    return lists.ever_alive;
}

// Linux XP2 RVA 0x2423740
const std::vector<Id>& Initializer::GetWasEverAliveMajorIDs() const noexcept {
    return lists.ever_majors;
}

// Linux XP2 RVA 0x20b9e00
Hash Initializer::GetWasEverAliveCount() const noexcept {
    return static_cast<Hash>(lists.ever_alive.size());
}

// Linux XP2 RVA 0x2118ef0
Hash Initializer::GetWasEverAliveMajorsCount() const noexcept {
    return static_cast<Hash>(lists.ever_majors.size());
}

// Linux XP2 RVA 0x2425460
Hash Initializer::GetWasEverAliveMinorsCount() const noexcept {
    return static_cast<Hash>(lists.ever_minors.size());
}

// Linux XP2 RVA 0x24274a0
const GameCore::Player::TeamMap& Initializer::GetTeamPlayersMap() const noexcept {
    return lists.teams;
}

// Linux XP2 RVA 0x2004680
const Id* Initializer::GetPlayerToIndex() const noexcept {
    return player_to_index.data();
}

// Linux XP2 RVA 0x27aa4e0
const Id* Initializer::GetPlayerToID() const noexcept {
    return player_to_id.data();
}

// Linux XP2 RVA 0x2b529e0
GameCore::Player::Instance* Initializer::GetScratchPlayer(bool refresh) {
    if (!GetPlayer(scratch_id) || refresh) ManagerInitializePlayer(scratch_id, -1);
    return GetPlayer(scratch_id);
}

// Linux XP2 RVA 0x2b52a40
void Initializer::ReleaseScratchPlayer() {
    if (GetPlayer(scratch_id)) UninitializePlayer(scratch_id);
}

// Linux XP2 RVA 0x2b51910
void Initializer::DeallocateInstance(Id id, GameCore::Player::Instance* instance) {
    if (id == -1 || !instance) return;
    const Id index = player_to_index.at(id);
    if (index >= 0) allocation.at(index) = -1;
    instance->Destroy();
    turn_state(id) = {};
    player_to_index.at(id) = -1;
    player_to_id.at(id) = -1;
    if (id < scratch_id) --PlayerCount();
}

// Linux XP2 RVA 0x2b51ec0
void Initializer::UninitializePlayer(Id id) {
    if (id == -1) return;
    auto* instance = GetPlayer(id);
    if (!instance) return;
    UninitializePlayerInstance(id);
    DeallocateInstance(id, instance);
    InitializeLists();
    effects.Run(Step::player_removed, id);
}

// Linux XP2 RVA 0x2b51840
void Initializer::UninitializePlayerManager() {
    if (!manager_initialized) return;
    manager_initialized = false;
    for (Id id : allocation) {
        if (id == -1) continue;
        auto* instance = GetPlayer(id);
        if (!instance) continue;
        UninitializePlayerInstance(id);
        DeallocateInstance(id, instance);
    }
    allocation.clear();
    processor.local_player = local_observer = -1;
    ClearLists();
}

} // namespace Simulation::Initialization

namespace Simulation::FoundCity {

// Linux XP2 RVA 0x2a58540
Player::Player(GameCore::Player::Instance* parent) : owner(parent) {}

// Linux XP2 RVA 0x2a5c5b0
const GameCore::Player::Instance& Player::GetPlayer() const {
    if (!owner) throw std::logic_error("missing city manager owner");
    return *owner;
}

const Player::List& Player::GetList() const { return cities; }

// Linux XP2 RVA 0x1fcd090
Player::List::const_iterator Player::Begin() const { return cities.begin(); }

// Linux XP2 RVA 0x1fcd0b0
Player::List::const_iterator Player::End() const { return cities.end(); }

// Linux XP2 RVA 0x20a8d10
Player::List::iterator Player::Begin() { return cities.begin(); }

// Linux XP2 RVA 0x20a8d20
Player::List::iterator Player::End() { return cities.end(); }

// Linux XP2 RVA 0x2425490
Hash Player::GetPeakCities() const { return peak; }

// Linux XP2 RVA 0x2a5b0e0
Id Player::GetNumOriginalCapitalsCaptured() const {
    Id count = 0;
    for (const auto& [id, city] : GetList()) {
        if (city.GetOwner() != CityTransfer::GetOriginalOwner(city) && CityTransfer::IsOriginalCapital(city))
            ++count;
    }
    return count;
}

// Linux XP2 RVA 0x241ff20
void Player::SetCitiesFreshWaterHousingBonus(bool enabled) { fresh_water_housing = enabled; }

// Linux XP2 RVA 0x288c680
bool Player::HasCitiesFreshWaterHousingBonus() const { return fresh_water_housing; }

// Linux XP2 RVA 0x28bcf90
void Player::SetHomeContinent(Id continent) { home_continent = continent; }

// Linux XP2 RVA 0x2a5a1d0
void Player::ChangeExtraStartingPopulationOffHomeContinent(Id delta) {
    if (delta != 0) extra_off_continent = static_cast<Id>(Hash(extra_off_continent) + Hash(delta));
}

// Linux XP2 RVA 0x287ecd0
Id Player::GetExtraStartingPopulationOffHomeContinent() const { return extra_off_continent; }

} // namespace Simulation::FoundCity

namespace Simulation {
namespace {

// Both unit percentage setters multiply in single precision before converting
// to Q8. The native constructor splits at floor, including for negative values.
std::int32_t change_percent(std::int32_t value, std::int32_t percent) {
    const auto fraction = static_cast<float>(percent) * 0.01f;
    const auto delta = static_cast<std::int64_t>(std::floor(fraction * 256.0f));
    return static_cast<std::int32_t>(value + delta);
}

} // namespace

// Linux XP2 RVA 0x2429640
void PlayerUnitProduction::SetBuildDisabled(std::int32_t index, bool value) {
    build_disabled.at(index) = value;
}

// Linux XP2 RVA 0x242c1e0
void PlayerUnitProduction::SetFavoredProductionYield(PurchaseYield yield) { favored = yield; }

// Linux XP2 RVA 0x242c200
void PlayerUnitProduction::ChangeFavoredProductionYieldModifier(std::int32_t percent) {
    favored_modifier_q8 = change_percent(favored_modifier_q8, percent);
}

}

namespace GameCore::Player {

// Linux XP2 RVA 0x2ae4310
const Instance& Districts::GetPlayer() const {
    if (!owner) throw std::logic_error("missing district manager owner");
    return *owner;
}

// Linux XP2 RVA 0x20bd0a0
const Districts::List& Districts::GetList() const { return districts; }

// Linux XP2 RVA 0x21433b0
Districts::List::const_iterator Districts::Begin() const {
    return districts.begin();
}

// Linux XP2 RVA 0x21433c0
Districts::List::const_iterator Districts::End() const {
    return districts.end();
}

// Linux XP2 RVA 0x2428160
std::uint32_t Districts::GetCount() const {
    return static_cast<std::uint32_t>(districts.size());
}

// Linux XP2 RVA 0x2ae2240
bool Districts::HasDistrictUnlockModifiedCivic(DistrictTypes district) const {
    for (const auto& [type, civic] : UnlockCivics()) {
        if (type != district) continue;
        const auto& player = GetPlayer();
        const auto* culture = player.GetCulture();
        const auto* rules = Simulation::DistrictCivicRules(player);
        if (culture && rules && culture->HasCivic(*rules, int(civic))) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2ae2350
bool Districts::HasDistrictUnlockModifiedTech(DistrictTypes district) const {
    for (const auto& [type, tech] : UnlockTechs()) {
        if (type != district) continue;
        const auto& player = GetPlayer();
        const auto* techs = player.GetTechs();
        const auto* rules = Simulation::DistrictTechRules(player);
        if (techs && rules && techs->HasTech(*rules, int(tech))) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2ae1cd0
void Districts::AddDistrictCreateUnit(DistrictTypes district, UnitTypes unit) {
    const auto* roster = GetPlayer().roster;
    if (!roster) throw std::logic_error("missing unit definitions for district creation");
    const auto& types = roster->player.world.cities.grants.types;
    DistrictCreateUnit row;
    row.m_eDistrict = district;
    row.m_eUnitTypeHash = types.at(int(unit)).hash;
    m_aCreationUnits.edit().push_back(row);
}

std::int32_t Districts::ResolveCreationUnit(std::uint32_t unit) const {
    if (!owner || !owner->roster) return static_cast<std::int32_t>(unit);
    const auto& grants = owner->roster->player.world.cities.grants;
    const auto* definition = grants.FindUnitDefinition(unit);
    if (!definition) throw std::logic_error("unknown district creation unit");
    return static_cast<std::int32_t>(definition - grants.types.data());
}

} // namespace GameCore::Player

namespace Simulation::Initialization {

const GrantPlayer::List& GrantPlayer::GetList() const { return units; }

// Linux XP2 RVA 0x2020c20
GrantPlayer::List::iterator GrantPlayer::Begin() { return units.begin(); }

// Linux XP2 RVA 0x2020c30
GrantPlayer::List::iterator GrantPlayer::End() { return units.end(); }

// Linux XP2 RVA 0x2021450
GrantPlayer::List::const_iterator GrantPlayer::Begin() const { return units.begin(); }

// Linux XP2 RVA 0x2021470
GrantPlayer::List::const_iterator GrantPlayer::End() const { return units.end(); }

// Linux XP2 RVA 0x1fe4ee0
Hash GrantPlayer::GetCount() const { return static_cast<Hash>(units.size()); }

// Linux XP2 RVA 0x24254a0
Hash GrantPlayer::GetPeakUnits() const { return peak_units; }

// Linux XP2 RVA 0x2ba5680
Id GrantPlayer::GetNumUnitsOfType(Id type) const {
    Id count = 0;
    for (auto it = Begin(); it != End(); ++it) {
        if (it->second.GetType() == type) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2ba7290
Hash GrantPlayer::GetUnitIDs(std::vector<Hash>& out) const {
    out.clear();
    if (GetCount() != 0) {
        for (auto it = Begin(); it != End(); ++it) out.push_back(it->second.GetID());
    }
    return static_cast<Hash>(out.size());
}

// Linux XP2 RVA 0x2428830
void GrantPlayer::SetSettlingDisabled(bool value) { no_settling = value; }

// Linux XP2 RVA 0x2d9e7a0
bool GrantPlayer::IsSettlingDisabled() const { return no_settling; }

// Linux XP2 RVA 0x2421000
void GrantPlayer::ChangeEmbarkedMovementModifier(Id delta) {
    embarked_modifier = static_cast<Id>(Hash(embarked_modifier) + Hash(delta));
}

// Linux XP2 RVA 0x2c2c380
Id GrantPlayer::GetEmbarkedMovementModifier() const { return embarked_modifier; }

// Linux XP2 RVA 0x242c6f0
void GrantPlayer::ChangeRockBandAlbumSalesModifier(Id delta) {
    album_sales_modifier = static_cast<Id>(Hash(album_sales_modifier) + Hash(delta));
}

// Linux XP2 RVA 0x2c45830
Id GrantPlayer::GetRockBandAlbumSalesModifier() const { return album_sales_modifier; }

// Linux XP2 RVA 0x242ca60
void GrantPlayer::ChangeUpgradeCostModifier(Id percent) {
    upgrade_cost_q8 = change_percent(upgrade_cost_q8, percent);
}

// Linux XP2 RVA 0x2c496a0
Id GrantPlayer::GetUpgradeCostModifier() const { return upgrade_cost_q8; }

// Linux XP2 RVA 0x21d5f00
int GrantPlayer::GetExtraBuildCharges(GameCore::UnitTypes type) const {
    const int index = static_cast<int>(type);
    return index >= 0 && std::size_t(index) < extra_build_by_type.size() ? extra_build_by_type[index] : 0;
}

// Linux XP2 RVA 0x2422550
void GrantPlayer::ChangeExtraBuildCharges(Id type, Id delta) {
    if (type < 0 || std::size_t(type) >= extra_build_by_type.size()) return;
    auto& count = extra_build_by_type[type];
    count = std::max(0, static_cast<Id>(Hash(count) + Hash(delta)));
}

// Linux XP2 RVA 0x242ce90
void GrantPlayer::ChangeEnableWallAttackWholeGamePromotionClass(Id promotion_class, Id delta) {
    auto& count = wall_attack_by_class.at(promotion_class);
    count = static_cast<Id>(Hash(count) + Hash(delta));
}

// Linux XP2 RVA 0x2ba4e90
void UnitManager::Initialize(GameCore::Player::Instance& player, const TrainingTraits& traits, const BuildingCosts& era,
                             std::size_t resources, std::size_t classes, FormationUnlock corps,
                             FormationUnlock army) {
    parent = &player;
    archive_id = player.IsParticipant()
        ? GameCore::Player::ComponentID{GameCore::PlayerTypes(player.GetID()), 0, GameCore::Player::ComponentID::PLAYER_UNITS}.GetBits() : none;
    Reset(traits, era, resources, classes, corps, army);
}

// Linux XP2 RVA 0x2ba5c00
void UnitManager::RecomputeAllCosts() {
    for (std::size_t i = 0; i < training.definitions.size(); ++i) {
        if (!training.creation) throw std::logic_error("missing unit cost inputs");
        training.creation->RecomputeCost(training, static_cast<Id>(i));
        training.player.RecomputeResourceCost(static_cast<Id>(i), training.definitions[i], training.economic);
    }
}

// Linux XP2 RVA 0x293d410
void UnitManager::UpdateTechUnlocks(Hash formation, Simulation::Movement::Reporter& reports) {
    owner.movement.UpdateAttributes(formation, reports);
}

// Linux XP2 RVA 0x2ba8410
void UnitManager::DoTechUpdates(Simulation::Movement::Reporter& reports) {
    if (!owner.GetCount()) return;
    for (auto it = owner.Begin(); it != owner.End(); ++it) {
        auto& member = it->second;
        if (member.operations.IsDelayedDeath()) continue;
        const auto* unit = owner.FindByID(member.GetID());
        if (!unit) continue;
        const auto link = owner.movement.units.at(unit->GetID()).formation;
        if (link && owner.movement.formations.contains(*link)) UpdateTechUnlocks(*link, reports);
    }
}

// Linux XP2 RVA 0x2ae1160
void DistrictManager::Initialize(GameCore::Player::Instance& player, const DistrictTraits& traits, std::size_t features) {
    owner = &player;
    player.districts = this;
    archive_id = player.IsParticipant()
        ? GameCore::Player::ComponentID{GameCore::PlayerTypes(player.GetID()), 0, GameCore::Player::ComponentID::PLAYER_DISTRICTS}.GetBits() : none;
    Reset(traits, features);
}

// Linux XP2 RVA 0x2ae0da0
void DistrictManager::SetCanEverZone(const DistrictTraits& traits) {
    replacements.assign(definitions.size(), -1);
    build_districts = replacements;
    if (!traits.civilization && !traits.leader) return;
    if (traits.rows.size() != definitions.size()) throw std::invalid_argument("district trait row count");
    const auto owns = [&](Id trait) {
        return (traits.civilization && std::ranges::find(*traits.civilization, trait) != traits.civilization->end()) ||
               (traits.leader && std::ranges::find(*traits.leader, trait) != traits.leader->end());
    };
    for (std::size_t i = 0; i < definitions.size(); ++i) {
        if (replacements[i] != -1) continue;
        const auto type = static_cast<Id>(i);
        replacements[i] = type;
        const auto& row = traits.rows[i];
        bool allowed = true;
        if (row.trait != -1) {
            allowed = owns(row.trait);
            if (allowed) {
                for (Id base : row.replaces) replacements.at(base) = type;
            }
        }
        // Exclusion applies to the unique entry after its aliases have been installed.
        for (Id exclusion : row.exclusions) {
            if (exclusion != -1 && owns(exclusion)) allowed = false;
        }
        if (!allowed) replacements[i] = -1;
    }
}

// Linux XP2 RVA 0x2ae0b30
void DistrictManager::Reset(const DistrictTraits& traits, std::size_t features) {
    Clear();
    free_buildings = non_specialty_envoys = 0;
    StreamValue(m_aCreationYields).clear();
    StreamValue(m_aCreationUnits).clear();
    StreamValue(m_aDistrictAndBuildingsCreationUnits).clear();
    SetCanEverZone(traits);
    costs.assign(definitions.size(), 0);
    free_building_exceptions.assign(definitions.size(), 0);
    district_envoys.assign(definitions.size(), 0);
    no_adjacent_city.assign(definitions.size(), 0);
    required_features.assign(features, 0);
    for (std::size_t i = 0; i < definitions.size(); ++i) costs[i] = definitions[i].cost;
    StreamValue(m_aUnlockTechs).clear();
    StreamValue(m_aUnlockCivics).clear();
}

// Linux XP2 RVA 0x2ae0a90
void DistrictManager::Uninitialize() {
    archive_id = none;
    Clear();
    costs.clear();
    StreamValue(m_aCreationYields).clear();
    StreamValue(m_aCreationUnits).clear();
    StreamValue(m_aDistrictAndBuildingsCreationUnits).clear();
    StreamValue(m_aUnlockTechs).clear();
    StreamValue(m_aUnlockCivics).clear();
}

} // namespace Simulation::Initialization

namespace GameCore::Player {

// XP2 pending 0x208ea90
const GameCore::AI::Economic & Instance::GetEconomicAI() const {
    /* XP2 assembly
    0x208ea90: mov    rax,QWORD PTR [rdi+0x670]
    0x208ea97: ret
    */
    ::xp2::unimplemented(0x208ea90);
}

// XP2 pending 0x27a30a0
const GameCore::Player::NameManager & Instance::GetNameManager() const {
    /* XP2 assembly
    0x27a30a0: mov    rax,QWORD PTR [rdi+0x6e0]
    0x27a30a7: ret
    */
    ::xp2::unimplemented(0x27a30a0);
}

// XP2 pending 0x2974bb0
GameCore::Player::NameManager & Instance::EditNameManager() {
    /* XP2 assembly
    0x2974bb0: mov    rax,QWORD PTR [rdi+0x6e0]
    0x2974bb7: ret
    */
    ::xp2::unimplemented(0x2974bb0);
}

// XP2 pending 0x2b2f4a0
void Instance::Destruct() {
    /* XP2 assembly
    0x2b2f4a0: push   rbx
    0x2b2f4a1: mov    rbx,rdi
    0x2b2f4a4: call   1fa05a0 <GameCore::Player::Instance::~Instance()@plt>
    0x2b2f4a9: mov    rdi,rbx
    0x2b2f4ac: pop    rbx
    0x2b2f4ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2b2f4a0);
}

// XP2 pending 0x2b312f0
bool Instance::RestoreVisualState() {
    /* XP2 assembly
    0x2b312f0: push   r15
    0x2b312f2: push   r14
    0x2b312f4: push   r13
    0x2b312f6: push   r12
    0x2b312f8: push   rbx
    0x2b312f9: sub    rsp,0x10
    0x2b312fd: mov    r14,rdi
    0x2b31300: call   1f4d190 <GameCore::Player::Instance::EditCities()@plt>
    0x2b31305: mov    r15,rax
    0x2b31308: mov    rdi,r15
    0x2b3130b: call   1fa1310 <GameCore::Player::Cities::Begin()@plt>
    0x2b31310: mov    QWORD PTR [rsp+0x8],rax
    0x2b31315: mov    rdi,r15
    0x2b31318: call   1ed11e0 <GameCore::Player::Cities::End()@plt>
    0x2b3131d: mov    QWORD PTR [rsp],rax
    0x2b31321: lea    rdi,[rsp+0x8]
    0x2b31326: mov    rsi,rsp
    0x2b31329: call   1ef14b0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator const&)@plt>
    0x2b3132e: mov    bl,0x1
    0x2b31330: test   al,al
    0x2b31332: je     2b31375
    0x2b31334: mov    bl,0x1
    0x2b31336: lea    r12,[rsp+0x8]
    0x2b3133b: mov    r13,rsp
    0x2b3133e: xchg   ax,ax
    0x2b31340: mov    rdi,r12
    0x2b31343: call   1eaff20 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator*()@plt>
    0x2b31348: mov    rdi,rax
    0x2b3134b: call   1e8d1b0 <GameCore::City::Instance::RestoreVisualState()@plt>
    0x2b31350: and    bl,al
    0x2b31352: mov    rdi,r12
    0x2b31355: call   1fa5a50 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator++()@plt>
    0x2b3135a: mov    rdi,r15
    0x2b3135d: call   1ed11e0 <GameCore::Player::Cities::End()@plt>
    0x2b31362: mov    QWORD PTR [rsp],rax
    0x2b31366: mov    rdi,r12
    0x2b31369: mov    rsi,r13
    0x2b3136c: call   1ef14b0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator const&)@plt>
    0x2b31371: test   al,al
    0x2b31373: jne    2b31340
    0x2b31375: mov    rdi,r14
    0x2b31378: call   1f9dbc0 <GameCore::Player::Instance::EditUnits()@plt>
    0x2b3137d: mov    r14,rax
    0x2b31380: mov    rdi,r14
    0x2b31383: call   1f84760 <GameCore::Player::Units::Begin()@plt>
    0x2b31388: mov    QWORD PTR [rsp+0x8],rax
    0x2b3138d: mov    rdi,r14
    0x2b31390: call   1e9f1d0 <GameCore::Player::Units::End()@plt>
    0x2b31395: mov    QWORD PTR [rsp],rax
    0x2b31399: lea    rdi,[rsp+0x8]
    0x2b3139e: mov    rsi,rsp
    0x2b313a1: call   1ecf280 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator const&)@plt>
    0x2b313a6: test   al,al
    0x2b313a8: je     2b313f5
    0x2b313aa: lea    r15,[rsp+0x8]
    0x2b313af: mov    r12,rsp
    0x2b313b2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2b313c0: mov    rdi,r15
    0x2b313c3: call   1e522b0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator*()@plt>
    0x2b313c8: mov    rdi,rax
    0x2b313cb: call   1ed2ef0 <GameCore::Unit::Instance::RestoreVisualState()@plt>
    0x2b313d0: and    bl,al
    0x2b313d2: mov    rdi,r15
    0x2b313d5: call   1e055c0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator++()@plt>
    0x2b313da: mov    rdi,r14
    0x2b313dd: call   1e9f1d0 <GameCore::Player::Units::End()@plt>
    0x2b313e2: mov    QWORD PTR [rsp],rax
    0x2b313e6: mov    rdi,r15
    0x2b313e9: mov    rsi,r12
    0x2b313ec: call   1ecf280 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator const&)@plt>
    0x2b313f1: test   al,al
    0x2b313f3: jne    2b313c0
    0x2b313f5: mov    eax,ebx
    0x2b313f7: add    rsp,0x10
    0x2b313fb: pop    rbx
    0x2b313fc: pop    r12
    0x2b313fe: pop    r13
    0x2b31400: pop    r14
    0x2b31402: pop    r15
    0x2b31404: ret
    */
    ::xp2::unimplemented(0x2b312f0);
}

// XP2 pending 0x2b31410
bool Instance::RestoreVisibility() {
    /* XP2 assembly
    0x2b31410: push   r15
    0x2b31412: push   r14
    0x2b31414: push   r13
    0x2b31416: push   r12
    0x2b31418: push   rbx
    0x2b31419: sub    rsp,0x10
    0x2b3141d: mov    r14,rdi
    0x2b31420: call   1f4d190 <GameCore::Player::Instance::EditCities()@plt>
    0x2b31425: mov    r15,rax
    0x2b31428: mov    rdi,r15
    0x2b3142b: call   1fa1310 <GameCore::Player::Cities::Begin()@plt>
    0x2b31430: mov    QWORD PTR [rsp+0x8],rax
    0x2b31435: mov    rdi,r15
    0x2b31438: call   1ed11e0 <GameCore::Player::Cities::End()@plt>
    0x2b3143d: mov    QWORD PTR [rsp],rax
    0x2b31441: lea    rdi,[rsp+0x8]
    0x2b31446: mov    rsi,rsp
    0x2b31449: call   1ef14b0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator const&)@plt>
    0x2b3144e: mov    bl,0x1
    0x2b31450: test   al,al
    0x2b31452: je     2b31495
    0x2b31454: mov    bl,0x1
    0x2b31456: lea    r12,[rsp+0x8]
    0x2b3145b: mov    r13,rsp
    0x2b3145e: xchg   ax,ax
    0x2b31460: mov    rdi,r12
    0x2b31463: call   1eaff20 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator*()@plt>
    0x2b31468: mov    rdi,rax
    0x2b3146b: call   1f605e0 <GameCore::City::Instance::RestoreVisibility()@plt>
    0x2b31470: and    bl,al
    0x2b31472: mov    rdi,r12
    0x2b31475: call   1fa5a50 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator++()@plt>
    0x2b3147a: mov    rdi,r15
    0x2b3147d: call   1ed11e0 <GameCore::Player::Cities::End()@plt>
    0x2b31482: mov    QWORD PTR [rsp],rax
    0x2b31486: mov    rdi,r12
    0x2b31489: mov    rsi,r13
    0x2b3148c: call   1ef14b0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator const&)@plt>
    0x2b31491: test   al,al
    0x2b31493: jne    2b31460
    0x2b31495: mov    rdi,r14
    0x2b31498: call   1f9dbc0 <GameCore::Player::Instance::EditUnits()@plt>
    0x2b3149d: mov    r14,rax
    0x2b314a0: mov    rdi,r14
    0x2b314a3: call   1f84760 <GameCore::Player::Units::Begin()@plt>
    0x2b314a8: mov    QWORD PTR [rsp+0x8],rax
    0x2b314ad: mov    rdi,r14
    0x2b314b0: call   1e9f1d0 <GameCore::Player::Units::End()@plt>
    0x2b314b5: mov    QWORD PTR [rsp],rax
    0x2b314b9: lea    rdi,[rsp+0x8]
    0x2b314be: mov    rsi,rsp
    0x2b314c1: call   1ecf280 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator const&)@plt>
    0x2b314c6: test   al,al
    0x2b314c8: je     2b31515
    0x2b314ca: lea    r15,[rsp+0x8]
    0x2b314cf: mov    r12,rsp
    0x2b314d2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2b314e0: mov    rdi,r15
    0x2b314e3: call   1e522b0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator*()@plt>
    0x2b314e8: mov    rdi,rax
    0x2b314eb: call   1f1ab10 <GameCore::Unit::Instance::RestoreVisibility()@plt>
    0x2b314f0: and    bl,al
    0x2b314f2: mov    rdi,r15
    0x2b314f5: call   1e055c0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator++()@plt>
    0x2b314fa: mov    rdi,r14
    0x2b314fd: call   1e9f1d0 <GameCore::Player::Units::End()@plt>
    0x2b31502: mov    QWORD PTR [rsp],rax
    0x2b31506: mov    rdi,r15
    0x2b31509: mov    rsi,r12
    0x2b3150c: call   1ecf280 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator const&)@plt>
    0x2b31511: test   al,al
    0x2b31513: jne    2b314e0
    0x2b31515: mov    eax,ebx
    0x2b31517: add    rsp,0x10
    0x2b3151b: pop    rbx
    0x2b3151c: pop    r12
    0x2b3151e: pop    r13
    0x2b31520: pop    r14
    0x2b31522: pop    r15
    0x2b31524: ret
    */
    ::xp2::unimplemented(0x2b31410);
}

// XP2 pending 0x2b31a90
const char * Instance::GetName() const {
    /* XP2 assembly
    0x2b31a90: push   rbx
    0x2b31a91: mov    rbx,rdi
    0x2b31a94: call   1e37ab0 <GameCore::Context::Globals::GetConfiguration()@plt>
    0x2b31a99: mov    esi,DWORD PTR [rbx+0xe0]
    0x2b31a9f: mov    rdi,rax
    0x2b31aa2: call   1f72ff0 <GameCore::Configuration::Game::Instance::GetPlayerConfiguration(unsigned int) const@plt>
    0x2b31aa7: mov    rdi,rax
    0x2b31aaa: pop    rbx
    0x2b31aab: jmp    1fb9510 <GameCore::Configuration::Player::Instance::GetPlayerName() const@plt>
    */
    ::xp2::unimplemented(0x2b31a90);
}

// XP2 pending 0x2b31ab0
const char * Instance::GetCivilizationDescription() const {
    /* XP2 assembly
    0x2b31ab0: push   rbx
    0x2b31ab1: mov    rbx,rdi
    0x2b31ab4: call   1e37ab0 <GameCore::Context::Globals::GetConfiguration()@plt>
    0x2b31ab9: mov    esi,DWORD PTR [rbx+0xe0]
    0x2b31abf: mov    rdi,rax
    0x2b31ac2: call   1f72ff0 <GameCore::Configuration::Game::Instance::GetPlayerConfiguration(unsigned int) const@plt>
    0x2b31ac7: mov    rdi,rax
    0x2b31aca: pop    rbx
    0x2b31acb: jmp    1fb9280 <GameCore::Configuration::Player::Instance::GetCivilizationDescription() const@plt>
    */
    ::xp2::unimplemented(0x2b31ab0);
}

} // namespace GameCore::Player

namespace Simulation {

const GameCore::Game::Techs* DistrictTechRules(const GameCore::Player::Instance& player) {
    if (const auto* upkeep = player.active_upkeep()) return &upkeep->tech_rules;
    if (player.roster) return &player.roster->player.world.cities.grants.techs;
    if (player.game) {
        if (player.game->grants) return &player.game->grants->techs;
        if (player.game->graphs) return &player.game->graphs->techs;
    }
    return nullptr;
}

const GameCore::Game::Culture* DistrictCivicRules(const GameCore::Player::Instance& player) {
    if (const auto* upkeep = player.active_upkeep()) return &upkeep->civic_rules;
    if (player.roster) return &player.roster->player.world.cities.grants.civics;
    if (player.game) {
        if (player.game->grants) return &player.game->grants->civics;
        if (player.game->graphs) return &player.game->graphs->culture;
    }
    return nullptr;
}

} // namespace Simulation
