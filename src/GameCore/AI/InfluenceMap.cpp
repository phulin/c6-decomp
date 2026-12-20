#include "GameCore/AI/ValueManager.hpp"
#include "Simulation/Stats/Units.hpp"
#include "GameCore/AI/InfluenceMap.hpp"
#include "GameCore/Formation/Movement.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "Simulation/TurnUnit.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/AI/UnitInfluenceJob.hpp"
#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District_XP2.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Formation/Instance.hpp"

#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "Platform/CriticalSection.hpp"
#include "Platform/JobSet.hpp"

#include <algorithm>
#include <stdexcept>
#include <vector>

#include "Serialization/MessageStream.hpp"
#include "Serialization/Stream.hpp"

namespace GameCore::AI {

bool InfluenceMap::boundTo(const Player::Instance& player) const {
    return m_player == &player && !players_.expired();
}

void InfluenceMap::writeLayers(std::ostream& out) const {
    for (const auto* cells : {&m_influence.m_value, &m_religiousInfluence.m_value}) {
        Simulation::MessageStream::Write(out, static_cast<unsigned>(cells->size()));
        for (short cell : *cells) Simulation::MessageStream::Write(out, cell);
    }
}

void InfluenceMap::readLayers(std::istream& in) {
    for (auto* layer : {&m_influence, &m_religiousInfluence}) {
        unsigned count;
        Simulation::MessageStream::Read(in, count);
        // XP2 can leave either layer unallocated. Read only cells actually supplied.
        auto& cells = layer->edit();
        cells.clear();
        for (unsigned i = 0; i < count; ++i) {
            short cell;
            Simulation::MessageStream::Read(in, cell);
            cells.emplace_back(cell);
        }
    }
}

// Linux XP2 RVA 0x2140eb0
InfluenceMap::InfluenceMap()
    : m_influence("m_influence", m_syncArchive),
      m_religiousInfluence("m_religiousInfluence", m_syncArchive) {}

// Linux XP2 RVA 0x2140fe0
InfluenceMap::~InfluenceMap() {
    Uninitialize();
}

// Linux XP2 RVA 0x2141060
void InfluenceMap::Uninitialize() {
    m_syncArchive.SetID(UINT32_MAX);
    m_influence.edit().clear();
    if (m_player) m_unitDiedHandle.Unsubscribe();
    deathEndpoint_.reset();
    if (auto storage = players_.lock(); storage && m_player && m_player->influence_map == this)
        m_player->influence_map = nullptr;
    players_.reset();
    m_player = nullptr;
    sites_ = nullptr;
    relations_ = nullptr;
    strength_ = nullptr;
    raids_ = nullptr;
    search_ = nullptr;
}

// Linux XP2 RVA 0x21410c0
void InfluenceMap::Initialize(GameCore::Player::Instance * player) {
    Uninitialize();
    m_syncArchive.SetID(Player::ComponentID{GameCore::PlayerTypes(player->GetID()), 0, Player::ComponentID::AI_INFLUENCEMAP}.GetBits());
    m_player = player;
    players_ = player->game->player_view.storage;
    if (player->game->map) map_ = player->game->map;
    player->influence_map = this;
    // Linux XP2 RVA 0x21425b0
    const auto destroyed = [this](const Unit::Instance*) {
        const int owner = m_player->GetID();
        const auto& game = *m_player->game;
        if (game.GetConfiguration(owner).IsHuman() && game.turn_state(owner).IsTurnActive())
            UpdateInfluenceMap();
    };
    m_unitDiedHandle = player->game->GetSignals().unit_destroyed.SubscribeHandle(destroyed, &deathEndpoint_);
}

void InfluenceMap::bindGeneration(Simulation::DistrictConstruction::World& sites,
                                  const Simulation::Movement::Relations& relations,
                                  const Simulation::CityRangeAttack::DistrictStrength* strength,
                                  const Simulation::CoastalRaid::Capture* raids,
                                  const Simulation::InfluenceSearch* search) {
    auto& grants = sites.terrain.builder.game.grants;
    if (!m_player || m_player->game != &grants.game || !grants.game.map ||
        (strength && &strength->units != &grants) ||
        (search && (search->pool.map != grants.game.map || &search->placement.map() != grants.game.map ||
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
    m_influence.edit().assign(count, 0);
    m_religiousInfluence.edit().assign(count, 0);
}

// Linux XP2 RVA 0x2141230
void InfluenceMap::UpdateInfluenceMap() {
    if (!sites_ || !m_player || !map_) throw std::logic_error("missing influence generation bindings");
    if (m_influence.m_value.empty() || m_religiousInfluence.m_value.empty()) Allocate();
    const auto count = map_->GetPlotCount();
    if (m_influence.m_value.size() != count || m_religiousInfluence.m_value.size() != count)
        throw std::logic_error("influence cells belong to a different map");
    auto& cells = m_influence.edit();
    std::ranges::fill(cells, 0);
    auto& religious = m_religiousInfluence.edit();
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
                if (!ours) {
                    // Linux XP2 RVA 0x21426b0
                    const auto addDanger = [this](const Map::IInstance::Plot* p) {
                        ++m_influence.edit()[p->GetIndex(*map_)];
                    };
                    map_->IterateRing(plot, 1, addDanger);
                }
                continue;
            }
            const auto attack = static_cast<short>(FixedPointT<8>::AsInt(district.Strength()));
            const int radius = district.GetAttackRange();
            if (ours) {
                // Linux XP2 RVA 0x21427f0
                const auto cover = [this, attack, center = work->GetLocation(*map_)](const Map::IInstance::Plot* p) {
                    if (p->GetLocation() == center) return;
                    const auto index = p->GetIndex(*map_);
                    const short value = m_influence.m_value.at(index);
                    if (value > 0) m_influence.edit()[index] = static_cast<short>(std::max(1, value - attack));
                };
                // Linux XP2 RVA 0x2141cf0
                auto copy = cover;
                // Linux XP2 RVA 0x21427c0
                Map::IInstance::Visitor visit(std::move(copy));
                map_->IterateNeighbors(plot, radius, std::move(visit));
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
        moving.ranged_combat, moving.bombard_combat, unit.health.ranged_modifier, unit.health.GetBombardStrengthModifier()};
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
        if (!fallout_ || !planner->placement_ || &planner->placement_->map() != map_ || &fallout_->map != map_)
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

InfluenceMap::InfluenceVector& InfluenceMap::bindMap(const Map::IInstance& map) {
    map_ = &map;
    return m_influence.m_value;
}

InfluenceMap::InfluenceVector& InfluenceMap::religiousCells() { return m_religiousInfluence.m_value; }

bool InfluenceMap::generatesFor(const Player::Instance& player) const { return sites_ && m_player == &player; }

} // namespace GameCore::AI

namespace Serialization {

// Linux XP2 RVA 0x2140e00
OStream& operator<<(OStream& stream, const GameCore::AI::InfluenceMap& map) {
    Simulation::MessageStream::Write(stream.bytes, 2u);
    map.writeLayers(stream.bytes);
    return stream;
}

// Linux XP2 RVA 0x2140e50
IStream& operator>>(IStream& stream, GameCore::AI::InfluenceMap& map) {
    unsigned version;
    Simulation::MessageStream::Read(stream.bytes, version);
    if (version != 2) throw std::invalid_argument("unsupported influence map version");
    map.readLayers(stream.bytes);
    return stream;
}

} // namespace Serialization
