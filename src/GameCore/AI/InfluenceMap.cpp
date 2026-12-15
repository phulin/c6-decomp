#include "GameCore/AI/InfluenceMap.hpp"
#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/AI/UnitInfluenceJob.hpp"
#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District_XP2.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Formation/Instance.hpp"

#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Processor.hpp"
#include "Platform/CriticalSection.hpp"
#include "Platform/JobSet.hpp"

#include <algorithm>
#include <stdexcept>

namespace GameCore::AI {

// Linux XP2 RVA 0x2140eb0
InfluenceMap::InfluenceMap() {
    m_influence.m_owner = m_religiousInfluence.m_owner = &m_syncArchive;
    m_syncArchive.Register("m_influence", &m_influence);
    m_syncArchive.Register("m_religiousInfluence", &m_religiousInfluence);
}

// Linux XP2 RVA 0x2140fe0
InfluenceMap::~InfluenceMap() {
    Uninitialize();
}

// Linux XP2 RVA 0x2141060
void InfluenceMap::Uninitialize() {
    m_syncArchive.SetID(UINT32_MAX);
    m_influence.m_value.clear();
    if (m_player) m_unitDiedHandle.Unsubscribe();
    m_player = nullptr;
    sites_ = nullptr;
    relations_ = nullptr;
    strength_ = nullptr;
    raids_ = nullptr;
    search_ = nullptr;
}

// Linux XP2 RVA 0x21410c0
void InfluenceMap::Initialize(GameCore::Player::Instance * player) {
    /* XP2 assembly
    0x21410c0: push   r15
    0x21410c2: push   r14
    0x21410c4: push   rbx
    0x21410c5: sub    rsp,0x40
    0x21410c9: mov    r14,rsi
    0x21410cc: mov    rbx,rdi
    0x21410cf: call   1f714a0 <GameCore::AI::InfluenceMap::Uninitialize()@plt>
    0x21410d4: mov    rdi,r14
    0x21410d7: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21410dc: mov    r15,rsp
    0x21410df: xor    edx,edx
    0x21410e1: mov    ecx,0x41
    0x21410e6: mov    rdi,r15
    0x21410e9: mov    esi,eax
    0x21410eb: call   1ed06e0 <GameCore::Player::ComponentID::ComponentID(GameCore::PlayerTypes, unsigned int, GameCore::Player::ComponentID::Type)@plt>
    0x21410f0: mov    rdi,r15
    0x21410f3: call   1ef35d0 <GameCore::Player::ComponentID::GetBits() const@plt>
    0x21410f8: mov    rdi,rbx
    0x21410fb: mov    rsi,rax
    0x21410fe: call   1ece0b0 <FAutoArchive::SetID(unsigned long)@plt>
    0x2141103: mov    QWORD PTR [rbx+0x98],r14
    0x214110a: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x214110f: mov    rdi,rax
    0x2141112: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x2141117: lea    r14,[rax+0x1470]
    0x214111e: lea    r15,[rsp+0x10]
    0x2141123: mov    rdi,r15
    0x2141126: mov    rsi,rbx
    0x2141129: call   2141190 <std::__1::function<void (GameCore::Unit::Instance*)>::function<GameCore::AI::InfluenceMap::Initialize(GameCore::Player::Instance*)::$_0, void>(GameCore::AI::InfluenceMap::Initialize(GameCore::Player::Instance*)::$_0)>
    0x214112e: mov    rdi,rsp
    0x2141131: mov    rsi,r14
    0x2141134: mov    rdx,r15
    0x2141137: call   1ea2e20 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance*), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Unit::Instance*)>)@plt>
    0x214113c: add    rbx,0xa0
    0x2141143: mov    rsi,rsp
    0x2141146: mov    rdi,rbx
    0x2141149: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x214114e: mov    rdi,rsp
    0x2141151: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2141156: lea    rdi,[rsp+0x10]
    0x214115b: call   1f2de20 <std::__1::function<void (GameCore::Unit::Instance*)>::~function()@plt>
    0x2141160: add    rsp,0x40
    0x2141164: pop    rbx
    0x2141165: pop    r14
    0x2141167: pop    r15
    0x2141169: ret
    0x214116a: mov    rbx,rax
    0x214116d: mov    rdi,rsp
    0x2141170: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2141175: jmp    214117a
    0x2141177: mov    rbx,rax
    0x214117a: lea    rdi,[rsp+0x10]
    0x214117f: call   1f2de20 <std::__1::function<void (GameCore::Unit::Instance*)>::~function()@plt>
    0x2141184: mov    rdi,rbx
    0x2141187: call   1f76d40 <_Unwind_Resume@plt>
    */
    Uninitialize();
    m_syncArchive.SetID(Player::ComponentID{static_cast<short>(player->GetID()), 0x41, 0}.GetBits());
    m_player = player;
    // The pending unit-death subscription refreshes active humans only (0x21425b0).
}

void InfluenceMap::bindGeneration(Simulation::DistrictConstruction::World& sites,
                                  const Simulation::Movement::Relations& relations,
                                  const Simulation::CityRangeAttack::DistrictStrength* strength,
                                  const Simulation::CoastalRaid::Capture* raids,
                                  const Simulation::InfluenceSearch* search) {
    auto& grants = sites.terrain.builder.game.grants;
    if (!m_player || m_player->game != &grants.game || !grants.game.map ||
        (strength && &strength->units != &grants) ||
        (search && (search->pool.map != grants.game.map || &search->placement.map != grants.game.map ||
                    !search->placement.plot)))
        throw std::invalid_argument("influence generation requires the initialized player's world");
    map_ = grants.game.map;
    sites_ = &sites;
    relations_ = &relations;
    strength_ = strength;
    raids_ = raids;
    search_ = search;
}

// Linux XP2 RVA 0x21411b0
void InfluenceMap::Allocate() {
    if (!map_) return;
    const int count = static_cast<int>(map_->GetPlotCount());
    if (count <= 0) return;
    m_syncArchive.variables.at(0).dirty = true;
    m_influence.m_value.assign(count, 0);
    m_syncArchive.variables.at(1).dirty = true;
    m_religiousInfluence.m_value.assign(count, 0);
}

// Linux XP2 RVA 0x2141230
void InfluenceMap::UpdateInfluenceMap() {
    if (!sites_ || !m_player || !map_) throw std::logic_error("missing influence generation bindings");
    auto& cells = m_influence.m_value;
    auto& religious = m_religiousInfluence.m_value;
    if (cells.empty() || religious.empty()) Allocate();
    const auto count = map_->GetPlotCount();
    if (cells.size() != count || religious.size() != count)
        throw std::logic_error("influence cells belong to a different map");
    m_syncArchive.variables.at(0).dirty = true;
    std::ranges::fill(cells, 0);
    m_syncArchive.variables.at(1).dirty = true;
    std::ranges::fill(religious, 0);

    auto& builder = sites_->terrain.builder;
    auto& grants = builder.game.grants;
    auto& game = grants.game;
    const auto districts = [&](const Player::Instance& player, bool ours) {
        const auto owner = player.GetID();
        const auto* roster = player.GetDistricts();
        if (!roster) {
            const auto it = sites_->players.find(owner);
            if (it == sites_->players.end()) return;
            roster = it->second;
        }
        for (auto it = roster->Begin(); it != roster->End(); ++it) {
            const auto [id, work] = *it;
            if (!ours && ShouldIgnoreDistrict(*work)) continue;
            const auto* plot = work->GetPlot(*map_);
            auto* city = work->EditCity(*sites_);
            auto* combat = work->GetCombat();
            if (!plot || !city || !combat) throw std::logic_error("incomplete live influence district");
            const auto values = sites_->city_defenses ? sites_->city_defenses(*city) : Simulation::CityDefenses{};
            std::optional<int> range;
            if (const auto* def = work->GetDefinition(sites_->definitions); def && Context::Globals::GetContext()) {
                if (const auto* xp2 = Definitions::GetDistrict_XP2Definitions().Find(def->hash))
                    range = xp2->GetAttackRange();
            }
            const Simulation::CityRangeAttack::District district{{owner, id}, plot->location, *city,
                *combat, values, range, work->IsComplete(), work->IsPillaged(), nullptr, strength_};
            const auto defense = FixedPointT<8>::FromRaw(district.GetDefenseStrength(false));
            if (defense.raw > 0) {
                auto& cell = cells.at(plot->index);
                cell = ours ? 0 : static_cast<short>(cell + defense.AsInt());
            }
            if (!combat->CanAttack(district.OuterHP(), values.max_ranged_strength_trained, city->turn.combat)) {
                if (!ours) map_->IterateRing(plot, 1, [&](const auto* p) { ++cells.at(p->index); });
                continue;
            }
            const auto attack = static_cast<short>(FixedPointT<8>::AsInt(district.Strength()));
            const int radius = district.GetAttackRange();
            if (ours) {
                map_->IterateNeighbors(plot, radius, [&](const auto* p) {
                    auto& value = cells.at(p->index);
                    if (p->location != plot->location && value > 0)
                        value = static_cast<short>(std::max(1, value - attack));
                });
            } else {
                for (int dx = -radius; dx <= radius; ++dx)
                    for (int dy = -radius; dy <= radius; ++dy) {
                        const auto* p = map_->GetPlotFromDeltaWithRangeCheck(plot->location, dx, dy, radius);
                        if (p && (dx || dy)) cells.at(p->index) += attack;
                    }
            }
        }
    };

    for (int owner : game.GetAliveIDs()) {
        const auto* player = game.GetPlayer(owner);
        if (!player || ShouldIgnorePlayer(*player)) continue;
        if (!game.visibility) throw std::logic_error("missing influence observer visibility");
        if (auto it = grants.players.find(owner); it != grants.players.end()) {
            const auto& roster = it->second;
            UnitInfluenceJob::UnitVector units;
            for (auto u = roster.Begin(); u != roster.End(); ++u)
                if (!ShouldIgnoreUnit(u->second)) units.push_back(&u->second);
            if (units.size()) {
                struct StateLock {
                    Simulation::Initialization::Initializer& game;
                    explicit StateLock(Simulation::Initialization::Initializer& g) : game(g) {
                        game.IncrementGameStateLock();
                    }
                    ~StateLock() { game.DecrementGameStateLock(); }
                } lock(game);
                const Formation::Movement* pool = search_ ? &search_->pool : nullptr;
                std::vector<Simulation::Movement::Plot> plots;
                if (search_) {
                    // Resolve mutable terrain views once, before workers read them or add danger.
                    plots.reserve(count);
                    for (unsigned i = 0; i < count; ++i)
                        plots.push_back(search_->placement.plot(map_->GetPlotXY(i)));
                } else {
                    for (const auto* unit : units) {
                        const auto* planner = unit->GetAiPlanner();
                        if (!planner || !planner->pool_) continue;
                        if (pool && pool != planner->pool_)
                            throw std::logic_error("influence planners must share the map's finder pool");
                        pool = planner->pool_;
                    }
                }
                const unsigned workers = pool ? std::min(units.size(), pool->GetMaxPathFinders()) : 1u;
                const auto observer = PlayerTypes(m_player->GetID());
                if (workers <= 1) {
                    UnitInfluenceJob job;
                    job.bindWorld(*sites_, raids_, search_, plots);
                    job.Intialize(observer, &units, nullptr, &cells, &religious, nullptr);
                    for (unsigned i = 0; i < units.size(); ++i) job.ExecuteIndex(i);
                } else {
                    UnitInfluenceJob::AvailableUnitsVector available;
                    available.resize(units.size());
                    ::Types::Vector<UnitInfluenceJob, ::Types::LinearAlloc::Default<1, 0>> jobs;
                    jobs.resize(workers);
                    Platform::CriticalSection section;
                    for (auto& job : jobs) {
                        job.bindWorld(*sites_, raids_, search_, plots);
                        job.Intialize(observer, &units, &available, &cells, &religious, &section);
                    }
                    auto& host = Game::GetInstance();
                    if (!host.HasGlobalAi()) throw std::logic_error("parallel influence requires global AI");
                    auto& ai = host.GetGlobalAi();
                    {
                        Simulation::JobSubmission submission(ai.m_aiJobList);
                        for (unsigned i = 1; i < workers; ++i) ai.SubmitJob(jobs[i], "AI Influence Map");
                        ai.RunJobs();
                    }
                    try {
                        jobs[0].Execute(0);
                    } catch (...) {
                        // Outstanding tasks still borrow the lock, units and both cell layers.
                        ai.WaitForJobs();
                        throw;
                    }
                    ai.WaitForJobs();
                }
            }
        }
        districts(*player, false);
    }
    districts(*m_player, true);
    for (unsigned i = 0; i < count; ++i) {
        const auto type = Simulation::TeleportOperations::GetFeatureType(builder.yields.plots.at(i));
        if (type != -1) cells[i] += static_cast<short>(builder.yields.defs.features.at(type).GetDangerValue());
    }
}

// Linux XP2 RVA 0x2141bf0
bool InfluenceMap::ShouldIgnorePlayer(const GameCore::Player::Instance & player) const {
    const auto owner = m_player->GetID();
    const auto& game = *m_player->game;
    return !game.GetPlayer(owner) || !game.turn_state(owner).IsAlive() ||
           !relations_->IsAtWar(player.GetID(), owner);
}

// Linux XP2 RVA 0x2141c10
bool InfluenceMap::ShouldIgnoreUnit(const GameCore::Unit::Instance & unit) const {
    const auto& visibility = m_player->GetVisibility(*m_player->game->visibility);
    if (unit.operations.IsDelayedDeath()) return true;
    auto& roster = sites_->terrain.builder.game.grants.players.at(unit.GetOwner());
    auto& moving = roster.movement.units.at(unit.GetID());
    const Simulation::Stats::Unit stats{unit.health, unit.GetType(), moving.GetDomain(),
        moving.ranged_combat, moving.bombard_combat, unit.hero_ranged_modifier, unit.health.GetBombardStrengthModifier()};
    if (unit.health.GetCombat(false) <= 0 && stats.GetRangedCombat() <= 0 && stats.GetBombardCombat() <= 0)
        return true;
    if (!unit.GetLocation().IsValid()) return true;
    auto& live = roster.units.at(unit.GetID());
    const Simulation::TurnUnit view{moving, live.health, live.operations, {}, nullptr, unit.GetLocation(), unit.GetType()};
    return !visibility.IsVisible(&view);
}

// Linux XP2 RVA 0x2141c80
bool InfluenceMap::ShouldIgnoreDistrict(const Simulation::DistrictWork& district) const {
    const auto& visibility = m_player->GetVisibility(*m_player->game->visibility);
    const auto* plot = district.GetPlot(*map_);
    if (!plot) throw std::logic_error("influence district outside map");
    return !visibility.IsVisible(static_cast<unsigned>(plot->index));
}

// Linux XP2 RVA 0x2141d50
unsigned int InfluenceMap::NumCells() const {
    return static_cast<unsigned>(m_influence.m_value.size());
}

// Linux XP2 RVA 0x2141d60
int InfluenceMap::GetInfluence(int index) const {
    const auto& cells = m_influence.m_value;
    return index >= 0 && static_cast<unsigned>(index) < cells.size() ? cells[index] : 0;
}

// Linux XP2 RVA 0x2141db0
int InfluenceMap::GetInfluence(const PlotCoord& plot) const {
    return GetInfluence(map_->GetPlotIndex(plot));
}

// Linux XP2 RVA 0x2141de0
int InfluenceMap::GetReligiousInfluence(int index) const {
    const auto& cells = m_religiousInfluence.m_value;
    return index >= 0 && static_cast<unsigned>(index) < cells.size() ? cells[index] : 0;
}

void InfluenceMap::bindMovement(std::span<const Map::Plot::Instance> plots, const Game::Fallout::Manager& fallout) {
    if (map_ != &fallout.map || plots.size() != map_->GetPlotCount())
        throw std::invalid_argument("influence needs one live plot per map cell and matching fallout");
    for (unsigned i = 0; i < plots.size(); ++i)
        if (&plots[i].plot != map_->GetPlot(i) || &plots[i].GetMap() != map_)
            throw std::invalid_argument("influence plot views must follow map index order");
    plots_ = plots;
    fallout_ = &fallout;
}

// Linux XP2 RVA 0x2141e30
const Map::Plot::Instance* InfluenceMap::GetSafestMovePlotFor(Unit::Instance* unit, FixedPointT<8>,
    const LocationVector* excludedPlots, bool canSwap, PlotCoord goal, int needMovesLeft) const {
    // XP2 reads the planner's cached turns and moves. The range argument is unused.
    const auto* planner = unit->GetAiPlanner();
    if (!planner) return nullptr;
    const auto charges = unit->GetReligion().GetSpreadCharges();
    struct Candidate {
        const Map::Plot::Instance* plot{};
        int danger{}, distance{};
        FixedPointT<8> moves{};
        bool district{}, owned{}, water{};
    } best;
    int goalDistance = -1;
    const auto prefer = [&](const Candidate& next, PlotCoord location) {
        if (!best.plot) return true;
        if (!best.water && !unit->health.GetCombat(true) && next.danger > 0 && next.water &&
            Simulation::FormationCommands::GetUnitCount(*planner->formation()) == 1) return false;
        if (next.district) return !best.district || next.danger < best.danger;
        if (!best.district && next.danger <= 0) {
            if (best.danger > 0 || (!best.owned && next.owned)) return true;
            return next.moves.raw < best.moves.raw;
        }
        if (next.owned) {
            if (best.danger <= 0 || best.district) return false;
            if (!best.owned || next.danger < best.danger) return true;
            return next.danger == best.danger && next.moves.raw < best.moves.raw;
        }
        if (goal.IsValid() && (goalDistance < 0 || map_->GetPlotDistance(location, goal) < goalDistance)) {
            if (unit->health.GetCombat(false) > 0 || map_->GetPlotDistance(location, goal) > 0) return true;
        }
        return next.danger < best.danger || (next.danger == best.danger && next.distance > best.distance);
    };

    FixedPointT<8> minimum;
    minimum = needMovesLeft;
    for (const auto& move : *planner) {
        const auto& location = move.ReachablePosition;
        if (move.NumTurns > 1) continue;
        if (excludedPlots && std::find(excludedPlots->begin(), excludedPlots->end(), location) != excludedPlots->end())
            continue;
        if (move.MovesRemaining.raw < minimum.raw) continue;
        if (!fallout_ || !planner->placement_ || &planner->placement_->map != map_ || &fallout_->map != map_)
            throw std::logic_error("safest move needs the planner's placement, live plots and fallout");
        const auto& plot = plots_[map_->GetPlot(location)->GetIndex(*map_)];
        const auto index = plot.plot.GetIndex(*map_);
        if (fallout_->HasFallout(index)) continue;
        const auto& build = plot.terrain.world.build;
        const auto working = Simulation::GrowthPlots::GetWorkingCity(build.game.plots.at(index));
        const auto district = plot.GetDistrictType();
        const auto& rules = *planner->placement_;
        const auto layer = unit->GetLocationLayer(planner->grants_->occupants);
        const auto occupants = rules.occupants(location, layer);
        if (!canSwap && rules.GetFriendlyUnitsOfTypeCount(occupants, false)) continue;
        bool obstructs = false;
        if (rules.HasVisibleEnemyUnit(planner->formation(), occupants, &obstructs) && obstructs) continue;

        Candidate next{&plot, GetInfluence(index), 0, move.MovesRemaining};
        if (charges > 0) next.danger += GetReligiousInfluence(index);
        if (district != -1 && working.owner == unit->GetOwner()) {
            const auto* row = Definitions::GetDistrictDefinitions().At(unsigned(district));
            next.district = row && row->GetHitPoints().has_value();
        }
        next.owned = plot.tile().GetOwner() == unit->GetOwner();
        next.water = plot.tile().IsWater(build.yields.defs);
        next.distance = map_->GetPlotDistance(unit->GetLocation(), location);
        if (!prefer(next, location)) continue;
        best = next;
        if (goal.IsValid()) goalDistance = map_->GetPlotDistance(location, goal);
    }
    return best.plot;
}

// Linux XP2 RVA 0x2142490
bool InfluenceMap::ShouldIgnoreCity(const GameCore::City::Instance & city) const {
    const auto& visibility = m_player->GetVisibility(*m_player->game->visibility);
    const auto* plot = city.GetPlot(*map_);
    if (!plot) throw std::logic_error("influence city outside map");
    return !visibility.IsVisible(static_cast<unsigned>(plot->index));
}

// Linux XP2 RVA 0x2708950
const short * InfluenceMap::front() const {
    return m_influence.m_value.data();
}

} // namespace GameCore::AI
