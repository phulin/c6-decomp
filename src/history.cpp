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
    throw "TODO: reconstruct 0x29eeed0";
}
// XP2 pending 0x29ed570
c6::history::ArtifactExtracted::~ArtifactExtracted() {
    throw "TODO: reconstruct 0x29ed570";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::History::BuildingConstructedMomentDispatcher
// XP2 pending 0x29ef690
c6::history::BuildingConstructedMomentDispatcher::BuildingConstructedMomentDispatcher() {
    throw "TODO: reconstruct 0x29ef690";
}
// XP2 pending 0x29ed5b0
c6::history::BuildingConstructedMomentDispatcher::~BuildingConstructedMomentDispatcher() {
    throw "TODO: reconstruct 0x29ed5b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::History::CivicCompletedMomentDispatcher
// XP2 pending 0x29f0a20
c6::history::EraDispatchers::EraDispatchers() {
    throw "TODO: reconstruct 0x29f0a20";
}
// XP2 pending 0x29ed670
c6::history::EraDispatchers::~EraDispatchers() {
    throw "TODO: reconstruct 0x29ed670";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::History::DiplomaticVPChanged
// XP2 pending 0x29f11a0
c6::history::CongressDispatchers::CongressDispatchers() {
    throw "TODO: reconstruct 0x29f11a0";
}
// XP2 pending 0x29ed6d0
c6::history::CongressDispatchers::~CongressDispatchers() {
    throw "TODO: reconstruct 0x29ed6d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::History::EmergencyEndedMomentDispatcher
// XP2 pending 0x29f18d0
c6::history::CongressDispatchers::CongressDispatchers() {
    throw "TODO: reconstruct 0x29f18d0";
}
// XP2 pending 0x29ed730
c6::history::CongressDispatchers::~CongressDispatchers() {
    throw "TODO: reconstruct 0x29ed730";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::History::GameEraChangedMomentDispatcher
// XP2 pending 0x29f1b40
c6::history::EraDispatchers::EraDispatchers() {
    throw "TODO: reconstruct 0x29f1b40";
}
// XP2 pending 0x29ed750
c6::history::EraDispatchers::~EraDispatchers() {
    throw "TODO: reconstruct 0x29ed750";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::History::GovernmentEnactedMomentDispatcher
// XP2 pending 0x29f1db0
c6::history::EraDispatchers::EraDispatchers() {
    throw "TODO: reconstruct 0x29f1db0";
}
// XP2 pending 0x29ed770
c6::history::EraDispatchers::~EraDispatchers() {
    throw "TODO: reconstruct 0x29ed770";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::History::IHistoricMomentDispatcher
// XP2 pending 0x29ee6a0
c6::history::Dispatcher::Dispatcher() {
    throw "TODO: reconstruct 0x29ee6a0";
}
// XP2 pending 0x29ed790
c6::history::Dispatcher::~Dispatcher() {
    throw "TODO: reconstruct 0x29ed790";
}
// XP2 pending 0x29eda10
c6::history::Dispatcher::~Dispatcher() {
    throw "TODO: reconstruct 0x29eda10";
}
// XP2 pending 0x29ed4f0
void c6::history::Dispatcher::Shutdown() {
    throw "TODO: reconstruct 0x29ed4f0";
}
// XP2 pending 0x29eb750
void c6::history::Dispatcher::Listen<GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::Unit::Instance *, GameCore::HeroClassTypes)> >(GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::HeroClassTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (GameCore::Unit::Instance *, GameCore::HeroClassTypes)> slot) {
    throw "TODO: reconstruct 0x29eb750";
}
// XP2 pending 0x29eb890
void c6::history::Dispatcher::Listen<GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::PlayerTypes, GameCore::ResourceTypes)> >(GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (GameCore::PlayerTypes, GameCore::ResourceTypes)> slot) {
    throw "TODO: reconstruct 0x29eb890";
}
// XP2 pending 0x29eb980
void c6::history::Dispatcher::Listen<GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (const GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes)> >(GameCore::Message::Signal<void (GameCore::Unit::Instance *, GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (const GameCore::Unit::Instance *, const GameCore::Map::Plot::Instance *, GameCore::GreatWorkTypes)> slot) {
    throw "TODO: reconstruct 0x29eb980";
}
// XP2 pending 0x29ebac0
void c6::history::Dispatcher::Listen<GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes)> >(GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes, GameCore::BeliefTypes)> slot) {
    throw "TODO: reconstruct 0x29ebac0";
}
// XP2 pending 0x29ebbe0
void c6::history::Dispatcher::Listen<GameCore::Message::Signal<void (GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (const GameCore::City::Instance *, bool)> >(GameCore::Message::Signal<void (GameCore::City::Instance *, bool), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (const GameCore::City::Instance *, bool)> slot) {
    throw "TODO: reconstruct 0x29ebbe0";
}
// XP2 pending 0x29ebd00
void c6::history::Dispatcher::Listen<GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (const GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes)> >(GameCore::Message::Signal<void (GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (const GameCore::City::Instance *, GameCore::ReligionTypes, GameCore::ReligionTypes)> slot) {
    throw "TODO: reconstruct 0x29ebd00";
}
// XP2 pending 0x29ebe40
void c6::history::Dispatcher::Listen<GameCore::Message::Signal<void (const GameCore::City::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (const GameCore::City::Instance *, int)> >(GameCore::Message::Signal<void (const GameCore::City::Instance *, int), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (const GameCore::City::Instance *, int)> slot) {
    throw "TODO: reconstruct 0x29ebe40";
}
// XP2 pending 0x29ebf30
void c6::history::Dispatcher::Listen<GameCore::Message::Signal<void (const GameCore::City::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (const GameCore::City::Instance *, GameCore::ResourceTypes)> >(GameCore::Message::Signal<void (const GameCore::City::Instance *, GameCore::ResourceTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (const GameCore::City::Instance *, GameCore::ResourceTypes)> slot) {
    throw "TODO: reconstruct 0x29ebf30";
}
// XP2 pending 0x29ec020
void c6::history::Dispatcher::Listen<GameCore::Message::Signal<void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes)> >(GameCore::Message::Signal<void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (const GameCore::City::Instance *, GameCore::PlayerTypes, GameCore::CityTransferTypes)> slot) {
    throw "TODO: reconstruct 0x29ec020";
}
// XP2 pending 0x29ec110
void c6::history::Dispatcher::Listen<GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::Player::Instance *, GameCore::CivicTypes)> >(GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (GameCore::Player::Instance *, GameCore::CivicTypes)> slot) {
    throw "TODO: reconstruct 0x29ec110";
}
// XP2 pending 0x29ec200
void c6::history::Dispatcher::Listen<GameCore::Message::Signal<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes)> >(GameCore::Message::Signal<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (GameCore::Player::CityID, GameCore::CoastalLowlandTypes)> slot) {
    throw "TODO: reconstruct 0x29ec200";
}
// XP2 pending 0x29ec300
void c6::history::Dispatcher::Listen<GameCore::Message::Signal<void (GameCore::PlayerTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::PlayerTypes, int, bool)> >(GameCore::Message::Signal<void (GameCore::PlayerTypes, int, bool), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (GameCore::PlayerTypes, int, bool)> slot) {
    throw "TODO: reconstruct 0x29ec300";
}
// XP2 pending 0x29ec3f0
void c6::history::Dispatcher::Listen<GameCore::Message::Signal<void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::PlayerTypes, const GameCore::City::Instance *)> >(GameCore::Message::Signal<void (GameCore::PlayerTypes, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (GameCore::PlayerTypes, const GameCore::City::Instance *)> slot) {
    throw "TODO: reconstruct 0x29ec3f0";
}
// XP2 pending 0x29ec4f0
void c6::history::Dispatcher::Listen<GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int)> >(GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int)> slot) {
    throw "TODO: reconstruct 0x29ec4f0";
}
// XP2 pending 0x29ec5e0
void c6::history::Dispatcher::Listen<GameCore::Message::Signal<void (GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::EraTypes, GameCore::EraTypes)> >(GameCore::Message::Signal<void (GameCore::EraTypes, GameCore::EraTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (GameCore::EraTypes, GameCore::EraTypes)> slot) {
    throw "TODO: reconstruct 0x29ec5e0";
}
// XP2 pending 0x29ec6e0
void c6::history::Dispatcher::Listen<GameCore::Message::Signal<void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes)> >(GameCore::Message::Signal<void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (const GameCore::Governor::Instance *, GameCore::GovernorPromotionTypes)> slot) {
    throw "TODO: reconstruct 0x29ec6e0";
}
// XP2 pending 0x29ec7d0
void c6::history::Dispatcher::Listen<GameCore::Message::Signal<void (const GameCore::Governor::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (const GameCore::Governor::Instance *)> >(GameCore::Message::Signal<void (const GameCore::Governor::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (const GameCore::Governor::Instance *)> slot) {
    throw "TODO: reconstruct 0x29ec7d0";
}
// XP2 pending 0x29ec8f0
void c6::history::Dispatcher::Listen<GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes)> >(GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes)> slot) {
    throw "TODO: reconstruct 0x29ec8f0";
}
// XP2 pending 0x29ec9e0
void c6::history::Dispatcher::Listen<GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::PlayerTypes, GameCore::PlotCoord)> >(GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::PlotCoord), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (GameCore::PlayerTypes, GameCore::PlotCoord)> slot) {
    throw "TODO: reconstruct 0x29ec9e0";
}
// XP2 pending 0x29ecb00
void c6::history::Dispatcher::Listen<GameCore::Message::Signal<void (GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::RandomEventTypes)> >(GameCore::Message::Signal<void (GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (GameCore::RandomEventTypes)> slot) {
    throw "TODO: reconstruct 0x29ecb00";
}
// XP2 pending 0x29ecc50
void c6::history::Dispatcher::Listen<GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes)> >(GameCore::Message::Signal<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (GameCore::PlayerTypes, GameCore::NamedRiverTypes, GameCore::RandomEventTypes)> slot) {
    throw "TODO: reconstruct 0x29ecc50";
}
// XP2 pending 0x29ecd50
void c6::history::Dispatcher::Listen<GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::Player::Instance *, GameCore::TechTypes)> >(GameCore::Message::Signal<void (GameCore::Player::Instance *, GameCore::TechTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (GameCore::Player::Instance *, GameCore::TechTypes)> slot) {
    throw "TODO: reconstruct 0x29ecd50";
}
// XP2 pending 0x29ece40
void c6::history::Dispatcher::Listen<GameCore::Message::Signal<void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool)> >(GameCore::Message::Signal<void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (const GameCore::City::Instance &, GameCore::PlayerTypes, bool)> slot) {
    throw "TODO: reconstruct 0x29ece40";
}
// XP2 pending 0x29ecf40
void c6::history::Dispatcher::Listen<GameCore::Message::Signal<void (const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (const GameCore::Unit::Instance *)> >(GameCore::Message::Signal<void (const GameCore::Unit::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (const GameCore::Unit::Instance *)> slot) {
    throw "TODO: reconstruct 0x29ecf40";
}
// XP2 pending 0x29ed080
void c6::history::Dispatcher::Listen<GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (const GameCore::Unit::Instance *, const GameCore::City::Instance *)> >(GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::City::Instance *), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (const GameCore::Unit::Instance *, const GameCore::City::Instance *)> slot) {
    throw "TODO: reconstruct 0x29ed080";
}
// XP2 pending 0x29ed1c0
void c6::history::Dispatcher::Listen<GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (const GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes)> >(GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (const GameCore::Unit::Instance *, const GameCore::PlotCoord &, int, GameCore::RockBandResultTypes)> slot) {
    throw "TODO: reconstruct 0x29ed1c0";
}
// XP2 pending 0x29ed300
void c6::history::Dispatcher::Listen<GameCore::Message::Signal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes)> >(GameCore::Message::Signal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &, GameCore::PlayerTypes)> slot) {
    throw "TODO: reconstruct 0x29ed300";
}
// XP2 pending 0x29ed3f0
void c6::history::Dispatcher::Listen<GameCore::Message::Signal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &), GameCore::Message::SignalBase::CollectorDefault<void> >, std::__1::function<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &)> >(GameCore::Message::Signal<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &), GameCore::Message::SignalBase::CollectorDefault<void> > & signal, std::__1::function<void (GameCore::Congress::Manager &, const GameCore::Congress::Resolution &)> slot) {
    throw "TODO: reconstruct 0x29ed3f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::History::Manager
// XP2 pending 0x29dbb70
c6::history::Manager::~Manager() {
    throw "TODO: reconstruct 0x29dbb70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::History::Moment
// XP2 pending 0x29dfba0
AutoVariableString c6::history::Moment::toString() const {
    throw "TODO: reconstruct 0x29dfba0";
}
// XP2 pending 0x29dfe70
Localization::String c6::history::Moment::GenerateInstanceDescription() const {
    throw "TODO: reconstruct 0x29dfe70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::History::TechCompletedMomentDispatcher
// XP2 pending 0x29f3780
c6::history::EraDispatchers::EraDispatchers() {
    throw "TODO: reconstruct 0x29f3780";
}
// XP2 pending 0x29ed8f0
c6::history::EraDispatchers::~EraDispatchers() {
    throw "TODO: reconstruct 0x29ed8f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::History::WorldCongressResolutionBidSuccessful
// XP2 pending 0x29f4d30
c6::history::CongressDispatchers::CongressDispatchers() {
    throw "TODO: reconstruct 0x29f4d30";
}
// XP2 pending 0x29ed9d0
c6::history::CongressDispatchers::~CongressDispatchers() {
    throw "TODO: reconstruct 0x29ed9d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::History::WorldCongressResolutionVoteSuccessful
// XP2 pending 0x29f4fa0
c6::history::CongressDispatchers::CongressDispatchers() {
    throw "TODO: reconstruct 0x29f4fa0";
}
// XP2 pending 0x29ed9f0
c6::history::CongressDispatchers::~CongressDispatchers() {
    throw "TODO: reconstruct 0x29ed9f0";
}
#endif // XP2 scaffold
