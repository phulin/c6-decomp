#include "c6/history.hpp"
#include "c6/history_cities.hpp"
#include "c6/history_construction.hpp"
#include "c6/history_religion.hpp"
#include "c6/history_units.hpp"
#include "c6/history_climate_trade.hpp"
#include "c6/history_results.hpp"

#include "c6/capabilities.hpp"
#include "c6/building_overrides.hpp"
#include "c6/player_events.hpp"
#include "c6/stats.hpp"
#include "c6/emergency.hpp"
#include "c6/policies.hpp"
#include "c6/dismissal_commands.hpp"
#include "c6/envoy_orders.hpp"
#include "c6/great_grants.hpp"
#include "c6/village.hpp"
#include "c6/relation_requirements.hpp"
#include "c6/relations.hpp"
#include "c6/teleport_operations.hpp"

#include <algorithm>
#include <stdexcept>

namespace c6::history {

// Linux XP2 RVA 0x29dfa60
Moment::Moment() = default;

// Linux XP2 RVA 0x29dfb00
Moment::Moment(Hash type, Id actor, PlotCoord plot) : type(type), actor(actor), location(plot) {}

// Linux XP2 RVA 0x2961170
Hash Moment::GetType() const { return type; }

// Linux XP2 RVA 0x29613e0
Id Moment::GetActingPlayerID() const { return actor; }

// Linux XP2 RVA 0x2961180
PlotCoord Moment::GetActionPlot() const { return location; }

// Linux XP2 RVA 0x29dfd90
Id Moment::GetExtraData(Hash key) const {
    for (auto [type, value] : extra)
        if (type == key) return value;
    return -1;
}

// Linux XP2 RVA 0x29dfa10
void Moment::SetExtraData(Hash key, Id value) {
    if (key != UINT32_MAX && GetExtraData(key) == -1) extra.emplace_back(key, value);
}

// Linux XP2 RVA 0x29dfd30
void Moment::SetGameData(const eras::GameEras* world) {
    if (!world) return;
    turn = world->game.GetCurrentGameTurn();
    era = world->GetCurrentEra();
}

// Linux XP2 RVA 0x29dfd60
void Moment::SetID(Id value) { id = value; }

// Linux XP2 RVA 0x29db620
Id Moment::GetID() const { return id; }

// Linux XP2 RVA 0x29dfd70
void Moment::SetEraScore(Id value) { era_score = value; }

// Linux XP2 RVA 0x299e4c0
Id Moment::GetTurn() const { return turn; }

// Linux XP2 RVA 0x29dddd0
Id Moment::GetGameEra() const { return era; }

// Linux XP2 RVA 0x29dfd80
void Moment::SetHasEverBeenCommemorated(bool value) { commemorated = value; }

// Linux XP2 RVA 0x29dfe40
void Moment::SetCityName(const std::string& value) { city_name = value; }

// Linux XP2 RVA 0x29db750
std::string Moment::GetCityName() const { return city_name; }

// Linux XP2 RVA 0x29da030
Manager::Manager(eras::GameEras& world, const teleport_operations::World& map,
                 const requirements::RelationQueries& relations)
    : archive_id(NotificationTarget{-1, 0xf, 0}.GetBits()), eras(world), cities(map), diplomacy(relations),
      same_or_replacement(city_transfer::BuildingOverrides::AreSameOrReplacement) {}

// Linux XP2 RVA 0x29dbb20
Manager::~Manager() {
    for (auto& disconnect : dispatcher_listeners) disconnect();
    clear_handles();
    if (eras.live_history == this) eras.live_history = nullptr;
}

void Manager::clear_handles() {
    for (auto& disconnect : listeners) disconnect();
    listeners.clear();
}

// Linux XP2 RVA 0x29da1d0
void Manager::Initialize(VariantKeys& keys) {
    eras.live_history = this;
    keys.emplace_back(0xa63970dd, std::nullopt);
    keys.emplace_back(0x68081e66, std::nullopt);
    Reset();
    SubscribeToSignals();
}

// Linux XP2 RVA 0x29da220
void Manager::SubscribeToSignals() {
    auto& game = eras.game;
    if (!game.game_attached || !game.capability_manager ||
        !game.capability_manager->HasCapability(subscription_capability)) return;
    if (const auto* grants = eras.people.grants) {
        const OnGreatPersonCreated created{*grants, [this](Hash type, Id owner, PlotCoord where, Hash key, Id value) {
            Moment moment(type, owner, where);
            moment.SetExtraData(key, value);
            HandleMoment(moment);
        }};
        listeners.push_back(created.SubscribeToSignal());
    }
    listeners.push_back(SubscribeFindNewContinent());
    listeners.push_back(SubscribeFindWonder());
    listeners.push_back(SubscribeImprovementDestroyedByUnit());
    listeners.push_back(SubscribePantheonFounded());
    listeners.push_back(SubscribePlayerGaveInfluenceToken());
    listeners.push_back(SubscribePlayerLevyMilitary());
    listeners.push_back(SubscribePlayersMet());
    listeners.push_back(SubscribePlotTriggerGoodyHut());
    listeners.push_back(SubscribeUnitTriggerGoodyHut());
    listeners.push_back(SubscribeWarDeclared());
    listeners.push_back(SubscribeWorldCircumnavigated());

    // Static registry order from the XP2 moment handler initializer at 0x1fc5540.
    UnitDispatchers units{{*this}};
    ReligionDispatchers faith{{*this}};
    EraDispatchers events{{*this}};
    CongressDispatchers session{{*this}};
    units.InitializeHeroCreated();
    units.InitializeHeroExpired();
    ResourceMonopolyGained{{*this}}.Initialize();
    ArtifactExtracted{{*this}}.Initialize();
    faith.InitializeBeliefAdded();
    BuildingConstructedMomentDispatcher{{*this}}.Initialize();
    CityBuiltMomentDispatcher{{*this}}.Initialize();
    faith.InitializeCityChangesReligion();
    CityPopulationChangedMomentDispatcher{{*this}}.Initialize();
    CityPowerGeneratedFromResource{{*this}}.Initialize();
    CityTransferredMomentDispatcher{{*this}}.Initialize();
    events.InitializeCivics();
    CoastalFloodMitigated{{*this}}.Initialize();
    CombatOccurredMomentDispatcher{{*this}}.Initialize();
    session.InitializeVictoryPoints();
    DisloyalCityKeptMomentDispatcher{{*this}}.Initialize();
    DistrictConstructedMomentDispatcher{{*this}}.Initialize();
    session.InitializeEmergencies();
    events.InitializeEraChanges();
    events.InitializeGovernment();
    faith.InitializeGovernorPromoted();
    faith.InitializeGovernorAppointed();
    ImprovementConstructedMomentDispatcher{{*this}}.Initialize();
    faith.InitializeInquisitionLaunched();
    NationalParkCreatedDispatcher{{*this}}.Initialize();
    ProjectCompletedMomentDispatcher{{*this}}.Initialize();
    RandomEventSeaLevelDispatcher{{*this}}.Initialize();
    faith.InitializeReligionFounded();
    RiverFloodMitigated{{*this}}.Initialize();
    RouteChangedDispatched{{*this}}.Initialize();
    events.InitializeTechnologies();
    TradingPostChangedDispatcher{{*this}}.Initialize();
    units.InitializeUnitPromoted();
    units.InitializeArmyFormed();
    units.InitializeCorpsFormed();
    units.InitializeUnitCreated();
    units.InitializeConcert();
    session.InitializeBids();
    session.InitializeVotes();
}

// Linux XP2 RVA 0x29da450
void Manager::Uninitialize() {
    UnsubscribeFromSignals();
    Reset();
}

// Linux XP2 RVA 0x29da470
void Manager::UnsubscribeFromSignals() {
    const auto* capabilities = eras.game.capability_manager;
    if (!capabilities || !capabilities->HasCapability(subscription_capability)) return;
    for (auto& disconnect : dispatcher_listeners) disconnect();
    dispatcher_listeners.clear();
    clear_handles();
}

// Linux XP2 RVA 0x29dafd0
void Manager::Reset() {
    moments.clear();
    next_id = 0;
    clear_handles();
}

// Linux XP2 RVA 0x29da520
const std::vector<Moment>& Manager::GetMomentList() const { return moments; }

namespace {
template<class List>
auto find_moment(List& list, Id id) -> decltype(&list.front()) {
    if (Hash(id) < list.size() && list[id].GetID() == id) return &list[id];
    for (auto& entry : list)
        if (entry.GetID() == id) return &entry;
    return nullptr;
}

// Era definitions accept a collection index or type hash. GetMaxEra returns
// the original argument, including when two different rows tie.
Hash later_era(const initialization::Configuration& config, Hash first, Hash second) {
    const auto index = [&](Hash key) -> Id {
        if (key < config.eras.size()) return Id(key);
        const auto row = std::ranges::find(config.eras, key, &initialization::Era::type);
        return row == config.eras.end() ? -1 : Id(row - config.eras.begin());
    };
    const Id a = index(first), b = index(second);
    const auto later = great_people::GetMaxEra(config.eras, a, b);
    return later == -1 ? UINT32_MAX : later == a ? first : second;
}
} // namespace

// Linux XP2 RVA 0x29da530
const Moment* Manager::GetMomentByID(Id id) const { return find_moment(moments, id); }

// Linux XP2 RVA 0x29db020
Moment* Manager::EditMomentByID(Id id) { return find_moment(moments, id); }

// Linux XP2 RVA 0x29da5d0
Id Manager::GetEraScore(Hash type, Id player) const {
    const auto row = definitions.find(type);
    if (row == definitions.end() || !row->second.era_score) return 0;
    const Id base = *row->second.era_score;
    const Id bonus = eras.scores.GetExtraScorePerPrideMoment(player);
    if (bonus > 0 && base >= eras.scores.GetMinScoreForExtraEraScore(player))
        return Id(Hash(base) + Hash(bonus));
    return base;
}

// Linux XP2 RVA 0x29da970
void Manager::HandleMoment(Moment& moment) {
    auto& game = eras.game;
    if (!game.capability_manager || !game.capability_manager->HasCapability(capability) ||
        !game.IsMajor(moment.GetActingPlayerID()) || !game.game_attached) return;
    const Id turn = game.GetCurrentGameTurn();
    const auto row = definitions.find(moment.GetType());
    if (row == definitions.end()) return;
    const auto& def = row->second;
    const Id current = eras.GetCurrentEra();
    if (!eras.configuration_present) return;
    const auto& config = game.config;
    if (def.minimum != -1 && def.minimum != current &&
        later_era(config, def.minimum, current) == Hash(def.minimum)) return;
    if (def.maximum != -1 && def.maximum != current &&
        later_era(config, def.maximum, current) == Hash(current)) return;
    if (def.obsolete != UINT32_MAX && (def.obsolete == config.start_era ||
        later_era(config, def.obsolete, config.start_era) == config.start_era)) return;

    if (def.repeat_turn_cooldown.value_or(0) > 0) {
        const Id cooldown = eras.people.AdjustForGameSpeed(*def.repeat_turn_cooldown);
        const Id earliest = Id(Hash(turn) - Hash(cooldown));
        for (auto it = moments.rbegin(); it != moments.rend(); ++it) {
            if (it->GetTurn() < earliest) break;
            if (it->GetType() == moment.GetType() &&
                it->GetActingPlayerID() == moment.GetActingPlayerID()) return;
        }
    }

    if (moment.GetCityName().empty() && moment.GetActionPlot().IsValid()) {
        if (const auto* city = cities.GetCityAt(moment.GetActionPlot())) moment.SetCityName(city->name);
    }
    const Id score = GetEraScore(moment.GetType(), moment.GetActingPlayerID());
    moment.SetEraScore(score);
    moment.SetGameData(&eras);
    const Id id = next_id;
    next_id = Id(Hash(next_id) + 1u);
    moment.SetID(id);
    moments.push_back(moment);
    game.GetSignals().moment_recorded.Emit(id, moment.GetType(), moment.GetActingPlayerID());
    if (report) report(0x4710f1a4, moment.GetID(), moment.GetType());
    if (score > 0) eras.scores.ChangeEraScore(moment.GetActingPlayerID(), score, 0);
}

// Linux XP2 RVA 0x29e1730
void Dispatcher::HandleMoment(Moment& moment) const {
    if (manager.eras.game.game_attached) manager.HandleMoment(moment);
}

// Linux XP2 RVA 0x29e1760
bool Dispatcher::HasMoment(Hash type, Id player) const {
    for (const auto& entry : manager.GetMomentList())
        if (entry.GetType() == type && (player == -1 || entry.GetActingPlayerID() == player)) return true;
    return false;
}

// Linux XP2 RVA 0x29e17e0
bool Dispatcher::HasMomentWithData(Hash type, Hash key, Id value, Id player) const {
    for (const auto& entry : manager.GetMomentList())
        if (entry.GetType() == type && (player == -1 || entry.GetActingPlayerID() == player)
            && entry.GetExtraData(key) == value) return true;
    return false;
}

// Linux XP2 RVA 0x29e1880
bool Dispatcher::HasMomentWithActionPlot(Hash type, PlotCoord plot, Id player) const {
    for (const auto& entry : manager.GetMomentList())
        if (entry.GetType() == type && (player == -1 || entry.GetActingPlayerID() == player)
            && entry.GetActionPlot().IsValid() && entry.GetActionPlot() == plot) return true;
    return false;
}

// Linux XP2 RVA 0x29e1b90
requirements::Unsubscribe Manager::SubscribeFindNewContinent() {
    return eras.game.GetSignals().find_new_continent.Subscribe(
        [this](Id player, Id continent) { OnFindNewContinent(player, continent); });
}

// Linux XP2 RVA 0x29e1c00
void Manager::OnFindNewContinent(Id player, Id continent) {
    const auto& game = eras.game;
    if (Hash(player) >= game.players.size()) return;
    const auto* actor = game.GetPlayer(player);
    if (!actor || !actor->HasFoundAnyNewContinent() || !game.game_attached) return;
    for (auto id : game.GetWasEverAliveMajors()) {
        const auto* other = game.GetPlayer(id);
        if (other && id != player && other->HasFoundContinent(continent)) return;
    }
    Moment moment(0xc05e7b33, player, PlotCoord::Default());
    moment.SetExtraData(0xc345363f, continent);
    HandleMoment(moment);
}

// Linux XP2 RVA 0x29e1d50
requirements::Unsubscribe Manager::SubscribeFindWonder() {
    return eras.game.GetSignals().find_wonder.Subscribe(
        [this](Id player, Id feature, PlotCoord where) { OnFindWonder(player, feature, where); });
}

// Linux XP2 RVA 0x29e1dc0
void Manager::OnFindWonder(Id player, Id feature, PlotCoord) {
    const auto& game = eras.game;
    if (!game.game_attached) return;
    Hash type = 0xbc50184b;
    for (auto id : game.GetWasEverAliveMajors()) {
        const auto* other = game.GetPlayer(id);
        if (other && id != player && other->GetRevealedFeature(feature)) {
            type = 0xb0ded3d6;
            break;
        }
    }
    Moment moment(type, player, PlotCoord::Default());
    moment.SetExtraData(0x536178f1, feature);
    HandleMoment(moment);
}

// Linux XP2 RVA 0x29e2260
requirements::Unsubscribe Manager::SubscribePantheonFounded() {
    return cities.terrain.builder.game.religions.pantheon_founded.Subscribe(
        [this](Id player, Id belief) { OnPantheonFounded(player, belief); });
}

// Linux XP2 RVA 0x29e22d0
void Manager::OnPantheonFounded(Id player, Id belief) {
    const auto& game = eras.game;
    if (!game.game_attached || player == -1) return;
    const auto& faith = cities.terrain.builder.game.grants.faith;
    Hash type = 0x870dcb50;
    for (auto id : game.GetAlive()) {
        if (id != player && game.GetPlayer(id) && faith.players.at(id).HasCreatedPantheon()) {
            type = 0xc8ed86d6;
            break;
        }
    }
    Moment moment(type, player, PlotCoord::Default());
    moment.SetExtraData(0xfff6ad73, belief);
    HandleMoment(moment);
}

// Linux XP2 RVA 0x29e2430
requirements::Unsubscribe Manager::SubscribePlayerGaveInfluenceToken() {
    return eras.game.GetSignals().gave_influence_token.Subscribe(
        [this](Id owner, Id target, Id, Id previous, bool levy) {
            const auto* orders = eras.game.GetSignals().envoys;
            if (!orders || !eras.game.game_attached) return;
            orders->OnHistoryToken(owner, target, previous, levy, [this](influence::EnvoyMoment data) {
                Moment moment(data.type, data.actor, PlotCoord::Default());
                moment.SetExtraData(city_state, data.city_state);
                if (data.previous != -1) moment.SetExtraData(other_player, data.previous);
                HandleMoment(moment);
            });
        });
}

// Linux XP2 RVA 0x29e2d60
requirements::Unsubscribe Manager::SubscribeUnitTriggerGoodyHut() {
    return eras.game.GetSignals().unit_trigger_goody_hut.Subscribe(
        [this](const initialization::StartingUnit* unit, Id subtype) { OnUnitTriggerGoodyHut(unit, subtype); });
}

// Linux XP2 RVA 0x29e2dd0
void Manager::OnUnitTriggerGoodyHut(const initialization::StartingUnit* unit, Id subtype) {
    if (!eras.game.game_attached || !unit || hidden_hut_subtypes.contains(subtype)) return;
    const Id player = unit->GetOwner();
    Moment moment(0x9c51164c, player, unit->GetLocation());
    // Both village handlers write the actor ID to the field normally used for era.
    moment.SetExtraData(player_era, player);
    HandleMoment(moment);
}

// Linux XP2 RVA 0x29e2f20
requirements::Unsubscribe Manager::SubscribePlotTriggerGoodyHut() {
    return eras.game.GetSignals().plot_trigger_goody_hut.Subscribe(
        [this](const village::Plot* plot, Id subtype) { OnPlotTriggerGoodyHut(plot, subtype); });
}

// Linux XP2 RVA 0x29e2f90
void Manager::OnPlotTriggerGoodyHut(const village::Plot* plot, Id subtype) {
    if (!eras.game.game_attached || !plot || hidden_hut_subtypes.contains(subtype)) return;
    Moment moment(0x9c51164c, plot->owner, plot->location);
    moment.SetExtraData(player_era, plot->owner);
    HandleMoment(moment);
}

// Linux XP2 RVA 0x29e30e0
requirements::Unsubscribe Manager::SubscribeWarDeclared() {
    return eras.game.GetSignals().war_declared.Subscribe(
        [this](Id owner, Id target, Hash type, bool joint) { OnWarDeclared(owner, target, type, joint); });
}

// Linux XP2 RVA 0x29e3150
void Manager::OnWarDeclared(Id owner, Id target, Hash type, bool) {
    const auto& game = eras.game;
    if (!game.game_attached || !game.IsMajor(owner) || !game.IsMajor(target)) return;
    switch (type) {
        case 0xfb189687: case UINT32_MAX: case 0x01f4de45:
        case 0x1d3fe969: case 0x4396d725: case 0x5064ce64: case 0x73b8c966:
            return;
    }
    Moment moment(0xfbadad05, owner, PlotCoord::Default());
    moment.SetExtraData(other_player, target);
    moment.SetExtraData(0xe902fdb8, Id(type));
    HandleMoment(moment);
}

// Linux XP2 RVA 0x29e32f0
requirements::Unsubscribe Manager::SubscribeWorldCircumnavigated() {
    return eras.game.GetSignals().world_circumnavigated.Subscribe(
        [this](Id owner, PlotCoord location) { OnWorldCircumnavigated(owner, location); });
}

// Linux XP2 RVA 0x29e3360
void Manager::OnWorldCircumnavigated(Id player, PlotCoord location) {
    const auto& game = eras.game;
    if (!game.game_attached) return;
    Hash type = 0x17cd04dd;
    for (auto id : game.GetWasEverAliveMajors()) {
        const auto* other = game.GetPlayer(id);
        if (other && id != player && other->HasCircumnavigatedWorld()) {
            type = 0x2ada545a;
            break;
        }
    }
    Moment moment(type, player, location);
    HandleMoment(moment);
}

// Linux XP2 RVA 0x29e39d0
bool ArtifactExtracted::Initialize() {
    auto& game = manager.eras.game;
    if (game.game_attached)
        manager.dispatcher_listeners.push_back(game.GetSignals().artifact_extracted.Subscribe(
            [self = *this](const initialization::StartingUnit* unit, const Map::Plot* plot, Id work) {
                self.OnSignal(unit, plot, work);
            }));
    return true;
}

// Linux XP2 RVA 0x29e3a40
void ArtifactExtracted::OnSignal(const initialization::StartingUnit* unit, const Map::Plot* plot, Id work) const {
    if (!unit || !plot || work == -1) return;
    const auto& terrain = manager.cities.terrain.builder.yields;
    const Id owner = unit->GetOwner();
    Hash type = 0x2e88a3fe;
    if (terrain.plots.at(plot->index).IsWater(terrain.defs)) {
        if (!HasMoment(0x5fcb8a95, -1)) type = 0x5fcb8a95;
        else if (!HasMoment(0x5fcb8a95, owner) && !HasMoment(0xe7e0eed9, owner)) type = 0xe7e0eed9;
    }
    Moment moment(type, owner, plot->GetLocation());
    moment.SetExtraData(0x2403a7a2, work);
    HandleMoment(moment);
}

// Linux XP2 RVA 0x29e5740
bool CongressDispatchers::InitializeVictoryPoints() {
    auto& game = manager.eras.game;
    if (game.game_attached)
        manager.dispatcher_listeners.push_back(game.GetSignals().diplomatic_vp_changed.Subscribe(
            [self = *this](Id owner, Id delta, bool resolution) {
                self.OnVictoryPoints(owner, delta, resolution);
            }));
    return true;
}

// Linux XP2 RVA 0x29e57b0
void CongressDispatchers::OnVictoryPoints(Id owner, Id delta, bool resolution) const {
    if (owner == -1 || delta <= 0 || !resolution) return;
    Moment moment(0x9e189648, owner, PlotCoord::Default());
    HandleMoment(moment);
}

// Linux XP2 RVA 0x29e5ba0
bool CongressDispatchers::InitializeEmergencies() {
    auto* emergencies = manager.emergencies;
    if (manager.eras.game.game_attached && emergencies && emergencies->events)
        manager.dispatcher_listeners.push_back(emergencies->events->ended.Subscribe(
            [self = *this](Id target, Id type, Id start) { self.OnEmergencyEnded(target, type, start); }));
    return true;
}

// Linux XP2 RVA 0x29e5c10
void CongressDispatchers::OnEmergencyEnded(Id target, Id type, Id start) const {
    const auto* emergencies = manager.emergencies;
    if (!manager.eras.game.game_attached || !emergencies) return;
    const auto* entry = emergencies->congress.emergencies.GetEmergency(target, type, start);
    if (!entry) return;
    const auto row = emergencies->definitions.find(emergencies->FindEmergencyIndex(Hash(type)));
    if (row == emergencies->definitions.end() || !row->second.hostile.value_or(false)) return;
    if (entry->IsGoalCompleted()) {
        for (auto it = entry->GetMemberPlayers(); it != entry->GetMemberPlayersEnd(); ++it) {
            Moment moment(0xf9ee0474, *it, PlotCoord::Default());
            moment.SetExtraData(0x895f2b5e, type);
            moment.SetExtraData(other_player, entry->GetTarget());
            HandleMoment(moment);
        }
    } else {
        Moment moment(0xcf65d1f0, entry->GetTarget(), PlotCoord::Default());
        moment.SetExtraData(0x895f2b5e, type);
        HandleMoment(moment);
    }
}

// Linux XP2 RVA 0x29e81a0
bool CongressDispatchers::InitializeBids() {
    auto& game = manager.eras.game;
    if (game.game_attached)
        manager.dispatcher_listeners.push_back(game.GetSignals().resolution_bid_successful.Subscribe(
            [self = *this](congress::Manager& session, const congress::Resolution& r, Id owner) {
                self.OnSuccessfulBid(session, r, owner);
            }));
    return true;
}

// Linux XP2 RVA 0x29e8210
void CongressDispatchers::OnSuccessfulBid(congress::Manager&, const congress::Resolution& r, Id owner) const {
    if (owner == -1 || HasMoment(0xb39b130d, owner)) return;
    Moment moment(0xb39b130d, owner, PlotCoord::Default());
    moment.SetExtraData(0xfbc552df, r.GetResolutionType());
    HandleMoment(moment);
}

// Linux XP2 RVA 0x29e82b0
bool CongressDispatchers::InitializeVotes() {
    auto& game = manager.eras.game;
    if (game.game_attached)
        manager.dispatcher_listeners.push_back(game.GetSignals().resolution_vote_successful.Subscribe(
            [self = *this](congress::Manager& session, const congress::Resolution& r) {
                self.OnSuccessfulVote(session, r);
            }));
    return true;
}

// Linux XP2 RVA 0x29e8320
void CongressDispatchers::OnSuccessfulVote(congress::Manager&, const congress::Resolution& r) const {
    Id voter = -1;
    for (Id id : manager.eras.game.GetWasEverAliveIDs()) {
        if (r.GetPlayerVotes(id) <= 0) continue;
        if (voter != -1) return;
        voter = id;
    }
    if (voter == -1 || HasMoment(0xbfe65695, voter)) return;
    Moment moment(0xbfe65695, voter, PlotCoord::Default());
    moment.SetExtraData(0xfbc552df, r.GetResolutionType());
    HandleMoment(moment);
}

// Linux XP2 RVA 0x29e51c0
bool EraDispatchers::InitializeCivics() {
    auto& game = manager.eras.game;
    if (game.game_attached)
        manager.dispatcher_listeners.push_back(game.GetSignals().civic_culturevated.Subscribe(
            [self = *this](Id player, Id civic) { self.OnCivicCompleted(player, civic); }));
    return true;
}

// Linux XP2 RVA 0x29e6ff0
bool EraDispatchers::InitializeTechnologies() {
    auto& game = manager.eras.game;
    if (game.game_attached)
        manager.dispatcher_listeners.push_back(game.GetSignals().tech_researched.Subscribe(
            [self = *this](Id player, Id tech) { self.OnTechCompleted(player, tech); }));
    return true;
}

namespace {
template<class Count>
void first_in_era(const Dispatcher& dispatcher, Id owner, Id index, Id era, Hash world_first,
                  Hash personal_first, Hash key, Count count) {
    auto& ages = dispatcher.manager.eras;
    auto& game = ages.game;
    const auto& config = game.config;
    if (!ages.configuration_present || Hash(era) >= config.eras.size()) return;
    const Hash type = config.eras[era].type;
    if (config.start_era == type || later_era(config, config.start_era, type) == config.start_era) return;

    bool first = true, personal = false;
    for (Id id : game.GetWasEverAlive()) {
        const auto* player = game.GetPlayer(id);
        if (!player) continue;
        const auto* stats = player->GetStats();
        if (!stats) throw std::logic_error("research moment requires player statistics");
        const Id total = count(*stats, era);
        if (id == owner) personal = total == 1;
        else if (total > 0) first = false;
    }
    if (!personal) return;
    Moment moment(first ? world_first : personal_first, owner, PlotCoord::Default());
    moment.SetExtraData(player_era, Id(type));
    moment.SetExtraData(key, index);
    dispatcher.HandleMoment(moment);
}
} // namespace

// Linux XP2 RVA 0x29e5230
void EraDispatchers::OnCivicCompleted(Id owner, Id civic) const {
    const auto& ages = manager.eras;
    if (Hash(owner) >= ages.game.players.size() || !ages.game.GetPlayer(owner) ||
        Hash(civic) >= ages.civics.definitions.size() || !ages.civics.definitions[civic].present) return;
    first_in_era(*this, owner, civic, ages.civics.definitions[civic].era, 0x7447ad7c, 0xd715f5a7, 0x76a31604,
        [&](const stats::Stats& s, Id era) { return s.GetNumCivicsCulturevatedPerEra(ages.civics, era); });
}

// Linux XP2 RVA 0x29e7060
void EraDispatchers::OnTechCompleted(Id owner, Id tech) const {
    const auto& ages = manager.eras;
    if (Hash(owner) >= ages.game.players.size() || !ages.game.GetPlayer(owner) ||
        Hash(tech) >= ages.technologies.definitions.size() || !ages.technologies.definitions[tech].present) return;
    first_in_era(*this, owner, tech, ages.technologies.definitions[tech].era, 0xfb62d79e, 0x3abaa94e, 0xf2750f18,
        [&](const stats::Stats& s, Id era) { return s.GetNumTechnologiesResearchedPerEra(ages.technologies, era); });
}

// Linux XP2 RVA 0x29e5dd0
bool EraDispatchers::InitializeEraChanges() {
    auto& game = manager.eras.game;
    if (game.game_attached)
        manager.dispatcher_listeners.push_back(game.GetSignals().game_era_changed.Subscribe(
            [self = *this](Id old, Id era) { self.OnGameEraChanged(old, era); }));
    return true;
}

// Linux XP2 RVA 0x29e5e40
void EraDispatchers::OnGameEraChanged(Id, Id era) const {
    const auto& ages = manager.eras;
    const auto& game = ages.game;
    if (!game.game_attached || !ages.configuration_present) return;
    const auto& rows = game.config.eras;
    const auto start = game.config.start_era;
    const auto it = std::ranges::find(rows, start, &initialization::Era::type);
    const Id index = start < rows.size() ? Id(start) : it == rows.end() ? -1 : Id(it - rows.begin());
    if (index == era) return;
    for (Id owner : game.GetAliveMajorIDs()) {
        const Hash type = ages.HasHeroicGoldenAge(owner) ? 0x2dd14aa9 :
                          ages.HasGoldenAge(owner) ? 0xad90e893 :
                          ages.HasDarkAge(owner) ? 0xd63056d1 : 0x4c7db4e5;
        Moment moment(type, owner, PlotCoord::Default());
        moment.SetExtraData(player_era, era);
        HandleMoment(moment);
    }
}

// Linux XP2 RVA 0x29e5f90
bool EraDispatchers::InitializeGovernment() {
    tiers = {initialization::MakeHash("Tier1"), initialization::MakeHash("Tier2"),
             initialization::MakeHash("Tier3"), initialization::MakeHash("Tier4")};
    auto& game = manager.eras.game;
    if (game.game_attached)
        manager.dispatcher_listeners.push_back(game.GetSignals().government_enacted.Subscribe(
            [self = *this](Id player, Id government) { self.OnGovernmentEnacted(player, government); }));
    return true;
}

// Linux XP2 RVA 0x29ea130
void EraDispatchers::OnGovernmentEnacted(Id owner, Id government) const {
    const auto& game = manager.eras.game;
    const auto& policies = manager.cities.terrain.builder.game.grants.policies;
    const auto index = policies.GetGovernmentIndex(Hash(government));
    if (Hash(owner) >= game.players.size() || !game.GetPlayer(owner) || Hash(index) >= policies.governments.size()) return;
    const auto tier = policies.governments[index].tier;
    if (Hash(tier) >= manager.government_tier_hashes.size()) return;
    const auto it = std::ranges::find(tiers, manager.government_tier_hashes[tier]);
    if (it == tiers.end()) return;
    constexpr Hash first[]{0x8f4b40ce, 0xa683f43c, 0x08eb65ad, 0xf5129dd8};
    constexpr Hash later[]{0x69d266b8, 0x583a7c25, 0xfe4d7791, 0x3bea491f};
    const auto position = it - tiers.begin();
    Hash type = first[position];
    if (HasMoment(type, -1)) {
        if (HasMoment(type, owner) || HasMoment(later[position], owner)) return;
        type = later[position];
    }
    Moment moment(type, owner, PlotCoord::Default());
    moment.SetExtraData(0xad622ff5, government);
    HandleMoment(moment);
}

// Linux XP2 RVA 0x29e2990
requirements::Unsubscribe Manager::SubscribePlayersMet() {
    return eras.game.GetSignals().players_met.Subscribe(
        [this](Id first, Id second) { OnPlayersMet(first, second); });
}

// Linux XP2 RVA 0x29e2a00
void Manager::OnPlayersMet(Id first, Id second) {
    auto& game = eras.game;
    if (game.config.IsWorldBuilderEditor() || world_builder_generating || !game.game_attached ||
        !game.IsMajor(first) || !game.IsMajor(second)) return;

    const auto& relations = diplomacy.relations;
    bool first_all = false, second_all = false, other_all = false;
    for (Id player : game.GetAliveMajors()) {
        if (!game.GetPlayer(player)) continue;
        const auto met = [&](Id other) {
            return other == player || relations.player(player).HasMet(other, relations);
        };
        if (!std::ranges::all_of(game.GetAliveMajorIDs(), met)) continue;
        if (player == first) first_all = true;
        else if (player == second) second_all = true;
        else other_all = true;
    }
    // Both actors can receive the world first on the same contact.
    const auto record = [&](Id actor, Id other, bool all) {
        const Hash type = !all ? 0x30a05382 : other_all ? 0x3cf13636 : 0xca271f14;
        Moment moment(type, actor, PlotCoord::Default());
        moment.SetExtraData(other_player, other);
        HandleMoment(moment);
    };
    record(first, second, first_all);
    record(second, first, second_all);
}

// Linux XP2 RVA 0x29e1f50
requirements::Unsubscribe Manager::SubscribeImprovementDestroyedByUnit() {
    return eras.game.GetSignals().improvement_destroyed_by_unit.Subscribe(
        [this](Id type, const initialization::StartingUnit* unit) { OnImprovementDestroyedByUnit(type, unit); });
}

// Linux XP2 RVA 0x29e84f0
void Manager::VisitCampNeighbor(const Map::Plot* plot, Id owner, NotificationTarget& result) const {
    if (!plot) return;
    const auto& rules = cities.terrain.builder.yields;
    const auto& tile = rules.plots.at(plot->index);
    if (tile.IsCity(rules.defs) && tile.GetOwner() == owner && result.IsInvalid())
        result = teleport_operations::GetOwningCity(tile);
}

// Linux XP2 RVA 0x29e1fc0
void Manager::OnImprovementDestroyedByUnit(Id type, const initialization::StartingUnit* unit) {
    auto& game = eras.game;
    if (!game.game_attached) return;
    const auto& improvements = cities.terrain.builder.definitions;
    if (Hash(type) >= improvements.size() || !improvements[type].IsBarbarianCamp() || !unit) return;
    const Id owner = unit->GetOwner();
    if (Hash(owner) >= game.players.size()) return;
    const auto* player = game.GetPlayer(owner);
    if (!player) return;
    NotificationTarget nearby;
    if (game.map) game.map->IterateNeighbors(unit->GetLocation(), 6,
        [&](const Map::Plot* plot) { VisitCampNeighbor(plot, owner, nearby); });
    Moment moment(nearby.IsValid() ? 0xcc33031a : 0xe1a9060b, owner, unit->GetLocation());
    moment.SetExtraData(player_era, player->GetEra());
    if (nearby.IsValid()) {
        if (const auto* city = cities.GetCity(nearby.owner, nearby.id)) moment.SetCityName(city->name);
    }
    HandleMoment(moment);
}

// Linux XP2 RVA 0x29e2730
requirements::Unsubscribe Manager::SubscribePlayerLevyMilitary() {
    return eras.game.GetSignals().player_levy_military.Subscribe(
        [this](Id owner, Id target) { OnPlayerLevyMilitary(owner, target); });
}

// Linux XP2 RVA 0x29e8620
void Manager::VisitLevyNeighbor(const Map::Plot* plot, Id owner, Id& result) const {
    if (!plot) return;
    const auto& rules = cities.terrain.builder.yields;
    const auto& tile = rules.plots.at(plot->index);
    if (tile.IsCity(rules.defs) && diplomacy.IsAtWarWith(owner, tile.GetOwner()) &&
        eras.game.IsMajor(tile.GetOwner())) result = tile.GetOwner();
}

// Linux XP2 RVA 0x29e27a0
void Manager::OnPlayerLevyMilitary(Id owner, Id target) {
    auto& game = eras.game;
    if (!game.game_attached || owner == -1 || target == -1) return;
    const auto* city = capital ? capital(target) : nullptr;
    if (!capital) {
        const auto& players = cities.terrain.builder.game.players;
        if (const auto it = players.find(target); it != players.end()) {
            for (const auto& [key, record] : it->second.cities) {
                if (!record.IsCapital()) continue;
                city = &record;
                break;
            }
        }
    }
    if (!city || !game.map) return;
    Id enemy = -1;
    game.map->IterateNeighbors(city->GetLocation(), 6,
        [&](const Map::Plot* plot) { VisitLevyNeighbor(plot, owner, enemy); });
    Moment moment(enemy == -1 ? 0x607c613f : 0x34484989, owner, city->GetLocation());
    moment.SetExtraData(city_state, target);
    if (enemy != -1) moment.SetExtraData(other_player, enemy);
    HandleMoment(moment);
}

// Linux XP2 RVA 0x29e3ce0
bool BuildingConstructedMomentDispatcher::Initialize() {
    auto& game = manager.eras.game;
    auto& signals = game.GetSignals();
    const auto& districts = manager.cities.terrain.builder.yields.defs.districts;
    constexpr const char* buildings[] = {"BUILDING_AIRPORT", "BUILDING_MILITARY_ACADEMY",
                                        "BUILDING_STADIUM", "BUILDING_AQUATICS_CENTER"};
    constexpr const char* names[] = {"DISTRICT_AERODROME", "DISTRICT_ENCAMPMENT",
        "DISTRICT_ENTERTAINMENT_COMPLEX", "DISTRICT_WATER_ENTERTAINMENT_COMPLEX"};
    for (std::size_t i = 0; i < pairs.size(); ++i) {
        const auto hash = initialization::MakeHash(buildings[i]);
        const auto row = std::ranges::find_if(signals.buildings,
            [hash](const auto& def) { return def.rules.type_hash == hash; });
        pairs[i].building = row == signals.buildings.end() ? -1 : Id(row - signals.buildings.begin());
    }
    for (std::size_t i = 0; i < pairs.size(); ++i) {
        const auto row = std::ranges::find(districts, initialization::MakeHash(names[i]),
                                            &plot_yield::District::hash);
        pairs[i].district = row == districts.end() ? -1 : Id(row - districts.begin());
    }
    if (game.game_attached)
        manager.dispatcher_listeners.push_back(signals.building_constructed.Subscribe(
            [dispatcher = *this](const found_city::Record* city, Id type, Id plot, bool built) {
                dispatcher.OnBuildingConstructed(city, type, plot, built);
            }));
    return true;
}

// Linux XP2 RVA 0x29e87d0
void BuildingConstructedMomentDispatcher::OnBuildingConstructed(
    const found_city::Record* city, Id building, Id plot, bool constructed) const {
    auto& game = manager.eras.game;
    if (!game.game_attached || !city || !game.map) return;
    const auto& signals = game.GetSignals();
    if (Hash(building) >= signals.buildings.size() || !constructed) return;
    const auto& def = signals.buildings[building];
    const Id owner = city->GetOwner();
    const auto location = [&] {
        const auto* tile = game.map->GetPlot(plot);
        return tile ? tile->GetLocation() : PlotCoord::Default();
    };
    if (def.rules.wonder) {
        const Id era = signals.GetEraOfPrereqs(building, game.config);
        const bool current = era != -1 && great_people::GetMaxEra(
            game.config.eras, manager.eras.GetCurrentEra(), era) == era;
        Moment moment(current ? 0xd26a4edd : 0xd455d571, owner, city->GetLocation());
        moment.SetExtraData(building_type, building);
        HandleMoment(moment);
    }
    if (def.trait != -1) {
        const auto& traits = manager.traits.at(owner);
        const auto contains = [&](auto rows) { return std::ranges::find(rows, def.trait) != rows.end(); };
        if (traits.civilization && traits.leader &&
            (contains(*traits.civilization) || contains(*traits.leader)) &&
            !HasMomentWithData(0x79fff832, building_type, building, owner)) {
            Moment moment(0x79fff832, owner, location());
            moment.SetExtraData(building_type, building);
            HandleMoment(moment);
        }
    }
    constexpr Hash types[] = {0x9376f9e6, 0x64f5cebf, 0xe749e024, 0xb7bfa65c};
    const auto& defs = manager.cities.terrain.builder.yields.defs;
    for (std::size_t i = 0; i < pairs.size(); ++i) {
        if (!city->plot_state.HasDistrict(defs, pairs[i].district, true, true)) continue;
        if (!manager.same_or_replacement) throw std::logic_error("missing building replacement rules");
        if (!manager.same_or_replacement(signals.buildings, building, pairs[i].building)) continue;
        if (!HasMoment(types[i], owner)) {
            Moment moment(types[i], owner, location());
            moment.SetExtraData(building_type, building);
            moment.SetCityName(city->name);
            HandleMoment(moment);
        }
        break;
    }
}

} // namespace c6::history

#if 0 // XP2 scaffold
// GameCore::Game::History::ArtifactExtracted
// XP2 pending 0x29eeed0
c6::history::ArtifactExtracted::ArtifactExtracted() {
    /* XP2 assembly
    0x29eeed0: push   rbx
    0x29eeed1: mov    rbx,rdi
    0x29eeed4: call   1f5ca10 <GameCore::Game::History::IHistoricMomentDispatcher::IHistoricMomentDispatcher()@plt>
    0x29eeed9: mov    rax,QWORD PTR [rip+0x1128da8]        # 3b17c88 <vtable for GameCore::Game::History::ArtifactExtracted+0x47830>
    0x29eeee0: add    rax,0x10
    0x29eeee4: mov    QWORD PTR [rbx],rax
    0x29eeee7: pop    rbx
    0x29eeee8: ret
    */
    throw "TODO: reconstruct 0x29eeed0";
}
// XP2 pending 0x29ed570
c6::history::ArtifactExtracted::~ArtifactExtracted() {
    /* XP2 assembly
    0x29ed570: push   rbx
    0x29ed571: mov    rbx,rdi
    0x29ed574: call   1e5dd20 <GameCore::Game::History::IHistoricMomentDispatcher::~IHistoricMomentDispatcher()@plt>
    0x29ed579: mov    rdi,rbx
    0x29ed57c: pop    rbx
    0x29ed57d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x29ed570";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::History::BuildingConstructedMomentDispatcher
// XP2 pending 0x29ef690
c6::history::BuildingConstructedMomentDispatcher::BuildingConstructedMomentDispatcher() {
    /* XP2 assembly
    0x29ef690: push   rbx
    0x29ef691: mov    rbx,rdi
    0x29ef694: call   1f5ca10 <GameCore::Game::History::IHistoricMomentDispatcher::IHistoricMomentDispatcher()@plt>
    0x29ef699: mov    rax,QWORD PTR [rip+0x112b138]        # 3b1a7d8 <vtable for GameCore::Game::History::BuildingConstructedMomentDispatcher+0x4a2e0>
    0x29ef6a0: add    rax,0x10
    0x29ef6a4: mov    QWORD PTR [rbx],rax
    0x29ef6a7: pop    rbx
    0x29ef6a8: ret
    */
    throw "TODO: reconstruct 0x29ef690";
}
// XP2 pending 0x29ed5b0
c6::history::BuildingConstructedMomentDispatcher::~BuildingConstructedMomentDispatcher() {
    /* XP2 assembly
    0x29ed5b0: push   rbx
    0x29ed5b1: mov    rbx,rdi
    0x29ed5b4: call   1e5dd20 <GameCore::Game::History::IHistoricMomentDispatcher::~IHistoricMomentDispatcher()@plt>
    0x29ed5b9: mov    rdi,rbx
    0x29ed5bc: pop    rbx
    0x29ed5bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x29ed5b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::History::CivicCompletedMomentDispatcher
// XP2 pending 0x29f0a20
c6::history::EraDispatchers::EraDispatchers() {
    /* XP2 assembly
    0x29f0a20: push   rbx
    0x29f0a21: mov    rbx,rdi
    0x29f0a24: call   1f5ca10 <GameCore::Game::History::IHistoricMomentDispatcher::IHistoricMomentDispatcher()@plt>
    0x29f0a29: mov    rax,QWORD PTR [rip+0x112dbc0]        # 3b1e5f0 <vtable for GameCore::Game::History::CivicCompletedMomentDispatcher+0x4df18>
    0x29f0a30: add    rax,0x10
    0x29f0a34: mov    QWORD PTR [rbx],rax
    0x29f0a37: pop    rbx
    0x29f0a38: ret
    */
    throw "TODO: reconstruct 0x29f0a20";
}
// XP2 pending 0x29ed670
c6::history::EraDispatchers::~EraDispatchers() {
    /* XP2 assembly
    0x29ed670: push   rbx
    0x29ed671: mov    rbx,rdi
    0x29ed674: call   1e5dd20 <GameCore::Game::History::IHistoricMomentDispatcher::~IHistoricMomentDispatcher()@plt>
    0x29ed679: mov    rdi,rbx
    0x29ed67c: pop    rbx
    0x29ed67d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x29ed670";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::History::DiplomaticVPChanged
// XP2 pending 0x29f11a0
c6::history::CongressDispatchers::CongressDispatchers() {
    /* XP2 assembly
    0x29f11a0: push   rbx
    0x29f11a1: mov    rbx,rdi
    0x29f11a4: call   1f5ca10 <GameCore::Game::History::IHistoricMomentDispatcher::IHistoricMomentDispatcher()@plt>
    0x29f11a9: mov    rax,QWORD PTR [rip+0x11165c8]        # 3b07778 <vtable for GameCore::Game::History::DiplomaticVPChanged+0x36fb0>
    0x29f11b0: add    rax,0x10
    0x29f11b4: mov    QWORD PTR [rbx],rax
    0x29f11b7: pop    rbx
    0x29f11b8: ret
    */
    throw "TODO: reconstruct 0x29f11a0";
}
// XP2 pending 0x29ed6d0
c6::history::CongressDispatchers::~CongressDispatchers() {
    /* XP2 assembly
    0x29ed6d0: push   rbx
    0x29ed6d1: mov    rbx,rdi
    0x29ed6d4: call   1e5dd20 <GameCore::Game::History::IHistoricMomentDispatcher::~IHistoricMomentDispatcher()@plt>
    0x29ed6d9: mov    rdi,rbx
    0x29ed6dc: pop    rbx
    0x29ed6dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x29ed6d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::History::EmergencyEndedMomentDispatcher
// XP2 pending 0x29f18d0
c6::history::CongressDispatchers::CongressDispatchers() {
    /* XP2 assembly
    0x29f18d0: push   rbx
    0x29f18d1: mov    rbx,rdi
    0x29f18d4: call   1f5ca10 <GameCore::Game::History::IHistoricMomentDispatcher::IHistoricMomentDispatcher()@plt>
    0x29f18d9: mov    rax,QWORD PTR [rip+0x111fed0]        # 3b117b0 <vtable for GameCore::Game::History::EmergencyEndedMomentDispatcher+0x40ef8>
    0x29f18e0: add    rax,0x10
    0x29f18e4: mov    QWORD PTR [rbx],rax
    0x29f18e7: pop    rbx
    0x29f18e8: ret
    */
    throw "TODO: reconstruct 0x29f18d0";
}
// XP2 pending 0x29ed730
c6::history::CongressDispatchers::~CongressDispatchers() {
    /* XP2 assembly
    0x29ed730: push   rbx
    0x29ed731: mov    rbx,rdi
    0x29ed734: call   1e5dd20 <GameCore::Game::History::IHistoricMomentDispatcher::~IHistoricMomentDispatcher()@plt>
    0x29ed739: mov    rdi,rbx
    0x29ed73c: pop    rbx
    0x29ed73d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x29ed730";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::History::GameEraChangedMomentDispatcher
// XP2 pending 0x29f1b40
c6::history::EraDispatchers::EraDispatchers() {
    /* XP2 assembly
    0x29f1b40: push   rbx
    0x29f1b41: mov    rbx,rdi
    0x29f1b44: call   1f5ca10 <GameCore::Game::History::IHistoricMomentDispatcher::IHistoricMomentDispatcher()@plt>
    0x29f1b49: mov    rax,QWORD PTR [rip+0x112e4d8]        # 3b20028 <vtable for GameCore::Game::History::GameEraChangedMomentDispatcher+0x4f720>
    0x29f1b50: add    rax,0x10
    0x29f1b54: mov    QWORD PTR [rbx],rax
    0x29f1b57: pop    rbx
    0x29f1b58: ret
    */
    throw "TODO: reconstruct 0x29f1b40";
}
// XP2 pending 0x29ed750
c6::history::EraDispatchers::~EraDispatchers() {
    /* XP2 assembly
    0x29ed750: push   rbx
    0x29ed751: mov    rbx,rdi
    0x29ed754: call   1e5dd20 <GameCore::Game::History::IHistoricMomentDispatcher::~IHistoricMomentDispatcher()@plt>
    0x29ed759: mov    rdi,rbx
    0x29ed75c: pop    rbx
    0x29ed75d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x29ed750";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::History::GovernmentEnactedMomentDispatcher
// XP2 pending 0x29f1db0
c6::history::EraDispatchers::EraDispatchers() {
    /* XP2 assembly
    0x29f1db0: push   rbx
    0x29f1db1: mov    rbx,rdi
    0x29f1db4: call   1f5ca10 <GameCore::Game::History::IHistoricMomentDispatcher::IHistoricMomentDispatcher()@plt>
    0x29f1db9: mov    rax,QWORD PTR [rip+0x112c230]        # 3b1dff0 <vtable for GameCore::Game::History::GovernmentEnactedMomentDispatcher+0x4d698>
    0x29f1dc0: add    rax,0x10
    0x29f1dc4: mov    QWORD PTR [rbx],rax
    0x29f1dc7: pop    rbx
    0x29f1dc8: ret
    */
    throw "TODO: reconstruct 0x29f1db0";
}
// XP2 pending 0x29ed770
c6::history::EraDispatchers::~EraDispatchers() {
    /* XP2 assembly
    0x29ed770: push   rbx
    0x29ed771: mov    rbx,rdi
    0x29ed774: call   1e5dd20 <GameCore::Game::History::IHistoricMomentDispatcher::~IHistoricMomentDispatcher()@plt>
    0x29ed779: mov    rdi,rbx
    0x29ed77c: pop    rbx
    0x29ed77d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x29ed770";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::History::IHistoricMomentDispatcher
// XP2 pending 0x29ee6a0
c6::history::Dispatcher::Dispatcher() {
    /* XP2 assembly
    0x29ee6a0: mov    rax,QWORD PTR [rip+0x1128d69]        # 3b17410 <vtable for GameCore::Game::History::IHistoricMomentDispatcher+0x45d68>
    0x29ee6a7: add    rax,0x10
    0x29ee6ab: mov    QWORD PTR [rdi],rax
    0x29ee6ae: xorps  xmm0,xmm0
    0x29ee6b1: movups XMMWORD PTR [rdi+0x8],xmm0
    0x29ee6b5: mov    QWORD PTR [rdi+0x18],0x0
    0x29ee6bd: ret
    */
    throw "TODO: reconstruct 0x29ee6a0";
}
// XP2 pending 0x29ed790
c6::history::Dispatcher::~Dispatcher() {
    /* XP2 assembly
    0x29ed790: mov    rax,QWORD PTR [rip+0x1129c79]        # 3b17410 <vtable for GameCore::Game::History::IHistoricMomentDispatcher+0x45d68>
    0x29ed797: add    rax,0x10
    0x29ed79b: mov    QWORD PTR [rdi],rax
    0x29ed79e: add    rdi,0x8
    0x29ed7a2: jmp    1f986f0 <std::__1::__vector_base<GameCore::Message::Handle, std::__1::allocator<GameCore::Message::Handle> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x29ed790";
}
// XP2 pending 0x29eda10
c6::history::Dispatcher::~Dispatcher() {
    /* XP2 assembly
    0x29eda10: ud2
    */
    throw "TODO: reconstruct 0x29eda10";
}
// XP2 pending 0x29ed4f0
void c6::history::Dispatcher::Shutdown() {
    /* XP2 assembly
    0x29ed4f0: push   r14
    0x29ed4f2: push   rbx
    0x29ed4f3: push   rax
    0x29ed4f4: mov    rbx,QWORD PTR [rdi+0x8]
    0x29ed4f8: mov    r14,QWORD PTR [rdi+0x10]
    0x29ed4fc: cmp    rbx,r14
    0x29ed4ff: je     29ed521
    0x29ed501: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x29ed510: mov    rdi,rbx
    0x29ed513: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x29ed518: add    rbx,0x10
    0x29ed51c: cmp    r14,rbx
    0x29ed51f: jne    29ed510
    0x29ed521: add    rsp,0x8
    0x29ed525: pop    rbx
    0x29ed526: pop    r14
    0x29ed528: ret
    */
    throw "TODO: reconstruct 0x29ed4f0";
}
// XP2 pending 0x29eb750
void c6::history::Dispatcher::Listen<GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::Unit::Instance *, GameCore::HeroClassTypes)> >(GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (GameCore::Unit::Instance *, GameCore::HeroClassTypes)> slot) {
    /* XP2 assembly
    0x29eb750: push   r15
    0x29eb752: push   r14
    0x29eb754: push   rbx
    0x29eb755: sub    rsp,0x40
    0x29eb759: mov    r14,rsi
    0x29eb75c: mov    rbx,rdi
    0x29eb75f: lea    r15,[rsp+0x10]
    0x29eb764: mov    rdi,r15
    0x29eb767: mov    rsi,rdx
    0x29eb76a: call   1fab5c0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::HeroClassTypes)>::function(std::__1::function<void (GameCore::Unit::Instance*, GameCore::HeroClassTypes)> const&)@plt>
    0x29eb76f: mov    rdi,rsp
    0x29eb772: mov    rsi,r14
    0x29eb775: mov    rdx,r15
    0x29eb778: call   1e893f0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Unit::Instance*, GameCore::HeroClassTypes)>)@plt>
    0x29eb77d: lea    rdi,[rsp+0x10]
    0x29eb782: call   1ef71b0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::HeroClassTypes)>::~function()@plt>
    0x29eb787: mov    rdi,QWORD PTR [rbx+0x10]
    0x29eb78b: cmp    rdi,QWORD PTR [rbx+0x18]
    0x29eb78f: jae    29eb7a0
    0x29eb791: mov    rsi,rsp
    0x29eb794: call   1f90bf0 <GameCore::Message::Handle::Handle(GameCore::Message::Handle&&)@plt>
    0x29eb799: add    QWORD PTR [rbx+0x10],0x10
    0x29eb79e: jmp    29eb7af
    0x29eb7a0: add    rbx,0x8
    0x29eb7a4: mov    rsi,rsp
    0x29eb7a7: mov    rdi,rbx
    0x29eb7aa: call   1e81d70 <void std::__1::vector<GameCore::Message::Handle, std::__1::allocator<GameCore::Message::Handle> >::__emplace_back_slow_path<GameCore::Message::Handle>(GameCore::Message::Handle&&)@plt>
    0x29eb7af: mov    rdi,rsp
    0x29eb7b2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29eb7b7: add    rsp,0x40
    0x29eb7bb: pop    rbx
    0x29eb7bc: pop    r14
    0x29eb7be: pop    r15
    0x29eb7c0: ret
    0x29eb7c1: mov    rbx,rax
    0x29eb7c4: mov    rdi,rsp
    0x29eb7c7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29eb7cc: mov    rdi,rbx
    0x29eb7cf: call   1f76d40 <_Unwind_Resume@plt>
    0x29eb7d4: mov    rbx,rax
    0x29eb7d7: lea    rdi,[rsp+0x10]
    0x29eb7dc: call   1ef71b0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::HeroClassTypes)>::~function()@plt>
    0x29eb7e1: mov    rdi,rbx
    0x29eb7e4: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29eb750";
}
// XP2 pending 0x29eb890
void c6::history::Dispatcher::Listen<GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::PlayerTypes, GameCore::ResourceTypes)> >(GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (GameCore::PlayerTypes, GameCore::ResourceTypes)> slot) {
    /* XP2 assembly
    0x29eb890: push   r15
    0x29eb892: push   r14
    0x29eb894: push   rbx
    0x29eb895: sub    rsp,0x40
    0x29eb899: mov    r14,rsi
    0x29eb89c: mov    rbx,rdi
    0x29eb89f: lea    r15,[rsp+0x10]
    0x29eb8a4: mov    rdi,r15
    0x29eb8a7: mov    rsi,rdx
    0x29eb8aa: call   1f60830 <std::__1::function<void (GameCore::PlayerTypes, GameCore::ResourceTypes)>::function(std::__1::function<void (GameCore::PlayerTypes, GameCore::ResourceTypes)> const&)@plt>
    0x29eb8af: mov    rdi,rsp
    0x29eb8b2: mov    rsi,r14
    0x29eb8b5: mov    rdx,r15
    0x29eb8b8: call   1e48c70 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes, GameCore::ResourceTypes)>)@plt>
    0x29eb8bd: lea    rdi,[rsp+0x10]
    0x29eb8c2: call   1f01490 <std::__1::function<void (GameCore::PlayerTypes, GameCore::ResourceTypes)>::~function()@plt>
    0x29eb8c7: mov    rdi,QWORD PTR [rbx+0x10]
    0x29eb8cb: cmp    rdi,QWORD PTR [rbx+0x18]
    0x29eb8cf: jae    29eb8e0
    0x29eb8d1: mov    rsi,rsp
    0x29eb8d4: call   1f90bf0 <GameCore::Message::Handle::Handle(GameCore::Message::Handle&&)@plt>
    0x29eb8d9: add    QWORD PTR [rbx+0x10],0x10
    0x29eb8de: jmp    29eb8ef
    0x29eb8e0: add    rbx,0x8
    0x29eb8e4: mov    rsi,rsp
    0x29eb8e7: mov    rdi,rbx
    0x29eb8ea: call   1e81d70 <void std::__1::vector<GameCore::Message::Handle, std::__1::allocator<GameCore::Message::Handle> >::__emplace_back_slow_path<GameCore::Message::Handle>(GameCore::Message::Handle&&)@plt>
    0x29eb8ef: mov    rdi,rsp
    0x29eb8f2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29eb8f7: add    rsp,0x40
    0x29eb8fb: pop    rbx
    0x29eb8fc: pop    r14
    0x29eb8fe: pop    r15
    0x29eb900: ret
    0x29eb901: mov    rbx,rax
    0x29eb904: mov    rdi,rsp
    0x29eb907: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29eb90c: mov    rdi,rbx
    0x29eb90f: call   1f76d40 <_Unwind_Resume@plt>
    0x29eb914: mov    rbx,rax
    0x29eb917: lea    rdi,[rsp+0x10]
    0x29eb91c: call   1f01490 <std::__1::function<void (GameCore::PlayerTypes, GameCore::ResourceTypes)>::~function()@plt>
    0x29eb921: mov    rdi,rbx
    0x29eb924: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29eb890";
}
// XP2 pending 0x29eb980
void c6::history::Dispatcher::Listen<GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (const GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes)> >(GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (const GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes)> slot) {
    /* XP2 assembly
    0x29eb980: push   r15
    0x29eb982: push   r14
    0x29eb984: push   rbx
    0x29eb985: sub    rsp,0x70
    0x29eb989: mov    r14,rsi
    0x29eb98c: mov    rbx,rdi
    0x29eb98f: lea    r15,[rsp+0x40]
    0x29eb994: mov    rdi,r15
    0x29eb997: mov    rsi,rdx
    0x29eb99a: call   1ea27f0 <std::__1::function<void (GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const*, GameCore::GreatWorkTypes)>::function(std::__1::function<void (GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const*, GameCore::GreatWorkTypes)> const&)@plt>
    0x29eb99f: lea    rdi,[rsp+0x10]
    0x29eb9a4: mov    rsi,r15
    0x29eb9a7: call   1e0e0a0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance*, GameCore::GreatWorkTypes)>::function<std::__1::function<void (GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const*, GameCore::GreatWorkTypes)>, void>(std::__1::function<void (GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const*, GameCore::GreatWorkTypes)>)@plt>
    0x29eb9ac: mov    rdi,rsp
    0x29eb9af: lea    rdx,[rsp+0x10]
    0x29eb9b4: mov    rsi,r14
    0x29eb9b7: call   1ec18e0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance*, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance*, GameCore::GreatWorkTypes)>)@plt>
    0x29eb9bc: lea    rdi,[rsp+0x10]
    0x29eb9c1: call   1f65070 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance*, GameCore::GreatWorkTypes)>::~function()@plt>
    0x29eb9c6: lea    rdi,[rsp+0x40]
    0x29eb9cb: call   1f03040 <std::__1::function<void (GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const*, GameCore::GreatWorkTypes)>::~function()@plt>
    0x29eb9d0: mov    rdi,QWORD PTR [rbx+0x10]
    0x29eb9d4: cmp    rdi,QWORD PTR [rbx+0x18]
    0x29eb9d8: jae    29eb9e9
    0x29eb9da: mov    rsi,rsp
    0x29eb9dd: call   1f90bf0 <GameCore::Message::Handle::Handle(GameCore::Message::Handle&&)@plt>
    0x29eb9e2: add    QWORD PTR [rbx+0x10],0x10
    0x29eb9e7: jmp    29eb9f8
    0x29eb9e9: add    rbx,0x8
    0x29eb9ed: mov    rsi,rsp
    0x29eb9f0: mov    rdi,rbx
    0x29eb9f3: call   1e81d70 <void std::__1::vector<GameCore::Message::Handle, std::__1::allocator<GameCore::Message::Handle> >::__emplace_back_slow_path<GameCore::Message::Handle>(GameCore::Message::Handle&&)@plt>
    0x29eb9f8: mov    rdi,rsp
    0x29eb9fb: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29eba00: add    rsp,0x70
    0x29eba04: pop    rbx
    0x29eba05: pop    r14
    0x29eba07: pop    r15
    0x29eba09: ret
    0x29eba0a: mov    rbx,rax
    0x29eba0d: mov    rdi,rsp
    0x29eba10: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29eba15: mov    rdi,rbx
    0x29eba18: call   1f76d40 <_Unwind_Resume@plt>
    0x29eba1d: mov    rbx,rax
    0x29eba20: lea    rdi,[rsp+0x10]
    0x29eba25: call   1f65070 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::Map::Plot::Instance*, GameCore::GreatWorkTypes)>::~function()@plt>
    0x29eba2a: jmp    29eba2f
    0x29eba2c: mov    rbx,rax
    0x29eba2f: lea    rdi,[rsp+0x40]
    0x29eba34: call   1f03040 <std::__1::function<void (GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const*, GameCore::GreatWorkTypes)>::~function()@plt>
    0x29eba39: mov    rdi,rbx
    0x29eba3c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29eb980";
}
// XP2 pending 0x29ebac0
void c6::history::Dispatcher::Listen<GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes)> >(GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes)> slot) {
    /* XP2 assembly
    0x29ebac0: push   r15
    0x29ebac2: push   r14
    0x29ebac4: push   rbx
    0x29ebac5: sub    rsp,0x40
    0x29ebac9: mov    r14,rsi
    0x29ebacc: mov    rbx,rdi
    0x29ebacf: lea    r15,[rsp+0x10]
    0x29ebad4: mov    rdi,r15
    0x29ebad7: mov    rsi,rdx
    0x29ebada: call   1dff4d0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes)>::function(std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes)> const&)@plt>
    0x29ebadf: mov    rdi,rsp
    0x29ebae2: mov    rsi,r14
    0x29ebae5: mov    rdx,r15
    0x29ebae8: call   1f6e260 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes)>)@plt>
    0x29ebaed: lea    rdi,[rsp+0x10]
    0x29ebaf2: call   1e010c0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes)>::~function()@plt>
    0x29ebaf7: mov    rdi,QWORD PTR [rbx+0x10]
    0x29ebafb: cmp    rdi,QWORD PTR [rbx+0x18]
    0x29ebaff: jae    29ebb10
    0x29ebb01: mov    rsi,rsp
    0x29ebb04: call   1f90bf0 <GameCore::Message::Handle::Handle(GameCore::Message::Handle&&)@plt>
    0x29ebb09: add    QWORD PTR [rbx+0x10],0x10
    0x29ebb0e: jmp    29ebb1f
    0x29ebb10: add    rbx,0x8
    0x29ebb14: mov    rsi,rsp
    0x29ebb17: mov    rdi,rbx
    0x29ebb1a: call   1e81d70 <void std::__1::vector<GameCore::Message::Handle, std::__1::allocator<GameCore::Message::Handle> >::__emplace_back_slow_path<GameCore::Message::Handle>(GameCore::Message::Handle&&)@plt>
    0x29ebb1f: mov    rdi,rsp
    0x29ebb22: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ebb27: add    rsp,0x40
    0x29ebb2b: pop    rbx
    0x29ebb2c: pop    r14
    0x29ebb2e: pop    r15
    0x29ebb30: ret
    0x29ebb31: mov    rbx,rax
    0x29ebb34: mov    rdi,rsp
    0x29ebb37: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ebb3c: mov    rdi,rbx
    0x29ebb3f: call   1f76d40 <_Unwind_Resume@plt>
    0x29ebb44: mov    rbx,rax
    0x29ebb47: lea    rdi,[rsp+0x10]
    0x29ebb4c: call   1e010c0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes)>::~function()@plt>
    0x29ebb51: mov    rdi,rbx
    0x29ebb54: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29ebac0";
}
// XP2 pending 0x29ebbe0
void c6::history::Dispatcher::Listen<GameCore::Message::Signal<void (GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (const GameCore::City::Instance *, bool)> >(GameCore::Message::Signal<void (GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (const GameCore::City::Instance *, bool)> slot) {
    /* XP2 assembly
    0x29ebbe0: push   r15
    0x29ebbe2: push   r14
    0x29ebbe4: push   rbx
    0x29ebbe5: sub    rsp,0x70
    0x29ebbe9: mov    r14,rsi
    0x29ebbec: mov    rbx,rdi
    0x29ebbef: lea    r15,[rsp+0x40]
    0x29ebbf4: mov    rdi,r15
    0x29ebbf7: mov    rsi,rdx
    0x29ebbfa: call   1edfaa0 <std::__1::function<void (GameCore::City::Instance const*, bool)>::function(std::__1::function<void (GameCore::City::Instance const*, bool)> const&)@plt>
    0x29ebbff: lea    rdi,[rsp+0x10]
    0x29ebc04: mov    rsi,r15
    0x29ebc07: call   1f00e70 <std::__1::function<void (GameCore::City::Instance*, bool)>::function<std::__1::function<void (GameCore::City::Instance const*, bool)>, void>(std::__1::function<void (GameCore::City::Instance const*, bool)>)@plt>
    0x29ebc0c: mov    rdi,rsp
    0x29ebc0f: lea    rdx,[rsp+0x10]
    0x29ebc14: mov    rsi,r14
    0x29ebc17: call   1f79a40 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance*, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::City::Instance*, bool)>)@plt>
    0x29ebc1c: lea    rdi,[rsp+0x10]
    0x29ebc21: call   1f5ba20 <std::__1::function<void (GameCore::City::Instance*, bool)>::~function()@plt>
    0x29ebc26: lea    rdi,[rsp+0x40]
    0x29ebc2b: call   1f94120 <std::__1::function<void (GameCore::City::Instance const*, bool)>::~function()@plt>
    0x29ebc30: mov    rdi,QWORD PTR [rbx+0x10]
    0x29ebc34: cmp    rdi,QWORD PTR [rbx+0x18]
    0x29ebc38: jae    29ebc49
    0x29ebc3a: mov    rsi,rsp
    0x29ebc3d: call   1f90bf0 <GameCore::Message::Handle::Handle(GameCore::Message::Handle&&)@plt>
    0x29ebc42: add    QWORD PTR [rbx+0x10],0x10
    0x29ebc47: jmp    29ebc58
    0x29ebc49: add    rbx,0x8
    0x29ebc4d: mov    rsi,rsp
    0x29ebc50: mov    rdi,rbx
    0x29ebc53: call   1e81d70 <void std::__1::vector<GameCore::Message::Handle, std::__1::allocator<GameCore::Message::Handle> >::__emplace_back_slow_path<GameCore::Message::Handle>(GameCore::Message::Handle&&)@plt>
    0x29ebc58: mov    rdi,rsp
    0x29ebc5b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ebc60: add    rsp,0x70
    0x29ebc64: pop    rbx
    0x29ebc65: pop    r14
    0x29ebc67: pop    r15
    0x29ebc69: ret
    0x29ebc6a: mov    rbx,rax
    0x29ebc6d: mov    rdi,rsp
    0x29ebc70: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ebc75: mov    rdi,rbx
    0x29ebc78: call   1f76d40 <_Unwind_Resume@plt>
    0x29ebc7d: mov    rbx,rax
    0x29ebc80: lea    rdi,[rsp+0x10]
    0x29ebc85: call   1f5ba20 <std::__1::function<void (GameCore::City::Instance*, bool)>::~function()@plt>
    0x29ebc8a: jmp    29ebc8f
    0x29ebc8c: mov    rbx,rax
    0x29ebc8f: lea    rdi,[rsp+0x40]
    0x29ebc94: call   1f94120 <std::__1::function<void (GameCore::City::Instance const*, bool)>::~function()@plt>
    0x29ebc99: mov    rdi,rbx
    0x29ebc9c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29ebbe0";
}
// XP2 pending 0x29ebd00
void c6::history::Dispatcher::Listen<GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (const GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes)> >(GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (const GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes)> slot) {
    /* XP2 assembly
    0x29ebd00: push   r15
    0x29ebd02: push   r14
    0x29ebd04: push   rbx
    0x29ebd05: sub    rsp,0x70
    0x29ebd09: mov    r14,rsi
    0x29ebd0c: mov    rbx,rdi
    0x29ebd0f: lea    r15,[rsp+0x40]
    0x29ebd14: mov    rdi,r15
    0x29ebd17: mov    rsi,rdx
    0x29ebd1a: call   1f54d10 <std::__1::function<void (GameCore::City::Instance const*, GameCore::ReligionTypes, GameCore::ReligionTypes)>::function(std::__1::function<void (GameCore::City::Instance const*, GameCore::ReligionTypes, GameCore::ReligionTypes)> const&)@plt>
    0x29ebd1f: lea    rdi,[rsp+0x10]
    0x29ebd24: mov    rsi,r15
    0x29ebd27: call   1e6f160 <std::__1::function<void (GameCore::City::Instance*, GameCore::ReligionTypes, GameCore::ReligionTypes)>::function<std::__1::function<void (GameCore::City::Instance const*, GameCore::ReligionTypes, GameCore::ReligionTypes)>, void>(std::__1::function<void (GameCore::City::Instance const*, GameCore::ReligionTypes, GameCore::ReligionTypes)>)@plt>
    0x29ebd2c: mov    rdi,rsp
    0x29ebd2f: lea    rdx,[rsp+0x10]
    0x29ebd34: mov    rsi,r14
    0x29ebd37: call   1e37e00 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance*, GameCore::ReligionTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::City::Instance*, GameCore::ReligionTypes, GameCore::ReligionTypes)>)@plt>
    0x29ebd3c: lea    rdi,[rsp+0x10]
    0x29ebd41: call   1f49870 <std::__1::function<void (GameCore::City::Instance*, GameCore::ReligionTypes, GameCore::ReligionTypes)>::~function()@plt>
    0x29ebd46: lea    rdi,[rsp+0x40]
    0x29ebd4b: call   1ec7ef0 <std::__1::function<void (GameCore::City::Instance const*, GameCore::ReligionTypes, GameCore::ReligionTypes)>::~function()@plt>
    0x29ebd50: mov    rdi,QWORD PTR [rbx+0x10]
    0x29ebd54: cmp    rdi,QWORD PTR [rbx+0x18]
    0x29ebd58: jae    29ebd69
    0x29ebd5a: mov    rsi,rsp
    0x29ebd5d: call   1f90bf0 <GameCore::Message::Handle::Handle(GameCore::Message::Handle&&)@plt>
    0x29ebd62: add    QWORD PTR [rbx+0x10],0x10
    0x29ebd67: jmp    29ebd78
    0x29ebd69: add    rbx,0x8
    0x29ebd6d: mov    rsi,rsp
    0x29ebd70: mov    rdi,rbx
    0x29ebd73: call   1e81d70 <void std::__1::vector<GameCore::Message::Handle, std::__1::allocator<GameCore::Message::Handle> >::__emplace_back_slow_path<GameCore::Message::Handle>(GameCore::Message::Handle&&)@plt>
    0x29ebd78: mov    rdi,rsp
    0x29ebd7b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ebd80: add    rsp,0x70
    0x29ebd84: pop    rbx
    0x29ebd85: pop    r14
    0x29ebd87: pop    r15
    0x29ebd89: ret
    0x29ebd8a: mov    rbx,rax
    0x29ebd8d: mov    rdi,rsp
    0x29ebd90: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ebd95: mov    rdi,rbx
    0x29ebd98: call   1f76d40 <_Unwind_Resume@plt>
    0x29ebd9d: mov    rbx,rax
    0x29ebda0: lea    rdi,[rsp+0x10]
    0x29ebda5: call   1f49870 <std::__1::function<void (GameCore::City::Instance*, GameCore::ReligionTypes, GameCore::ReligionTypes)>::~function()@plt>
    0x29ebdaa: jmp    29ebdaf
    0x29ebdac: mov    rbx,rax
    0x29ebdaf: lea    rdi,[rsp+0x40]
    0x29ebdb4: call   1ec7ef0 <std::__1::function<void (GameCore::City::Instance const*, GameCore::ReligionTypes, GameCore::ReligionTypes)>::~function()@plt>
    0x29ebdb9: mov    rdi,rbx
    0x29ebdbc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29ebd00";
}
// XP2 pending 0x29ebe40
void c6::history::Dispatcher::Listen<GameCore::Message::Signal<void (const GameCore::City::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (const GameCore::City::Instance *, int)> >(GameCore::Message::Signal<void (const GameCore::City::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (const GameCore::City::Instance *, int)> slot) {
    /* XP2 assembly
    0x29ebe40: push   r15
    0x29ebe42: push   r14
    0x29ebe44: push   rbx
    0x29ebe45: sub    rsp,0x40
    0x29ebe49: mov    r14,rsi
    0x29ebe4c: mov    rbx,rdi
    0x29ebe4f: lea    r15,[rsp+0x10]
    0x29ebe54: mov    rdi,r15
    0x29ebe57: mov    rsi,rdx
    0x29ebe5a: call   1fa58b0 <std::__1::function<void (GameCore::City::Instance const*, int)>::function(std::__1::function<void (GameCore::City::Instance const*, int)> const&)@plt>
    0x29ebe5f: mov    rdi,rsp
    0x29ebe62: mov    rsi,r14
    0x29ebe65: mov    rdx,r15
    0x29ebe68: call   1e4b670 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance const*, int), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::City::Instance const*, int)>)@plt>
    0x29ebe6d: lea    rdi,[rsp+0x10]
    0x29ebe72: call   1e281f0 <std::__1::function<void (GameCore::City::Instance const*, int)>::~function()@plt>
    0x29ebe77: mov    rdi,QWORD PTR [rbx+0x10]
    0x29ebe7b: cmp    rdi,QWORD PTR [rbx+0x18]
    0x29ebe7f: jae    29ebe90
    0x29ebe81: mov    rsi,rsp
    0x29ebe84: call   1f90bf0 <GameCore::Message::Handle::Handle(GameCore::Message::Handle&&)@plt>
    0x29ebe89: add    QWORD PTR [rbx+0x10],0x10
    0x29ebe8e: jmp    29ebe9f
    0x29ebe90: add    rbx,0x8
    0x29ebe94: mov    rsi,rsp
    0x29ebe97: mov    rdi,rbx
    0x29ebe9a: call   1e81d70 <void std::__1::vector<GameCore::Message::Handle, std::__1::allocator<GameCore::Message::Handle> >::__emplace_back_slow_path<GameCore::Message::Handle>(GameCore::Message::Handle&&)@plt>
    0x29ebe9f: mov    rdi,rsp
    0x29ebea2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ebea7: add    rsp,0x40
    0x29ebeab: pop    rbx
    0x29ebeac: pop    r14
    0x29ebeae: pop    r15
    0x29ebeb0: ret
    0x29ebeb1: mov    rbx,rax
    0x29ebeb4: mov    rdi,rsp
    0x29ebeb7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ebebc: mov    rdi,rbx
    0x29ebebf: call   1f76d40 <_Unwind_Resume@plt>
    0x29ebec4: mov    rbx,rax
    0x29ebec7: lea    rdi,[rsp+0x10]
    0x29ebecc: call   1e281f0 <std::__1::function<void (GameCore::City::Instance const*, int)>::~function()@plt>
    0x29ebed1: mov    rdi,rbx
    0x29ebed4: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29ebe40";
}
// XP2 pending 0x29ebf30
void c6::history::Dispatcher::Listen<GameCore::Message::Signal<void (const GameCore::City::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (const GameCore::City::Instance *, GameCore::ResourceTypes)> >(GameCore::Message::Signal<void (const GameCore::City::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (const GameCore::City::Instance *, GameCore::ResourceTypes)> slot) {
    /* XP2 assembly
    0x29ebf30: push   r15
    0x29ebf32: push   r14
    0x29ebf34: push   rbx
    0x29ebf35: sub    rsp,0x40
    0x29ebf39: mov    r14,rsi
    0x29ebf3c: mov    rbx,rdi
    0x29ebf3f: lea    r15,[rsp+0x10]
    0x29ebf44: mov    rdi,r15
    0x29ebf47: mov    rsi,rdx
    0x29ebf4a: call   1eb8e70 <std::__1::function<void (GameCore::City::Instance const*, GameCore::ResourceTypes)>::function(std::__1::function<void (GameCore::City::Instance const*, GameCore::ResourceTypes)> const&)@plt>
    0x29ebf4f: mov    rdi,rsp
    0x29ebf52: mov    rsi,r14
    0x29ebf55: mov    rdx,r15
    0x29ebf58: call   1f0f2a0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance const*, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::City::Instance const*, GameCore::ResourceTypes)>)@plt>
    0x29ebf5d: lea    rdi,[rsp+0x10]
    0x29ebf62: call   1f67e80 <std::__1::function<void (GameCore::City::Instance const*, GameCore::ResourceTypes)>::~function()@plt>
    0x29ebf67: mov    rdi,QWORD PTR [rbx+0x10]
    0x29ebf6b: cmp    rdi,QWORD PTR [rbx+0x18]
    0x29ebf6f: jae    29ebf80
    0x29ebf71: mov    rsi,rsp
    0x29ebf74: call   1f90bf0 <GameCore::Message::Handle::Handle(GameCore::Message::Handle&&)@plt>
    0x29ebf79: add    QWORD PTR [rbx+0x10],0x10
    0x29ebf7e: jmp    29ebf8f
    0x29ebf80: add    rbx,0x8
    0x29ebf84: mov    rsi,rsp
    0x29ebf87: mov    rdi,rbx
    0x29ebf8a: call   1e81d70 <void std::__1::vector<GameCore::Message::Handle, std::__1::allocator<GameCore::Message::Handle> >::__emplace_back_slow_path<GameCore::Message::Handle>(GameCore::Message::Handle&&)@plt>
    0x29ebf8f: mov    rdi,rsp
    0x29ebf92: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ebf97: add    rsp,0x40
    0x29ebf9b: pop    rbx
    0x29ebf9c: pop    r14
    0x29ebf9e: pop    r15
    0x29ebfa0: ret
    0x29ebfa1: mov    rbx,rax
    0x29ebfa4: mov    rdi,rsp
    0x29ebfa7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ebfac: mov    rdi,rbx
    0x29ebfaf: call   1f76d40 <_Unwind_Resume@plt>
    0x29ebfb4: mov    rbx,rax
    0x29ebfb7: lea    rdi,[rsp+0x10]
    0x29ebfbc: call   1f67e80 <std::__1::function<void (GameCore::City::Instance const*, GameCore::ResourceTypes)>::~function()@plt>
    0x29ebfc1: mov    rdi,rbx
    0x29ebfc4: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29ebf30";
}
// XP2 pending 0x29ec020
void c6::history::Dispatcher::Listen<GameCore::Message::Signal<void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes)> >(GameCore::Message::Signal<void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes)> slot) {
    /* XP2 assembly
    0x29ec020: push   r15
    0x29ec022: push   r14
    0x29ec024: push   rbx
    0x29ec025: sub    rsp,0x40
    0x29ec029: mov    r14,rsi
    0x29ec02c: mov    rbx,rdi
    0x29ec02f: lea    r15,[rsp+0x10]
    0x29ec034: mov    rdi,r15
    0x29ec037: mov    rsi,rdx
    0x29ec03a: call   1e1d2c0 <std::__1::function<void (GameCore::City::Instance const*, GameCore::PlayerTypes, GameCore::CityTransferTypes)>::function(std::__1::function<void (GameCore::City::Instance const*, GameCore::PlayerTypes, GameCore::CityTransferTypes)> const&)@plt>
    0x29ec03f: mov    rdi,rsp
    0x29ec042: mov    rsi,r14
    0x29ec045: mov    rdx,r15
    0x29ec048: call   1f1f880 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance const*, GameCore::PlayerTypes, GameCore::CityTransferTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::City::Instance const*, GameCore::PlayerTypes, GameCore::CityTransferTypes)>)@plt>
    0x29ec04d: lea    rdi,[rsp+0x10]
    0x29ec052: call   1ec8ab0 <std::__1::function<void (GameCore::City::Instance const*, GameCore::PlayerTypes, GameCore::CityTransferTypes)>::~function()@plt>
    0x29ec057: mov    rdi,QWORD PTR [rbx+0x10]
    0x29ec05b: cmp    rdi,QWORD PTR [rbx+0x18]
    0x29ec05f: jae    29ec070
    0x29ec061: mov    rsi,rsp
    0x29ec064: call   1f90bf0 <GameCore::Message::Handle::Handle(GameCore::Message::Handle&&)@plt>
    0x29ec069: add    QWORD PTR [rbx+0x10],0x10
    0x29ec06e: jmp    29ec07f
    0x29ec070: add    rbx,0x8
    0x29ec074: mov    rsi,rsp
    0x29ec077: mov    rdi,rbx
    0x29ec07a: call   1e81d70 <void std::__1::vector<GameCore::Message::Handle, std::__1::allocator<GameCore::Message::Handle> >::__emplace_back_slow_path<GameCore::Message::Handle>(GameCore::Message::Handle&&)@plt>
    0x29ec07f: mov    rdi,rsp
    0x29ec082: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ec087: add    rsp,0x40
    0x29ec08b: pop    rbx
    0x29ec08c: pop    r14
    0x29ec08e: pop    r15
    0x29ec090: ret
    0x29ec091: mov    rbx,rax
    0x29ec094: mov    rdi,rsp
    0x29ec097: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ec09c: mov    rdi,rbx
    0x29ec09f: call   1f76d40 <_Unwind_Resume@plt>
    0x29ec0a4: mov    rbx,rax
    0x29ec0a7: lea    rdi,[rsp+0x10]
    0x29ec0ac: call   1ec8ab0 <std::__1::function<void (GameCore::City::Instance const*, GameCore::PlayerTypes, GameCore::CityTransferTypes)>::~function()@plt>
    0x29ec0b1: mov    rdi,rbx
    0x29ec0b4: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29ec020";
}
// XP2 pending 0x29ec110
void c6::history::Dispatcher::Listen<GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::Player::Instance *, GameCore::CivicTypes)> >(GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (GameCore::Player::Instance *, GameCore::CivicTypes)> slot) {
    /* XP2 assembly
    0x29ec110: push   r15
    0x29ec112: push   r14
    0x29ec114: push   rbx
    0x29ec115: sub    rsp,0x40
    0x29ec119: mov    r14,rsi
    0x29ec11c: mov    rbx,rdi
    0x29ec11f: lea    r15,[rsp+0x10]
    0x29ec124: mov    rdi,r15
    0x29ec127: mov    rsi,rdx
    0x29ec12a: call   1f942c0 <std::__1::function<void (GameCore::Player::Instance*, GameCore::CivicTypes)>::function(std::__1::function<void (GameCore::Player::Instance*, GameCore::CivicTypes)> const&)@plt>
    0x29ec12f: mov    rdi,rsp
    0x29ec132: mov    rsi,r14
    0x29ec135: mov    rdx,r15
    0x29ec138: call   1ec0c50 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Player::Instance*, GameCore::CivicTypes)>)@plt>
    0x29ec13d: lea    rdi,[rsp+0x10]
    0x29ec142: call   1f28f10 <std::__1::function<void (GameCore::Player::Instance*, GameCore::CivicTypes)>::~function()@plt>
    0x29ec147: mov    rdi,QWORD PTR [rbx+0x10]
    0x29ec14b: cmp    rdi,QWORD PTR [rbx+0x18]
    0x29ec14f: jae    29ec160
    0x29ec151: mov    rsi,rsp
    0x29ec154: call   1f90bf0 <GameCore::Message::Handle::Handle(GameCore::Message::Handle&&)@plt>
    0x29ec159: add    QWORD PTR [rbx+0x10],0x10
    0x29ec15e: jmp    29ec16f
    0x29ec160: add    rbx,0x8
    0x29ec164: mov    rsi,rsp
    0x29ec167: mov    rdi,rbx
    0x29ec16a: call   1e81d70 <void std::__1::vector<GameCore::Message::Handle, std::__1::allocator<GameCore::Message::Handle> >::__emplace_back_slow_path<GameCore::Message::Handle>(GameCore::Message::Handle&&)@plt>
    0x29ec16f: mov    rdi,rsp
    0x29ec172: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ec177: add    rsp,0x40
    0x29ec17b: pop    rbx
    0x29ec17c: pop    r14
    0x29ec17e: pop    r15
    0x29ec180: ret
    0x29ec181: mov    rbx,rax
    0x29ec184: mov    rdi,rsp
    0x29ec187: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ec18c: mov    rdi,rbx
    0x29ec18f: call   1f76d40 <_Unwind_Resume@plt>
    0x29ec194: mov    rbx,rax
    0x29ec197: lea    rdi,[rsp+0x10]
    0x29ec19c: call   1f28f10 <std::__1::function<void (GameCore::Player::Instance*, GameCore::CivicTypes)>::~function()@plt>
    0x29ec1a1: mov    rdi,rbx
    0x29ec1a4: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29ec110";
}
// XP2 pending 0x29ec200
void c6::history::Dispatcher::Listen<GameCore::Message::Signal<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes)> >(GameCore::Message::Signal<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes)> slot) {
    /* XP2 assembly
    0x29ec200: push   r15
    0x29ec202: push   r14
    0x29ec204: push   rbx
    0x29ec205: sub    rsp,0x40
    0x29ec209: mov    r14,rsi
    0x29ec20c: mov    rbx,rdi
    0x29ec20f: lea    r15,[rsp+0x10]
    0x29ec214: mov    rdi,r15
    0x29ec217: mov    rsi,rdx
    0x29ec21a: call   1f02990 <std::__1::function<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes)>::function(std::__1::function<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes)> const&)@plt>
    0x29ec21f: mov    rdi,rsp
    0x29ec222: mov    rsi,r14
    0x29ec225: mov    rdx,r15
    0x29ec228: call   1f4f0f0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes)>)@plt>
    0x29ec22d: lea    rdi,[rsp+0x10]
    0x29ec232: call   1f6ef00 <std::__1::function<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes)>::~function()@plt>
    0x29ec237: mov    rdi,QWORD PTR [rbx+0x10]
    0x29ec23b: cmp    rdi,QWORD PTR [rbx+0x18]
    0x29ec23f: jae    29ec250
    0x29ec241: mov    rsi,rsp
    0x29ec244: call   1f90bf0 <GameCore::Message::Handle::Handle(GameCore::Message::Handle&&)@plt>
    0x29ec249: add    QWORD PTR [rbx+0x10],0x10
    0x29ec24e: jmp    29ec25f
    0x29ec250: add    rbx,0x8
    0x29ec254: mov    rsi,rsp
    0x29ec257: mov    rdi,rbx
    0x29ec25a: call   1e81d70 <void std::__1::vector<GameCore::Message::Handle, std::__1::allocator<GameCore::Message::Handle> >::__emplace_back_slow_path<GameCore::Message::Handle>(GameCore::Message::Handle&&)@plt>
    0x29ec25f: mov    rdi,rsp
    0x29ec262: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ec267: add    rsp,0x40
    0x29ec26b: pop    rbx
    0x29ec26c: pop    r14
    0x29ec26e: pop    r15
    0x29ec270: ret
    0x29ec271: mov    rbx,rax
    0x29ec274: mov    rdi,rsp
    0x29ec277: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ec27c: mov    rdi,rbx
    0x29ec27f: call   1f76d40 <_Unwind_Resume@plt>
    0x29ec284: mov    rbx,rax
    0x29ec287: lea    rdi,[rsp+0x10]
    0x29ec28c: call   1f6ef00 <std::__1::function<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes)>::~function()@plt>
    0x29ec291: mov    rdi,rbx
    0x29ec294: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29ec200";
}
// XP2 pending 0x29ec300
void c6::history::Dispatcher::Listen<GameCore::Message::Signal<void (GameCore::PlayerTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::PlayerTypes, int, bool)> >(GameCore::Message::Signal<void (GameCore::PlayerTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (GameCore::PlayerTypes, int, bool)> slot) {
    /* XP2 assembly
    0x29ec300: push   r15
    0x29ec302: push   r14
    0x29ec304: push   rbx
    0x29ec305: sub    rsp,0x40
    0x29ec309: mov    r14,rsi
    0x29ec30c: mov    rbx,rdi
    0x29ec30f: lea    r15,[rsp+0x10]
    0x29ec314: mov    rdi,r15
    0x29ec317: mov    rsi,rdx
    0x29ec31a: call   1f8f4e0 <std::__1::function<void (GameCore::PlayerTypes, int, bool)>::function(std::__1::function<void (GameCore::PlayerTypes, int, bool)> const&)@plt>
    0x29ec31f: mov    rdi,rsp
    0x29ec322: mov    rsi,r14
    0x29ec325: mov    rdx,r15
    0x29ec328: call   1ed3190 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes, int, bool)>)@plt>
    0x29ec32d: lea    rdi,[rsp+0x10]
    0x29ec332: call   1f87860 <std::__1::function<void (GameCore::PlayerTypes, int, bool)>::~function()@plt>
    0x29ec337: mov    rdi,QWORD PTR [rbx+0x10]
    0x29ec33b: cmp    rdi,QWORD PTR [rbx+0x18]
    0x29ec33f: jae    29ec350
    0x29ec341: mov    rsi,rsp
    0x29ec344: call   1f90bf0 <GameCore::Message::Handle::Handle(GameCore::Message::Handle&&)@plt>
    0x29ec349: add    QWORD PTR [rbx+0x10],0x10
    0x29ec34e: jmp    29ec35f
    0x29ec350: add    rbx,0x8
    0x29ec354: mov    rsi,rsp
    0x29ec357: mov    rdi,rbx
    0x29ec35a: call   1e81d70 <void std::__1::vector<GameCore::Message::Handle, std::__1::allocator<GameCore::Message::Handle> >::__emplace_back_slow_path<GameCore::Message::Handle>(GameCore::Message::Handle&&)@plt>
    0x29ec35f: mov    rdi,rsp
    0x29ec362: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ec367: add    rsp,0x40
    0x29ec36b: pop    rbx
    0x29ec36c: pop    r14
    0x29ec36e: pop    r15
    0x29ec370: ret
    0x29ec371: mov    rbx,rax
    0x29ec374: mov    rdi,rsp
    0x29ec377: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ec37c: mov    rdi,rbx
    0x29ec37f: call   1f76d40 <_Unwind_Resume@plt>
    0x29ec384: mov    rbx,rax
    0x29ec387: lea    rdi,[rsp+0x10]
    0x29ec38c: call   1f87860 <std::__1::function<void (GameCore::PlayerTypes, int, bool)>::~function()@plt>
    0x29ec391: mov    rdi,rbx
    0x29ec394: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29ec300";
}
// XP2 pending 0x29ec3f0
void c6::history::Dispatcher::Listen<GameCore::Message::Signal<void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::PlayerTypes, const GameCore::City::Instance *)> >(GameCore::Message::Signal<void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (GameCore::PlayerTypes, const GameCore::City::Instance *)> slot) {
    /* XP2 assembly
    0x29ec3f0: push   r15
    0x29ec3f2: push   r14
    0x29ec3f4: push   rbx
    0x29ec3f5: sub    rsp,0x40
    0x29ec3f9: mov    r14,rsi
    0x29ec3fc: mov    rbx,rdi
    0x29ec3ff: lea    r15,[rsp+0x10]
    0x29ec404: mov    rdi,r15
    0x29ec407: mov    rsi,rdx
    0x29ec40a: call   1e8b5b0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance const*)>::function(std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance const*)> const&)@plt>
    0x29ec40f: mov    rdi,rsp
    0x29ec412: mov    rsi,r14
    0x29ec415: mov    rdx,r15
    0x29ec418: call   1f79220 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::City::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance const*)>)@plt>
    0x29ec41d: lea    rdi,[rsp+0x10]
    0x29ec422: call   1f964a0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance const*)>::~function()@plt>
    0x29ec427: mov    rdi,QWORD PTR [rbx+0x10]
    0x29ec42b: cmp    rdi,QWORD PTR [rbx+0x18]
    0x29ec42f: jae    29ec440
    0x29ec431: mov    rsi,rsp
    0x29ec434: call   1f90bf0 <GameCore::Message::Handle::Handle(GameCore::Message::Handle&&)@plt>
    0x29ec439: add    QWORD PTR [rbx+0x10],0x10
    0x29ec43e: jmp    29ec44f
    0x29ec440: add    rbx,0x8
    0x29ec444: mov    rsi,rsp
    0x29ec447: mov    rdi,rbx
    0x29ec44a: call   1e81d70 <void std::__1::vector<GameCore::Message::Handle, std::__1::allocator<GameCore::Message::Handle> >::__emplace_back_slow_path<GameCore::Message::Handle>(GameCore::Message::Handle&&)@plt>
    0x29ec44f: mov    rdi,rsp
    0x29ec452: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ec457: add    rsp,0x40
    0x29ec45b: pop    rbx
    0x29ec45c: pop    r14
    0x29ec45e: pop    r15
    0x29ec460: ret
    0x29ec461: mov    rbx,rax
    0x29ec464: mov    rdi,rsp
    0x29ec467: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ec46c: mov    rdi,rbx
    0x29ec46f: call   1f76d40 <_Unwind_Resume@plt>
    0x29ec474: mov    rbx,rax
    0x29ec477: lea    rdi,[rsp+0x10]
    0x29ec47c: call   1f964a0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::City::Instance const*)>::~function()@plt>
    0x29ec481: mov    rdi,rbx
    0x29ec484: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29ec3f0";
}
// XP2 pending 0x29ec4f0
void c6::history::Dispatcher::Listen<GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int)> >(GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int)> slot) {
    /* XP2 assembly
    0x29ec4f0: push   r15
    0x29ec4f2: push   r14
    0x29ec4f4: push   rbx
    0x29ec4f5: sub    rsp,0x40
    0x29ec4f9: mov    r14,rsi
    0x29ec4fc: mov    rbx,rdi
    0x29ec4ff: lea    r15,[rsp+0x10]
    0x29ec504: mov    rdi,r15
    0x29ec507: mov    rsi,rdx
    0x29ec50a: call   1e48260 <std::__1::function<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int)>::function(std::__1::function<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int)> const&)@plt>
    0x29ec50f: mov    rdi,rsp
    0x29ec512: mov    rsi,r14
    0x29ec515: mov    rdx,r15
    0x29ec518: call   1ec5740 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int)>)@plt>
    0x29ec51d: lea    rdi,[rsp+0x10]
    0x29ec522: call   1e62920 <std::__1::function<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int)>::~function()@plt>
    0x29ec527: mov    rdi,QWORD PTR [rbx+0x10]
    0x29ec52b: cmp    rdi,QWORD PTR [rbx+0x18]
    0x29ec52f: jae    29ec540
    0x29ec531: mov    rsi,rsp
    0x29ec534: call   1f90bf0 <GameCore::Message::Handle::Handle(GameCore::Message::Handle&&)@plt>
    0x29ec539: add    QWORD PTR [rbx+0x10],0x10
    0x29ec53e: jmp    29ec54f
    0x29ec540: add    rbx,0x8
    0x29ec544: mov    rsi,rsp
    0x29ec547: mov    rdi,rbx
    0x29ec54a: call   1e81d70 <void std::__1::vector<GameCore::Message::Handle, std::__1::allocator<GameCore::Message::Handle> >::__emplace_back_slow_path<GameCore::Message::Handle>(GameCore::Message::Handle&&)@plt>
    0x29ec54f: mov    rdi,rsp
    0x29ec552: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ec557: add    rsp,0x40
    0x29ec55b: pop    rbx
    0x29ec55c: pop    r14
    0x29ec55e: pop    r15
    0x29ec560: ret
    0x29ec561: mov    rbx,rax
    0x29ec564: mov    rdi,rsp
    0x29ec567: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ec56c: mov    rdi,rbx
    0x29ec56f: call   1f76d40 <_Unwind_Resume@plt>
    0x29ec574: mov    rbx,rax
    0x29ec577: lea    rdi,[rsp+0x10]
    0x29ec57c: call   1e62920 <std::__1::function<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int)>::~function()@plt>
    0x29ec581: mov    rdi,rbx
    0x29ec584: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29ec4f0";
}
// XP2 pending 0x29ec5e0
void c6::history::Dispatcher::Listen<GameCore::Message::Signal<void (GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::EraTypes, GameCore::EraTypes)> >(GameCore::Message::Signal<void (GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (GameCore::EraTypes, GameCore::EraTypes)> slot) {
    /* XP2 assembly
    0x29ec5e0: push   r15
    0x29ec5e2: push   r14
    0x29ec5e4: push   rbx
    0x29ec5e5: sub    rsp,0x40
    0x29ec5e9: mov    r14,rsi
    0x29ec5ec: mov    rbx,rdi
    0x29ec5ef: lea    r15,[rsp+0x10]
    0x29ec5f4: mov    rdi,r15
    0x29ec5f7: mov    rsi,rdx
    0x29ec5fa: call   1f73f20 <std::__1::function<void (GameCore::EraTypes, GameCore::EraTypes)>::function(std::__1::function<void (GameCore::EraTypes, GameCore::EraTypes)> const&)@plt>
    0x29ec5ff: mov    rdi,rsp
    0x29ec602: mov    rsi,r14
    0x29ec605: mov    rdx,r15
    0x29ec608: call   1e685e0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::EraTypes, GameCore::EraTypes)>)@plt>
    0x29ec60d: lea    rdi,[rsp+0x10]
    0x29ec612: call   1f64360 <std::__1::function<void (GameCore::EraTypes, GameCore::EraTypes)>::~function()@plt>
    0x29ec617: mov    rdi,QWORD PTR [rbx+0x10]
    0x29ec61b: cmp    rdi,QWORD PTR [rbx+0x18]
    0x29ec61f: jae    29ec630
    0x29ec621: mov    rsi,rsp
    0x29ec624: call   1f90bf0 <GameCore::Message::Handle::Handle(GameCore::Message::Handle&&)@plt>
    0x29ec629: add    QWORD PTR [rbx+0x10],0x10
    0x29ec62e: jmp    29ec63f
    0x29ec630: add    rbx,0x8
    0x29ec634: mov    rsi,rsp
    0x29ec637: mov    rdi,rbx
    0x29ec63a: call   1e81d70 <void std::__1::vector<GameCore::Message::Handle, std::__1::allocator<GameCore::Message::Handle> >::__emplace_back_slow_path<GameCore::Message::Handle>(GameCore::Message::Handle&&)@plt>
    0x29ec63f: mov    rdi,rsp
    0x29ec642: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ec647: add    rsp,0x40
    0x29ec64b: pop    rbx
    0x29ec64c: pop    r14
    0x29ec64e: pop    r15
    0x29ec650: ret
    0x29ec651: mov    rbx,rax
    0x29ec654: mov    rdi,rsp
    0x29ec657: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ec65c: mov    rdi,rbx
    0x29ec65f: call   1f76d40 <_Unwind_Resume@plt>
    0x29ec664: mov    rbx,rax
    0x29ec667: lea    rdi,[rsp+0x10]
    0x29ec66c: call   1f64360 <std::__1::function<void (GameCore::EraTypes, GameCore::EraTypes)>::~function()@plt>
    0x29ec671: mov    rdi,rbx
    0x29ec674: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29ec5e0";
}
// XP2 pending 0x29ec6e0
void c6::history::Dispatcher::Listen<GameCore::Message::Signal<void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes)> >(GameCore::Message::Signal<void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes)> slot) {
    /* XP2 assembly
    0x29ec6e0: push   r15
    0x29ec6e2: push   r14
    0x29ec6e4: push   rbx
    0x29ec6e5: sub    rsp,0x40
    0x29ec6e9: mov    r14,rsi
    0x29ec6ec: mov    rbx,rdi
    0x29ec6ef: lea    r15,[rsp+0x10]
    0x29ec6f4: mov    rdi,r15
    0x29ec6f7: mov    rsi,rdx
    0x29ec6fa: call   1fa0fb0 <std::__1::function<void (GameCore::Governor::Instance const*, GameCore::GovernorPromotionTypes)>::function(std::__1::function<void (GameCore::Governor::Instance const*, GameCore::GovernorPromotionTypes)> const&)@plt>
    0x29ec6ff: mov    rdi,rsp
    0x29ec702: mov    rsi,r14
    0x29ec705: mov    rdx,r15
    0x29ec708: call   1efa220 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Governor::Instance const*, GameCore::GovernorPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Governor::Instance const*, GameCore::GovernorPromotionTypes)>)@plt>
    0x29ec70d: lea    rdi,[rsp+0x10]
    0x29ec712: call   1f81cd0 <std::__1::function<void (GameCore::Governor::Instance const*, GameCore::GovernorPromotionTypes)>::~function()@plt>
    0x29ec717: mov    rdi,QWORD PTR [rbx+0x10]
    0x29ec71b: cmp    rdi,QWORD PTR [rbx+0x18]
    0x29ec71f: jae    29ec730
    0x29ec721: mov    rsi,rsp
    0x29ec724: call   1f90bf0 <GameCore::Message::Handle::Handle(GameCore::Message::Handle&&)@plt>
    0x29ec729: add    QWORD PTR [rbx+0x10],0x10
    0x29ec72e: jmp    29ec73f
    0x29ec730: add    rbx,0x8
    0x29ec734: mov    rsi,rsp
    0x29ec737: mov    rdi,rbx
    0x29ec73a: call   1e81d70 <void std::__1::vector<GameCore::Message::Handle, std::__1::allocator<GameCore::Message::Handle> >::__emplace_back_slow_path<GameCore::Message::Handle>(GameCore::Message::Handle&&)@plt>
    0x29ec73f: mov    rdi,rsp
    0x29ec742: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ec747: add    rsp,0x40
    0x29ec74b: pop    rbx
    0x29ec74c: pop    r14
    0x29ec74e: pop    r15
    0x29ec750: ret
    0x29ec751: mov    rbx,rax
    0x29ec754: mov    rdi,rsp
    0x29ec757: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ec75c: mov    rdi,rbx
    0x29ec75f: call   1f76d40 <_Unwind_Resume@plt>
    0x29ec764: mov    rbx,rax
    0x29ec767: lea    rdi,[rsp+0x10]
    0x29ec76c: call   1f81cd0 <std::__1::function<void (GameCore::Governor::Instance const*, GameCore::GovernorPromotionTypes)>::~function()@plt>
    0x29ec771: mov    rdi,rbx
    0x29ec774: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29ec6e0";
}
// XP2 pending 0x29ec7d0
void c6::history::Dispatcher::Listen<GameCore::Message::Signal<void (const GameCore::Governor::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (const GameCore::Governor::Instance *)> >(GameCore::Message::Signal<void (const GameCore::Governor::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (const GameCore::Governor::Instance *)> slot) {
    /* XP2 assembly
    0x29ec7d0: push   r15
    0x29ec7d2: push   r14
    0x29ec7d4: push   rbx
    0x29ec7d5: sub    rsp,0x40
    0x29ec7d9: mov    r14,rsi
    0x29ec7dc: mov    rbx,rdi
    0x29ec7df: lea    r15,[rsp+0x10]
    0x29ec7e4: mov    rdi,r15
    0x29ec7e7: mov    rsi,rdx
    0x29ec7ea: call   1edc350 <std::__1::function<void (GameCore::Governor::Instance const*)>::function(std::__1::function<void (GameCore::Governor::Instance const*)> const&)@plt>
    0x29ec7ef: mov    rdi,rsp
    0x29ec7f2: mov    rsi,r14
    0x29ec7f5: mov    rdx,r15
    0x29ec7f8: call   1f959c0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Governor::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Governor::Instance const*)>)@plt>
    0x29ec7fd: lea    rdi,[rsp+0x10]
    0x29ec802: call   1f9d8e0 <std::__1::function<void (GameCore::Governor::Instance const*)>::~function()@plt>
    0x29ec807: mov    rdi,QWORD PTR [rbx+0x10]
    0x29ec80b: cmp    rdi,QWORD PTR [rbx+0x18]
    0x29ec80f: jae    29ec820
    0x29ec811: mov    rsi,rsp
    0x29ec814: call   1f90bf0 <GameCore::Message::Handle::Handle(GameCore::Message::Handle&&)@plt>
    0x29ec819: add    QWORD PTR [rbx+0x10],0x10
    0x29ec81e: jmp    29ec82f
    0x29ec820: add    rbx,0x8
    0x29ec824: mov    rsi,rsp
    0x29ec827: mov    rdi,rbx
    0x29ec82a: call   1e81d70 <void std::__1::vector<GameCore::Message::Handle, std::__1::allocator<GameCore::Message::Handle> >::__emplace_back_slow_path<GameCore::Message::Handle>(GameCore::Message::Handle&&)@plt>
    0x29ec82f: mov    rdi,rsp
    0x29ec832: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ec837: add    rsp,0x40
    0x29ec83b: pop    rbx
    0x29ec83c: pop    r14
    0x29ec83e: pop    r15
    0x29ec840: ret
    0x29ec841: mov    rbx,rax
    0x29ec844: mov    rdi,rsp
    0x29ec847: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ec84c: mov    rdi,rbx
    0x29ec84f: call   1f76d40 <_Unwind_Resume@plt>
    0x29ec854: mov    rbx,rax
    0x29ec857: lea    rdi,[rsp+0x10]
    0x29ec85c: call   1f9d8e0 <std::__1::function<void (GameCore::Governor::Instance const*)>::~function()@plt>
    0x29ec861: mov    rdi,rbx
    0x29ec864: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29ec7d0";
}
// XP2 pending 0x29ec8f0
void c6::history::Dispatcher::Listen<GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes)> >(GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes)> slot) {
    /* XP2 assembly
    0x29ec8f0: push   r15
    0x29ec8f2: push   r14
    0x29ec8f4: push   rbx
    0x29ec8f5: sub    rsp,0x40
    0x29ec8f9: mov    r14,rsi
    0x29ec8fc: mov    rbx,rdi
    0x29ec8ff: lea    r15,[rsp+0x10]
    0x29ec904: mov    rdi,r15
    0x29ec907: mov    rsi,rdx
    0x29ec90a: call   1e7dc40 <std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes)>::function(std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes)> const&)@plt>
    0x29ec90f: mov    rdi,rsp
    0x29ec912: mov    rsi,r14
    0x29ec915: mov    rdx,r15
    0x29ec918: call   1f481e0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes)>)@plt>
    0x29ec91d: lea    rdi,[rsp+0x10]
    0x29ec922: call   1e43490 <std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes)>::~function()@plt>
    0x29ec927: mov    rdi,QWORD PTR [rbx+0x10]
    0x29ec92b: cmp    rdi,QWORD PTR [rbx+0x18]
    0x29ec92f: jae    29ec940
    0x29ec931: mov    rsi,rsp
    0x29ec934: call   1f90bf0 <GameCore::Message::Handle::Handle(GameCore::Message::Handle&&)@plt>
    0x29ec939: add    QWORD PTR [rbx+0x10],0x10
    0x29ec93e: jmp    29ec94f
    0x29ec940: add    rbx,0x8
    0x29ec944: mov    rsi,rsp
    0x29ec947: mov    rdi,rbx
    0x29ec94a: call   1e81d70 <void std::__1::vector<GameCore::Message::Handle, std::__1::allocator<GameCore::Message::Handle> >::__emplace_back_slow_path<GameCore::Message::Handle>(GameCore::Message::Handle&&)@plt>
    0x29ec94f: mov    rdi,rsp
    0x29ec952: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ec957: add    rsp,0x40
    0x29ec95b: pop    rbx
    0x29ec95c: pop    r14
    0x29ec95e: pop    r15
    0x29ec960: ret
    0x29ec961: mov    rbx,rax
    0x29ec964: mov    rdi,rsp
    0x29ec967: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ec96c: mov    rdi,rbx
    0x29ec96f: call   1f76d40 <_Unwind_Resume@plt>
    0x29ec974: mov    rbx,rax
    0x29ec977: lea    rdi,[rsp+0x10]
    0x29ec97c: call   1e43490 <std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes)>::~function()@plt>
    0x29ec981: mov    rdi,rbx
    0x29ec984: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29ec8f0";
}
// XP2 pending 0x29ec9e0
void c6::history::Dispatcher::Listen<GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::PlayerTypes, GameCore::PlotCoord)> >(GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (GameCore::PlayerTypes, GameCore::PlotCoord)> slot) {
    /* XP2 assembly
    0x29ec9e0: push   r15
    0x29ec9e2: push   r14
    0x29ec9e4: push   rbx
    0x29ec9e5: sub    rsp,0x40
    0x29ec9e9: mov    r14,rsi
    0x29ec9ec: mov    rbx,rdi
    0x29ec9ef: lea    r15,[rsp+0x10]
    0x29ec9f4: mov    rdi,r15
    0x29ec9f7: mov    rsi,rdx
    0x29ec9fa: call   1e12f60 <std::__1::function<void (GameCore::PlayerTypes, GameCore::PlotCoord)>::function(std::__1::function<void (GameCore::PlayerTypes, GameCore::PlotCoord)> const&)@plt>
    0x29ec9ff: mov    rdi,rsp
    0x29eca02: mov    rsi,r14
    0x29eca05: mov    rdx,r15
    0x29eca08: call   1f67500 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes, GameCore::PlotCoord)>)@plt>
    0x29eca0d: lea    rdi,[rsp+0x10]
    0x29eca12: call   1f2c7d0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::PlotCoord)>::~function()@plt>
    0x29eca17: mov    rdi,QWORD PTR [rbx+0x10]
    0x29eca1b: cmp    rdi,QWORD PTR [rbx+0x18]
    0x29eca1f: jae    29eca30
    0x29eca21: mov    rsi,rsp
    0x29eca24: call   1f90bf0 <GameCore::Message::Handle::Handle(GameCore::Message::Handle&&)@plt>
    0x29eca29: add    QWORD PTR [rbx+0x10],0x10
    0x29eca2e: jmp    29eca3f
    0x29eca30: add    rbx,0x8
    0x29eca34: mov    rsi,rsp
    0x29eca37: mov    rdi,rbx
    0x29eca3a: call   1e81d70 <void std::__1::vector<GameCore::Message::Handle, std::__1::allocator<GameCore::Message::Handle> >::__emplace_back_slow_path<GameCore::Message::Handle>(GameCore::Message::Handle&&)@plt>
    0x29eca3f: mov    rdi,rsp
    0x29eca42: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29eca47: add    rsp,0x40
    0x29eca4b: pop    rbx
    0x29eca4c: pop    r14
    0x29eca4e: pop    r15
    0x29eca50: ret
    0x29eca51: mov    rbx,rax
    0x29eca54: mov    rdi,rsp
    0x29eca57: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29eca5c: mov    rdi,rbx
    0x29eca5f: call   1f76d40 <_Unwind_Resume@plt>
    0x29eca64: mov    rbx,rax
    0x29eca67: lea    rdi,[rsp+0x10]
    0x29eca6c: call   1f2c7d0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::PlotCoord)>::~function()@plt>
    0x29eca71: mov    rdi,rbx
    0x29eca74: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29ec9e0";
}
// XP2 pending 0x29ecb00
void c6::history::Dispatcher::Listen<GameCore::Message::Signal<void (GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::RandomEventTypes)> >(GameCore::Message::Signal<void (GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (GameCore::RandomEventTypes)> slot) {
    /* XP2 assembly
    0x29ecb00: push   r15
    0x29ecb02: push   r14
    0x29ecb04: push   rbx
    0x29ecb05: sub    rsp,0x40
    0x29ecb09: mov    r14,rsi
    0x29ecb0c: mov    rbx,rdi
    0x29ecb0f: lea    r15,[rsp+0x10]
    0x29ecb14: mov    rdi,r15
    0x29ecb17: mov    rsi,rdx
    0x29ecb1a: call   1f99a90 <std::__1::function<void (GameCore::RandomEventTypes)>::function(std::__1::function<void (GameCore::RandomEventTypes)> const&)@plt>
    0x29ecb1f: mov    rdi,rsp
    0x29ecb22: mov    rsi,r14
    0x29ecb25: mov    rdx,r15
    0x29ecb28: call   1f943a0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::RandomEventTypes)>)@plt>
    0x29ecb2d: lea    rdi,[rsp+0x10]
    0x29ecb32: call   1e5c0e0 <std::__1::function<void (GameCore::RandomEventTypes)>::~function()@plt>
    0x29ecb37: mov    rdi,QWORD PTR [rbx+0x10]
    0x29ecb3b: cmp    rdi,QWORD PTR [rbx+0x18]
    0x29ecb3f: jae    29ecb50
    0x29ecb41: mov    rsi,rsp
    0x29ecb44: call   1f90bf0 <GameCore::Message::Handle::Handle(GameCore::Message::Handle&&)@plt>
    0x29ecb49: add    QWORD PTR [rbx+0x10],0x10
    0x29ecb4e: jmp    29ecb5f
    0x29ecb50: add    rbx,0x8
    0x29ecb54: mov    rsi,rsp
    0x29ecb57: mov    rdi,rbx
    0x29ecb5a: call   1e81d70 <void std::__1::vector<GameCore::Message::Handle, std::__1::allocator<GameCore::Message::Handle> >::__emplace_back_slow_path<GameCore::Message::Handle>(GameCore::Message::Handle&&)@plt>
    0x29ecb5f: mov    rdi,rsp
    0x29ecb62: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ecb67: add    rsp,0x40
    0x29ecb6b: pop    rbx
    0x29ecb6c: pop    r14
    0x29ecb6e: pop    r15
    0x29ecb70: ret
    0x29ecb71: mov    rbx,rax
    0x29ecb74: mov    rdi,rsp
    0x29ecb77: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ecb7c: mov    rdi,rbx
    0x29ecb7f: call   1f76d40 <_Unwind_Resume@plt>
    0x29ecb84: mov    rbx,rax
    0x29ecb87: lea    rdi,[rsp+0x10]
    0x29ecb8c: call   1e5c0e0 <std::__1::function<void (GameCore::RandomEventTypes)>::~function()@plt>
    0x29ecb91: mov    rdi,rbx
    0x29ecb94: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29ecb00";
}
// XP2 pending 0x29ecc50
void c6::history::Dispatcher::Listen<GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes)> >(GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes)> slot) {
    /* XP2 assembly
    0x29ecc50: push   r15
    0x29ecc52: push   r14
    0x29ecc54: push   rbx
    0x29ecc55: sub    rsp,0x40
    0x29ecc59: mov    r14,rsi
    0x29ecc5c: mov    rbx,rdi
    0x29ecc5f: lea    r15,[rsp+0x10]
    0x29ecc64: mov    rdi,r15
    0x29ecc67: mov    rsi,rdx
    0x29ecc6a: call   1f95b50 <std::__1::function<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes)>::function(std::__1::function<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes)> const&)@plt>
    0x29ecc6f: mov    rdi,rsp
    0x29ecc72: mov    rsi,r14
    0x29ecc75: mov    rdx,r15
    0x29ecc78: call   1e7d910 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes)>)@plt>
    0x29ecc7d: lea    rdi,[rsp+0x10]
    0x29ecc82: call   1f83e40 <std::__1::function<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes)>::~function()@plt>
    0x29ecc87: mov    rdi,QWORD PTR [rbx+0x10]
    0x29ecc8b: cmp    rdi,QWORD PTR [rbx+0x18]
    0x29ecc8f: jae    29ecca0
    0x29ecc91: mov    rsi,rsp
    0x29ecc94: call   1f90bf0 <GameCore::Message::Handle::Handle(GameCore::Message::Handle&&)@plt>
    0x29ecc99: add    QWORD PTR [rbx+0x10],0x10
    0x29ecc9e: jmp    29eccaf
    0x29ecca0: add    rbx,0x8
    0x29ecca4: mov    rsi,rsp
    0x29ecca7: mov    rdi,rbx
    0x29eccaa: call   1e81d70 <void std::__1::vector<GameCore::Message::Handle, std::__1::allocator<GameCore::Message::Handle> >::__emplace_back_slow_path<GameCore::Message::Handle>(GameCore::Message::Handle&&)@plt>
    0x29eccaf: mov    rdi,rsp
    0x29eccb2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29eccb7: add    rsp,0x40
    0x29eccbb: pop    rbx
    0x29eccbc: pop    r14
    0x29eccbe: pop    r15
    0x29eccc0: ret
    0x29eccc1: mov    rbx,rax
    0x29eccc4: mov    rdi,rsp
    0x29eccc7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ecccc: mov    rdi,rbx
    0x29ecccf: call   1f76d40 <_Unwind_Resume@plt>
    0x29eccd4: mov    rbx,rax
    0x29eccd7: lea    rdi,[rsp+0x10]
    0x29eccdc: call   1f83e40 <std::__1::function<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes)>::~function()@plt>
    0x29ecce1: mov    rdi,rbx
    0x29ecce4: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29ecc50";
}
// XP2 pending 0x29ecd50
void c6::history::Dispatcher::Listen<GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::Player::Instance *, GameCore::TechTypes)> >(GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (GameCore::Player::Instance *, GameCore::TechTypes)> slot) {
    /* XP2 assembly
    0x29ecd50: push   r15
    0x29ecd52: push   r14
    0x29ecd54: push   rbx
    0x29ecd55: sub    rsp,0x40
    0x29ecd59: mov    r14,rsi
    0x29ecd5c: mov    rbx,rdi
    0x29ecd5f: lea    r15,[rsp+0x10]
    0x29ecd64: mov    rdi,r15
    0x29ecd67: mov    rsi,rdx
    0x29ecd6a: call   1f23d30 <std::__1::function<void (GameCore::Player::Instance*, GameCore::TechTypes)>::function(std::__1::function<void (GameCore::Player::Instance*, GameCore::TechTypes)> const&)@plt>
    0x29ecd6f: mov    rdi,rsp
    0x29ecd72: mov    rsi,r14
    0x29ecd75: mov    rdx,r15
    0x29ecd78: call   1f10490 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance*, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Player::Instance*, GameCore::TechTypes)>)@plt>
    0x29ecd7d: lea    rdi,[rsp+0x10]
    0x29ecd82: call   1edb730 <std::__1::function<void (GameCore::Player::Instance*, GameCore::TechTypes)>::~function()@plt>
    0x29ecd87: mov    rdi,QWORD PTR [rbx+0x10]
    0x29ecd8b: cmp    rdi,QWORD PTR [rbx+0x18]
    0x29ecd8f: jae    29ecda0
    0x29ecd91: mov    rsi,rsp
    0x29ecd94: call   1f90bf0 <GameCore::Message::Handle::Handle(GameCore::Message::Handle&&)@plt>
    0x29ecd99: add    QWORD PTR [rbx+0x10],0x10
    0x29ecd9e: jmp    29ecdaf
    0x29ecda0: add    rbx,0x8
    0x29ecda4: mov    rsi,rsp
    0x29ecda7: mov    rdi,rbx
    0x29ecdaa: call   1e81d70 <void std::__1::vector<GameCore::Message::Handle, std::__1::allocator<GameCore::Message::Handle> >::__emplace_back_slow_path<GameCore::Message::Handle>(GameCore::Message::Handle&&)@plt>
    0x29ecdaf: mov    rdi,rsp
    0x29ecdb2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ecdb7: add    rsp,0x40
    0x29ecdbb: pop    rbx
    0x29ecdbc: pop    r14
    0x29ecdbe: pop    r15
    0x29ecdc0: ret
    0x29ecdc1: mov    rbx,rax
    0x29ecdc4: mov    rdi,rsp
    0x29ecdc7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ecdcc: mov    rdi,rbx
    0x29ecdcf: call   1f76d40 <_Unwind_Resume@plt>
    0x29ecdd4: mov    rbx,rax
    0x29ecdd7: lea    rdi,[rsp+0x10]
    0x29ecddc: call   1edb730 <std::__1::function<void (GameCore::Player::Instance*, GameCore::TechTypes)>::~function()@plt>
    0x29ecde1: mov    rdi,rbx
    0x29ecde4: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29ecd50";
}
// XP2 pending 0x29ece40
void c6::history::Dispatcher::Listen<GameCore::Message::Signal<void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool)> >(GameCore::Message::Signal<void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool)> slot) {
    /* XP2 assembly
    0x29ece40: push   r15
    0x29ece42: push   r14
    0x29ece44: push   rbx
    0x29ece45: sub    rsp,0x40
    0x29ece49: mov    r14,rsi
    0x29ece4c: mov    rbx,rdi
    0x29ece4f: lea    r15,[rsp+0x10]
    0x29ece54: mov    rdi,r15
    0x29ece57: mov    rsi,rdx
    0x29ece5a: call   1eb9b50 <std::__1::function<void (GameCore::City::Instance const&, GameCore::PlayerTypes, bool)>::function(std::__1::function<void (GameCore::City::Instance const&, GameCore::PlayerTypes, bool)> const&)@plt>
    0x29ece5f: mov    rdi,rsp
    0x29ece62: mov    rsi,r14
    0x29ece65: mov    rdx,r15
    0x29ece68: call   1e2ae40 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::City::Instance const&, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::City::Instance const&, GameCore::PlayerTypes, bool)>)@plt>
    0x29ece6d: lea    rdi,[rsp+0x10]
    0x29ece72: call   1f13550 <std::__1::function<void (GameCore::City::Instance const&, GameCore::PlayerTypes, bool)>::~function()@plt>
    0x29ece77: mov    rdi,QWORD PTR [rbx+0x10]
    0x29ece7b: cmp    rdi,QWORD PTR [rbx+0x18]
    0x29ece7f: jae    29ece90
    0x29ece81: mov    rsi,rsp
    0x29ece84: call   1f90bf0 <GameCore::Message::Handle::Handle(GameCore::Message::Handle&&)@plt>
    0x29ece89: add    QWORD PTR [rbx+0x10],0x10
    0x29ece8e: jmp    29ece9f
    0x29ece90: add    rbx,0x8
    0x29ece94: mov    rsi,rsp
    0x29ece97: mov    rdi,rbx
    0x29ece9a: call   1e81d70 <void std::__1::vector<GameCore::Message::Handle, std::__1::allocator<GameCore::Message::Handle> >::__emplace_back_slow_path<GameCore::Message::Handle>(GameCore::Message::Handle&&)@plt>
    0x29ece9f: mov    rdi,rsp
    0x29ecea2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ecea7: add    rsp,0x40
    0x29eceab: pop    rbx
    0x29eceac: pop    r14
    0x29eceae: pop    r15
    0x29eceb0: ret
    0x29eceb1: mov    rbx,rax
    0x29eceb4: mov    rdi,rsp
    0x29eceb7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ecebc: mov    rdi,rbx
    0x29ecebf: call   1f76d40 <_Unwind_Resume@plt>
    0x29ecec4: mov    rbx,rax
    0x29ecec7: lea    rdi,[rsp+0x10]
    0x29ececc: call   1f13550 <std::__1::function<void (GameCore::City::Instance const&, GameCore::PlayerTypes, bool)>::~function()@plt>
    0x29eced1: mov    rdi,rbx
    0x29eced4: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29ece40";
}
// XP2 pending 0x29ecf40
void c6::history::Dispatcher::Listen<GameCore::Message::Signal<void (const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (const GameCore::Unit::Instance *)> >(GameCore::Message::Signal<void (const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (const GameCore::Unit::Instance *)> slot) {
    /* XP2 assembly
    0x29ecf40: push   r15
    0x29ecf42: push   r14
    0x29ecf44: push   rbx
    0x29ecf45: sub    rsp,0x40
    0x29ecf49: mov    r14,rsi
    0x29ecf4c: mov    rbx,rdi
    0x29ecf4f: lea    r15,[rsp+0x10]
    0x29ecf54: mov    rdi,r15
    0x29ecf57: mov    rsi,rdx
    0x29ecf5a: call   1fa6ee0 <std::__1::function<void (GameCore::Unit::Instance const*)>::function(std::__1::function<void (GameCore::Unit::Instance const*)> const&)@plt>
    0x29ecf5f: mov    rdi,rsp
    0x29ecf62: mov    rsi,r14
    0x29ecf65: mov    rdx,r15
    0x29ecf68: call   1f576e0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Unit::Instance const*)>)@plt>
    0x29ecf6d: lea    rdi,[rsp+0x10]
    0x29ecf72: call   1eab5f0 <std::__1::function<void (GameCore::Unit::Instance const*)>::~function()@plt>
    0x29ecf77: mov    rdi,QWORD PTR [rbx+0x10]
    0x29ecf7b: cmp    rdi,QWORD PTR [rbx+0x18]
    0x29ecf7f: jae    29ecf90
    0x29ecf81: mov    rsi,rsp
    0x29ecf84: call   1f90bf0 <GameCore::Message::Handle::Handle(GameCore::Message::Handle&&)@plt>
    0x29ecf89: add    QWORD PTR [rbx+0x10],0x10
    0x29ecf8e: jmp    29ecf9f
    0x29ecf90: add    rbx,0x8
    0x29ecf94: mov    rsi,rsp
    0x29ecf97: mov    rdi,rbx
    0x29ecf9a: call   1e81d70 <void std::__1::vector<GameCore::Message::Handle, std::__1::allocator<GameCore::Message::Handle> >::__emplace_back_slow_path<GameCore::Message::Handle>(GameCore::Message::Handle&&)@plt>
    0x29ecf9f: mov    rdi,rsp
    0x29ecfa2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ecfa7: add    rsp,0x40
    0x29ecfab: pop    rbx
    0x29ecfac: pop    r14
    0x29ecfae: pop    r15
    0x29ecfb0: ret
    0x29ecfb1: mov    rbx,rax
    0x29ecfb4: mov    rdi,rsp
    0x29ecfb7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ecfbc: mov    rdi,rbx
    0x29ecfbf: call   1f76d40 <_Unwind_Resume@plt>
    0x29ecfc4: mov    rbx,rax
    0x29ecfc7: lea    rdi,[rsp+0x10]
    0x29ecfcc: call   1eab5f0 <std::__1::function<void (GameCore::Unit::Instance const*)>::~function()@plt>
    0x29ecfd1: mov    rdi,rbx
    0x29ecfd4: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29ecf40";
}
// XP2 pending 0x29ed080
void c6::history::Dispatcher::Listen<GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (const GameCore::Unit::Instance *, const GameCore::City::Instance *)> >(GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (const GameCore::Unit::Instance *, const GameCore::City::Instance *)> slot) {
    /* XP2 assembly
    0x29ed080: push   r15
    0x29ed082: push   r14
    0x29ed084: push   rbx
    0x29ed085: sub    rsp,0x70
    0x29ed089: mov    r14,rsi
    0x29ed08c: mov    rbx,rdi
    0x29ed08f: lea    r15,[rsp+0x40]
    0x29ed094: mov    rdi,r15
    0x29ed097: mov    rsi,rdx
    0x29ed09a: call   1e3e1f0 <std::__1::function<void (GameCore::Unit::Instance const*, GameCore::City::Instance const*)>::function(std::__1::function<void (GameCore::Unit::Instance const*, GameCore::City::Instance const*)> const&)@plt>
    0x29ed09f: lea    rdi,[rsp+0x10]
    0x29ed0a4: mov    rsi,r15
    0x29ed0a7: call   1e3f2b0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::City::Instance const*)>::function<std::__1::function<void (GameCore::Unit::Instance const*, GameCore::City::Instance const*)>, void>(std::__1::function<void (GameCore::Unit::Instance const*, GameCore::City::Instance const*)>)@plt>
    0x29ed0ac: mov    rdi,rsp
    0x29ed0af: lea    rdx,[rsp+0x10]
    0x29ed0b4: mov    rsi,r14
    0x29ed0b7: call   1f05340 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::City::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Unit::Instance*, GameCore::City::Instance const*)>)@plt>
    0x29ed0bc: lea    rdi,[rsp+0x10]
    0x29ed0c1: call   1f96ee0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::City::Instance const*)>::~function()@plt>
    0x29ed0c6: lea    rdi,[rsp+0x40]
    0x29ed0cb: call   1f9d7d0 <std::__1::function<void (GameCore::Unit::Instance const*, GameCore::City::Instance const*)>::~function()@plt>
    0x29ed0d0: mov    rdi,QWORD PTR [rbx+0x10]
    0x29ed0d4: cmp    rdi,QWORD PTR [rbx+0x18]
    0x29ed0d8: jae    29ed0e9
    0x29ed0da: mov    rsi,rsp
    0x29ed0dd: call   1f90bf0 <GameCore::Message::Handle::Handle(GameCore::Message::Handle&&)@plt>
    0x29ed0e2: add    QWORD PTR [rbx+0x10],0x10
    0x29ed0e7: jmp    29ed0f8
    0x29ed0e9: add    rbx,0x8
    0x29ed0ed: mov    rsi,rsp
    0x29ed0f0: mov    rdi,rbx
    0x29ed0f3: call   1e81d70 <void std::__1::vector<GameCore::Message::Handle, std::__1::allocator<GameCore::Message::Handle> >::__emplace_back_slow_path<GameCore::Message::Handle>(GameCore::Message::Handle&&)@plt>
    0x29ed0f8: mov    rdi,rsp
    0x29ed0fb: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ed100: add    rsp,0x70
    0x29ed104: pop    rbx
    0x29ed105: pop    r14
    0x29ed107: pop    r15
    0x29ed109: ret
    0x29ed10a: mov    rbx,rax
    0x29ed10d: mov    rdi,rsp
    0x29ed110: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ed115: mov    rdi,rbx
    0x29ed118: call   1f76d40 <_Unwind_Resume@plt>
    0x29ed11d: mov    rbx,rax
    0x29ed120: lea    rdi,[rsp+0x10]
    0x29ed125: call   1f96ee0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::City::Instance const*)>::~function()@plt>
    0x29ed12a: jmp    29ed12f
    0x29ed12c: mov    rbx,rax
    0x29ed12f: lea    rdi,[rsp+0x40]
    0x29ed134: call   1f9d7d0 <std::__1::function<void (GameCore::Unit::Instance const*, GameCore::City::Instance const*)>::~function()@plt>
    0x29ed139: mov    rdi,rbx
    0x29ed13c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29ed080";
}
// XP2 pending 0x29ed1c0
void c6::history::Dispatcher::Listen<GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (const GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes)> >(GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (const GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes)> slot) {
    /* XP2 assembly
    0x29ed1c0: push   r15
    0x29ed1c2: push   r14
    0x29ed1c4: push   rbx
    0x29ed1c5: sub    rsp,0x70
    0x29ed1c9: mov    r14,rsi
    0x29ed1cc: mov    rbx,rdi
    0x29ed1cf: lea    r15,[rsp+0x40]
    0x29ed1d4: mov    rdi,r15
    0x29ed1d7: mov    rsi,rdx
    0x29ed1da: call   1f86540 <std::__1::function<void (GameCore::Unit::Instance const*, GameCore::PlotCoord const&, int, GameCore::RockBandResultTypes)>::function(std::__1::function<void (GameCore::Unit::Instance const*, GameCore::PlotCoord const&, int, GameCore::RockBandResultTypes)> const&)@plt>
    0x29ed1df: lea    rdi,[rsp+0x10]
    0x29ed1e4: mov    rsi,r15
    0x29ed1e7: call   1ecd1f0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::PlotCoord const&, int, GameCore::RockBandResultTypes)>::function<std::__1::function<void (GameCore::Unit::Instance const*, GameCore::PlotCoord const&, int, GameCore::RockBandResultTypes)>, void>(std::__1::function<void (GameCore::Unit::Instance const*, GameCore::PlotCoord const&, int, GameCore::RockBandResultTypes)>)@plt>
    0x29ed1ec: mov    rdi,rsp
    0x29ed1ef: lea    rdx,[rsp+0x10]
    0x29ed1f4: mov    rsi,r14
    0x29ed1f7: call   1fb2bc0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*, GameCore::PlotCoord const&, int, GameCore::RockBandResultTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Unit::Instance*, GameCore::PlotCoord const&, int, GameCore::RockBandResultTypes)>)@plt>
    0x29ed1fc: lea    rdi,[rsp+0x10]
    0x29ed201: call   1e465c0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::PlotCoord const&, int, GameCore::RockBandResultTypes)>::~function()@plt>
    0x29ed206: lea    rdi,[rsp+0x40]
    0x29ed20b: call   1f81c40 <std::__1::function<void (GameCore::Unit::Instance const*, GameCore::PlotCoord const&, int, GameCore::RockBandResultTypes)>::~function()@plt>
    0x29ed210: mov    rdi,QWORD PTR [rbx+0x10]
    0x29ed214: cmp    rdi,QWORD PTR [rbx+0x18]
    0x29ed218: jae    29ed229
    0x29ed21a: mov    rsi,rsp
    0x29ed21d: call   1f90bf0 <GameCore::Message::Handle::Handle(GameCore::Message::Handle&&)@plt>
    0x29ed222: add    QWORD PTR [rbx+0x10],0x10
    0x29ed227: jmp    29ed238
    0x29ed229: add    rbx,0x8
    0x29ed22d: mov    rsi,rsp
    0x29ed230: mov    rdi,rbx
    0x29ed233: call   1e81d70 <void std::__1::vector<GameCore::Message::Handle, std::__1::allocator<GameCore::Message::Handle> >::__emplace_back_slow_path<GameCore::Message::Handle>(GameCore::Message::Handle&&)@plt>
    0x29ed238: mov    rdi,rsp
    0x29ed23b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ed240: add    rsp,0x70
    0x29ed244: pop    rbx
    0x29ed245: pop    r14
    0x29ed247: pop    r15
    0x29ed249: ret
    0x29ed24a: mov    rbx,rax
    0x29ed24d: mov    rdi,rsp
    0x29ed250: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ed255: mov    rdi,rbx
    0x29ed258: call   1f76d40 <_Unwind_Resume@plt>
    0x29ed25d: mov    rbx,rax
    0x29ed260: lea    rdi,[rsp+0x10]
    0x29ed265: call   1e465c0 <std::__1::function<void (GameCore::Unit::Instance*, GameCore::PlotCoord const&, int, GameCore::RockBandResultTypes)>::~function()@plt>
    0x29ed26a: jmp    29ed26f
    0x29ed26c: mov    rbx,rax
    0x29ed26f: lea    rdi,[rsp+0x40]
    0x29ed274: call   1f81c40 <std::__1::function<void (GameCore::Unit::Instance const*, GameCore::PlotCoord const&, int, GameCore::RockBandResultTypes)>::~function()@plt>
    0x29ed279: mov    rdi,rbx
    0x29ed27c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29ed1c0";
}
// XP2 pending 0x29ed300
void c6::history::Dispatcher::Listen<GameCore::Message::Signal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes)> >(GameCore::Message::Signal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes)> slot) {
    /* XP2 assembly
    0x29ed300: push   r15
    0x29ed302: push   r14
    0x29ed304: push   rbx
    0x29ed305: sub    rsp,0x40
    0x29ed309: mov    r14,rsi
    0x29ed30c: mov    rbx,rdi
    0x29ed30f: lea    r15,[rsp+0x10]
    0x29ed314: mov    rdi,r15
    0x29ed317: mov    rsi,rdx
    0x29ed31a: call   1e5f050 <std::__1::function<void (GameCore::Congress::Manager&, GameCore::Congress::Resolution const&, GameCore::PlayerTypes)>::function(std::__1::function<void (GameCore::Congress::Manager&, GameCore::Congress::Resolution const&, GameCore::PlayerTypes)> const&)@plt>
    0x29ed31f: mov    rdi,rsp
    0x29ed322: mov    rsi,r14
    0x29ed325: mov    rdx,r15
    0x29ed328: call   1f0d0d0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager&, GameCore::Congress::Resolution const&, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Congress::Manager&, GameCore::Congress::Resolution const&, GameCore::PlayerTypes)>)@plt>
    0x29ed32d: lea    rdi,[rsp+0x10]
    0x29ed332: call   1f92440 <std::__1::function<void (GameCore::Congress::Manager&, GameCore::Congress::Resolution const&, GameCore::PlayerTypes)>::~function()@plt>
    0x29ed337: mov    rdi,QWORD PTR [rbx+0x10]
    0x29ed33b: cmp    rdi,QWORD PTR [rbx+0x18]
    0x29ed33f: jae    29ed350
    0x29ed341: mov    rsi,rsp
    0x29ed344: call   1f90bf0 <GameCore::Message::Handle::Handle(GameCore::Message::Handle&&)@plt>
    0x29ed349: add    QWORD PTR [rbx+0x10],0x10
    0x29ed34e: jmp    29ed35f
    0x29ed350: add    rbx,0x8
    0x29ed354: mov    rsi,rsp
    0x29ed357: mov    rdi,rbx
    0x29ed35a: call   1e81d70 <void std::__1::vector<GameCore::Message::Handle, std::__1::allocator<GameCore::Message::Handle> >::__emplace_back_slow_path<GameCore::Message::Handle>(GameCore::Message::Handle&&)@plt>
    0x29ed35f: mov    rdi,rsp
    0x29ed362: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ed367: add    rsp,0x40
    0x29ed36b: pop    rbx
    0x29ed36c: pop    r14
    0x29ed36e: pop    r15
    0x29ed370: ret
    0x29ed371: mov    rbx,rax
    0x29ed374: mov    rdi,rsp
    0x29ed377: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ed37c: mov    rdi,rbx
    0x29ed37f: call   1f76d40 <_Unwind_Resume@plt>
    0x29ed384: mov    rbx,rax
    0x29ed387: lea    rdi,[rsp+0x10]
    0x29ed38c: call   1f92440 <std::__1::function<void (GameCore::Congress::Manager&, GameCore::Congress::Resolution const&, GameCore::PlayerTypes)>::~function()@plt>
    0x29ed391: mov    rdi,rbx
    0x29ed394: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29ed300";
}
// XP2 pending 0x29ed3f0
void c6::history::Dispatcher::Listen<GameCore::Message::Signal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &)> >(GameCore::Message::Signal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &)> slot) {
    /* XP2 assembly
    0x29ed3f0: push   r15
    0x29ed3f2: push   r14
    0x29ed3f4: push   rbx
    0x29ed3f5: sub    rsp,0x40
    0x29ed3f9: mov    r14,rsi
    0x29ed3fc: mov    rbx,rdi
    0x29ed3ff: lea    r15,[rsp+0x10]
    0x29ed404: mov    rdi,r15
    0x29ed407: mov    rsi,rdx
    0x29ed40a: call   1e66550 <std::__1::function<void (GameCore::Congress::Manager&, GameCore::Congress::Resolution const&)>::function(std::__1::function<void (GameCore::Congress::Manager&, GameCore::Congress::Resolution const&)> const&)@plt>
    0x29ed40f: mov    rdi,rsp
    0x29ed412: mov    rsi,r14
    0x29ed415: mov    rdx,r15
    0x29ed418: call   1ed23e0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager&, GameCore::Congress::Resolution const&), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Congress::Manager&, GameCore::Congress::Resolution const&)>)@plt>
    0x29ed41d: lea    rdi,[rsp+0x10]
    0x29ed422: call   1f96ad0 <std::__1::function<void (GameCore::Congress::Manager&, GameCore::Congress::Resolution const&)>::~function()@plt>
    0x29ed427: mov    rdi,QWORD PTR [rbx+0x10]
    0x29ed42b: cmp    rdi,QWORD PTR [rbx+0x18]
    0x29ed42f: jae    29ed440
    0x29ed431: mov    rsi,rsp
    0x29ed434: call   1f90bf0 <GameCore::Message::Handle::Handle(GameCore::Message::Handle&&)@plt>
    0x29ed439: add    QWORD PTR [rbx+0x10],0x10
    0x29ed43e: jmp    29ed44f
    0x29ed440: add    rbx,0x8
    0x29ed444: mov    rsi,rsp
    0x29ed447: mov    rdi,rbx
    0x29ed44a: call   1e81d70 <void std::__1::vector<GameCore::Message::Handle, std::__1::allocator<GameCore::Message::Handle> >::__emplace_back_slow_path<GameCore::Message::Handle>(GameCore::Message::Handle&&)@plt>
    0x29ed44f: mov    rdi,rsp
    0x29ed452: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ed457: add    rsp,0x40
    0x29ed45b: pop    rbx
    0x29ed45c: pop    r14
    0x29ed45e: pop    r15
    0x29ed460: ret
    0x29ed461: mov    rbx,rax
    0x29ed464: mov    rdi,rsp
    0x29ed467: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29ed46c: mov    rdi,rbx
    0x29ed46f: call   1f76d40 <_Unwind_Resume@plt>
    0x29ed474: mov    rbx,rax
    0x29ed477: lea    rdi,[rsp+0x10]
    0x29ed47c: call   1f96ad0 <std::__1::function<void (GameCore::Congress::Manager&, GameCore::Congress::Resolution const&)>::~function()@plt>
    0x29ed481: mov    rdi,rbx
    0x29ed484: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29ed3f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::History::Manager
// XP2 pending 0x29dbb70
c6::history::Manager::~Manager() {
    /* XP2 assembly
    0x29dbb70: push   rbx
    0x29dbb71: mov    rbx,rdi
    0x29dbb74: call   1f9b3d0 <GameCore::Game::History::Manager::~Manager()@plt>
    0x29dbb79: mov    rdi,rbx
    0x29dbb7c: pop    rbx
    0x29dbb7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x29dbb70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::History::Moment
// XP2 pending 0x29dfba0
AutoVariableString c6::history::Moment::toString() const {
    /* XP2 assembly
    0x29dfba0: push   rbp
    0x29dfba1: push   r15
    0x29dfba3: push   r14
    0x29dfba5: push   r13
    0x29dfba7: push   r12
    0x29dfba9: push   rbx
    0x29dfbaa: sub    rsp,0x38
    0x29dfbae: mov    r15,rsi
    0x29dfbb1: mov    r14,rdi
    0x29dfbb4: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x29dfbb9: mov    esi,0x100
    0x29dfbbe: mov    rdi,r14
    0x29dfbc1: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x29dfbc6: mov    eax,DWORD PTR [r15]
    0x29dfbc9: mov    DWORD PTR [rsp+0xc],eax
    0x29dfbcd: mov    eax,DWORD PTR [r15+0x4]
    0x29dfbd1: mov    DWORD PTR [rsp+0x8],eax
    0x29dfbd5: mov    eax,DWORD PTR [r15+0x8]
    0x29dfbd9: mov    DWORD PTR [rsp+0x4],eax
    0x29dfbdd: mov    ebp,DWORD PTR [r15+0xc]
    0x29dfbe1: mov    eax,DWORD PTR [r15+0x10]
    0x29dfbe5: mov    QWORD PTR [rsp+0x30],rax
    0x29dfbea: mov    eax,DWORD PTR [r15+0x14]
    0x29dfbee: mov    QWORD PTR [rsp+0x28],rax
    0x29dfbf3: mov    eax,DWORD PTR [r15+0x18]
    0x29dfbf7: mov    QWORD PTR [rsp+0x20],rax
    0x29dfbfc: mov    eax,DWORD PTR [r15+0x1c]
    0x29dfc00: mov    QWORD PTR [rsp+0x18],rax
    0x29dfc05: movzx  eax,BYTE PTR [r15+0x20]
    0x29dfc0a: mov    QWORD PTR [rsp+0x10],rax
    0x29dfc0f: lea    rdi,[r15+0x48]
    0x29dfc13: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x29dfc18: mov    r12,rax
    0x29dfc1b: lea    rdi,[r15+0x50]
    0x29dfc1f: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x29dfc24: mov    r13,rax
    0x29dfc27: lea    rdi,[r15+0x58]
    0x29dfc2b: call   1f3d700 <String::Base<(String::Encoding)1>::c_str() const@plt>
    0x29dfc30: mov    rbx,rax
    0x29dfc33: lea    rsi,[rip+0x56b2ee]        # 2f4af28 <Serialization::CurrentVersion+0x4>
    0x29dfc3a: mov    eax,0x0
    0x29dfc3f: mov    rdi,r14
    0x29dfc42: mov    edx,DWORD PTR [rsp+0xc]
    0x29dfc46: mov    ecx,DWORD PTR [rsp+0x8]
    0x29dfc4a: mov    r8d,DWORD PTR [rsp+0x4]
    0x29dfc4f: mov    r9d,ebp
    0x29dfc52: push   rbx
    0x29dfc53: push   r13
    0x29dfc55: push   r12
    0x29dfc57: push   QWORD PTR [rsp+0x28]
    0x29dfc5b: push   QWORD PTR [rsp+0x38]
    0x29dfc5f: push   QWORD PTR [rsp+0x48]
    0x29dfc63: push   QWORD PTR [rsp+0x58]
    0x29dfc67: push   QWORD PTR [rsp+0x68]
    0x29dfc6b: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x29dfc70: add    rsp,0x40
    0x29dfc74: lea    rsi,[rip+0x56b3a4]        # 2f4b01f <Serialization::CurrentVersion+0xfb>
    0x29dfc7b: mov    rdi,r14
    0x29dfc7e: call   1f84650 <eastl::basic_string<char, eastl::allocator>::append(char const*)@plt>
    0x29dfc83: add    r15,0x28
    0x29dfc87: mov    rdi,r15
    0x29dfc8a: call   1e16ff0 <eastl::vector<eastl::pair<GameCore::MomentDataTypes, int>, eastl::allocator>::begin() const@plt>
    0x29dfc8f: mov    rbx,rax
    0x29dfc92: mov    rdi,r15
    0x29dfc95: call   1ec60b0 <eastl::vector<eastl::pair<GameCore::MomentDataTypes, int>, eastl::allocator>::end() const@plt>
    0x29dfc9a: cmp    rbx,rax
    0x29dfc9d: je     29dfceb
    0x29dfc9f: lea    r12,[rip+0x5bb51d]        # 2f9b1c3 <typeinfo name for GameCore::Game::SecretSocietyManager+0xc3>
    0x29dfca6: lea    r13,[rip+0x4244a0]        # 2e0414d <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x5ad>
    0x29dfcad: nop    DWORD PTR [rax]
    0x29dfcb0: mov    rdi,r15
    0x29dfcb3: call   1e16ff0 <eastl::vector<eastl::pair<GameCore::MomentDataTypes, int>, eastl::allocator>::begin() const@plt>
    0x29dfcb8: cmp    rbx,rax
    0x29dfcbb: je     29dfcc8
    0x29dfcbd: mov    rdi,r14
    0x29dfcc0: mov    rsi,r13
    0x29dfcc3: call   1f84650 <eastl::basic_string<char, eastl::allocator>::append(char const*)@plt>
    0x29dfcc8: mov    edx,DWORD PTR [rbx]
    0x29dfcca: mov    ecx,DWORD PTR [rbx+0x4]
    0x29dfccd: xor    eax,eax
    0x29dfccf: mov    rdi,r14
    0x29dfcd2: mov    rsi,r12
    0x29dfcd5: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x29dfcda: mov    rdi,r15
    0x29dfcdd: call   1ec60b0 <eastl::vector<eastl::pair<GameCore::MomentDataTypes, int>, eastl::allocator>::end() const@plt>
    0x29dfce2: add    rbx,0x8
    0x29dfce6: cmp    rbx,rax
    0x29dfce9: jne    29dfcb0
    0x29dfceb: lea    rsi,[rip+0x4b60c8]        # 2e95dba <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x68a>
    0x29dfcf2: mov    rdi,r14
    0x29dfcf5: call   1f84650 <eastl::basic_string<char, eastl::allocator>::append(char const*)@plt>
    0x29dfcfa: mov    rax,r14
    0x29dfcfd: add    rsp,0x38
    0x29dfd01: pop    rbx
    0x29dfd02: pop    r12
    0x29dfd04: pop    r13
    0x29dfd06: pop    r14
    0x29dfd08: pop    r15
    0x29dfd0a: pop    rbp
    0x29dfd0b: ret
    0x29dfd0c: jmp    29dfd0e
    0x29dfd0e: mov    rbx,rax
    0x29dfd11: mov    rdi,r14
    0x29dfd14: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x29dfd19: mov    rdi,rbx
    0x29dfd1c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29dfba0";
}
// XP2 pending 0x29dfe70
Localization::String c6::history::Moment::GenerateInstanceDescription() const {
    /* XP2 assembly
    0x29dfe70: push   rbp
    0x29dfe71: push   r15
    0x29dfe73: push   r14
    0x29dfe75: push   r13
    0x29dfe77: push   r12
    0x29dfe79: push   rbx
    0x29dfe7a: sub    rsp,0x208
    0x29dfe81: mov    rbp,rsi
    0x29dfe84: mov    r14,rdi
    0x29dfe87: call   1f25ae0 <GameCore::Definitions::GetMomentDefinitions()@plt>
    0x29dfe8c: mov    rbx,rax
    0x29dfe8f: mov    rdi,rbp
    0x29dfe92: call   1e7ad80 <GameCore::Game::History::Moment::GetType() const@plt>
    0x29dfe97: mov    rdi,rbx
    0x29dfe9a: mov    esi,eax
    0x29dfe9c: call   1e54e20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Moment>::Find(unsigned int) const@plt>
    0x29dfea1: mov    r15,rax
    0x29dfea4: test   r15,r15
    0x29dfea7: je     29e0f9c
    0x29dfead: mov    rdi,r15
    0x29dfeb0: call   1f55120 <GameCore::Definition::Moment::GetInstanceDescription() const@plt>
    0x29dfeb5: test   rax,rax
    0x29dfeb8: je     29e0fad
    0x29dfebe: mov    rdi,r15
    0x29dfec1: call   1f55120 <GameCore::Definition::Moment::GetInstanceDescription() const@plt>
    0x29dfec6: lea    rdi,[rsp+0x108]
    0x29dfece: mov    rsi,rax
    0x29dfed1: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29dfed6: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x29dfedb: mov    rbx,rax
    0x29dfede: mov    rdi,rbp
    0x29dfee1: call   1f3e640 <GameCore::Game::History::Moment::GetActingPlayerID() const@plt>
    0x29dfee6: mov    rdi,rbx
    0x29dfee9: mov    esi,eax
    0x29dfeeb: call   1ed3bb0 <GameCore::Player::Manager::GetValidPlayer(GameCore::PlayerTypes) const@plt>
    0x29dfef0: mov    rbx,rax
    0x29dfef3: test   rbx,rbx
    0x29dfef6: je     29dff76
    0x29dfef8: mov    rdi,rbx
    0x29dfefb: call   1e93b50 <GameCore::Player::Instance::GetName() const@plt>
    0x29dff00: lea    rdi,[rsp+0x108]
    0x29dff08: mov    rsi,rax
    0x29dff0b: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29dff10: lea    rdi,[rsp+0x108]
    0x29dff18: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x29dff1d: lea    rdx,[rip+0x56b10a]        # 2f4b02e <Serialization::CurrentVersion+0x10a>
    0x29dff24: lea    rdi,[rsp+0x108]
    0x29dff2c: mov    esi,eax
    0x29dff2e: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x29dff33: mov    rdi,rbx
    0x29dff36: call   1e816b0 <GameCore::Player::Instance::GetConfiguration() const@plt>
    0x29dff3b: mov    rdi,rax
    0x29dff3e: call   1fb8fc8 <GameCore::Configuration::Player::Instance::GetCivilizationShortDescription() const@plt>
    0x29dff43: lea    rdi,[rsp+0x108]
    0x29dff4b: mov    rsi,rax
    0x29dff4e: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29dff53: lea    rdi,[rsp+0x108]
    0x29dff5b: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x29dff60: lea    rdx,[rip+0x56b0de]        # 2f4b045 <Serialization::CurrentVersion+0x121>
    0x29dff67: lea    rdi,[rsp+0x108]
    0x29dff6f: mov    esi,eax
    0x29dff71: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x29dff76: lea    rbx,[rbp+0x48]
    0x29dff7a: lea    rsi,[rip+0x41cdd1]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x29dff81: mov    rdi,rbx
    0x29dff84: call   1e91dd0 <String::Base<(String::Encoding)0>::Compare(char const*) const@plt>
    0x29dff89: test   eax,eax
    0x29dff8b: je     29dffc8
    0x29dff8d: mov    rdi,rbx
    0x29dff90: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x29dff95: lea    rdi,[rsp+0x108]
    0x29dff9d: mov    rsi,rax
    0x29dffa0: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29dffa5: lea    rdi,[rsp+0x108]
    0x29dffad: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x29dffb2: lea    rdx,[rip+0x528236]        # 2f081ef <typeinfo name for GameCore::Cache::Emergency::EventStream::Manager+0x3f>
    0x29dffb9: lea    rdi,[rsp+0x108]
    0x29dffc1: mov    esi,eax
    0x29dffc3: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x29dffc8: lea    rbx,[rbp+0x50]
    0x29dffcc: lea    rsi,[rip+0x41cd7f]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x29dffd3: mov    rdi,rbx
    0x29dffd6: call   1e91dd0 <String::Base<(String::Encoding)0>::Compare(char const*) const@plt>
    0x29dffdb: test   eax,eax
    0x29dffdd: je     29e001a
    0x29dffdf: mov    rdi,rbx
    0x29dffe2: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x29dffe7: lea    rdi,[rsp+0x108]
    0x29dffef: mov    rsi,rax
    0x29dfff2: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29dfff7: lea    rdi,[rsp+0x108]
    0x29dffff: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x29e0004: lea    rdx,[rip+0x56b04e]        # 2f4b059 <Serialization::CurrentVersion+0x135>
    0x29e000b: lea    rdi,[rsp+0x108]
    0x29e0013: mov    esi,eax
    0x29e0015: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x29e001a: lea    rbx,[rbp+0x58]
    0x29e001e: lea    rsi,[rip+0x41cd2d]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x29e0025: mov    rdi,rbx
    0x29e0028: call   1f37220 <String::Base<(String::Encoding)1>::Compare(char const*) const@plt>
    0x29e002d: test   eax,eax
    0x29e002f: je     29e006c
    0x29e0031: mov    rdi,rbx
    0x29e0034: call   1f3d700 <String::Base<(String::Encoding)1>::c_str() const@plt>
    0x29e0039: lea    rdi,[rsp+0x108]
    0x29e0041: mov    rsi,rax
    0x29e0044: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29e0049: lea    rdi,[rsp+0x108]
    0x29e0051: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x29e0056: lea    rdx,[rip+0x56b00a]        # 2f4b067 <Serialization::CurrentVersion+0x143>
    0x29e005d: lea    rdi,[rsp+0x108]
    0x29e0065: mov    esi,eax
    0x29e0067: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x29e006c: add    rbp,0x28
    0x29e0070: mov    rdi,rbp
    0x29e0073: call   1e16ff0 <eastl::vector<eastl::pair<GameCore::MomentDataTypes, int>, eastl::allocator>::begin() const@plt>
    0x29e0078: mov    rbx,rax
    0x29e007b: mov    rdi,rbp
    0x29e007e: call   1ec60b0 <eastl::vector<eastl::pair<GameCore::MomentDataTypes, int>, eastl::allocator>::end() const@plt>
    0x29e0083: mov    r12,rax
    0x29e0086: cmp    rbx,r12
    0x29e0089: je     29e0f2d
    0x29e008f: lea    r13,[rsp+0x108]
    0x29e0097: nop    WORD PTR [rax+rax*1+0x0]
    0x29e00a0: mov    ebp,DWORD PTR [rbx+0x4]
    0x29e00a3: cmp    ebp,0xffffffff
    0x29e00a6: je     29e0f20
    0x29e00ac: mov    eax,DWORD PTR [rbx]
    0x29e00ae: cmp    eax,0x49a17d0
    0x29e00b3: jg     29e0140
    0x29e00b9: cmp    eax,0xc49926ab
    0x29e00be: jg     29e01c0
    0x29e00c4: cmp    eax,0xa6fe45c3
    0x29e00c9: jle    29e02aa
    0x29e00cf: cmp    eax,0xb68a2b27
    0x29e00d4: jg     29e0452
    0x29e00da: cmp    eax,0xa6fe45c4
    0x29e00df: je     29e05ce
    0x29e00e5: cmp    eax,0xad622ff5
    0x29e00ea: jne    29e0f20
    0x29e00f0: call   1e3eb40 <GameCore::Definitions::GetGovernmentDefinitions()@plt>
    0x29e00f5: mov    rdi,rax
    0x29e00f8: mov    esi,ebp
    0x29e00fa: call   1eeb9f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::Find(unsigned int) const@plt>
    0x29e00ff: test   rax,rax
    0x29e0102: je     29e0f20
    0x29e0108: mov    rdi,rax
    0x29e010b: call   1e59f20 <GameCore::Definition::Government::GetName() const@plt>
    0x29e0110: mov    rdi,r13
    0x29e0113: mov    rsi,rax
    0x29e0116: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29e011b: mov    rdi,r13
    0x29e011e: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x29e0123: mov    rdi,r13
    0x29e0126: mov    esi,eax
    0x29e0128: lea    rdx,[rip+0x4c2824]        # 2ea2953 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd223>
    0x29e012f: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x29e0134: jmp    29e0f20
    0x29e0139: nop    DWORD PTR [rax+0x0]
    0x29e0140: cmp    eax,0x52ab403d
    0x29e0145: jg     29e0235
    0x29e014b: cmp    eax,0x26009006
    0x29e0150: jle    29e0314
    0x29e0156: cmp    eax,0x3bda8bb8
    0x29e015b: jg     29e04b1
    0x29e0161: cmp    eax,0x26009007
    0x29e0166: je     29e064e
    0x29e016c: cmp    eax,0x35283dd0
    0x29e0171: jne    29e0f20
    0x29e0177: call   1f9baa0 <GameCore::Definitions::GetRandomEventDefinitions()@plt>
    0x29e017c: mov    rdi,rax
    0x29e017f: mov    esi,ebp
    0x29e0181: call   1e46530 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>::Find(unsigned int) const@plt>
    0x29e0186: test   rax,rax
    0x29e0189: je     29e0f20
    0x29e018f: mov    rdi,rax
    0x29e0192: call   1f987f0 <GameCore::Definition::RandomEvent::GetName() const@plt>
    0x29e0197: mov    rdi,r13
    0x29e019a: mov    rsi,rax
    0x29e019d: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29e01a2: mov    rdi,r13
    0x29e01a5: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x29e01aa: mov    rdi,r13
    0x29e01ad: mov    esi,eax
    0x29e01af: lea    rdx,[rip+0x56af69]        # 2f4b11f <Serialization::CurrentVersion+0x1fb>
    0x29e01b6: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x29e01bb: jmp    29e0f20
    0x29e01c0: cmp    eax,0xe902fdb7
    0x29e01c5: jle    29e037e
    0x29e01cb: cmp    eax,0xfbc552de
    0x29e01d0: jg     29e0510
    0x29e01d6: cmp    eax,0xe902fdb8
    0x29e01db: je     29e0697
    0x29e01e1: cmp    eax,0xf2750f18
    0x29e01e6: jne    29e0f20
    0x29e01ec: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x29e01f1: mov    rdi,rax
    0x29e01f4: mov    esi,ebp
    0x29e01f6: call   1f4e920 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::Find(unsigned int) const@plt>
    0x29e01fb: test   rax,rax
    0x29e01fe: je     29e0f20
    0x29e0204: mov    rdi,rax
    0x29e0207: call   1f8af50 <GameCore::Definition::Technology::GetName() const@plt>
    0x29e020c: mov    rdi,r13
    0x29e020f: mov    rsi,rax
    0x29e0212: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29e0217: mov    rdi,r13
    0x29e021a: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x29e021f: mov    rdi,r13
    0x29e0222: mov    esi,eax
    0x29e0224: lea    rdx,[rip+0x436b87]        # 2e16db2 <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x342>
    0x29e022b: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x29e0230: jmp    29e0f20
    0x29e0235: cmp    eax,0x6305dd78
    0x29e023a: jle    29e03e8
    0x29e0240: cmp    eax,0x73ce4e3a
    0x29e0245: jg     29e056f
    0x29e024b: cmp    eax,0x6305dd79
    0x29e0250: je     29e071e
    0x29e0256: cmp    eax,0x66241e7b
    0x29e025b: jne    29e0f20
    0x29e0261: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x29e0266: mov    rdi,rax
    0x29e0269: mov    esi,ebp
    0x29e026b: call   1e728a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::Find(unsigned int) const@plt>
    0x29e0270: test   rax,rax
    0x29e0273: je     29e0f20
    0x29e0279: mov    rdi,rax
    0x29e027c: call   1eb5010 <GameCore::Definition::Building::GetName() const@plt>
    0x29e0281: mov    rdi,r13
    0x29e0284: mov    rsi,rax
    0x29e0287: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29e028c: mov    rdi,r13
    0x29e028f: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x29e0294: mov    rdi,r13
    0x29e0297: mov    esi,eax
    0x29e0299: lea    rdx,[rip+0x52e588]        # 2f0e828 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameGreatPeople, GameCore::Cache::Game::GreatPeople>+0x118>
    0x29e02a0: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x29e02a5: jmp    29e0f20
    0x29e02aa: cmp    eax,0x895f2b5e
    0x29e02af: je     29e0767
    0x29e02b5: cmp    eax,0x971e8b56
    0x29e02ba: je     29e07b0
    0x29e02c0: cmp    eax,0xa136e882
    0x29e02c5: jne    29e0f20
    0x29e02cb: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x29e02d0: mov    rdi,rax
    0x29e02d3: mov    esi,ebp
    0x29e02d5: call   1eb18e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::Find(unsigned int) const@plt>
    0x29e02da: test   rax,rax
    0x29e02dd: je     29e0f20
    0x29e02e3: mov    rdi,rax
    0x29e02e6: call   1ea4a90 <GameCore::Definition::Unit::GetName() const@plt>
    0x29e02eb: mov    rdi,r13
    0x29e02ee: mov    rsi,rax
    0x29e02f1: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29e02f6: mov    rdi,r13
    0x29e02f9: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x29e02fe: mov    rdi,r13
    0x29e0301: mov    esi,eax
    0x29e0303: lea    rdx,[rip+0x529770]        # 2f09a7a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x21a>
    0x29e030a: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x29e030f: jmp    29e0f20
    0x29e0314: cmp    eax,0x49a17d1
    0x29e0319: je     29e0822
    0x29e031f: cmp    eax,0x1601cacc
    0x29e0324: je     29e086b
    0x29e032a: cmp    eax,0x2403a7a2
    0x29e032f: jne    29e0f20
    0x29e0335: call   1f25880 <GameCore::Definitions::GetGreatWorkDefinitions()@plt>
    0x29e033a: mov    rdi,rax
    0x29e033d: mov    esi,ebp
    0x29e033f: call   1f08df0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork>::Find(unsigned int) const@plt>
    0x29e0344: test   rax,rax
    0x29e0347: je     29e0f20
    0x29e034d: mov    rdi,rax
    0x29e0350: call   1e56e60 <GameCore::Definition::GreatWork::GetName() const@plt>
    0x29e0355: mov    rdi,r13
    0x29e0358: mov    rsi,rax
    0x29e035b: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29e0360: mov    rdi,r13
    0x29e0363: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x29e0368: mov    rdi,r13
    0x29e036b: mov    esi,eax
    0x29e036d: lea    rdx,[rip+0x56ad7c]        # 2f4b0f0 <Serialization::CurrentVersion+0x1cc>
    0x29e0374: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x29e0379: jmp    29e0f20
    0x29e037e: cmp    eax,0xc49926ac
    0x29e0383: je     29e08e3
    0x29e0389: cmp    eax,0xd49dbf8f
    0x29e038e: je     29e0955
    0x29e0394: cmp    eax,0xe6d72764
    0x29e0399: jne    29e0f20
    0x29e039f: call   1f2fa30 <GameCore::Definitions::GetGreatPersonIndividualDefinitions()@plt>
    0x29e03a4: mov    rdi,rax
    0x29e03a7: mov    esi,ebp
    0x29e03a9: call   1f75080 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>::Find(unsigned int) const@plt>
    0x29e03ae: test   rax,rax
    0x29e03b1: je     29e0f20
    0x29e03b7: mov    rdi,rax
    0x29e03ba: call   1f0fdc0 <GameCore::Definition::GreatPersonIndividual::GetName() const@plt>
    0x29e03bf: mov    rdi,r13
    0x29e03c2: mov    rsi,rax
    0x29e03c5: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29e03ca: mov    rdi,r13
    0x29e03cd: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x29e03d2: mov    rdi,r13
    0x29e03d5: mov    esi,eax
    0x29e03d7: lea    rdx,[rip+0x56acf8]        # 2f4b0d6 <Serialization::CurrentVersion+0x1b2>
    0x29e03de: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x29e03e3: jmp    29e0f20
    0x29e03e8: cmp    eax,0x52ab403e
    0x29e03ed: je     29e09d5
    0x29e03f3: cmp    eax,0x536178f1
    0x29e03f8: je     29e0a1e
    0x29e03fe: cmp    eax,0x569de29b
    0x29e0403: jne    29e0f20
    0x29e0409: call   1f0c300 <GameCore::Definitions::GetEraDefinitions()@plt>
    0x29e040e: mov    rdi,rax
    0x29e0411: mov    esi,ebp
    0x29e0413: call   1f08c60 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::Find(unsigned int) const@plt>
    0x29e0418: test   rax,rax
    0x29e041b: je     29e0f20
    0x29e0421: mov    rdi,rax
    0x29e0424: call   1f96a20 <GameCore::Definition::Era::GetName() const@plt>
    0x29e0429: mov    rdi,r13
    0x29e042c: mov    rsi,rax
    0x29e042f: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29e0434: mov    rdi,r13
    0x29e0437: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x29e043c: mov    rdi,r13
    0x29e043f: mov    esi,eax
    0x29e0441: lea    rdx,[rip+0x56ad14]        # 2f4b15c <Serialization::CurrentVersion+0x238>
    0x29e0448: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x29e044d: jmp    29e0f20
    0x29e0452: cmp    eax,0xb68a2b28
    0x29e0457: je     29e0a67
    0x29e045d: cmp    eax,0xc345363f
    0x29e0462: jne    29e0f20
    0x29e0468: call   1f0ff20 <GameCore::Definitions::GetContinentDefinitions()@plt>
    0x29e046d: mov    rdi,rax
    0x29e0470: mov    esi,ebp
    0x29e0472: call   1f836a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent>::Find(unsigned int) const@plt>
    0x29e0477: test   rax,rax
    0x29e047a: je     29e0f20
    0x29e0480: mov    rdi,rax
    0x29e0483: call   1e71800 <GameCore::Definition::Continent::GetDescription() const@plt>
    0x29e0488: mov    rdi,r13
    0x29e048b: mov    rsi,rax
    0x29e048e: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29e0493: mov    rdi,r13
    0x29e0496: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x29e049b: mov    rdi,r13
    0x29e049e: mov    esi,eax
    0x29e04a0: lea    rdx,[rip+0x56ac01]        # 2f4b0a8 <Serialization::CurrentVersion+0x184>
    0x29e04a7: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x29e04ac: jmp    29e0f20
    0x29e04b1: cmp    eax,0x3bda8bb9
    0x29e04b6: je     29e0ab0
    0x29e04bc: cmp    eax,0x4de4292b
    0x29e04c1: jne    29e0f20
    0x29e04c7: call   1f0c300 <GameCore::Definitions::GetEraDefinitions()@plt>
    0x29e04cc: mov    rdi,rax
    0x29e04cf: mov    esi,ebp
    0x29e04d1: call   1f08c60 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::Find(unsigned int) const@plt>
    0x29e04d6: test   rax,rax
    0x29e04d9: je     29e0f20
    0x29e04df: mov    rdi,rax
    0x29e04e2: call   1f96a20 <GameCore::Definition::Era::GetName() const@plt>
    0x29e04e7: mov    rdi,r13
    0x29e04ea: mov    rsi,rax
    0x29e04ed: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29e04f2: mov    rdi,r13
    0x29e04f5: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x29e04fa: mov    rdi,r13
    0x29e04fd: mov    esi,eax
    0x29e04ff: lea    rdx,[rip+0x56ac5c]        # 2f4b162 <Serialization::CurrentVersion+0x23e>
    0x29e0506: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x29e050b: jmp    29e0f20
    0x29e0510: cmp    eax,0xfbc552df
    0x29e0515: je     29e0af9
    0x29e051b: cmp    eax,0xfff6ad73
    0x29e0520: jne    29e0f20
    0x29e0526: call   1ea46f0 <GameCore::Definitions::GetBeliefDefinitions()@plt>
    0x29e052b: mov    rdi,rax
    0x29e052e: mov    esi,ebp
    0x29e0530: call   1ef16b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>::Find(unsigned int) const@plt>
    0x29e0535: test   rax,rax
    0x29e0538: je     29e0f20
    0x29e053e: mov    rdi,rax
    0x29e0541: call   1fb4ba0 <GameCore::Definition::Belief::GetName() const@plt>
    0x29e0546: mov    rdi,r13
    0x29e0549: mov    rsi,rax
    0x29e054c: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29e0551: mov    rdi,r13
    0x29e0554: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x29e0559: mov    rdi,r13
    0x29e055c: mov    esi,eax
    0x29e055e: lea    rdx,[rip+0x4bbfdd]        # 2e9c542 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6e12>
    0x29e0565: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x29e056a: jmp    29e0f20
    0x29e056f: cmp    eax,0x73ce4e3b
    0x29e0574: je     29e0b42
    0x29e057a: cmp    eax,0x76a31604
    0x29e057f: jne    29e0f20
    0x29e0585: call   1f22c90 <GameCore::Definitions::GetCivicDefinitions()@plt>
    0x29e058a: mov    rdi,rax
    0x29e058d: mov    esi,ebp
    0x29e058f: call   1eafa00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::Find(unsigned int) const@plt>
    0x29e0594: test   rax,rax
    0x29e0597: je     29e0f20
    0x29e059d: mov    rdi,rax
    0x29e05a0: call   1e33710 <GameCore::Definition::Civic::GetName() const@plt>
    0x29e05a5: mov    rdi,r13
    0x29e05a8: mov    rsi,rax
    0x29e05ab: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29e05b0: mov    rdi,r13
    0x29e05b3: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x29e05b8: mov    rdi,r13
    0x29e05bb: mov    esi,eax
    0x29e05bd: lea    rdx,[rip+0x4367d9]        # 2e16d9d <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x32d>
    0x29e05c4: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x29e05c9: jmp    29e0f20
    0x29e05ce: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x29e05d3: mov    rdi,rax
    0x29e05d6: mov    esi,ebp
    0x29e05d8: call   1ed3bb0 <GameCore::Player::Manager::GetValidPlayer(GameCore::PlayerTypes) const@plt>
    0x29e05dd: mov    rbp,rax
    0x29e05e0: test   rbp,rbp
    0x29e05e3: je     29e0f20
    0x29e05e9: mov    rdi,rbp
    0x29e05ec: call   1e93b50 <GameCore::Player::Instance::GetName() const@plt>
    0x29e05f1: mov    rdi,r13
    0x29e05f4: mov    rsi,rax
    0x29e05f7: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29e05fc: mov    rdi,r13
    0x29e05ff: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x29e0604: mov    rdi,r13
    0x29e0607: mov    esi,eax
    0x29e0609: lea    rdx,[rip+0x56ab21]        # 2f4b131 <Serialization::CurrentVersion+0x20d>
    0x29e0610: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x29e0615: mov    rdi,rbp
    0x29e0618: call   1e816b0 <GameCore::Player::Instance::GetConfiguration() const@plt>
    0x29e061d: mov    rdi,rax
    0x29e0620: call   1fb8fc8 <GameCore::Configuration::Player::Instance::GetCivilizationShortDescription() const@plt>
    0x29e0625: mov    rdi,r13
    0x29e0628: mov    rsi,rax
    0x29e062b: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29e0630: mov    rdi,r13
    0x29e0633: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x29e0638: mov    rdi,r13
    0x29e063b: mov    esi,eax
    0x29e063d: lea    rdx,[rip+0x56ab04]        # 2f4b148 <Serialization::CurrentVersion+0x224>
    0x29e0644: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x29e0649: jmp    29e0f20
    0x29e064e: call   1f4a6f0 <GameCore::Definitions::GetNamedRiverDefinitions()@plt>
    0x29e0653: mov    rdi,rax
    0x29e0656: mov    esi,ebp
    0x29e0658: call   1f0d060 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedRiver>::Find(unsigned int) const@plt>
    0x29e065d: test   rax,rax
    0x29e0660: je     29e0f20
    0x29e0666: mov    rdi,rax
    0x29e0669: call   1e372d0 <GameCore::Definition::NamedRiver::GetName() const@plt>
    0x29e066e: mov    rdi,r13
    0x29e0671: mov    rsi,rax
    0x29e0674: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29e0679: mov    rdi,r13
    0x29e067c: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x29e0681: mov    rdi,r13
    0x29e0684: mov    esi,eax
    0x29e0686: lea    rdx,[rip+0x5a0aa8]        # 2f81135 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x975>
    0x29e068d: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x29e0692: jmp    29e0f20
    0x29e0697: mov    edi,ebp
    0x29e0699: call   1e98160 <GameCore::Types::GetHash(GameCore::WarTypes)@plt>
    0x29e069e: mov    ebp,eax
    0x29e06a0: lea    rdi,[rsp+0x88]
    0x29e06a8: call   1eeb740 <Localization::String::String()@plt>
    0x29e06ad: cmp    ebp,0x1d3fe968
    0x29e06b3: mov    QWORD PTR [rsp+0x80],r14
    0x29e06bb: jle    29e0b8b
    0x29e06c1: cmp    ebp,0x4599ae3e
    0x29e06c7: mov    rcx,rsp
    0x29e06ca: jg     29e0be8
    0x29e06d0: cmp    ebp,0x38eb3ceb
    0x29e06d6: jg     29e0c84
    0x29e06dc: cmp    ebp,0x1d3fe969
    0x29e06e2: je     29e0d4a
    0x29e06e8: cmp    ebp,0x21d37fe8
    0x29e06ee: jne    29e0e91
    0x29e06f4: mov    rdi,rcx
    0x29e06f7: lea    rsi,[rip+0x56ab9c]        # 2f4b29a <Serialization::CurrentVersion+0x376>
    0x29e06fe: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29e0703: lea    rbp,[rsp+0x88]
    0x29e070b: mov    rdi,rbp
    0x29e070e: mov    r14,rsp
    0x29e0711: mov    rsi,r14
    0x29e0714: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29e0719: jmp    29e0eb6
    0x29e071e: call   1fa6760 <GameCore::Definitions::GetProjectDefinitions()@plt>
    0x29e0723: mov    rdi,rax
    0x29e0726: mov    esi,ebp
    0x29e0728: call   1e7cb60 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::Find(unsigned int) const@plt>
    0x29e072d: test   rax,rax
    0x29e0730: je     29e0f20
    0x29e0736: mov    rdi,rax
    0x29e0739: call   1f023a0 <GameCore::Definition::Project::GetShortName() const@plt>
    0x29e073e: mov    rdi,r13
    0x29e0741: mov    rsi,rax
    0x29e0744: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29e0749: mov    rdi,r13
    0x29e074c: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x29e0751: mov    rdi,r13
    0x29e0754: mov    esi,eax
    0x29e0756: lea    rdx,[rip+0x56a9b1]        # 2f4b10e <Serialization::CurrentVersion+0x1ea>
    0x29e075d: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x29e0762: jmp    29e0f20
    0x29e0767: call   1f1b9a0 <GameCore::Definitions::GetEmergencyAllianceDefinitions()@plt>
    0x29e076c: mov    rdi,rax
    0x29e076f: mov    esi,ebp
    0x29e0771: call   1ec78b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance>::Find(unsigned int) const@plt>
    0x29e0776: test   rax,rax
    0x29e0779: je     29e0f20
    0x29e077f: mov    rdi,rax
    0x29e0782: call   1e8ff50 <GameCore::Definition::EmergencyAlliance::GetName() const@plt>
    0x29e0787: mov    rdi,r13
    0x29e078a: mov    rsi,rax
    0x29e078d: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29e0792: mov    rdi,r13
    0x29e0795: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x29e079a: mov    rdi,r13
    0x29e079d: mov    esi,eax
    0x29e079f: lea    rdx,[rip+0x52c512]        # 2f0ccb8 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IDistrict, GameCore::Cache::District::Instance>+0x228>
    0x29e07a6: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x29e07ab: jmp    29e0f20
    0x29e07b0: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x29e07b5: test   rax,rax
    0x29e07b8: je     29e0f20
    0x29e07be: call   1ee65a0 <GameCore::Game::Religion::Get()@plt>
    0x29e07c3: mov    rdi,rax
    0x29e07c6: mov    esi,ebp
    0x29e07c8: call   1ecdcb0 <GameCore::Game::Religion::GetReligion(GameCore::ReligionTypes) const@plt>
    0x29e07cd: test   rax,rax
    0x29e07d0: je     29e0f20
    0x29e07d6: lea    rbp,[rsp+0x88]
    0x29e07de: mov    rdi,rbp
    0x29e07e1: mov    rsi,rax
    0x29e07e4: call   1f4d730 <GameCore::Game::ReligionData::GetName() const@plt>
    0x29e07e9: mov    rdi,rbp
    0x29e07ec: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x29e07f1: mov    rdi,r13
    0x29e07f4: mov    rsi,rax
    0x29e07f7: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29e07fc: mov    rdi,rbp
    0x29e07ff: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x29e0804: mov    rdi,r13
    0x29e0807: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x29e080c: mov    rdi,r13
    0x29e080f: mov    esi,eax
    0x29e0811: lea    rdx,[rip+0x56a8e9]        # 2f4b101 <Serialization::CurrentVersion+0x1dd>
    0x29e0818: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x29e081d: jmp    29e0f20
    0x29e0822: call   1efdeb0 <GameCore::Definitions::GetNamedVolcanoDefinitions()@plt>
    0x29e0827: mov    rdi,rax
    0x29e082a: mov    esi,ebp
    0x29e082c: call   1f56fe0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedVolcano>::Find(unsigned int) const@plt>
    0x29e0831: test   rax,rax
    0x29e0834: je     29e0f20
    0x29e083a: mov    rdi,rax
    0x29e083d: call   1e9dde0 <GameCore::Definition::NamedVolcano::GetName() const@plt>
    0x29e0842: mov    rdi,r13
    0x29e0845: mov    rsi,rax
    0x29e0848: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29e084d: mov    rdi,r13
    0x29e0850: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x29e0855: mov    rdi,r13
    0x29e0858: mov    esi,eax
    0x29e085a: lea    rdx,[rip+0x5a0182]        # 2f809e3 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x223>
    0x29e0861: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x29e0866: jmp    29e0f20
    0x29e086b: call   1f56560 <GameCore::Definitions::GetGovernorDefinitions()@plt>
    0x29e0870: mov    rdi,rax
    0x29e0873: mov    esi,ebp
    0x29e0875: call   1f23680 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>::Find(unsigned int) const@plt>
    0x29e087a: mov    rbp,rax
    0x29e087d: test   rbp,rbp
    0x29e0880: je     29e0f20
    0x29e0886: mov    rdi,rbp
    0x29e0889: call   1e41d50 <GameCore::Definition::Governor::GetName() const@plt>
    0x29e088e: mov    rdi,r13
    0x29e0891: mov    rsi,rax
    0x29e0894: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29e0899: mov    rdi,r13
    0x29e089c: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x29e08a1: mov    rdi,r13
    0x29e08a4: mov    esi,eax
    0x29e08a6: lea    rdx,[rip+0x56a809]        # 2f4b0b6 <Serialization::CurrentVersion+0x192>
    0x29e08ad: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x29e08b2: mov    rdi,rbp
    0x29e08b5: call   1f12380 <GameCore::Definition::Governor::GetShortTitle() const@plt>
    0x29e08ba: mov    rdi,r13
    0x29e08bd: mov    rsi,rax
    0x29e08c0: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29e08c5: mov    rdi,r13
    0x29e08c8: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x29e08cd: mov    rdi,r13
    0x29e08d0: mov    esi,eax
    0x29e08d2: lea    rdx,[rip+0x56a7ea]        # 2f4b0c3 <Serialization::CurrentVersion+0x19f>
    0x29e08d9: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x29e08de: jmp    29e0f20
    0x29e08e3: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x29e08e8: test   rax,rax
    0x29e08eb: je     29e0f20
    0x29e08f1: call   1ee65a0 <GameCore::Game::Religion::Get()@plt>
    0x29e08f6: mov    rdi,rax
    0x29e08f9: mov    esi,ebp
    0x29e08fb: call   1ecdcb0 <GameCore::Game::Religion::GetReligion(GameCore::ReligionTypes) const@plt>
    0x29e0900: test   rax,rax
    0x29e0903: je     29e0f20
    0x29e0909: lea    rbp,[rsp+0x88]
    0x29e0911: mov    rdi,rbp
    0x29e0914: mov    rsi,rax
    0x29e0917: call   1f4d730 <GameCore::Game::ReligionData::GetName() const@plt>
    0x29e091c: mov    rdi,rbp
    0x29e091f: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x29e0924: mov    rdi,r13
    0x29e0927: mov    rsi,rax
    0x29e092a: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29e092f: mov    rdi,rbp
    0x29e0932: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x29e0937: mov    rdi,r13
    0x29e093a: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x29e093f: mov    rdi,r13
    0x29e0942: mov    esi,eax
    0x29e0944: lea    rdx,[rip+0x56a7b3]        # 2f4b0fe <Serialization::CurrentVersion+0x1da>
    0x29e094b: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x29e0950: jmp    29e0f20
    0x29e0955: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x29e095a: mov    rdi,rax
    0x29e095d: mov    esi,ebp
    0x29e095f: call   1ed3bb0 <GameCore::Player::Manager::GetValidPlayer(GameCore::PlayerTypes) const@plt>
    0x29e0964: mov    rbp,rax
    0x29e0967: test   rbp,rbp
    0x29e096a: je     29e0f20
    0x29e0970: mov    rdi,rbp
    0x29e0973: call   1e93b50 <GameCore::Player::Instance::GetName() const@plt>
    0x29e0978: mov    rdi,r13
    0x29e097b: mov    rsi,rax
    0x29e097e: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29e0983: mov    rdi,r13
    0x29e0986: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x29e098b: mov    rdi,r13
    0x29e098e: mov    esi,eax
    0x29e0990: lea    rdx,[rip+0x56a6e0]        # 2f4b077 <Serialization::CurrentVersion+0x153>
    0x29e0997: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x29e099c: mov    rdi,rbp
    0x29e099f: call   1e816b0 <GameCore::Player::Instance::GetConfiguration() const@plt>
    0x29e09a4: mov    rdi,rax
    0x29e09a7: call   1fb8fc8 <GameCore::Configuration::Player::Instance::GetCivilizationShortDescription() const@plt>
    0x29e09ac: mov    rdi,r13
    0x29e09af: mov    rsi,rax
    0x29e09b2: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29e09b7: mov    rdi,r13
    0x29e09ba: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x29e09bf: mov    rdi,r13
    0x29e09c2: mov    esi,eax
    0x29e09c4: lea    rdx,[rip+0x56a6c6]        # 2f4b091 <Serialization::CurrentVersion+0x16d>
    0x29e09cb: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x29e09d0: jmp    29e0f20
    0x29e09d5: call   1ef55e0 <GameCore::Definitions::GetImprovementDefinitions()@plt>
    0x29e09da: mov    rdi,rax
    0x29e09dd: mov    esi,ebp
    0x29e09df: call   1e4a8e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::Find(unsigned int) const@plt>
    0x29e09e4: test   rax,rax
    0x29e09e7: je     29e0f20
    0x29e09ed: mov    rdi,rax
    0x29e09f0: call   1e28a90 <GameCore::Definition::Improvement::GetName() const@plt>
    0x29e09f5: mov    rdi,r13
    0x29e09f8: mov    rsi,rax
    0x29e09fb: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29e0a00: mov    rdi,r13
    0x29e0a03: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x29e0a08: mov    rdi,r13
    0x29e0a0b: mov    esi,eax
    0x29e0a0d: lea    rdx,[rip+0x45be04]        # 2e3c818 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0x6bf8>
    0x29e0a14: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x29e0a19: jmp    29e0f20
    0x29e0a1e: call   1e9cba0 <GameCore::Definitions::GetFeatureDefinitions()@plt>
    0x29e0a23: mov    rdi,rax
    0x29e0a26: mov    esi,ebp
    0x29e0a28: call   1e6f930 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::Find(unsigned int) const@plt>
    0x29e0a2d: test   rax,rax
    0x29e0a30: je     29e0f20
    0x29e0a36: mov    rdi,rax
    0x29e0a39: call   1ead990 <GameCore::Definition::Feature::GetName() const@plt>
    0x29e0a3e: mov    rdi,r13
    0x29e0a41: mov    rsi,rax
    0x29e0a44: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29e0a49: mov    rdi,r13
    0x29e0a4c: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x29e0a51: mov    rdi,r13
    0x29e0a54: mov    esi,eax
    0x29e0a56: lea    rdx,[rip+0x5a02e4]        # 2f80d41 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x581>
    0x29e0a5d: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x29e0a62: jmp    29e0f20
    0x29e0a67: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x29e0a6c: mov    rdi,rax
    0x29e0a6f: mov    esi,ebp
    0x29e0a71: call   1e008d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::Find(unsigned int) const@plt>
    0x29e0a76: test   rax,rax
    0x29e0a79: je     29e0f20
    0x29e0a7f: mov    rdi,rax
    0x29e0a82: call   1f635d0 <GameCore::Definition::District::GetName() const@plt>
    0x29e0a87: mov    rdi,r13
    0x29e0a8a: mov    rsi,rax
    0x29e0a8d: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29e0a92: mov    rdi,r13
    0x29e0a95: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x29e0a9a: mov    rdi,r13
    0x29e0a9d: mov    esi,eax
    0x29e0a9f: lea    rdx,[rip+0x5500e2]        # 2f30b88 <Serialization::CurrentVersion+0x80>
    0x29e0aa6: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x29e0aab: jmp    29e0f20
    0x29e0ab0: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x29e0ab5: mov    rdi,rax
    0x29e0ab8: mov    esi,ebp
    0x29e0aba: call   1f88380 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::Find(unsigned int) const@plt>
    0x29e0abf: test   rax,rax
    0x29e0ac2: je     29e0f20
    0x29e0ac8: mov    rdi,rax
    0x29e0acb: call   1ec56e0 <GameCore::Definition::Resource::GetName() const@plt>
    0x29e0ad0: mov    rdi,r13
    0x29e0ad3: mov    rsi,rax
    0x29e0ad6: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29e0adb: mov    rdi,r13
    0x29e0ade: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x29e0ae3: mov    rdi,r13
    0x29e0ae6: mov    esi,eax
    0x29e0ae8: lea    rdx,[rip+0x5a0204]        # 2f80cf3 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x533>
    0x29e0aef: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x29e0af4: jmp    29e0f20
    0x29e0af9: call   1e62050 <GameCore::Definitions::GetResolutionDefinitions()@plt>
    0x29e0afe: mov    rdi,rax
    0x29e0b01: mov    esi,ebp
    0x29e0b03: call   1f47b40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>::Find(unsigned int) const@plt>
    0x29e0b08: test   rax,rax
    0x29e0b0b: je     29e0f20
    0x29e0b11: mov    rdi,rax
    0x29e0b14: call   1f8e5e0 <GameCore::Definition::Resolution::GetName() const@plt>
    0x29e0b19: mov    rdi,r13
    0x29e0b1c: mov    rsi,rax
    0x29e0b1f: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29e0b24: mov    rdi,r13
    0x29e0b27: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x29e0b2c: mov    rdi,r13
    0x29e0b2f: mov    esi,eax
    0x29e0b31: lea    rdx,[rip+0x436294]        # 2e16dcc <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x35c>
    0x29e0b38: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x29e0b3d: jmp    29e0f20
    0x29e0b42: call   1ec1aa0 <GameCore::Definitions::GetHeroClassDefinitions()@plt>
    0x29e0b47: mov    rdi,rax
    0x29e0b4a: mov    esi,ebp
    0x29e0b4c: call   1f8e8a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>::Find(unsigned int) const@plt>
    0x29e0b51: test   rax,rax
    0x29e0b54: je     29e0f20
    0x29e0b5a: mov    rdi,rax
    0x29e0b5d: call   1f56550 <GameCore::Definition::HeroClass::GetName() const@plt>
    0x29e0b62: mov    rdi,r13
    0x29e0b65: mov    rsi,rax
    0x29e0b68: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29e0b6d: mov    rdi,r13
    0x29e0b70: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x29e0b75: mov    rdi,r13
    0x29e0b78: mov    esi,eax
    0x29e0b7a: lea    rdx,[rip+0x56a7ee]        # 2f4b36f <Serialization::CurrentVersion+0x44b>
    0x29e0b81: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x29e0b86: jmp    29e0f20
    0x29e0b8b: cmp    ebp,0xfff75c0d
    0x29e0b91: mov    rcx,rsp
    0x29e0b94: jle    29e0c36
    0x29e0b9a: cmp    ebp,0x9e5f2ad
    0x29e0ba0: jg     29e0cc6
    0x29e0ba6: cmp    ebp,0xfff75c0e
    0x29e0bac: je     29e0d74
    0x29e0bb2: cmp    ebp,0x1f4de45
    0x29e0bb8: jne    29e0e91
    0x29e0bbe: mov    rdi,rcx
    0x29e0bc1: lea    rsi,[rip+0x56a73a]        # 2f4b302 <Serialization::CurrentVersion+0x3de>
    0x29e0bc8: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29e0bcd: lea    rbp,[rsp+0x88]
    0x29e0bd5: mov    rdi,rbp
    0x29e0bd8: mov    r14,rsp
    0x29e0bdb: mov    rsi,r14
    0x29e0bde: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29e0be3: jmp    29e0eb6
    0x29e0be8: cmp    ebp,0x73b8c965
    0x29e0bee: jg     29e0d08
    0x29e0bf4: cmp    ebp,0x4599ae3f
    0x29e0bfa: je     29e0d9e
    0x29e0c00: cmp    ebp,0x5064ce64
    0x29e0c06: jne    29e0e91
    0x29e0c0c: mov    rdi,rcx
    0x29e0c0f: lea    rsi,[rip+0x56a63e]        # 2f4b254 <Serialization::CurrentVersion+0x330>
    0x29e0c16: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29e0c1b: lea    rbp,[rsp+0x88]
    0x29e0c23: mov    rdi,rbp
    0x29e0c26: mov    r14,rsp
    0x29e0c29: mov    rsi,r14
    0x29e0c2c: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29e0c31: jmp    29e0eb6
    0x29e0c36: cmp    ebp,0xab59e8ec
    0x29e0c3c: je     29e0dc8
    0x29e0c42: cmp    ebp,0xd75800ed
    0x29e0c48: je     29e0df2
    0x29e0c4e: cmp    ebp,0xfb189687
    0x29e0c54: jne    29e0e91
    0x29e0c5a: mov    rdi,rcx
    0x29e0c5d: lea    rsi,[rip+0x56a5af]        # 2f4b213 <Serialization::CurrentVersion+0x2ef>
    0x29e0c64: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29e0c69: lea    rbp,[rsp+0x88]
    0x29e0c71: mov    rdi,rbp
    0x29e0c74: mov    r14,rsp
    0x29e0c77: mov    rsi,r14
    0x29e0c7a: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29e0c7f: jmp    29e0eb6
    0x29e0c84: cmp    ebp,0x38eb3cec
    0x29e0c8a: je     29e0e1c
    0x29e0c90: cmp    ebp,0x4396d725
    0x29e0c96: jne    29e0e91
    0x29e0c9c: mov    rdi,rcx
    0x29e0c9f: lea    rsi,[rip+0x56a4ca]        # 2f4b170 <Serialization::CurrentVersion+0x24c>
    0x29e0ca6: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29e0cab: lea    rbp,[rsp+0x88]
    0x29e0cb3: mov    rdi,rbp
    0x29e0cb6: mov    r14,rsp
    0x29e0cb9: mov    rsi,r14
    0x29e0cbc: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29e0cc1: jmp    29e0eb6
    0x29e0cc6: cmp    ebp,0x9e5f2ae
    0x29e0ccc: je     29e0e43
    0x29e0cd2: cmp    ebp,0x114b1c94
    0x29e0cd8: jne    29e0e91
    0x29e0cde: mov    rdi,rcx
    0x29e0ce1: lea    rsi,[rip+0x56a58d]        # 2f4b275 <Serialization::CurrentVersion+0x351>
    0x29e0ce8: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29e0ced: lea    rbp,[rsp+0x88]
    0x29e0cf5: mov    rdi,rbp
    0x29e0cf8: mov    r14,rsp
    0x29e0cfb: mov    rsi,r14
    0x29e0cfe: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29e0d03: jmp    29e0eb6
    0x29e0d08: cmp    ebp,0x73b8c966
    0x29e0d0e: je     29e0e6a
    0x29e0d14: cmp    ebp,0x75729ccc
    0x29e0d1a: jne    29e0e91
    0x29e0d20: mov    rdi,rcx
    0x29e0d23: lea    rsi,[rip+0x56a4a3]        # 2f4b1cd <Serialization::CurrentVersion+0x2a9>
    0x29e0d2a: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29e0d2f: lea    rbp,[rsp+0x88]
    0x29e0d37: mov    rdi,rbp
    0x29e0d3a: mov    r14,rsp
    0x29e0d3d: mov    rsi,r14
    0x29e0d40: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29e0d45: jmp    29e0eb6
    0x29e0d4a: mov    rdi,rcx
    0x29e0d4d: lea    rsi,[rip+0x56a4e2]        # 2f4b236 <Serialization::CurrentVersion+0x312>
    0x29e0d54: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29e0d59: lea    rbp,[rsp+0x88]
    0x29e0d61: mov    rdi,rbp
    0x29e0d64: mov    r14,rsp
    0x29e0d67: mov    rsi,r14
    0x29e0d6a: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29e0d6f: jmp    29e0eb6
    0x29e0d74: mov    rdi,rcx
    0x29e0d77: lea    rsi,[rip+0x56a472]        # 2f4b1f0 <Serialization::CurrentVersion+0x2cc>
    0x29e0d7e: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29e0d83: lea    rbp,[rsp+0x88]
    0x29e0d8b: mov    rdi,rbp
    0x29e0d8e: mov    r14,rsp
    0x29e0d91: mov    rsi,r14
    0x29e0d94: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29e0d99: jmp    29e0eb6
    0x29e0d9e: mov    rdi,rcx
    0x29e0da1: lea    rsi,[rip+0x56a513]        # 2f4b2bb <Serialization::CurrentVersion+0x397>
    0x29e0da8: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29e0dad: lea    rbp,[rsp+0x88]
    0x29e0db5: mov    rdi,rbp
    0x29e0db8: mov    r14,rsp
    0x29e0dbb: mov    rsi,r14
    0x29e0dbe: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29e0dc3: jmp    29e0eb6
    0x29e0dc8: mov    rdi,rcx
    0x29e0dcb: lea    rsi,[rip+0x56a579]        # 2f4b34b <Serialization::CurrentVersion+0x427>
    0x29e0dd2: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29e0dd7: lea    rbp,[rsp+0x88]
    0x29e0ddf: mov    rdi,rbp
    0x29e0de2: mov    r14,rsp
    0x29e0de5: mov    rsi,r14
    0x29e0de8: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29e0ded: jmp    29e0eb6
    0x29e0df2: mov    rdi,rcx
    0x29e0df5: lea    rsi,[rip+0x56a4e3]        # 2f4b2df <Serialization::CurrentVersion+0x3bb>
    0x29e0dfc: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29e0e01: lea    rbp,[rsp+0x88]
    0x29e0e09: mov    rdi,rbp
    0x29e0e0c: mov    r14,rsp
    0x29e0e0f: mov    rsi,r14
    0x29e0e12: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29e0e17: jmp    29e0eb6
    0x29e0e1c: mov    rdi,rcx
    0x29e0e1f: lea    rsi,[rip+0x56a4fe]        # 2f4b324 <Serialization::CurrentVersion+0x400>
    0x29e0e26: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29e0e2b: lea    rbp,[rsp+0x88]
    0x29e0e33: mov    rdi,rbp
    0x29e0e36: mov    r14,rsp
    0x29e0e39: mov    rsi,r14
    0x29e0e3c: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29e0e41: jmp    29e0eb6
    0x29e0e43: mov    rdi,rcx
    0x29e0e46: lea    rsi,[rip+0x56a363]        # 2f4b1b0 <Serialization::CurrentVersion+0x28c>
    0x29e0e4d: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29e0e52: lea    rbp,[rsp+0x88]
    0x29e0e5a: mov    rdi,rbp
    0x29e0e5d: mov    r14,rsp
    0x29e0e60: mov    rsi,r14
    0x29e0e63: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29e0e68: jmp    29e0eb6
    0x29e0e6a: mov    rdi,rcx
    0x29e0e6d: lea    rsi,[rip+0x56a31d]        # 2f4b191 <Serialization::CurrentVersion+0x26d>
    0x29e0e74: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29e0e79: lea    rbp,[rsp+0x88]
    0x29e0e81: mov    rdi,rbp
    0x29e0e84: mov    r14,rsp
    0x29e0e87: mov    rsi,r14
    0x29e0e8a: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29e0e8f: jmp    29e0eb6
    0x29e0e91: mov    rdi,rcx
    0x29e0e94: lea    rsi,[rip+0x56a2d5]        # 2f4b170 <Serialization::CurrentVersion+0x24c>
    0x29e0e9b: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29e0ea0: lea    rbp,[rsp+0x88]
    0x29e0ea8: mov    rdi,rbp
    0x29e0eab: mov    r14,rsp
    0x29e0eae: mov    rsi,r14
    0x29e0eb1: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29e0eb6: mov    rdi,r14
    0x29e0eb9: call   1e2f960 <Localization::String::~String()@plt>
    0x29e0ebe: lea    rdi,[rsp+0x188]
    0x29e0ec6: mov    r14,rbp
    0x29e0ec9: mov    rsi,rbp
    0x29e0ecc: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x29e0ed1: mov    rdi,r13
    0x29e0ed4: mov    rbp,r13
    0x29e0ed7: lea    r13,[rsp+0x188]
    0x29e0edf: mov    rsi,r13
    0x29e0ee2: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x29e0ee7: mov    rdi,r13
    0x29e0eea: call   1e2f960 <Localization::String::~String()@plt>
    0x29e0eef: mov    rdi,rbp
    0x29e0ef2: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x29e0ef7: mov    r13,rbp
    0x29e0efa: mov    rdi,r13
    0x29e0efd: mov    esi,eax
    0x29e0eff: lea    rdx,[rip+0x4bf13b]        # 2ea0041 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa911>
    0x29e0f06: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x29e0f0b: mov    rdi,r14
    0x29e0f0e: call   1e2f960 <Localization::String::~String()@plt>
    0x29e0f13: mov    r14,QWORD PTR [rsp+0x80]
    0x29e0f1b: nop    DWORD PTR [rax+rax*1+0x0]
    0x29e0f20: add    rbx,0x8
    0x29e0f24: cmp    r12,rbx
    0x29e0f27: jne    29e00a0
    0x29e0f2d: lea    rdi,[rsp+0x108]
    0x29e0f35: mov    esi,0x1
    0x29e0f3a: call   1e5ee20 <Localization::String::Compose(unsigned int)@plt>
    0x29e0f3f: test   al,al
    0x29e0f41: jne    29e0f7d
    0x29e0f43: mov    rdi,r15
    0x29e0f46: call   1e81800 <GameCore::Definition::Moment::GetDescription() const@plt>
    0x29e0f4b: lea    rdi,[rsp+0x88]
    0x29e0f53: mov    rsi,rax
    0x29e0f56: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29e0f5b: lea    rdi,[rsp+0x108]
    0x29e0f63: lea    rsi,[rsp+0x88]
    0x29e0f6b: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29e0f70: lea    rdi,[rsp+0x88]
    0x29e0f78: call   1e2f960 <Localization::String::~String()@plt>
    0x29e0f7d: lea    rsi,[rsp+0x108]
    0x29e0f85: mov    rdi,r14
    0x29e0f88: call   1f16c20 <Localization::String::String(Localization::String&&)@plt>
    0x29e0f8d: lea    rdi,[rsp+0x108]
    0x29e0f95: call   1e2f960 <Localization::String::~String()@plt>
    0x29e0f9a: jmp    29e0fc0
    0x29e0f9c: lea    rsi,[rip+0x41bdaf]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x29e0fa3: mov    rdi,r14
    0x29e0fa6: call   1f58800 <Localization::String::String(char const*)@plt>
    0x29e0fab: jmp    29e0fc0
    0x29e0fad: mov    rdi,r15
    0x29e0fb0: call   1e81800 <GameCore::Definition::Moment::GetDescription() const@plt>
    0x29e0fb5: mov    rdi,r14
    0x29e0fb8: mov    rsi,rax
    0x29e0fbb: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29e0fc0: mov    rax,r14
    0x29e0fc3: add    rsp,0x208
    0x29e0fca: pop    rbx
    0x29e0fcb: pop    r12
    0x29e0fcd: pop    r13
    0x29e0fcf: pop    r14
    0x29e0fd1: pop    r15
    0x29e0fd3: pop    rbp
    0x29e0fd4: ret
    0x29e0fd5: jmp    29e1065
    0x29e0fda: jmp    29e10a7
    0x29e0fdf: jmp    29e10a7
    0x29e0fe4: jmp    29e10a7
    0x29e0fe9: jmp    29e1007
    0x29e0feb: jmp    29e1007
    0x29e0fed: jmp    29e1007
    0x29e0fef: jmp    29e1007
    0x29e0ff1: jmp    29e1007
    0x29e0ff3: jmp    29e1007
    0x29e0ff5: jmp    29e1007
    0x29e0ff7: jmp    29e1007
    0x29e0ff9: jmp    29e1007
    0x29e0ffb: jmp    29e1007
    0x29e0ffd: jmp    29e1007
    0x29e0fff: jmp    29e1007
    0x29e1001: jmp    29e1007
    0x29e1003: jmp    29e1007
    0x29e1005: jmp    29e1007
    0x29e1007: mov    rbx,rax
    0x29e100a: mov    rdi,rsp
    0x29e100d: jmp    29e1052
    0x29e100f: jmp    29e1065
    0x29e1011: jmp    29e1065
    0x29e1013: jmp    29e1065
    0x29e1015: jmp    29e1065
    0x29e1017: jmp    29e1065
    0x29e1019: jmp    29e1065
    0x29e101b: jmp    29e1065
    0x29e101d: jmp    29e1065
    0x29e101f: jmp    29e1065
    0x29e1021: jmp    29e1065
    0x29e1023: jmp    29e1065
    0x29e1025: jmp    29e1065
    0x29e1027: jmp    29e1065
    0x29e1029: jmp    29e1065
    0x29e102b: jmp    29e1065
    0x29e102d: jmp    29e1065
    0x29e102f: jmp    29e10a7
    0x29e1031: jmp    29e10a7
    0x29e1033: jmp    29e1035
    0x29e1035: mov    rbx,rax
    0x29e1038: lea    rdi,[rsp+0x88]
    0x29e1040: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x29e1045: jmp    29e10aa
    0x29e1047: mov    rbx,rax
    0x29e104a: lea    rdi,[rsp+0x188]
    0x29e1052: call   1e2f960 <Localization::String::~String()@plt>
    0x29e1057: jmp    29e1068
    0x29e1059: jmp    29e10a7
    0x29e105b: jmp    29e10a7
    0x29e105d: jmp    29e10a7
    0x29e105f: jmp    29e10a7
    0x29e1061: jmp    29e10a7
    0x29e1063: jmp    29e10a7
    0x29e1065: mov    rbx,rax
    0x29e1068: lea    rdi,[rsp+0x88]
    0x29e1070: call   1e2f960 <Localization::String::~String()@plt>
    0x29e1075: jmp    29e10aa
    0x29e1077: jmp    29e10a7
    0x29e1079: jmp    29e10a7
    0x29e107b: jmp    29e10a7
    0x29e107d: jmp    29e10a7
    0x29e107f: jmp    29e10a7
    0x29e1081: jmp    29e10a7
    0x29e1083: jmp    29e10a7
    0x29e1085: jmp    29e10a7
    0x29e1087: jmp    29e10a7
    0x29e1089: jmp    29e10a7
    0x29e108b: jmp    29e10a7
    0x29e108d: jmp    29e10a7
    0x29e108f: jmp    29e10a7
    0x29e1091: jmp    29e10a7
    0x29e1093: jmp    29e10a7
    0x29e1095: jmp    29e10a7
    0x29e1097: jmp    29e10a7
    0x29e1099: jmp    29e10a7
    0x29e109b: jmp    29e10a7
    0x29e109d: jmp    29e10a7
    0x29e109f: jmp    29e10a7
    0x29e10a1: jmp    29e10a7
    0x29e10a3: jmp    29e10a7
    0x29e10a5: jmp    29e10a7
    0x29e10a7: mov    rbx,rax
    0x29e10aa: lea    rdi,[rsp+0x108]
    0x29e10b2: call   1e2f960 <Localization::String::~String()@plt>
    0x29e10b7: mov    rdi,rbx
    0x29e10ba: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29dfe70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::History::TechCompletedMomentDispatcher
// XP2 pending 0x29f3780
c6::history::EraDispatchers::EraDispatchers() {
    /* XP2 assembly
    0x29f3780: push   rbx
    0x29f3781: mov    rbx,rdi
    0x29f3784: call   1f5ca10 <GameCore::Game::History::IHistoricMomentDispatcher::IHistoricMomentDispatcher()@plt>
    0x29f3789: mov    rax,QWORD PTR [rip+0x1116408]        # 3b09b98 <vtable for GameCore::Game::History::TechCompletedMomentDispatcher+0x38ed0>
    0x29f3790: add    rax,0x10
    0x29f3794: mov    QWORD PTR [rbx],rax
    0x29f3797: pop    rbx
    0x29f3798: ret
    */
    throw "TODO: reconstruct 0x29f3780";
}
// XP2 pending 0x29ed8f0
c6::history::EraDispatchers::~EraDispatchers() {
    /* XP2 assembly
    0x29ed8f0: push   rbx
    0x29ed8f1: mov    rbx,rdi
    0x29ed8f4: call   1e5dd20 <GameCore::Game::History::IHistoricMomentDispatcher::~IHistoricMomentDispatcher()@plt>
    0x29ed8f9: mov    rdi,rbx
    0x29ed8fc: pop    rbx
    0x29ed8fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x29ed8f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::History::WorldCongressResolutionBidSuccessful
// XP2 pending 0x29f4d30
c6::history::CongressDispatchers::CongressDispatchers() {
    /* XP2 assembly
    0x29f4d30: push   rbx
    0x29f4d31: mov    rbx,rdi
    0x29f4d34: call   1f5ca10 <GameCore::Game::History::IHistoricMomentDispatcher::IHistoricMomentDispatcher()@plt>
    0x29f4d39: mov    rax,QWORD PTR [rip+0x11269a8]        # 3b1b6e8 <vtable for GameCore::Game::History::WorldCongressResolutionBidSuccessful+0x4a7f0>
    0x29f4d40: add    rax,0x10
    0x29f4d44: mov    QWORD PTR [rbx],rax
    0x29f4d47: pop    rbx
    0x29f4d48: ret
    */
    throw "TODO: reconstruct 0x29f4d30";
}
// XP2 pending 0x29ed9d0
c6::history::CongressDispatchers::~CongressDispatchers() {
    /* XP2 assembly
    0x29ed9d0: push   rbx
    0x29ed9d1: mov    rbx,rdi
    0x29ed9d4: call   1e5dd20 <GameCore::Game::History::IHistoricMomentDispatcher::~IHistoricMomentDispatcher()@plt>
    0x29ed9d9: mov    rdi,rbx
    0x29ed9dc: pop    rbx
    0x29ed9dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x29ed9d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::History::WorldCongressResolutionVoteSuccessful
// XP2 pending 0x29f4fa0
c6::history::CongressDispatchers::CongressDispatchers() {
    /* XP2 assembly
    0x29f4fa0: push   rbx
    0x29f4fa1: mov    rbx,rdi
    0x29f4fa4: call   1f5ca10 <GameCore::Game::History::IHistoricMomentDispatcher::IHistoricMomentDispatcher()@plt>
    0x29f4fa9: mov    rax,QWORD PTR [rip+0x1118158]        # 3b0d108 <vtable for GameCore::Game::History::WorldCongressResolutionVoteSuccessful+0x3c1c0>
    0x29f4fb0: add    rax,0x10
    0x29f4fb4: mov    QWORD PTR [rbx],rax
    0x29f4fb7: pop    rbx
    0x29f4fb8: ret
    */
    throw "TODO: reconstruct 0x29f4fa0";
}
// XP2 pending 0x29ed9f0
c6::history::CongressDispatchers::~CongressDispatchers() {
    /* XP2 assembly
    0x29ed9f0: push   rbx
    0x29ed9f1: mov    rbx,rdi
    0x29ed9f4: call   1e5dd20 <GameCore::Game::History::IHistoricMomentDispatcher::~IHistoricMomentDispatcher()@plt>
    0x29ed9f9: mov    rdi,rbx
    0x29ed9fc: pop    rbx
    0x29ed9fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x29ed9f0";
}
#endif // XP2 scaffold
