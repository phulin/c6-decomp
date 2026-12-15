#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/Combat/Ranged.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "RecycledIDContainer.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/TargetType.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Player/Operations/ClanActions.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Map/Route/Manager.hpp"

namespace GameCore::AI::Planning {

// Linux XP2 RVA 0x213ca10
Instance::const_iterator Instance::begin() const { return m_availablePlots.data(); }

// Linux XP2 RVA 0x213ca20
Instance::const_iterator Instance::end() const { return m_availablePlots.data() + m_availablePlots.size(); }

// Linux XP2 RVA 0x21a36f0
bool Instance::HasPotentialKill() const { return m_hasKill; }

// Linux XP2 RVA 0x21a39d0
const Instance::TargetPlanning& Instance::GetPotentialTargets() const { return m_availableTargets; }

// XP2 pending 0x21b7820
AutoVariableString Instance::toString() const {
    /* XP2 assembly
    0x21b7820: push   rbp
    0x21b7821: push   r15
    0x21b7823: push   r14
    0x21b7825: push   r12
    0x21b7827: push   rbx
    0x21b7828: mov    rbx,rsi
    0x21b782b: mov    r14,rdi
    0x21b782e: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x21b7833: mov    esi,0x200
    0x21b7838: mov    rdi,r14
    0x21b783b: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x21b7840: mov    rdi,QWORD PTR [rbx]
    0x21b7843: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x21b7848: mov    r15d,eax
    0x21b784b: mov    rdi,QWORD PTR [rbx]
    0x21b784e: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x21b7853: mov    r12d,eax
    0x21b7856: lea    rdi,[rbx+0x30]
    0x21b785a: call   1eb8e00 <Types::Vector<GameCore::AI::Planning::Instance::MoveInformation, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21b785f: mov    ebp,eax
    0x21b7861: add    rbx,0x48
    0x21b7865: mov    rdi,rbx
    0x21b7868: call   1e0a370 <Types::Vector<GameCore::AI::Planning::Instance::TargetInformation, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21b786d: mov    ebx,eax
    0x21b786f: lea    rsi,[rip+0xc7a801]        # 2e32077 <typeinfo name for GameCore::AI::Trade::TradeAiRecruiter+0x27>
    0x21b7876: xor    eax,eax
    0x21b7878: mov    rdi,r14
    0x21b787b: mov    edx,r15d
    0x21b787e: mov    ecx,r12d
    0x21b7881: mov    r8d,ebp
    0x21b7884: mov    r9d,ebx
    0x21b7887: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x21b788c: mov    rax,r14
    0x21b788f: pop    rbx
    0x21b7890: pop    r12
    0x21b7892: pop    r14
    0x21b7894: pop    r15
    0x21b7896: pop    rbp
    0x21b7897: ret
    0x21b7898: mov    rbx,rax
    0x21b789b: mov    rdi,r14
    0x21b789e: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21b78a3: mov    rdi,rbx
    0x21b78a6: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21b7820);
}

// Linux XP2 RVA 0x21b79b0
Instance::Instance() : m_unit(nullptr), m_kUnitLocation(PlotCoord::Default()), m_hasKill(false) {}

// Linux XP2 RVA 0x21b7a00
Instance::~Instance() {
    m_availablePlots.clear();
}

// Linux XP2 RVA 0x21b7a30
void Instance::Initialize(Unit::Instance* unit, const Targets& targets, int numTurns) {
    m_unit = unit;
    m_combatRange = unit->range;
    m_hasKill = false;
    m_turnsToSearch = numTurns;
    const auto radius = unsigned(movementUnit().GetMaxMoves()) * unsigned(numTurns);
    m_availablePlots.reserve(int(1u + 3u * radius * (radius + 1u)));
    SetupTargets(targets);
}

// Linux XP2 RVA 0x21b7a90
void Instance::SetupTargets(const Targets& targets) {
    const auto radius = unsigned(movementUnit().GetMaxMoves()) * unsigned(m_turnsToSearch);
    const auto limit = int(radius + unsigned(m_unit->range));
    const auto origin = m_unit->GetLocation();
    m_availableTargets.clear();
    if (!targets.GetTargetList().size()) return;
    const auto inRange = [&](const AiTarget& target) {
        return placement_->map.GetPlotDistance(origin, target.Location) <= limit;
    };
    const auto count = std::count_if(targets.begin(), targets.end(), inRange);
    if (!count) return;
    // XP2 resolves these globals against the active target type collection.
    const auto resolve = [&targets](const char* name) {
        const auto key = AiTargetType(Utilities::MakeHash(name));
        if (targets.targetTypes) return Types::GetTypeIndexT(*targets.targetTypes, key);
        if (Context::Globals::GetContext()) return Types::GetIndex(key);
        throw std::logic_error("planner requires target definitions");
    };
    civilian_ = resolve("TARGET_CIVILIAN_UNIT");
    religious_ = resolve("TARGET_RELIGIOUS_CIVILIAN");
    trader_ = resolve("TARGET_TRADER");
    lowPriority_ = resolve("TARGET_LOW_PRIORITY_UNIT");
    highPriority_ = resolve("TARGET_HIGH_PRIORITY_UNIT");
    combatDistrict_ = resolve("TARGET_ENEMY_COMBAT_DISTRICT");
    m_availableTargets.reserve(count);
    for (const auto& target : targets) {
        if (!inRange(target)) continue;
        TargetInformation entry;
        entry.TargetType = target.TargetType;
        entry.TargetLocation = target.Location;
        entry.TargetId = target.TargetId;
        m_availableTargets.push_back(entry);
    }
}

// Linux XP2 RVA 0x21b7c20
void Instance::Reinitialize(const Targets& targets, int) {
    // XP2 retains the original search horizon and allocation.
    m_availablePlots.clear();
    SetupTargets(targets);
}

// Linux XP2 RVA 0x21b7c50
void Instance::UpdateCachedValues() {
    const auto& moving = movementUnit();
    m_uiUnitLayerID = m_unit->GetLocationLayer(grants_->occupants);
    m_eUnitDomain = DomainTypes(moving.GetDomain());
    m_kUnitLocation = m_unit->GetLocation();
    m_eUnitOwner = PlayerTypes(m_unit->GetOwner());
    m_iUnitRange = m_unit->range;
    m_bUnitCanAttackAfterMoving = m_unit->attack_after_moving ||
        (moving.base_moves && moving.GetMaxMoves() > *moving.base_moves);
    m_bUnitIsCombat = Simulation::Fortify::IsCombat(moving);
    m_bHasReligiousStrength = m_unit->GetReligion().GetReligiousStrength(moving) > 0;
}

// Linux XP2 RVA 0x21b7cc0
void Instance::Execute() {
    if (!m_unit || m_unit->operations.IsDelayedDeath() || movementUnit().GetDomain() == 1) return;
    UpdateCachedValues();
    if (formation()) Formation::Movement::BreadthFirstSearch(formation(), *this, true, m_turnsToSearch, 0x115);
}

// Linux XP2 RVA 0x21b7d20
void Instance::DoCombatSimulations() {
    using Simulation::RangedOperations::Slot;
    for (auto& target : m_availableTargets) {
        const int count = target.NumAttackPositions;
        if (count <= 0) continue;
        for (int i = 0; i < count; ++i) {
            target.ExpectedDamage[i] = target.ExpectedSelfDamage[i] = 0;
            target.ExpectedReturnDamage[i] = target.ExpectedTargetReturnDamage[i] = 0;
            target.IsKillAttack[i] = false;
        }
        const auto type = target.TargetType;
        const bool unitTarget = type >= civilian_ && type <= highPriority_;
        const auto* unit = unitTarget ? targetUnit(*grants_, target.TargetId) : nullptr;
        if (unitTarget && (!unit || unit->operations.IsDelayedDeath())) continue;
        auto* district = !unitTarget && type == combatDistrict_ && districts_
            ? districts_->EditDistrict(target.TargetId) : nullptr;
        if (!unitTarget && (!district || !district->GetCombat())) continue;
        const auto* registry = grants_->game.operations;
        if (!registry && grants_->game.components)
            registry = Simulation::UnitOperations::Registry::Get(*grants_->game.components);
        using Unit::Operations::RangeAttack;
        const auto* handler = registry ? dynamic_cast<const RangeAttack*>(
            registry->GetHandlerFromHash(RangeAttack::GetOperationHash())) : nullptr;
        if (!handler) throw std::logic_error("combat previews require a registered combat manager");
        auto& combat = handler->world;
        auto& attacker = combat.actor(movementUnit());
        Combat::Results results;
        results.SetUnit(Slot::attacker, &attacker);
        int left;
        if (unit) {
            const auto& moving = grants_->players.at(unit->GetOwner()).movement.units.at(unit->GetID());
            results.SetUnit(Slot::defender, &combat.actor(moving));
            left = unit->health.max_damage - unit->health.damage;
        } else {
            const auto& site = combat.placement(attacker).plot(district->GetLocation(placement_->map)).district;
            if (!site) continue;
            auto& defender = combat.district(*site);
            results.SetDistrict(Slot::defender, &defender);
            const auto& hitPoints = *district->GetCombat();
            const auto garrison = Simulation::Defense::garrison;
            left = hitPoints.GetMaxDamage(garrison, defender.damage.outer_max) - hitPoints.GetDamage(garrison);
        }
        const auto preview = [&](Combat::Results& results, PlotCoord location) {
            results.SetLocation(location);
            Combat::Manager::SetCombatTypeFromMembers(&results);
            combat.AddSupportMembers(&results, 0x40);
            combat.GenerateCombatResults(results, nullptr, true);
        };
        preview(results, target.TargetLocation);
        int damage = std::max(results.GetDamageTo(Slot::defender), results.GetDefenseDamageTo(Slot::defender));
        if (type == trader_ || type == civilian_) damage = 150;
        if (results.GetType() != Simulation::RangedOperations::Type::religious &&
            (type == trader_ || type == religious_)) damage = int(float(left) * 1.5f);
        const int self = results.GetDamageTo(Slot::attacker);
        if (damage > left) m_hasKill = true;
        for (int i = 0; i < count; ++i) {
            target.ExpectedDamage[i] = damage;
            target.ExpectedSelfDamage[i] = self;
            target.IsKillAttack[i] = damage >= left;
        }
        if ((type == religious_ && m_unit->GetReligion().GetReligiousStrength(movementUnit()) > 0) ||
            (type >= lowPriority_ && type <= highPriority_)) {
            results.SetUnit(Slot::attacker, results.GetUnit(Slot::defender));
        } else {
            if (!district) continue;
            const auto* city = district->GetCity(*districts_);
            if (!city) continue;
            const auto defenses = districts_->city_defenses ? districts_->city_defenses(*city) : Simulation::CityDefenses{};
            const int outer = city->turn.combat.GetOuterDefenseHitPoints(defenses, city->buildings);
            if (!district->GetCombat()->GetAttackStrength(false, outer, defenses.max_ranged_strength_trained,
                                                         city->turn.combat)) continue;
            // 0x21b80a1 writes only the attacking district. SetDistrict and
            // SetUnit update separate arrays, so GetVersusType still sees
            // the original attacking unit and defending district on reply.
            results.SetDistrict(Slot::attacker, results.GetDistrict(Slot::defender));
        }
        results.SetUnit(Slot::defender, &attacker);
        for (int i = 0; i < count; ++i) {
            preview(results, target.AttackPositions[i]);
            target.ExpectedReturnDamage[i] = results.GetDamageTo(Slot::defender);
            target.ExpectedTargetReturnDamage[i] = results.GetDamageTo(Slot::attacker);
        }
    }
}

void Instance::bindCombat(const Game::DiplomaticRelations& diplomacy, const Simulation::DistrictConstruction::World& districts) {
    diplomacy_ = &diplomacy;
    districts_ = &districts;
}

// CManager::GetUnit uses the valid player and its recycled unit slot.
const Unit::Instance* targetUnit(Simulation::Initialization::StartingGrants& grants, const Player::ComponentID& id) {
    if (!id.IsValid() || unsigned(id.GetPlayer()) >= grants.game.players.size() ||
        !grants.game.processor.players[id.GetPlayer()].valid) return nullptr;
    auto player = grants.players.find(id.GetPlayer());
    return player == grants.players.end() ? nullptr : player->second.FindByID(id.GetID());
}

// Linux XP2 RVA 0x21b8200
void Instance::AddReachablePosition(const PlotCoord& location, const PlotCoord& parent, unsigned numTurns, FixedPointT<8> movesRemaining, bool combatOnly) {
    // The capacity check precedes even the duplicate lookup.
    if (!combatOnly && m_availablePlots.size() >= m_availablePlots.capacity()) return;
    const auto* group = formation();
    if (!group || !group->IsValidLocation(placement_->units, location, 1, nullptr, INT32_MAX, {},
                                          placement_->Validator())) return;
    if (combatOnly) {
        const auto& plot = placement_->plot(location);
        for (auto& target : std::span(m_availableTargets.data(), m_availableTargets.size())) {
            auto position = location;
            const auto destination = target.TargetLocation;
            int distance = placement_->map.GetPlotDistance(position, destination);
            const auto type = target.TargetType;
            const bool unitTarget = type >= civilian_ && type <= highPriority_;
            if (!unitTarget && type != combatDistrict_) continue;

            unsigned turn = numTurns;
            if (!distance && (!m_combatRange || type == civilian_)) {
                // Contact on the target tile records the incoming edge's origin.
                if ((m_eUnitDomain == DomainTypes{2} && plot.water) ||
                    (m_eUnitDomain == DomainTypes{0} && !plot.water && !plot.city)) continue;
                position = parent;
            } else {
                if (!m_combatRange && distance == 1 && (!movesRemaining.raw || position == m_kUnitLocation)) {
                    const auto& occupants = grants_->occupants.GetUnits(destination, int(m_uiUnitLayerID));
                    if (std::ranges::all_of(occupants, [this](auto key) { return key.owner == int(m_eUnitOwner); }))
                        distance = 0;
                }
                if (!movesRemaining.raw || (position != m_kUnitLocation && !m_bUnitCanAttackAfterMoving)) ++turn;
            }
            const int index = target.NumAttackPositions;
            if (distance > m_combatRange || index >= TargetInformation::MAX_NUMBER_ATTACK_POSITIONS) continue;
            if (m_eUnitDomain == DomainTypes{2}) {
                if (!m_iUnitRange && placement_->plot(destination).water) continue;
                if (m_iUnitRange > 0 && placement_->plot(position).water) continue;
            }
            if (distance > 0 && (type == civilian_ || type == religious_ || type == trader_)) continue;
            const auto previous = std::span(target.AttackPositions).first(index);
            if (std::ranges::find(previous, position) != previous.end()) continue;

            const bool religiousAttack = type == religious_ && m_bHasReligiousStrength;
            if (!religiousAttack && !m_bUnitIsCombat) continue;
            if (type == religious_ && !religiousAttack) {
                if (!diplomacy_) throw std::logic_error("planner needs diplomatic relations for religious targets");
                if (diplomacy_->GetWarType(int(m_eUnitOwner), target.TargetId.GetOwner()) == -1) continue;
            }
            if (unitTarget) {
                const auto* defender = targetUnit(*grants_, target.TargetId);
                if (!defender || defender->operations.IsDelayedDeath()) continue;
            } else {
                if (!districts_) throw std::logic_error("planner needs the district roster for district targets");
                if (!districts_->EditDistrict(target.TargetId)) continue;
            }
            if (distance >= 2 && m_combatRange >= 2) {
                if (!grants_->unit_sight) throw std::logic_error("planner needs unit sight for ranged targets");
                if (!grants_->unit_sight->CanSeePlot(m_unit, int(m_eUnitOwner), distance, position, destination)) continue;
            }
            target.AttackPositions[index] = position;
            target.AttackTurn[index] = int(turn);
            target.ExpectedDamage[index] = 0;
            target.ExpectedSelfDamage[index] = 0;
            target.ExpectedReturnDamage[index] = 0;
            target.ExpectedTargetReturnDamage[index] = 0;
            target.IsKillAttack[index] = false;
            ++target.NumAttackPositions;
        }
        return;
    }
    for (unsigned i = 0; i < m_availablePlots.size(); ++i) {
        auto& move = m_availablePlots.data()[i];
        if (move.ReachablePosition != location) continue;
        if (move.NumTurns - 1u >= numTurns ||
            (move.NumTurns == numTurns && movesRemaining.raw > move.MovesRemaining.raw)) {
            move.NumTurns = numTurns;
            move.MovesRemaining = movesRemaining;
        }
        return;
    }
    MoveInformation move;
    move.ReachablePosition = location;
    move.NumTurns = numTurns;
    move.MovesRemaining = movesRemaining;
    m_availablePlots.push_back(move);
}

// XP2 pending 0x21b88f0
bool Instance::IsUnit(GameCore::IDType id) const {
    /* XP2 assembly
    0x21b88f0: push   rbx
    0x21b88f1: mov    ebx,esi
    0x21b88f3: mov    rdi,QWORD PTR [rdi]
    0x21b88f6: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x21b88fb: cmp    eax,ebx
    0x21b88fd: sete   al
    0x21b8900: pop    rbx
    0x21b8901: ret
    */
    xp2::unimplemented(0x21b88f0);
}

namespace {

const Unit::Instance& unitRecord(const Simulation::Initialization::StartingGrants& grants,
                                 const Simulation::Movement::Unit& moving) {
    const auto& player = grants.players.at(moving.owner);
    for (const auto& [id, member] : player.movement.units)
        if (&member == &moving) return player.units.at(id);
    throw std::logic_error("missing movement unit in planner roster");
}

const Simulation::Movement::Unit* occupant(const Simulation::Initialization::StartingGrants& grants,
                                            GameCore::Player::ComponentID key) {
    const auto player = grants.players.find(key.owner);
    const auto* unit = player == grants.players.end() ? nullptr :
        RecycledIDContainer<const Unit::Instance>::Find(player->second.units, key.id);
    return unit ? &player->second.movement.units.at(unit->GetID()) : nullptr;
}

} // namespace

void Instance::bindPlacement(Unit::Instance& unit, Simulation::Initialization::StartingGrants& grants,
                             Rules::Players::Shared::Instance& rules, std::span<const Simulation::Movement::Plot> plots) {
    if (plots.size() != rules.map.GetPlotCount() || rules.owner != unit.GetOwner() ||
        &rules.units != &grants.players.at(unit.GetOwner()).movement.units)
        throw std::invalid_argument("planner needs the unit owner's movement roster and one plot per map cell");
    m_unit = &unit;
    grants_ = &grants;
    placement_ = &rules;
    rules.plot = [&map = rules.map, plots](PlotCoord p) -> const auto& {
        const auto* tile = map.GetPlot(p);
        if (!tile) throw std::out_of_range("planner movement query outside map");
        return plots[tile->index];
    };
    bindUnits(grants, rules);
}

void Instance::bindUnits(Simulation::Initialization::StartingGrants& grants, Rules::Players::Shared::Instance& rules) {
    rules.location = [&grants](const auto& u) { return unitRecord(grants, u).GetLocation(); };
    rules.delayed_death = [&grants](const auto& u) { return unitRecord(grants, u).operations.IsDelayedDeath(); };
    rules.dead = [&grants](const auto& u) { return unitRecord(grants, u).health.IsDead(); };
    rules.zoc = [&grants](const auto& u) { return unitRecord(grants, u).zoc; };
    rules.unit_layer = [&grants](int owner, unsigned id, PlotCoord p) {
        return grants.occupants.GetUnitLayerID({std::int16_t(owner), 1, id}, p.x, p.y);
    };
    rules.occupants = [&grants, entries = std::vector<const Simulation::Movement::Unit*>{}]
        (PlotCoord p, int layer) mutable -> Simulation::Movement::Occupants {
        entries.clear();
        for (auto key : grants.occupants.GetUnits(p, layer)) entries.push_back(occupant(grants, key));
        return entries;
    };
}

const Simulation::Movement::Unit& Instance::movementUnit() const {
    if (!grants_ || m_unit->GetOwner() != placement_->owner)
        throw std::logic_error("planner requires the unit owner's placement binding");
    return placement_->units.at(m_unit->GetID());
}

const Formation::Instance* Instance::formation() const {
    const auto* result = grants_->players.at(m_unit->GetOwner()).movement.GetFormation(m_unit->GetID());
    if (result && result != &placement_->formation)
        throw std::logic_error("planner placement is bound to a different formation");
    return result;
}

void Instance::bindSearch(Formation::Movement& pool, const Map::Player::Visibility::Instance& visibility,
                          Simulation::Movement::Parameters parameters) {
    if (!placement_ || pool.map != &placement_->map || visibility.GetPlayerID() != placement_->owner)
        throw std::invalid_argument("planner requires its map's finder pool and owner visibility");
    pool_ = &pool;
    visibility_ = &visibility;
    parameters_ = parameters;
    placement_->visible = [&visibility](int, PlotCoord p) { return visibility.IsVisible(p); };
    placement_->hidden_visible = [&visibility](int, PlotCoord p) {
        return visibility.IsLayerVisible(p, visibility.GetParent().GetHiddenVisibilityLayerID(0));
    };
}

void Instance::bindFinder(Formation::MovementPathFinder& finder) const {
    const auto& rules = *placement_;
    rules.BindPath(finder.path);
    auto& q = finder.path.queries;
    q.player_visibility = [this](int) -> const auto& { return *visibility_; };
    q.is_automated = [this](unsigned id) {
        return grants_->players.at(placement_->owner).units.at(id).operations.IsAutomated();
    };
    q.feature = [&rules](PlotCoord p) { return rules.plot(p).path_feature; };
    q.influence = [&rules](PlotCoord p) { return rules.plot(p).influence; };
    q.canyon = [&rules](PlotCoord p) { return rules.plot(p).canyon; };
    q.hills = [&rules](PlotCoord p) { return rules.plot(p).hills; };
    q.edge = [this, &rules, &finder](PlotCoord a, PlotCoord b) {
        const auto& from = rules.plot(a);
        const auto& to = rules.plot(b);
        const auto& group = rules.formation;
        const auto* routes = finder.path.queries.portals;
        const auto* portal = routes ? routes->GetPortalAtPlot(a) : nullptr;
        const Simulation::Terrain::Edges edges{.river_crossings = from.river_crossings};
        return Rules::Movement::Instance{parameters_, finder.path.grid, from, to,
            group.GetIgnores(rules.units, to.terrain, to.feature), group.CanEmbark(),
            edges.IsRiverCrossing(rules.map.GetDirectionToPlot(a, b)), portal && portal->HasExitAt(b), {}, &group};
    };
    auto& reach = finder.reach;
    reach.plot = [&rules](PlotCoord p) { return &rules.plot(p); };
    reach.district_hit_points = [](int type) {
        const auto* district = Definitions::GetDistrictDefinitions().At(unsigned(type));
        return district ? district->GetHitPoints() : std::nullopt;
    };
    reach.is_unit = [this, &rules](PlotCoord p) {
        return Simulation::Initialization::GetUnitCount(*grants_, *rules.map.GetPlot(p)) > 0;
    };
    reach.units = [this, entries = std::vector<Simulation::Movement::SearchOccupant>{}]
        (PlotCoord p, int layer) mutable -> std::span<const Simulation::Movement::SearchOccupant> {
        entries.clear();
        for (auto key : grants_->occupants.GetUnits(p, layer))
            entries.push_back({key.owner, occupant(*grants_, key)});
        return entries;
    };
    reach.in_zoc = [&rules](PlotCoord p) {
        return rules.IsSlowedByZOC(rules.formation.GetLocation(), p, std::nullopt);
    };
}

// Linux XP2 RVA 0x21b8910
bool Instance::CanReach(const PlotCoord& location, unsigned numTurns, bool movesRemain,
                        unsigned distance, PlotCoord* goodLocation) const {
    if (distance && !placement_) throw std::logic_error("planner requires formation placement rules");
    for (unsigned i = 0; i < m_availablePlots.size(); ++i) {
        const auto& move = m_availablePlots.data()[i];
        const auto& plot = move.ReachablePosition;
        if (distance ? unsigned(placement_->map.GetPlotDistance(plot, location)) != distance
                     : plot != location) continue;
        if (move.NumTurns > numTurns || (movesRemain && move.MovesRemaining.raw <= 0)) continue;
        if (distance) {
            if (!formation()) throw std::logic_error("planner unit has no formation");
            const auto layer = m_unit->GetLocationLayer(grants_->occupants);
            const auto occupants = placement_->occupants(plot, layer);
            if (placement_->GetFriendlyUnitsOfTypeCount(occupants, false) && plot != m_unit->GetLocation())
                continue;
        }
        if (goodLocation) *goodLocation = plot;
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x21b8a70
bool Instance::TurnsTo(const PlotCoord& location, unsigned& numTurns, FixedPointT<8>& movesLeft) const {
    for (const auto& move : *this) {
        if (move.ReachablePosition != location) continue;
        numTurns = move.NumTurns;
        movesLeft = move.MovesRemaining;
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x21b8b00
const GameCore::AI::Planning::Instance::TargetInformation * Instance::TargetInfo(GameCore::Player::ComponentID id, GameCore::AI::AiTargetType targetType) const {
    for (const auto& target : m_availableTargets)
        if (target.TargetId == id && (targetType == AiTargetType{-1} || targetType == target.TargetType))
            return &target;
    return nullptr;
}

// Linux XP2 RVA 0x21b9d80
const GameCore::Unit::Instance * Instance::GetUnit() const { return m_unit; }

// Linux XP2 RVA 0x21b9d90
size_t Instance::size() const { return m_availablePlots.size(); }

// Linux XP2 RVA 0x21bbda0
Instance::Instance(const Instance&) = default;

// Linux XP2 RVA 0x294a970
bool Instance::GetsCombatInfo() const { return true; }

// XP2 pending 0x21ba120
Instance::MoveInformation::MoveInformation(Instance::MoveInformation &&) {
    /* XP2 assembly
    0x21ba120: push   r14
    0x21ba122: push   rbx
    0x21ba123: push   rax
    0x21ba124: mov    r14,rsi
    0x21ba127: mov    rbx,rdi
    0x21ba12a: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x21ba12f: mov    eax,DWORD PTR [r14+0x8]
    0x21ba133: mov    DWORD PTR [rbx+0x8],eax
    0x21ba136: add    rbx,0xc
    0x21ba13a: add    r14,0xc
    0x21ba13e: mov    rdi,rbx
    0x21ba141: mov    rsi,r14
    0x21ba144: add    rsp,0x8
    0x21ba148: pop    rbx
    0x21ba149: pop    r14
    0x21ba14b: jmp    1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    */
    xp2::unimplemented(0x21ba120);
}

// Linux XP2 RVA 0x21ba370
Instance::MoveInformation::MoveInformation() : ReachablePosition(PlotCoord::Default()) {}

// Linux XP2 RVA 0x21bbfa0
Instance::MoveInformation::MoveInformation(const Instance::MoveInformation&) = default;

// Linux XP2 RVA 0x21b9870
Instance::TargetInformation::TargetInformation()
    : TargetType{-1}, TargetLocation(PlotCoord::Default()), NumAttackPositions(0), AttackTurn{},
      ExpectedDamage{}, ExpectedSelfDamage{}, ExpectedReturnDamage{}, ExpectedTargetReturnDamage{}, IsKillAttack{} {
    for (auto& position : AttackPositions) position = PlotCoord::Default();
}

// XP2 pending 0x21ba290
Instance::TargetInformation::TargetInformation(Instance::TargetInformation &&) {
    /* XP2 assembly
    0x21ba290: push   r15
    0x21ba292: push   r14
    0x21ba294: push   r13
    0x21ba296: push   r12
    0x21ba298: push   rbx
    0x21ba299: mov    r15,rsi
    0x21ba29c: mov    r14,rdi
    0x21ba29f: mov    eax,DWORD PTR [r15]
    0x21ba2a2: mov    DWORD PTR [r14],eax
    0x21ba2a5: lea    rdi,[r14+0x8]
    0x21ba2a9: lea    rsi,[r15+0x8]
    0x21ba2ad: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x21ba2b2: lea    rdi,[r14+0x10]
    0x21ba2b6: lea    rsi,[r15+0x10]
    0x21ba2ba: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x21ba2bf: mov    eax,DWORD PTR [r15+0x18]
    0x21ba2c3: mov    DWORD PTR [r14+0x18],eax
    0x21ba2c7: lea    r12,[r15+0x1c]
    0x21ba2cb: lea    rbx,[r14+0x1c]
    0x21ba2cf: mov    r13d,0x6
    0x21ba2d5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21ba2e0: mov    rdi,rbx
    0x21ba2e3: mov    rsi,r12
    0x21ba2e6: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x21ba2eb: add    r12,0x8
    0x21ba2ef: add    rbx,0x8
    0x21ba2f3: add    r13,0xffffffffffffffff
    0x21ba2f7: jne    21ba2e0
    0x21ba2f9: movups xmm0,XMMWORD PTR [r15+0xba]
    0x21ba301: movups XMMWORD PTR [r14+0xba],xmm0
    0x21ba309: movups xmm0,XMMWORD PTR [r15+0xac]
    0x21ba311: movups XMMWORD PTR [r14+0xac],xmm0
    0x21ba319: movups xmm0,XMMWORD PTR [r15+0x9c]
    0x21ba321: movups XMMWORD PTR [r14+0x9c],xmm0
    0x21ba329: movups xmm0,XMMWORD PTR [r15+0x8c]
    0x21ba331: movups XMMWORD PTR [r14+0x8c],xmm0
    0x21ba339: movups xmm0,XMMWORD PTR [r15+0x4c]
    0x21ba33e: movups xmm1,XMMWORD PTR [r15+0x5c]
    0x21ba343: movups xmm2,XMMWORD PTR [r15+0x6c]
    0x21ba348: movups xmm3,XMMWORD PTR [r15+0x7c]
    0x21ba34d: movups XMMWORD PTR [r14+0x7c],xmm3
    0x21ba352: movups XMMWORD PTR [r14+0x6c],xmm2
    0x21ba357: movups XMMWORD PTR [r14+0x5c],xmm1
    0x21ba35c: movups XMMWORD PTR [r14+0x4c],xmm0
    0x21ba361: pop    rbx
    0x21ba362: pop    r12
    0x21ba364: pop    r13
    0x21ba366: pop    r14
    0x21ba368: pop    r15
    0x21ba36a: ret
    */
    xp2::unimplemented(0x21ba290);
}

// Linux XP2 RVA 0x21bc050
Instance::TargetInformation::TargetInformation(const Instance::TargetInformation&) = default;

} // namespace GameCore::AI::Planning
