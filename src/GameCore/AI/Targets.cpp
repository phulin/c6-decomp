#include "Simulation/Stats/Units.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/AI/Targets.hpp"
#include "Simulation/Movement/Relations.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/AI/GlobalAi.hpp"

#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/Combat/Ranged.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"

#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/InfluenceMap.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/District_XP2.hpp"
#include "GameCore/Definition/TargetType.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/Planning/Manager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "Simulation/TargetObservation.hpp"
#include "Simulation/Components/Context.hpp"
#include "RecycledIDContainer.hpp"

namespace Simulation {

// The initializer can replace both signal tables on reset. Keep their weak
// disconnectors behind the native handles so either side can be torn down first.
struct TargetSignals final : GameCore::Message::ISignal {
    std::array<Requirements::Unsubscribe, 12> slots;
    ~TargetSignals() {
        // A second read replaces the native handles without unsubscribing them.
        for (auto& disconnect : slots) if (disconnect) disconnect();
    }
    GameCore::Message::Handle bind(std::size_t index, Requirements::Unsubscribe disconnect) {
        slots.at(index) = std::move(disconnect);
        return {index + 1, this};
    }
    bool Unsubscribe(GameCore::Message::Handle& handle) override {
        auto disconnect = std::exchange(slots.at(handle.clear() - 1), {});
        disconnect();
        return true;
    }
};

} // namespace Simulation

namespace GameCore::AI {

namespace {
using Simulation::Initialization::StartingGrants;

bool npcTargets(const Configuration::Player::Instance& slot) {
    return slot.IsMinor() || slot.level == Simulation::Initialization::barbarian ||
           slot.level == Simulation::Initialization::free_cities;
}

Unit::Instance* findUnit(StartingGrants& grants, const Player::ComponentID& key) {
    // CManager::GetUnit and EditUnit validate the participant before resolving
    // the recycled unit slot (0x2c15817, 0x2c15895).
    if (!key.IsValid() || !grants.game.EditValidPlayer(int(key.GetPlayer()))) return nullptr;
    auto player = grants.players.find(int(key.GetPlayer()));
    return player == grants.players.end() ? nullptr : player->second.FindByID(key.GetID());
}

Simulation::Movement::Unit& movement(StartingGrants& grants, const Unit::Instance& unit) {
    return grants.players.at(unit.GetOwner()).movement.units.at(unit.GetID());
}

void observeUnit(CivKnowledge& knowledge, const Unit::Instance& unit) {
    knowledge.UpdateUnit(PlayerTypes{unit.GetOwner()}, UnitTypes{unit.GetType()}, unit.GetLocation(),
                         unit.health.damage, MilitaryFormationTypes{unit.military_formation}, unit.GetID());
}

bool visibleUnit(StartingGrants& grants, const Map::Player::Visibility::Instance& visibility, Unit::Instance& unit) {
    auto& moving = movement(grants, unit);
    if (!moving.hidden_visibility || unit.hidden_visibility_forfeited) return true;
    const Simulation::TurnUnit view{moving, unit.health, unit.operations, {}, nullptr, unit.GetLocation(), unit.GetType()};
    return visibility.IsVisible(&view);
}

// 0x20dee90 checks GetCombat(false) before the ranged and bombard values.
bool hasRangedStrength(const StartingGrants& grants, const Unit::Instance& unit) {
    const auto* row = unit.GetDefinition(grants);
    if (!row) return false;
    const Simulation::Stats::Unit stats{unit.health, unit.GetType(), row->domain, row->ranged, row->bombard,
                                        unit.health.ranged_modifier, unit.health.GetBombardStrengthModifier()};
    return stats.GetRangedCombat() > 0 || stats.GetBombardCombat() > 0;
}

bool combatUnit(const StartingGrants& grants, const Unit::Instance& unit) {
    return unit.health.GetCombat(false) > 0 || hasRangedStrength(grants, unit);
}
} // namespace
} // namespace GameCore::AI

namespace Simulation::TargetObservation {

// GetBestDefender(-1, observer, nullptr, 1) at 0x28c9e70. IsDead is
// deliberately tested by CollectTargets only after the winner is selected.
GameCore::Unit::Instance* BestDefender(Initialization::StartingGrants& grants, const PlotCoord& location,
                                        const Observer* observer) {
    GameCore::Unit::Instance* best = nullptr;
    for (const auto& key : grants.occupants.GetUnits(location, 0u)) {
        auto* unit = GameCore::AI::findUnit(grants, key);
        if (!unit || unit->operations.IsDelayedDeath()) continue;
        if (observer && (unit->GetOwner() == int(observer->owner) ||
            !observer->relations.IsAtWar(unit->GetOwner(), int(observer->owner)))) continue;
        if (!GameCore::AI::combatUnit(grants, *unit)) continue;
        if (observer) {
            // Combat::Manager::IsUnitVisible (0x28cecc0), options 1.
            const auto position = unit->GetLocation();
            const auto& view = observer->visibility;
            if (!position.IsValid() || !view.IsVisible(position)) continue;
            if (GameCore::AI::movement(grants, *unit).hidden_visibility && !unit->hidden_visibility_forfeited &&
                !view.IsLayerVisible(position, view.GetParent().GetHiddenVisibilityLayerID(0))) continue;
            const auto* row = unit->GetDefinition(grants);
            if (!row || row->team_visibility) continue;
        }
        // IsBetterDefenderThan (0x2bdfdb0) preserves the first occupant on a tie.
        if (!best || unit->health.GetCombat(false) > best->health.GetCombat(false)) best = unit;
    }
    return best;
}

} // namespace Simulation::TargetObservation

namespace GameCore::AI {

AiTargetType Targets::resolve(const char* name) const {
    const auto key = AiTargetType(Utilities::MakeHash(name));
    return targetTypes ? Types::GetTypeIndexT(*targetTypes, key) : Types::GetIndex(key);
}


// Linux XP2 RVA 0x20def40
const GameCore::AI::TargetList & Targets::GetTargetList() const {
    return m_targets.m_value;
}

// Linux XP2 RVA 0x213c9c0
int Targets::GetReleaseTurn() const {
    return m_releaseTurn.m_value;
}

// Linux XP2 RVA 0x213cc70
Targets::const_iterator Targets::begin() const { return GetTargetList().begin(); }

// Linux XP2 RVA 0x213cc80
Targets::const_iterator Targets::end() const { return GetTargetList().end(); }

// Linux XP2 RVA 0x213ce60
const char * Targets::TargetName(const GameCore::AI::AiTargetType & type) {
    return Definitions::GetTargetTypeDefinitions().At(unsigned(type))->GetTargetType();
}

// Linux XP2 RVA 0x2171630
const Targets::OperationStartPoints& Targets::GetOperationStartPoints() const {
    return m_operationStartPoints.m_value;
}

// Linux XP2 RVA 0x21a7c00
void Targets::PrioritizeUnitsNearCamps() {
    const auto* parameters = GetKnowledgeBase().parameters ? GetKnowledgeBase().parameters : Context::Globals::GetParameters();
    if (!parameters) throw std::logic_error("missing camp defense parameters");
    const int all = parameters->BARBARIAN_DEFENSE_ALL_UNITS();
    const int ranged = parameters->BARBARIAN_DEFENSE_RANGED_UNITS();
    const auto& game = *GetKnowledgeBase().game;
    const auto camp = resolve("TARGET_BARBARIAN_CAMP");
    const auto low = resolve("TARGET_LOW_PRIORITY_UNIT");
    const auto medium = resolve("TARGET_MEDIUM_PRIORITY_UNIT");
    const auto high = resolve("TARGET_HIGH_PRIORITY_UNIT");
    for (const auto& anchor : *this) {
        if (anchor.TargetType != camp) continue;
        for (auto& target : editTargets()) {
            if (target.TargetType != low && target.TargetType != medium) continue;
            const auto* unit = findUnit(*game.grants, target.TargetId);
            if (!unit) continue;
            const int distance = game.map->GetPlotDistance(unit->GetLocation(), anchor.Location);
            if (distance <= all || (hasRangedStrength(*game.grants, *unit) &&
                distance <= int(unsigned(unit->range) + unsigned(ranged))))
                target.TargetType = high;
        }
    }
}

// Linux XP2 RVA 0x21a7d80
void Targets::PrioritizeUnitsNearMyCities() {
    const auto& game = *GetKnowledgeBase().game;
    const auto mine = resolve("TARGET_FRIENDLY_CITY");
    const auto ally = resolve("TARGET_ALLY_SUPPORT");
    const auto low = resolve("TARGET_LOW_PRIORITY_UNIT");
    const auto medium = resolve("TARGET_MEDIUM_PRIORITY_UNIT");
    const auto high = resolve("TARGET_HIGH_PRIORITY_UNIT");
    for (const auto& anchor : *this) {
        if (anchor.TargetType != mine && anchor.TargetType != ally) continue;
        for (auto& target : editTargets()) {
            if (target.TargetType != low && target.TargetType != medium) continue;
            const auto* unit = findUnit(*game.grants, target.TargetId);
            if (!unit) continue;
            const int distance = game.map->GetPlotDistance(unit->GetLocation(), anchor.Location);
            const auto& moving = movement(*game.grants, *unit);
            if (hasRangedStrength(*game.grants, *unit)) {
                if (distance > unit->range) continue;
            } else if (distance > int(2u * moving.GetMaxMoves()) ||
                       distance >= int(2u * moving.GetMaxMoves())) continue;
            target.TargetType = anchor.TargetType == mine ? high : medium;
        }
    }
}

// Linux XP2 RVA 0x21a7f20
void Targets::InitializeSignals() {
    auto signals = std::make_unique<Simulation::TargetSignals>();
    auto& player = m_player->GetSignals();
    auto& game = m_player->game->GetSignals();
    auto activate = signals->bind(0, player.turn_activate.Subscribe([this](int priority, bool first) {
        DoTurnActivate(Control::ControlPriority{priority}, first, *m_player, *sites_, *strength_);
    }));
    auto deactivate = signals->bind(1, player.turn_deactivate.Subscribe([this](int priority) {
        UpdateKnowledgeBase(Control::ControlPriority{priority}, *m_player, *sites_, *strength_);
    }));
    auto revealed = signals->bind(2, game.plot_revealed.Subscribe([this](const auto* unit, const auto* tile) {
        const auto* map = m_player->game->map_instance;
        if (!map) return;
        const auto plot = map->View(tile->index);
        RevealedPlot(unit, &plot);
    }));
    auto combat = signals->bind(3, game.combat_occurred.Subscribe([this](const Combat::Results& results) {
        UnitKilled(results);
    }));
    auto war = signals->bind(4, game.war_declared.Subscribe([this](int a, int b, unsigned type, bool joint) {
        auto& players = m_player->game->players;
        if (unsigned(a) >= players.size() || unsigned(b) >= players.size()) return;
        WarStarted(&players.at(a), &players.at(b), WarTypes(type), joint);
    }));
    auto introduced = signals->bind(5, game.player_introduced.Subscribe([this](const auto* other, int reason) {
        PlayerIntroduced(other, PlayerIntroductionTypes(reason));
    }));
    auto destroyed = signals->bind(6, game.city_destroyed.Subscribe([this](const City::Instance* city) {
        // The host publishes a read-only view of the city being removed.
        CityDestroyed(const_cast<City::Instance*>(city));
    }));
    // Linux XP2 RVA 0x21aba70
    const auto removedPlayer = [this](Player::Instance* other) {
        EditKnowledgeBase().RemovePlayer(PlayerTypes{other->GetID()});
    };
    auto removed = signals->bind(7, game.player_destroyed.Subscribe([this, removedPlayer](int id) {
        auto& players = m_player->game->players;
        if (unsigned(id) < players.size()) removedPlayer(&players.at(id));
    }));
    // Linux XP2 RVA 0x21abb80
    const auto playersMet = [this](Player::Instance* a, Player::Instance* b) {
        if (a == m_player) EditKnowledgeBase().InitializePlayer(PlayerTypes{b->GetID()});
        else if (b == m_player) EditKnowledgeBase().InitializePlayer(PlayerTypes{a->GetID()});
    };
    auto met = signals->bind(8, game.players_met.Subscribe([this, playersMet](int a, int b) {
        auto& players = m_player->game->players;
        if (unsigned(a) < players.size() && unsigned(b) < players.size())
            playersMet(&players.at(a), &players.at(b));
    }));
    auto captured = signals->bind(9, player.unit_event.Subscribe([this](AiEvent event, GameModifierAnalysis* trigger) {
        UnitCaptured(event, trigger);
    }));
    auto created = signals->bind(10, player.unit_created_in_city.Subscribe([this](auto* unit, unsigned id) {
        UnitCreated(unit, id);
    }));
    // Linux XP2 RVA 0x21abcc0
    const auto damagedBy = [this](const Unit::Instance* unit) {
        observeUnit(EditKnowledgeBase(), *unit);
    };
    auto damaged = signals->bind(11, player.unit_damaged_by.Subscribe(damagedBy));
    signals_ = std::move(signals);
    m_turnActivatedSignal = std::move(activate);
    m_turnDeactivatedSignal = std::move(deactivate);
    m_plotVisibilitySignal = std::move(revealed);
    m_unitKilledSignal = std::move(combat);
    m_warStartedSignal = std::move(war);
    m_playerIntroducedSignal = std::move(introduced);
    m_cityDestroyedSignal = std::move(destroyed);
    m_playerDestroyedSignal = std::move(removed);
    m_playerMetSignal = std::move(met);
    m_unitCapturedSignal = std::move(captured);
    m_unitCreatedSignal = std::move(created);
    m_unitDamagedBySignal = std::move(damaged);
}

// Linux XP2 RVA 0x21a8570
void Targets::InitArchive() {
    if (m_player->IsParticipant()) {
        const Player::ComponentID id{PlayerTypes(m_player->GetID()), 0, Player::ComponentID::AI_TARGETS};
        m_syncArchive.SetID(id.GetBits());
    } else {
        m_syncArchive.SetID(UINT32_MAX);
    }
    // The edit is observable even with diagnostic CivKnowledge::InitLogging excluded.
    EditKnowledgeBase();
}

// Linux XP2 RVA 0x21a8720
Targets::Targets()
    : m_syncArchive(*this, "AI::Targets", Simulation::Components::CurrentArchiveSync()),
      m_releaseTurn("m_releaseTurn", m_syncArchive, 0),
      m_newWarStarted("m_newWarStarted", m_syncArchive, false),
      m_priority("m_priority", m_syncArchive, Control::ControlPriority{4}),
      m_targets("m_targets", m_syncArchive),
      m_knowledgeBase("m_knowledgeBase", m_syncArchive),
      m_operationStartPoints("m_operationStartPoints", m_syncArchive) {}

// Linux XP2 RVA 0x21a8d50
Targets::~Targets() = default;

bool Targets::newWarStarted() const { return m_newWarStarted.m_value; }

void Targets::setNewWarStarted(bool value) {
    m_newWarStarted.edit() = value;
}

Targets::OperationStartPoints& Targets::editOperationStartPoints() { return m_operationStartPoints.edit(); }

TargetList& Targets::editTargets() { return m_targets.edit(); }

void Targets::bindServices(Simulation::DistrictConstruction::World& sites,
                           const Simulation::CityRangeAttack::DistrictStrength& strength) {
    sites_ = &sites;
    strength_ = &strength;
}

void Targets::bindOwner(Player::Instance& player, bool barbarian) {
    m_player = &player;
    m_prioritizeUnits = barbarian ? &Targets::PrioritizeUnitsNearCamps : &Targets::PrioritizeUnitsNearMyCities;
}

void Targets::configureOwner(Player::Instance& player, bool barbarian) {
    bindOwner(player, barbarian);
    if (!targetTypes && Context::Globals::GetContext()) {
        m_desiredTargets.Reset(true);
    } else {
        m_desiredTargets.fallback = true;
        m_desiredTargets.edit().assign(targetTypes ? targetTypes->GetCount() : 0, true);
    }
    m_releaseTurn.edit() = 0;
    if (barbarian && player.game) m_releaseTurn.edit() = 1;
}

// Linux XP2 RVA 0x21a8e60
bool Targets::Initialize(GameCore::Player::Instance* player, Simulation::DistrictConstruction::World& sites, const Simulation::CityRangeAttack::DistrictStrength& strength) {
    if (m_Initialized) return true;
    auto& game = sites.terrain.builder.game.grants.game;
    if (!player || player->game != &game || !player->player_signals || !game.map_instance || !game.visibility)
        return false;
    const auto& config = game.GetConfiguration(player->GetID());
    const bool barbarian = config.level == Simulation::Initialization::barbarian;
    if (!npcTargets(config)) return false;
    bindServices(sites, strength);
    m_player = player;
    setNewWarStarted(false);
    editTargets().reserve(ESTIMATE_NUMBER_TARGETS);
    InitArchive();
    configureOwner(*player, barbarian);
    EditKnowledgeBase().Initialize(player);
    m_knowledgeBase.m_value.relations = relations;
    InitializeSignals();
    m_Initialized = true;
    return true;
}

// Linux XP2 RVA 0x21a8f80
bool Targets::IsInitialized() const { return m_Initialized; }

// Linux XP2 RVA 0x21a8f90
void Targets::Uninitialize() {
    if (!m_Initialized) return;
    m_Initialized = false;
    m_syncArchive.SetID(UINT32_MAX);
    editOperationStartPoints().clear();
    editTargets().clear();
    EditKnowledgeBase().Uninitialize();
    setNewWarStarted(false);
    if (!m_player) return;
    m_turnActivatedSignal.Unsubscribe();
    m_turnDeactivatedSignal.Unsubscribe();
    m_unitCapturedSignal.Unsubscribe();
    m_unitCreatedSignal.Unsubscribe();
    m_unitDamagedBySignal.Unsubscribe();
    m_plotVisibilitySignal.Unsubscribe();
    m_cityDestroyedSignal.Unsubscribe();
    m_unitKilledSignal.Unsubscribe();
    m_playerDestroyedSignal.Unsubscribe();
    m_playerMetSignal.Unsubscribe();
    m_warStartedSignal.Unsubscribe();
    m_playerIntroducedSignal.Unsubscribe();
    signals_.reset();
    // A simulator host can reuse this instance with a different map and player.
    m_mapVisibility.clear();
    m_mapAreaVisibility.clear();
    m_knowledgeBase.m_value.game = nullptr;
    m_knowledgeBase.m_value.relations = nullptr;
    m_player = nullptr;
    sites_ = nullptr;
    strength_ = nullptr;
}

// Linux XP2 RVA 0x21a9150
void Targets::InitializePostLoad() {}

// Linux XP2 RVA 0x21a9160
void Targets::CollectTargets() {
    editTargets().clear();
    Simulation::Regions::KnownRegions knownRegions;
    if (!m_player || !sites_) return;
    auto& builder = sites_->terrain.builder;
    auto& grants = builder.game.grants;
    auto& game = grants.game;
    const auto owner = m_player->GetID();
    const auto& config = game.GetConfiguration(owner);
    if (!npcTargets(config)) return;
    const auto& visibility = m_player->GetVisibility(*game.visibility);
    const int plotCount = game.map->GetPlotCount();
    const int turn = game.GetCurrentGameTurn();
    const int release = GetReleaseTurn();
    if (m_mapVisibility.empty()) {
        if (const auto* map = game.map_instance) {
            for (const auto& region : map->GetRegions())
                m_mapVisibility.insert_or_assign(region.GetID(), ExplorationInfo(region.GetPlotCount()));
            int cursor = 0;
            for (auto* area = map->GetAreas().First(cursor); area; area = map->GetAreas().Next(cursor))
                m_mapAreaVisibility.insert_or_assign(area->GetID(), ExplorationInfo(area->GetPlotCount()));
        }
    } else {
        for (auto* counters : {&m_mapVisibility, &m_mapAreaVisibility})
            for (auto& entry : *counters)
                entry.second.CellsVisible = entry.second.CellsRevealed = 0;
    }

    const int camp = builder.GetBarbarianCampImprovement();
    // Only the fields explicitly written by each branch change between pushes.
    AiTarget target;
    const auto* ground = std::as_const(grants.occupants).FindLayer(0);
    const auto* religious = std::as_const(grants.occupants).FindLayer(3);
    const auto* traders = std::as_const(grants.occupants).FindLayer(1);
    const auto desired = [&](AiTargetType type) { return int(type) >= 0 && m_desiredTargets[int(type)]; };
    const auto push = [&](AiTargetType type) {
        if (int(type) < 0) return;
        target.TargetType = type;
        editTargets().push_back(target);
    };
    const auto stationary = [&](AiTargetType type, bool visible) {
        target.TargetId = {};
        target.TargetPriority = 0;
        target.RefreshLocation = target.RefreshPriority = false;
        if (!visible) target.IsCurrentlyVisible = false;
        push(type);
    };
    const auto mobile = [&](AiTargetType type, const Unit::Instance& unit, bool refreshPriority) {
        target.TargetId = Simulation::UnitLifetime::GetComponentID(unit);
        target.TargetPriority = unit.health.damage;
        target.RefreshLocation = true;
        target.RefreshPriority = refreshPriority;
        push(type);
    };
    const auto war = [&](int other) {
        if (!relations) throw std::logic_error("missing target war relations");
        return relations->IsAtWar(owner, other);
    };
    const auto improvement = resolve("TARGET_ENEMY_IMPROVEMENT");
    const auto hut = resolve("TARGET_GOODY_HUT");
    const auto campType = resolve("TARGET_BARBARIAN_CAMP");
    const auto civilian = resolve("TARGET_CIVILIAN_UNIT");
    const auto low = resolve("TARGET_LOW_PRIORITY_UNIT");
    for (int i = 0; i < plotCount; ++i) {
        const bool visible = visibility.IsVisible(i);
        if (!visible && !visibility.IsRevealed(i)) continue;
        const auto& plot = *game.map->GetPlot(i);
        if (const auto* map = game.map_instance) {
            const auto live = map->View(plot.index);
            if (const auto* region = live.GetRegion()) {
                auto& counts = m_mapVisibility.try_emplace(region->GetID(), 0u).first->second;
                ++counts.CellsRevealed;
                if (visible) ++counts.CellsVisible;
                // 0x21a97bd indexes the area table with the region ID in fog.
                else ++m_mapAreaVisibility.try_emplace(region->GetID(), 0u).first->second.CellsRevealed;
                knownRegions.insert(region->GetID());
            }
            if (visible) {
                // Plot storage may hold the slot alone. XP2 counts by the
                // ID of the live area, including its generation.
                if (const auto* area = map->GetAreas().Get(builder.tiles.at(i).area)) {
                    auto& counts = m_mapAreaVisibility.try_emplace(area->GetID(), 0u).first->second;
                    ++counts.CellsRevealed;
                    ++counts.CellsVisible;
                }
            }
        }
        const auto& tile = builder.yields.plots.at(i);
        const int plotOwner = tile.GetOwner();
        if (visible && turn < release && plotOwner != -1 && plotOwner != owner) continue;
        target.Location = plot.GetLocation();
        const int type = tile.GetImprovementType();
        const auto enemyImprovement = [&] {
            return type != -1 && !tile.IsImprovementPillaged() && plotOwner != -1 && war(plotOwner);
        };
        if (!visible) {
            if (tile.IsGoodyHut(builder.yields.defs)) {
                if (desired(hut)) stationary(hut, false);
                continue;
            }
            if (type == camp) {
                stationary(campType, false);
                continue;
            }
            if (enemyImprovement()) {
                if (desired(improvement)) stationary(improvement, false);
                continue;
            }
        }

        const auto& attributes = builder.game.plots.at(i);
        if (attributes.district != -1 || tile.GetDistrictType() != -1) {
            const auto key = attributes.GetDistrict();
            auto* district = sites_->EditDistrict(key);
            if (!district) continue;
            target.TargetId = key;
            if (!m_player->influence_map) throw std::logic_error("missing district target influence map");
            target.TargetPriority = m_player->GetInfluenceMap().GetInfluence(i);
            target.RefreshLocation = false;
            target.RefreshPriority = true;
            if (!visible) target.IsCurrentlyVisible = false;
            const bool defensible = district->combat && Simulation::DistrictConstruction::IsDefensible(*district);
            const auto* def = district->GetDefinition(sites_->definitions);
            if (int(key.GetOwner()) == owner) {
                const auto mine = resolve("TARGET_FRIENDLY_CITY");
                if (desired(mine)) push(mine);
            } else if (war(int(key.GetOwner()))) {
                const auto combat = resolve("TARGET_ENEMY_COMBAT_DISTRICT");
                if (defensible && desired(combat)) {
                    auto* city = district->EditCity(*sites_);
                    auto* defenses = district->GetCombat();
                    if (!city || !defenses || !sites_->city_defenses)
                        throw std::logic_error("missing target district defenses");
                    const auto values = sites_->city_defenses(*city);
                    std::optional<int> range;
                    if (def && Context::Globals::GetContext()) {
                        const auto* xp2 = Definitions::GetDistrict_XP2Definitions().Find(def->hash);
                        if (xp2) range = xp2->GetAttackRange();
                    }
                    const Simulation::CityRangeAttack::District source{{int(key.GetOwner()), key.GetID()}, target.Location,
                        *city, *defenses, values, range, district->IsComplete(), district->IsPillaged(), nullptr, strength_};
                    target.TargetRange = source.GetAttackRange();
                    push(combat);
                }
                const auto passive = resolve("TARGET_ENEMY_PASSIVE_DISTRICT");
                if (def && def->requires_population && desired(passive) && district->IsComplete() && !district->IsPillaged())
                    push(passive);
            } else {
                const auto ally = resolve("TARGET_ALLY_SUPPORT");
                const auto neutral = resolve("TARGET_NEUTRAL_CITY");
                if (!relations->alliance_types.empty() && relations->IsAllied(owner, int(key.GetOwner())) && desired(ally))
                    push(ally);
                else if (desired(neutral)) push(neutral);
            }
            if (defensible) continue;
        }
        if (!visible) continue;
        if (!relations) throw std::logic_error("missing defender relations");
        const Simulation::TargetObservation::Observer observer{PlayerTypes(owner), *relations, visibility};
        auto* defender = Simulation::TargetObservation::BestDefender(grants, target.Location, &observer);
        if (defender && !defender->health.IsDead() && !defender->operations.IsDelayedDeath() &&
            visibleUnit(grants, visibility, *defender)) {
            const auto kind = movement(grants, *defender).GetDomain() == 1 ? resolve("TARGET_AIR_UNIT") : low;
            if (desired(kind)) {
                target.TargetRange = defender->range;
                mobile(kind, *defender, true);
            }
            continue;
        }
        if (camp != -1 && type == camp) {
            if (desired(campType)) stationary(campType, true);
            continue;
        }
        if (tile.IsGoodyHut(builder.yields.defs)) {
            if (desired(hut)) stationary(hut, true);
            continue;
        }
        const auto& trade = grants.occupants.GetUnits(target.Location, traders);
        if (!trade.empty()) {
            if (!desired(civilian)) continue;
            for (auto key : trade) {
                auto* unit = findUnit(grants, key);
                if (!unit || unit->GetOwner() == owner || Simulation::Harvest::GetFormationClass(grants, *unit) != 2) continue;
                const auto* active = m_player->active_upkeep();
                const auto* routes = active && active->trade ? &active->trade->manager : nullptr;
                if (!unit->GetTrade().IsOnActiveRoute(routes) || !war(unit->GetOwner()) ||
                    unit->GetTrade().IsImmuneToPlunder(tile.IsWater(builder.yields.defs) ? 0 : 2)) continue;
                mobile(resolve("TARGET_TRADER"), *unit, false);
            }
            continue;
        }
        const auto& units = grants.occupants.GetUnits(target.Location, ground);
        if (units.size() == 1 && int(units.front().GetOwner()) != owner) {
            if (!desired(civilian)) continue;
            auto* unit = findUnit(grants, units.front());
            if (!unit || unit->operations.IsDelayedDeath() || unit->GetOwner() == owner) continue;
            const auto* definition = unit->GetDefinition(grants);
            if (!definition || definition->spy || !visibleUnit(grants, visibility, *unit)) continue;
            const int formation = Simulation::Harvest::GetFormationClass(grants, *unit);
            if (formation == 2)
                mobile(war(unit->GetOwner()) ? civilian : resolve("TARGET_NEUTRAL_CIVILIAN_UNIT"), *unit, false);
            else if (formation == 1 && war(unit->GetOwner())) mobile(low, *unit, true);
            continue;
        }
        const auto& faith = grants.occupants.GetUnits(target.Location, religious);
        if (faith.size() == 1 && int(faith.front().GetOwner()) != owner) {
            const auto* religion = m_player->GetReligion();
            if (!religion) throw std::logic_error("missing target religion");
            const auto created = religion->GetReligionTypeCreated(builder.game.religions);
            if (!desired(civilian)) continue;
            auto* unit = findUnit(grants, faith.front());
            if (unit && unit->GetOwner() != owner && Unit::Religion::GetReligionType(movement(grants, *unit)) != created)
                mobile(resolve("TARGET_RELIGIOUS_CIVILIAN"), *unit, false);
            continue;
        }
        if (enemyImprovement() && desired(improvement)) stationary(improvement, true);
    }

    if (m_player->grand_strategic_ai)
        m_player->GetGrandStrategicAI().CreateTertiaryRegions(knownRegions);

    {
        CivKnowledge::ArmyInfo unseen;
        for (int other : game.lists.alive) {
            if (!war(other)) continue;
            GetKnowledgeBase().GetUnseenUnits(PlayerTypes(other), unseen, 1, 2);
            for (const auto& entry : unseen) {
                if (visibility.IsVisible(entry.Location)) continue;
                target.Location = entry.Location;
                target.TargetId = Player::UnitID(PlayerTypes(other), entry.Num);
                target.TargetPriority = 0;
                target.RefreshLocation = target.RefreshPriority = false;
                push(grants.types.at(unsigned(entry.UnitType)).combat > 0 ? low : civilian);
            }
        }
    }
    PrioritizeCivilianEscorts();
    (this->*m_prioritizeUnits)();
}

// Linux XP2 RVA 0x21aa8a0
const GameCore::AI::CivKnowledge & Targets::GetKnowledgeBase() const {
    return m_knowledgeBase.m_value;
}

// Linux XP2 RVA 0x21aa8b0
void Targets::PrioritizeCivilianEscorts() {
    auto& grants = *GetKnowledgeBase().game->grants;
    const auto low = resolve("TARGET_LOW_PRIORITY_UNIT");
    const auto medium = resolve("TARGET_MEDIUM_PRIORITY_UNIT");
    for (auto& target : editTargets()) {
        if (target.TargetType != low) continue;
        const auto& occupants = grants.occupants.GetUnits(target.Location);
        if (occupants.size() < 2) continue;
        for (const auto& key : occupants) {
            const auto* unit = findUnit(grants, key);
            if (unit && !combatUnit(grants, *unit)) {
                target.TargetType = medium;
                break;
            }
        }
    }
}

// Linux XP2 RVA 0x21aa9b0
void Targets::UpdateKnowledgeBase(GameCore::AI::Control::ControlPriority, GameCore::Player::Instance& player, Simulation::DistrictConstruction::World& sites, const Simulation::CityRangeAttack::DistrictStrength& strength) {
    if (m_Initialized && (m_player != &player || sites_ != &sites || strength_ != &strength)) return;
    auto& builder = sites.terrain.builder;
    auto& world = builder.game;
    auto& grants = world.grants;
    auto& game = grants.game;
    const auto& config = game.GetConfiguration(player.GetID());
    const bool barbarian = config.level == Simulation::Initialization::barbarian;
    if (!npcTargets(config)) return;
    if (!game.visibility) throw std::logic_error("missing target visibility");
    bindServices(sites, strength);
    // Standalone observations can also run without the turn subscriptions.
    if (!m_Initialized && (m_player != &player || m_prioritizeUnits !=
            (barbarian ? &Targets::PrioritizeUnitsNearCamps : &Targets::PrioritizeUnitsNearMyCities)))
        configureOwner(player, barbarian);
    m_knowledgeBase.m_value.game = &game;
    const int camp = builder.GetBarbarianCampImprovement();
    const auto& visibility = m_player->GetVisibility(*game.visibility);
    const auto* layer = std::as_const(grants.occupants).FindLayer(0);
    for (unsigned i = 0; i < game.map->GetPlotCount(); ++i) {
        const bool visible = visibility.IsVisible(i);
        if (!visible && !visibility.IsRevealed(i)) continue;
        const auto id = world.plots.at(i).GetDistrict();
        const auto& plot = *game.map->GetPlot(i);
        if (id.IsValid()) {
            EditKnowledgeBase().UpdateCity(id, sites, strength);
            if (!visible) continue;
        } else if (visible) {
            const int wonder = builder.yields.plots.at(i).GetWonderType();
            if (wonder != -1)
                EditKnowledgeBase().UpdateWonder(BuildingTypes(wonder), plot.GetLocation(), builder);
        }
        if (visible) {
            for (const auto& key : grants.occupants.GetUnits(plot.GetLocation(), layer)) {
                // CManager::GetUnit resolves the recycled slot (0x2baa661).
                // Record the live unit's full ID, even if the grid key is older.
                auto* unit = findUnit(grants, key);
                if (!unit || !visibleUnit(grants, visibility, *unit)) continue;
                observeUnit(EditKnowledgeBase(), *unit);
            }
        }
        const int improvement = builder.yields.plots.at(i).GetImprovementType();
        if ((!visible || improvement != -1) && improvement == camp && game.map_instance)
            EditKnowledgeBase().UpdateBarbarianCamp({game.map_instance->GetTerrainBuilder(), plot});
    }

    auto& origins = editOperationStartPoints();
    origins.clear();
    if (barbarian) {
        const auto& camps = EditKnowledgeBase().GetKnownBarbCamps();
        origins.reserve(camps.size());
        for (const auto& known : camps) origins.push_back(known.GetLocation());
        return;
    }
    const auto& cities = world.players.at(m_player->GetID());
    origins.reserve(cities.Size());
    for (const auto& [id, city] : cities.GetList())
        origins.push_back(city.GetLocation());
}

// Linux XP2 RVA 0x21aaeb0
void Targets::DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation, GameCore::Player::Instance& player, Simulation::DistrictConstruction::World& sites, const Simulation::CityRangeAttack::DistrictStrength& strength) {
    if (!firstActivation || m_priority.m_value != priority) return;
    if (m_Initialized && (m_player != &player || sites_ != &sites || strength_ != &strength)) return;
    auto& game = sites.terrain.builder.game.grants.game;
    const auto& config = game.GetConfiguration(player.GetID());
    if (!npcTargets(config)) return;
    auto& knowledge = EditKnowledgeBase();
    knowledge.game = &game;
    knowledge.relations = relations;
    knowledge.IncrementTurn();
    UpdateKnowledgeBase(priority, player, sites, strength);
    setNewWarStarted(false);
    CollectTargets();
}

// Linux XP2 RVA 0x21aaf20
bool Targets::DoTurn(GameCore::AI::Control::ControlPriority) {
    if (!newWarStarted()) return true;
    CollectTargets();
    if (!m_player->military_ai) throw std::logic_error("war refresh requires military AI");
    m_player->GetMilitaryAI().WarUpdateOps();
    if (!m_player->unit_planning || !m_player->unit_planning->IsInitialized())
        throw std::logic_error("war refresh requires initialized unit planning");
    m_player->EditUnitPlanning().OnWarDeclared();
    setNewWarStarted(false);
    return true;
}

// Linux XP2 RVA 0x21aaf90
void Targets::CityDestroyed(GameCore::City::Instance * city) {
    const auto& visibility = m_player->GetVisibility(*m_player->game->visibility);
    const auto& districts = city->GetDistricts();
    for (auto id : districts) {
        const auto* district = districts.Find(id);
        if (district && visibility.IsRevealed(district->GetLocation(*m_player->game->map))) {
            EditKnowledgeBase().DestroyCity(city->GetComponentID());
            return;
        }
    }
}

// Linux XP2 RVA 0x21ab060
void Targets::UnitCaptured(GameCore::AI::AiEvent aiEvent, GameCore::AI::GameModifierAnalysis * trigger) {
    if (!trigger || !GlobalAi::IsInstanced() || aiEvent != GlobalAi::Get().indices.events.AI_EVENT_UNIT_CAPTURED ||
        trigger->UnitList.empty()) return;
    const auto* units = m_player->GetUnits();
    if (!units) return;
    const auto* unit = units->units.Native().Find(trigger->UnitList.front());
    if (!unit) return;
    const auto* cities = m_player->GetCities();
    if (!cities) return;

    // XP2 0x21ab15e..0x21ab199 keeps this maximum on the stack and
    // returns without publishing a capture value or changing the war score.
    FixedPointT<8> best{};
    for (const auto& city : cities->cities.Native()) {
        if (!city.m_pCityBuildAI) continue;
        const auto value = FixedPointT<8>::FromRaw(city.GetCityBuildAI().UnitValue(unit->GetType()));
        if (best < value) best = value;
    }
}

// Linux XP2 RVA 0x21ab1a0
void Targets::UnitKilled(const GameCore::Combat::Results & results) {
    using Simulation::RangedOperations::Slot;
    const auto* source = results.GetUnit(Slot::attacker);
    const auto* target = results.GetUnit(Slot::defender);
    const auto* attackingDistrict = results.GetDistrict(Slot::attacker);
    const auto* district = results.GetDistrict(Slot::defender);
    const auto* attacker = source ? &source->xp.state.unit : nullptr;
    const auto* defender = target ? &target->xp.state.unit : nullptr;
    const int from = attacker ? attacker->GetOwner() : attackingDistrict ? attackingDistrict->site.owner : -1;
    const int to = defender ? defender->GetOwner() : district ? results.GetCombatMember(Slot::defender)->GetPlayer() : -1;
    const int observer = m_player->GetID();
    if (from == -1 || to == -1 || (from != observer && to != observer)) return;

    if (attacker && attacker->health.IsDead()) {
        EditKnowledgeBase().UnitKilledBy(attacker, PlayerTypes{to});
        return;
    }
    if (defender && defender->health.IsDead()) {
        EditKnowledgeBase().UnitKilledBy(defender, PlayerTypes{from});
        return;
    }
    if (!district) return;

    // Ownership at resolution may differ from the defending combat member.
    const auto owner = district->site.owner;
    const auto index = sites_->players.find(owner);
    if (index == sites_->players.end() || !index->second) return;
    const auto& slots = index->second->GetList();
    const auto slot = slots.find(district->damage.id);
    if (slot == slots.end() || !slot->second || slot->second->id != district->damage.id) return;
    const Player::CityID city{PlayerTypes{to}, slot->second->GetCityID()};
    const auto* known = GetKnowledgeBase().GetKnownCity(city);
    if (!known) return;
    const bool mine = owner == observer;
    auto& war = EditKnowledgeBase().EditWarKnowledge(PlayerTypes{mine ? from : to});
    if (district->HasMaxDamage()) war.LoseCity(city, *known, mine);
    else war.CityAttacked(city, *known, mine);
}

// Linux XP2 RVA 0x21ab510
void Targets::UnitCreated(GameCore::Unit::Instance * unit, GameCore::IDType) {
    observeUnit(EditKnowledgeBase(), *unit);
}

// Linux XP2 RVA 0x21ab5a0
void Targets::WarStarted(GameCore::Player::Instance* a, GameCore::Player::Instance* b, GameCore::WarTypes war, bool) {
    if (m_player != a && m_player != b) return;
    const auto opponent = (m_player == a ? b : a)->GetID();
    if (opponent == -1) return;
    EditKnowledgeBase().StartWar(PlayerTypes(opponent), war, FixedPointT<8>{0});
    setNewWarStarted(true);
}

// Linux XP2 RVA 0x21ab630
void Targets::RevealedPlot(const GameCore::Unit::Instance * unit, const GameCore::Map::Plot::Instance * plot) {
    if (unit->GetOwner() != m_player->GetID()) return;
    const auto& attributes = plot->terrain.world.build.game.plots.at(plot->plot.index);
    if (attributes.district == -1 && plot->GetDistrictType() == -1) return;
    EditKnowledgeBase().UpdateCity(attributes.GetDistrict(), *sites_, *strength_);
}

// Linux XP2 RVA 0x21ab6b0
void Targets::PlayerIntroduced(const GameCore::Player::Instance * pkPlayer, GameCore::PlayerIntroductionTypes) {
    if (pkPlayer) EditKnowledgeBase().IntroducePlayer(PlayerTypes{pkPlayer->GetID()});
}

// Linux XP2 RVA 0x21ab6f0
GameCore::AI::CivKnowledge & Targets::EditKnowledgeBase() {
    return m_knowledgeBase.edit();
}

// Linux XP2 RVA 0x21ab700
float Targets::GetRegionPercentRevealed(GameCore::IDType regionId) const {
    const auto it = m_mapVisibility.find(regionId);
    if (it == m_mapVisibility.end()) return 0.0f;
    return static_cast<float>(it->second.CellsRevealed) / static_cast<float>(it->second.NumCells);
}

// Linux XP2 RVA 0x21ab790
float Targets::GetAreaPercentRevealed(GameCore::IDType areaId) const {
    const auto it = m_mapAreaVisibility.find(areaId);
    if (it == m_mapAreaVisibility.end()) return 0.0f;
    return static_cast<float>(it->second.CellsRevealed) / static_cast<float>(it->second.NumCells);
}

// Linux XP2 RVA 0x21ab820
int Targets::NumNotVisibleTiles() const {
    unsigned count = 0;
    for (const auto& entry : m_mapAreaVisibility)
        count += entry.second.NumCells - entry.second.CellsVisible;
    return int(count);
}

// Linux XP2 RVA 0x21ab8b0
int Targets::NumUnrevealedTiles() const {
    unsigned count = 0;
    for (const auto& entry : m_mapAreaVisibility)
        count += entry.second.NumCells - entry.second.CellsRevealed;
    return int(count);
}

bool Targets::boundTo(const Player::Instance& player) const { return m_Initialized && m_player == &player; }

} // namespace GameCore::AI
