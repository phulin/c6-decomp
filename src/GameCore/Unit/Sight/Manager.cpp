#include "Simulation/PlotYield/DistrictState.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Unit/Sight/Manager.hpp"
#include "GameCore/Game/Initialization.hpp"

#include "FixedPointT.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"

#include <algorithm>
#include <cstdlib>
#include <stdexcept>

namespace GameCore::Definition {

// Linux XP2 RVA 0x2c48130
Simulation::PlotYield::Index Terrain::GetSightModifier() const {
    return sight_modifier;
}

// Linux XP2 RVA 0x2c48140
Simulation::PlotYield::Index Terrain::GetSightThroughModifier() const {
    return sight_through_modifier;
}

// Linux XP2 RVA 0x2c48150
Simulation::PlotYield::Index Feature::GetSightThroughModifier() const {
    return sight_through_modifier;
}

} // namespace GameCore::Definition

namespace GameCore::Unit::Sight {

// Linux XP2 RVA 0x2c482c0
PlotEntry::PlotEntry(Simulation::UnitSight::Index index, Simulation::UnitSight::Id ring) : plot(index), distance(ring) {}

} // namespace GameCore::Unit::Sight

namespace GameCore::Unit {

// Linux XP2 RVA 0x2c2c0a0
void SightModifiers::Reset(Simulation::UnitSight::Unit& unit) {
    unit.sight = 0;
    unit.vision.see_hidden = -1;
}

// Linux XP2 RVA 0x20e1c00
Simulation::UnitSight::Id SightModifiers::GetSightRange(const Simulation::UnitSight::Unit& unit) {
    return unit.sight;
}

// Linux XP2 RVA 0x2c2c100
void SightModifiers::SetSightRange(Simulation::UnitSight::Unit& unit, Simulation::UnitSight::Id range) {
    unit.sight = range;
}

// Linux XP2 RVA 0x2c2c550
Simulation::UnitSight::Id SightModifiers::GetSeeHiddenType(const Simulation::UnitSight::Unit& unit) {
    return unit.GetSightModifiers().see_hidden;
}

// Linux XP2 RVA 0x2c2c560
void SightModifiers::SetSeeHiddenType(Simulation::UnitSight::Unit& unit, Simulation::UnitSight::Id type) {
    unit.vision.see_hidden = type;
}

// Linux XP2 RVA 0x20df400
Simulation::Initialization::Id Instance::GetSightRange() const {
    return SightModifiers::GetSightRange(*this);
}

// Linux XP2 RVA 0x2c48010
bool Instance::CanSeeThroughFeatures() const {
    return vision.through_features;
}

// Linux XP2 RVA 0x2c48020
bool Instance::CanSeeThroughTerrain() const {
    return vision.through_terrain;
}

// Linux XP2 RVA 0x2b35a80
const std::vector<GameCore::Unit::Sight::PlotEntry>& Instance::GetSightPlots() const {
    return vision.plots;
}

} // namespace GameCore::Unit

namespace GameCore::Unit::Sight {

// Linux XP2 RVA 0x2c459f0
Simulation::UnitSight::Index Manager::GetSightPlotBufferSize(Simulation::UnitSight::Id range) {
    if (range < 0) throw std::invalid_argument("negative sight buffer range");
    Simulation::UnitSight::Index count = 1;
    for (Simulation::UnitSight::Index ring = 1; ring <= static_cast<Simulation::UnitSight::Index>(range); ++ring) count += 6 * ring;
    return count;
}

// Linux XP2 RVA 0x2c46bb0
Simulation::UnitSight::Id Manager::GetSightDistanceModifier(Simulation::UnitSight::Id, Simulation::UnitSight::Id x, Simulation::UnitSight::Id y) const {
    const auto* plot = tiles.map.GetPlot(x, y);
    if (!plot) return 0;
    const auto& tile = tiles.plots.at(plot->index);
    const Simulation::UnitSight::Id height = tile.terrain == -1 ? 0 : tiles.defs.terrains.at(tile.terrain).GetSightModifier();
    return tile.district && tile.district->defensible ? 1 : height;
}

// Linux XP2 RVA 0x2c46c40
Simulation::UnitSight::Id Manager::GetSightThroughDistanceModifer(Simulation::UnitSight::Id x, Simulation::UnitSight::Id y, bool feature, bool terrain) const {
    const auto* plot = tiles.map.GetPlot(x, y);
    if (!plot) return 0;
    const auto& tile = tiles.plots.at(plot->index);
    Simulation::UnitSight::Index height = 0;
    if (terrain && tile.terrain != -1)
        height = tiles.defs.terrains.at(tile.terrain).GetSightThroughModifier();
    if (feature && tile.feature != -1)
        height += tiles.defs.features.at(tile.feature).GetSightThroughModifier();
    return static_cast<Simulation::UnitSight::Id>(height);
}

} // namespace GameCore::Unit::Sight

namespace Simulation::UnitSight {

namespace {

constexpr Id split = 0x1000000;

struct Inward {
    PlotCoord location;
    Id height = -1;
    bool divided = false;
};

// Odd rows are shifted by 1/2. Twice the absolute line equation is integral,
// so two values within the native Q8 tolerance (0.05) must be equal.
std::int64_t line_error(PlotCoord from, PlotCoord to, PlotCoord p) {
    const auto x = [](PlotCoord c) { return std::int64_t{2} * c.x + (c.y & 1); };
    return std::abs((to.y - from.y) * (x(p) - x(from)) - (x(to) - x(from)) * (p.y - from.y));
}

bool visible(const GameCore::Map::IInstance& map, PlotCoord origin, const GameCore::Map::IInstance::Plot& plot, Id direction, Id ring,
             Id range, Id eye, Id current, std::vector<Id>& heights) {
    constexpr Id inward[6][2] = {{1, 2}, {3, 2}, {3, 4}, {4, 5}, {5, 0}, {1, 0}};
    const auto previous = [&](Id dir) {
        const Id width = map.GetGridWidth(), height = map.GetGridHeight();
        const bool wx = map.IsWrapX(), wy = map.IsWrapY();
        const auto p = GameCore::Map::IInstance::GetAdjacentPlotCoord(plot.location, dir, width, height, wx, wy);
        Inward result{p};
        if (p.IsValid() && GameCore::Map::IInstance::GetPlotDistance(origin, p, width, height, wx, wy) == ring - 1) {
            const auto stored = heights[map.GetPlotIndex(p)];
            result.divided = stored >= split;
            result.height = result.divided ? stored - split : stored;
        }
        return result;
    };

    const auto a = previous(inward[direction][0]);
    const auto b = previous(inward[direction][1]);
    Id obstruction;
    bool divided = false;
    if (a.height != -1 && b.height != -1 && a.height != b.height && !a.divided && !b.divided) {
        const auto first = line_error(origin, plot.location, a.location);
        const auto second = line_error(origin, plot.location, b.location);
        if (first == second) {
            obstruction = std::min(a.height, b.height);
            divided = std::max(a.height, b.height) > current;
        } else {
            obstruction = first < second ? a.height : b.height;
        }
    } else if (!a.divided && a.height != -1) {
        obstruction = a.height;
    } else if (!b.divided && b.height != -1) {
        obstruction = b.height;
    } else {
        obstruction = a.height == -1 ? b.height : a.height;
        if (obstruction == -1) {
            heights[plot.index] = current;
            return false;
        }
    }
    heights[plot.index] = std::max(current, obstruction) + (divided ? split : 0);
    return current > obstruction || (ring <= range && eye >= obstruction);
}

// Both native walks advance in axial space, including steps outside the map.
// A point query stops on the first visible match and always includes terrain.
template<class Visit>
bool walk(const GameCore::Unit::Sight::Manager& manager, Id owner, Id range, PlotCoord origin, bool through_features,
          bool through_terrain, bool point_query, Visit visit) {
    const auto& map = manager.tiles.map;
    const Id eye = manager.GetSightDistanceModifier(owner, origin.x, origin.y);
    if (range < -1 || !map.IsPlot(origin)) return false;
    std::vector<Id> heights(map.GetPlotCount());
    if (visit(map.GetPlotIndex(origin), 0)) return true;

    constexpr PlotCoord delta[] = {{0, 1}, {1, 0}, {1, -1}, {0, -1}, {-1, 0}, {-1, 1}};
    Id q = 0, r = 0;
    for (Id ring = 1; ring <= range + 1; ++ring) {
        Id direction = 1;
        ++r;
        for (Id i = 0; i < 6 * ring; ++i) {
            if (i != 0) {
                if (Hexspace::Distance(q + delta[direction].x, r + delta[direction].y) > ring)
                    direction = (direction + 1) % 6;
                q += delta[direction].x;
                r += delta[direction].y;
            }
            const auto* plot = map.GetPlotFromDeltaWithRangeCheck(origin, q, r, range + 1);
            if (!plot) continue;
            const auto [x, y] = plot->location;
            const Id current = manager.GetSightThroughDistanceModifer(
                x, y, ring <= range && !through_features, point_query || (ring <= range && !through_terrain));
            if (visible(map, origin, *plot, direction, ring, range, eye, current, heights) &&
                visit(plot->index, ring)) return true;
        }
    }
    return false;
}

} // namespace

}

namespace GameCore::Unit::Sight {

// Linux XP2 RVA 0x2c45f70
void Manager::GetSightPlots(Simulation::UnitSight::Id owner, Simulation::UnitSight::Id range, Simulation::UnitSight::Id x, Simulation::UnitSight::Id y, bool through_features, bool through_terrain,
                            std::vector<PlotEntry>& out) const {
    out.clear();
    Simulation::UnitSight::walk(*this, owner, range, {x, y}, through_features, through_terrain, false, [&](Simulation::UnitSight::Id plot, Simulation::UnitSight::Id ring) {
        out.emplace_back(plot, ring);
        return false;
    });
}

// Linux XP2 RVA 0x2c46cf0
bool Manager::IsInSightPlots(Simulation::UnitSight::Id owner, Simulation::UnitSight::Id range, Simulation::UnitSight::Id x, Simulation::UnitSight::Id y, bool through_features, Simulation::UnitSight::Id target) const {
    return Simulation::UnitSight::walk(*this, owner, range, {x, y}, through_features, false, true,
                [target](Simulation::UnitSight::Id plot, Simulation::UnitSight::Id) { return plot == target; });
}

// Linux XP2 RVA 0x2c47fb0
bool Manager::MatchesPlot(Simulation::UnitSight::Index target, const PlotEntry& entry) {
    return entry.plot == target;
}

// Linux XP2 RVA 0x2c47940
bool Manager::CanSeePlot(const Simulation::UnitSight::Unit* unit, Simulation::UnitSight::Id owner, Simulation::UnitSight::Id range, Simulation::PlotCoord from, Simulation::PlotCoord to) const {
    const auto* target = tiles.map.GetPlot(to);
    if (!target) return false;
    if (unit && unit->operations.location == from && unit->GetSightRange() >= range) {
        return std::ranges::any_of(unit->GetSightPlots(), [&](const PlotEntry& entry) {
            return MatchesPlot(target->index, entry);
        });
    }
    return IsInSightPlots(unit ? unit->owner : owner, range, from.x, from.y,
                          unit && unit->CanSeeThroughFeatures(), target->index);
}

// Linux XP2 RVA 0x2c47a60
bool Manager::CanSeeDisplacedPlot(GameCore::PlayerTypes, const GameCore::Map::Plot::Instance* origin,
                                  const GameCore::Map::Plot::Instance* destination, int dX, int dY, bool, bool) {
    const auto* map = Context::Globals::GetMap();
    const auto& terrains = Definitions::GetTerrainDefinitions();
    if (!destination) return true;
    const auto from = origin->plot.GetLocation();
    const int distance = map->grid.GetPlotDistance(from, destination->plot.GetLocation());
    if (distance <= 1) return true;

    const auto height = [&](const GameCore::Map::Plot::Instance& plot) {
        return terrains.At(plot.tile().GetTerrainType())->GetSightModifier();
    };
    const int eye = height(*origin);
    const auto sample = [&](int x, int y) { return map->grid.GetPlotFromDelta(from, x, y); };
    const auto higher = [&](const GameCore::Map::IInstance::Plot& plot) {
        return height(map->View(plot.index)) > eye;
    };

    using Fixed = FixedPointT<8>;
    const Fixed stepX = Fixed(dX) / Fixed(distance);
    const Fixed stepY = Fixed(dY) / Fixed(distance);
    const auto halfStep = [](Fixed step) {
        const Fixed magnitude = step.Abs();
        const Fixed epsilon = Fixed::FromRaw(1);
        const Fixed half(0.5f);
        return magnitude > -(epsilon - half) && magnitude < epsilon + half;
    };
    const bool halfX = halfStep(stepX);
    const bool halfY = halfStep(stepY);
    Fixed x(0), y(0);
    for (int i = 1; i < distance; ++i) {
        x += stepX;
        y += stepY;
        const bool odd = (i & 1) != 0;
        if (odd && halfX && halfY) {
            // XP2 rejects a missing X candidate, but skips a missing Y candidate.
            const auto* first = sample((x + stepX).AsInt(), y.AsInt());
            if (!first) return false;
            if (!higher(*first)) continue;
            const auto* second = sample(x.AsInt(), (y + stepY).AsInt());
            if (second && higher(*second)) return false;
            continue;
        }

        const auto* plot = sample(x.AsInt(), y.AsInt());
        if (plot && !higher(*plot)) continue;
        if (!odd || (!halfX && !halfY)) return false;
        const auto* alternate = sample(halfX ? (x + stepX).AsInt() : x.AsInt(),
                                       halfY ? (y + stepY).AsInt() : y.AsInt());
        if (!alternate || higher(*alternate)) return false;
    }
    return true;
}

// Linux XP2 RVA 0x2c46af0
void Manager::PolulateSight(Simulation::UnitSight::Unit& unit, Simulation::PlotCoord origin) {
    const Simulation::UnitSight::Id range = GameCore::Unit::SightModifiers::GetSightRange(unit);
    if (range <= 0 || !unit.vision.plots.empty()) return;
    unit.vision.plots.reserve(GetSightPlotBufferSize(range));
    GetSightPlots(unit.owner, range, origin.x, origin.y, unit.CanSeeThroughFeatures(),
                  unit.CanSeeThroughTerrain(), unit.vision.plots);
}

// Linux XP2 RVA 0x2c45c40
void Manager::DoUpdateMap(Simulation::UnitSight::Unit& unit, Simulation::PlotCoord origin, std::span<const PlotEntry> plots, bool add) {
    const Simulation::UnitSight::Id range = GameCore::Unit::SightModifiers::GetSightRange(unit);
    const Simulation::UnitSight::Id hidden = GameCore::Unit::SightModifiers::GetSeeHiddenType(unit);
    const Simulation::UnitSight::Id owner = unit.owner;
    const Simulation::UnitSight::Id from = tiles.map.GetPlotIndex(origin);
    const auto& view = visibility.GetVisibility(owner);
    const auto& player = units.game.players.at(owner);
    const Simulation::UnitSight::Id domain = units.players.at(owner).movement.units.at(unit.id).domain;
    const GameCore::Player::ComponentID source{GameCore::PlayerTypes(owner), unit.id, GameCore::Player::ComponentID::UNIT};
    for (const auto& entry : plots) {
        const auto& tile = tiles.plots.at(entry.plot);
        const Simulation::UnitSight::Id matching_domain = tile.IsWater(tiles.defs) ? 0 : 2;
        const bool known = player.GetRevealedFeature(tile.feature);
        const bool revealed = view.IsRevealed(entry.plot);
        const auto result = visibility.ChangeVisibilityCount(owner, entry.plot, add ? 1 : -1,
            domain == matching_domain ? hidden : -1, true, entry.distance < 2, from, range, source);
        if (result != Simulation::Visibility::State::visible) continue;

        const auto feature = tiles.plots.at(entry.plot).feature;
        if (player.GetRevealedFeature(feature) && !known && !revealed &&
            units.types.at(unit.type).promotion_class == "PROMOTION_CLASS_RECON") {
            if (!experience) throw std::logic_error("missing recon unit experience");
            const Simulation::UnitSight::Id modifier = experience_modifier_q8 ? experience_modifier_q8(unit) : 256;
            const Simulation::UnitSight::Id base = static_cast<Simulation::UnitSight::Id>(static_cast<Simulation::UnitSight::Index>(reveal_wonder_xp) << 8);
            const Simulation::UnitSight::Id scaled = static_cast<Simulation::UnitSight::Id>((std::int64_t{modifier} * base) >> 8);
            experience(unit).ChangeExperience(scaled >> 8);
        }
        const auto& plot = *tiles.map.GetPlot(entry.plot);
        if (visibility_changed) visibility_changed(plot, owner, source, -1, !revealed);
        units.game.GetSignals().plot_revealed.Emit(&unit, &plot);
    }
}

// Linux XP2 RVA 0x2c45a30
void Manager::UpdateMap(Simulation::UnitSight::Unit& unit, Simulation::PlotCoord origin, bool add) {
    std::vector<PlotEntry> next;
    const Simulation::UnitSight::Id range = add ? GameCore::Unit::SightModifiers::GetSightRange(unit) : 0;
    if (range > 0) {
        next.reserve(GetSightPlotBufferSize(range));
        GetSightPlots(unit.owner, range, origin.x, origin.y, unit.CanSeeThroughFeatures(),
                      unit.CanSeeThroughTerrain(), next);
        DoUpdateMap(unit, origin, next, true);
    }
    auto& cached = unit.vision.plots;
    if (!cached.empty()) {
        const auto previous = tiles.map.GetPlotXY(cached.front().plot);
        DoUpdateMap(unit, previous, cached, false);
        cached.clear();
    }
    if (!next.empty()) {
        cached.reserve(GetSightPlotBufferSize(range));
        cached.insert(cached.end(), next.begin(), next.end());
    }
}

// Linux XP2 RVA 0x2c28e50
void Manager::ChangeSightRange(Simulation::UnitSight::Unit& unit, Simulation::UnitSight::Id delta) {
    if (!delta) return;
    const Simulation::UnitSight::Id range = static_cast<Simulation::UnitSight::Id>(static_cast<Simulation::UnitSight::Index>(GameCore::Unit::SightModifiers::GetSightRange(unit)) + delta);
    if (range < 0) return;
    const bool placed = unit.operations.location.IsValid();
    GameCore::Unit::SightModifiers::SetSightRange(unit, range);
    if (placed) UpdateMap(unit, unit.operations.location, true);
}

// Linux XP2 RVA 0x2c28ed0
void Manager::SetSeeHiddenType(Simulation::UnitSight::Unit& unit, Simulation::UnitSight::Id type) {
    if (GameCore::Unit::SightModifiers::GetSeeHiddenType(unit) == type) return;
    const bool placed = unit.operations.location.IsValid();
    GameCore::Unit::SightModifiers::SetSeeHiddenType(unit, type);
    if (placed) UpdateMap(unit, unit.operations.location, true);
}

// Linux XP2 RVA 0x2c28f40
void Manager::SetCanSeeThroughFeatures(Simulation::UnitSight::Unit& unit, bool value) {
    if (unit.CanSeeThroughFeatures() == value) return;
    const bool placed = unit.operations.location.IsValid();
    unit.vision.through_features = value;
    if (placed) UpdateMap(unit, unit.operations.location, true);
}

// Linux XP2 RVA 0x2c28fb0
void Manager::SetCanSeeThroughTerrain(Simulation::UnitSight::Unit& unit, bool value) {
    if (unit.CanSeeThroughTerrain() == value) return;
    const bool placed = unit.operations.location.IsValid();
    unit.vision.through_terrain = value;
    if (placed) UpdateMap(unit, unit.operations.location, true);
}

// Linux XP2 RVA 0x2c38670
PlotEntry::PlotEntry() = default;

// XP2 pending 0x2c45990
AutoVariableString PlotEntry::toString() const {
    /* XP2 assembly
    0x2c45990: push   r14
    0x2c45992: push   rbx
    0x2c45993: push   rax
    0x2c45994: mov    r14,rsi
    0x2c45997: mov    rbx,rdi
    0x2c4599a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2c4599f: mov    esi,0x40
    0x2c459a4: mov    rdi,rbx
    0x2c459a7: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2c459ac: mov    edx,DWORD PTR [r14]
    0x2c459af: mov    ecx,DWORD PTR [r14+0x4]
    0x2c459b3: lea    rsi,[rip+0x32dcd2]        # 2f7368c <typeinfo name for GameCore::Unit::RockBand::GetActivationPlots(Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >&, int) const::$_0+0x25c>
    0x2c459ba: xor    eax,eax
    0x2c459bc: mov    rdi,rbx
    0x2c459bf: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2c459c4: mov    rax,rbx
    0x2c459c7: add    rsp,0x8
    0x2c459cb: pop    rbx
    0x2c459cc: pop    r14
    0x2c459ce: ret
    0x2c459cf: mov    r14,rax
    0x2c459d2: mov    rdi,rbx
    0x2c459d5: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2c459da: mov    rdi,r14
    0x2c459dd: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2c45990);
}

} // namespace GameCore::Unit::Sight

namespace GameCore::Unit {

// XP2 pending 0x2c2cb60
AutoVariableString SightModifiers::toString() const {
    /* XP2 assembly
    0x2c2cb60: push   r14
    0x2c2cb62: push   rbx
    0x2c2cb63: push   rax
    0x2c2cb64: mov    r14,rsi
    0x2c2cb67: mov    rbx,rdi
    0x2c2cb6a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2c2cb6f: mov    esi,0x40
    0x2c2cb74: mov    rdi,rbx
    0x2c2cb77: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2c2cb7c: mov    edx,DWORD PTR [r14]
    0x2c2cb7f: mov    ecx,DWORD PTR [r14+0x4]
    0x2c2cb83: lea    rsi,[rip+0x345d6e]        # 2f728f8 <typeinfo name for GameCore::Unit::Instance+0xb08>
    0x2c2cb8a: xor    eax,eax
    0x2c2cb8c: mov    rdi,rbx
    0x2c2cb8f: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2c2cb94: mov    rax,rbx
    0x2c2cb97: add    rsp,0x8
    0x2c2cb9b: pop    rbx
    0x2c2cb9c: pop    r14
    0x2c2cb9e: ret
    0x2c2cb9f: mov    r14,rax
    0x2c2cba2: mov    rdi,rbx
    0x2c2cba5: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2c2cbaa: mov    rdi,r14
    0x2c2cbad: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2c2cb60);
}

} // namespace GameCore::Unit
