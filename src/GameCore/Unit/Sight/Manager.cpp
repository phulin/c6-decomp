#include "GameCore/Unit/Sight/Manager.hpp"

#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Map/Plot/Yields.hpp"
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
    const GameCore::Player::ComponentID source{static_cast<std::int16_t>(owner), 1, unit.id};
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

// XP2 pending 0x2c47a60
bool Manager::CanSeeDisplacedPlot(GameCore::PlayerTypes ePlayer, const GameCore::Map::Plot::Instance * origin, const GameCore::Map::Plot::Instance * destination, int dX, int dY, bool firstPlot, bool outerRing) {
    /* XP2 assembly
    0x2c47a60: push   rbp
    0x2c47a61: push   r15
    0x2c47a63: push   r14
    0x2c47a65: push   r13
    0x2c47a67: push   r12
    0x2c47a69: push   rbx
    0x2c47a6a: sub    rsp,0xb8
    0x2c47a71: mov    r15d,r8d
    0x2c47a74: mov    r13d,ecx
    0x2c47a77: mov    rbx,rdx
    0x2c47a7a: mov    rbp,rsi
    0x2c47a7d: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2c47a82: mov    r12,rax
    0x2c47a85: call   1f96d00 <GameCore::Definitions::GetTerrainDefinitions()@plt>
    0x2c47a8a: mov    QWORD PTR [rsp+0x30],rax
    0x2c47a8f: mov    r14b,0x1
    0x2c47a92: test   rbx,rbx
    0x2c47a95: je     2c47f90
    0x2c47a9b: mov    DWORD PTR [rsp+0x14],r13d
    0x2c47aa0: mov    DWORD PTR [rsp+0x2c],r15d
    0x2c47aa5: lea    r13,[rsp+0x70]
    0x2c47aaa: mov    rdi,r13
    0x2c47aad: mov    rsi,rbp
    0x2c47ab0: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2c47ab5: mov    r15,rbp
    0x2c47ab8: mov    rbp,r12
    0x2c47abb: lea    r12,[rsp+0x50]
    0x2c47ac0: mov    rdi,r12
    0x2c47ac3: mov    rsi,rbx
    0x2c47ac6: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2c47acb: mov    rdi,rbp
    0x2c47ace: mov    rsi,r13
    0x2c47ad1: mov    rdx,r12
    0x2c47ad4: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x2c47ad9: mov    ebx,eax
    0x2c47adb: lea    rdi,[rsp+0x70]
    0x2c47ae0: mov    esi,ebx
    0x2c47ae2: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2c47ae7: cmp    ebx,0x1
    0x2c47aea: jle    2c47f90
    0x2c47af0: mov    DWORD PTR [rsp+0x6c],ebx
    0x2c47af4: mov    QWORD PTR [rsp+0x40],rbp
    0x2c47af9: mov    r12,r15
    0x2c47afc: mov    rdi,r12
    0x2c47aff: call   1f21ed0 <GameCore::Map::Plot::Instance::GetTerrainType() const@plt>
    0x2c47b04: mov    rdi,QWORD PTR [rsp+0x30]
    0x2c47b09: mov    esi,eax
    0x2c47b0b: call   1e2bcd0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::At(unsigned int) const@plt>
    0x2c47b10: mov    rdi,rax
    0x2c47b13: call   1e08560 <GameCore::Definition::Terrain::GetSightModifier() const@plt>
    0x2c47b18: mov    DWORD PTR [rsp+0x1c],eax
    0x2c47b1c: lea    rbx,[rsp+0x98]
    0x2c47b24: mov    rdi,rbx
    0x2c47b27: mov    esi,DWORD PTR [rsp+0x14]
    0x2c47b2b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2c47b30: lea    r15,[rsp+0x50]
    0x2c47b35: lea    r13,[rsp+0x70]
    0x2c47b3a: mov    rdi,r15
    0x2c47b3d: mov    rsi,rbx
    0x2c47b40: mov    rdx,r13
    0x2c47b43: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x2c47b48: lea    rbx,[rsp+0x90]
    0x2c47b50: mov    rdi,rbx
    0x2c47b53: mov    esi,DWORD PTR [rsp+0x2c]
    0x2c47b57: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2c47b5c: lea    rbp,[rsp+0x28]
    0x2c47b61: mov    rdi,rbp
    0x2c47b64: mov    rsi,rbx
    0x2c47b67: mov    rdx,r13
    0x2c47b6a: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x2c47b6f: lea    r14,[rsp+0x60]
    0x2c47b74: mov    rdi,r14
    0x2c47b77: mov    rsi,r15
    0x2c47b7a: call   1e461b0 <FixedPointT<8u>::Abs() const@plt>
    0x2c47b7f: lea    rdi,[rsp+0x38]
    0x2c47b84: mov    rsi,rbp
    0x2c47b87: call   1e461b0 <FixedPointT<8u>::Abs() const@plt>
    0x2c47b8c: lea    rbp,[rsp+0x20]
    0x2c47b91: mov    rdi,rbp
    0x2c47b94: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x2c47b99: mov    esi,0x1
    0x2c47b9e: mov    rdi,rbp
    0x2c47ba1: call   1ed8ed0 <FixedPointT<8u>::SetRaw(int)@plt>
    0x2c47ba6: lea    r15,[rsp+0x10]
    0x2c47bab: movss  xmm0,DWORD PTR [rip+0x1b47a1]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x2c47bb3: mov    rdi,r15
    0x2c47bb6: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x2c47bbb: lea    rbx,[rsp+0x88]
    0x2c47bc3: mov    rdi,rbx
    0x2c47bc6: mov    rsi,rbp
    0x2c47bc9: mov    rdx,r15
    0x2c47bcc: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x2c47bd1: lea    rbp,[rsp+0x18]
    0x2c47bd6: mov    rdi,rbp
    0x2c47bd9: mov    rsi,rbx
    0x2c47bdc: call   1e27920 <FixedPointT<8u>::operator-() const@plt>
    0x2c47be1: mov    rdi,r14
    0x2c47be4: mov    rsi,rbp
    0x2c47be7: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x2c47bec: test   al,al
    0x2c47bee: je     2c47c2d
    0x2c47bf0: lea    rbx,[rsp+0x58]
    0x2c47bf5: movss  xmm0,DWORD PTR [rip+0x1b4757]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x2c47bfd: mov    rdi,rbx
    0x2c47c00: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x2c47c05: lea    rbp,[rsp+0x8]
    0x2c47c0a: lea    rsi,[rsp+0x20]
    0x2c47c0f: mov    rdi,rbp
    0x2c47c12: mov    rdx,rbx
    0x2c47c15: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x2c47c1a: lea    rdi,[rsp+0x60]
    0x2c47c1f: mov    rsi,rbp
    0x2c47c22: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x2c47c27: mov    DWORD PTR [rsp+0x14],eax
    0x2c47c2b: jmp    2c47c35
    0x2c47c2d: mov    DWORD PTR [rsp+0x14],0x0
    0x2c47c35: lea    rbx,[rsp+0x10]
    0x2c47c3a: movss  xmm0,DWORD PTR [rip+0x1b4712]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x2c47c42: mov    rdi,rbx
    0x2c47c45: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x2c47c4a: lea    rbp,[rsp+0x80]
    0x2c47c52: lea    rsi,[rsp+0x20]
    0x2c47c57: mov    rdi,rbp
    0x2c47c5a: mov    rdx,rbx
    0x2c47c5d: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x2c47c62: lea    rbx,[rsp+0x18]
    0x2c47c67: mov    rdi,rbx
    0x2c47c6a: mov    rsi,rbp
    0x2c47c6d: call   1e27920 <FixedPointT<8u>::operator-() const@plt>
    0x2c47c72: lea    rdi,[rsp+0x38]
    0x2c47c77: mov    rsi,rbx
    0x2c47c7a: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x2c47c7f: test   al,al
    0x2c47c81: mov    QWORD PTR [rsp+0x48],r12
    0x2c47c86: je     2c47cc3
    0x2c47c88: lea    rbx,[rsp+0x58]
    0x2c47c8d: movss  xmm0,DWORD PTR [rip+0x1b46bf]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x2c47c95: mov    rdi,rbx
    0x2c47c98: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x2c47c9d: lea    rbp,[rsp+0x8]
    0x2c47ca2: lea    rsi,[rsp+0x20]
    0x2c47ca7: mov    rdi,rbp
    0x2c47caa: mov    rdx,rbx
    0x2c47cad: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x2c47cb2: lea    rdi,[rsp+0x38]
    0x2c47cb7: mov    rsi,rbp
    0x2c47cba: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x2c47cbf: mov    ebp,eax
    0x2c47cc1: jmp    2c47cc5
    0x2c47cc3: xor    ebp,ebp
    0x2c47cc5: lea    rbx,[rsp+0x18]
    0x2c47cca: xor    esi,esi
    0x2c47ccc: mov    rdi,rbx
    0x2c47ccf: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2c47cd4: lea    rdi,[rsp+0x10]
    0x2c47cd9: xor    esi,esi
    0x2c47cdb: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2c47ce0: mov    eax,DWORD PTR [rsp+0x14]
    0x2c47ce4: mov    DWORD PTR [rsp+0x68],ebp
    0x2c47ce8: and    al,bpl
    0x2c47ceb: xor    al,0x1
    0x2c47ced: mov    BYTE PTR [rsp+0x2c],al
    0x2c47cf1: mov    r12d,0x1
    0x2c47cf7: lea    r13,[rsp+0x50]
    0x2c47cfc: nop    DWORD PTR [rax+0x0]
    0x2c47d00: mov    rdi,rbx
    0x2c47d03: mov    rsi,r13
    0x2c47d06: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2c47d0b: lea    rbp,[rsp+0x10]
    0x2c47d10: mov    rdi,rbp
    0x2c47d13: lea    rsi,[rsp+0x28]
    0x2c47d18: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2c47d1d: mov    rdi,rbx
    0x2c47d20: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2c47d25: mov    r14d,eax
    0x2c47d28: mov    rdi,rbp
    0x2c47d2b: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2c47d30: mov    ebp,eax
    0x2c47d32: test   r12b,0x1
    0x2c47d36: sete   al
    0x2c47d39: or     al,BYTE PTR [rsp+0x2c]
    0x2c47d3d: je     2c47e10
    0x2c47d43: lea    rbx,[rsp+0xa8]
    0x2c47d4b: mov    rdi,rbx
    0x2c47d4e: mov    rsi,QWORD PTR [rsp+0x48]
    0x2c47d53: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2c47d58: mov    rdi,QWORD PTR [rsp+0x40]
    0x2c47d5d: mov    rsi,rbx
    0x2c47d60: mov    edx,r14d
    0x2c47d63: mov    ecx,ebp
    0x2c47d65: call   1e32ec0 <GameCore::Map::IInstance::GetPlotFromDelta(GameCore::PlotCoord, int, int) const@plt>
    0x2c47d6a: test   rax,rax
    0x2c47d6d: je     2c47f00
    0x2c47d73: mov    rdi,rax
    0x2c47d76: call   1f21ed0 <GameCore::Map::Plot::Instance::GetTerrainType() const@plt>
    0x2c47d7b: mov    rdi,QWORD PTR [rsp+0x30]
    0x2c47d80: mov    esi,eax
    0x2c47d82: call   1e2bcd0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::At(unsigned int) const@plt>
    0x2c47d87: mov    rdi,rax
    0x2c47d8a: call   1e08560 <GameCore::Definition::Terrain::GetSightModifier() const@plt>
    0x2c47d8f: cmp    DWORD PTR [rsp+0x1c],eax
    0x2c47d93: setl   r13b
    0x2c47d97: test   r12b,0x1
    0x2c47d9b: je     2c47f6a
    0x2c47da1: test   r13b,r13b
    0x2c47da4: je     2c47f6a
    0x2c47daa: mov    r13b,0x1
    0x2c47dad: cmp    BYTE PTR [rsp+0x14],0x0
    0x2c47db2: je     2c47dd9
    0x2c47db4: lea    rbx,[rsp+0x8]
    0x2c47db9: mov    rdi,rbx
    0x2c47dbc: lea    rsi,[rsp+0x18]
    0x2c47dc1: lea    rdx,[rsp+0x50]
    0x2c47dc6: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x2c47dcb: mov    rdi,rbx
    0x2c47dce: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2c47dd3: mov    r14d,eax
    0x2c47dd6: xor    r13d,r13d
    0x2c47dd9: cmp    BYTE PTR [rsp+0x68],0x0
    0x2c47dde: je     2c47f0f
    0x2c47de4: lea    rbx,[rsp+0x8]
    0x2c47de9: mov    rdi,rbx
    0x2c47dec: lea    rsi,[rsp+0x10]
    0x2c47df1: lea    rdx,[rsp+0x28]
    0x2c47df6: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x2c47dfb: mov    rdi,rbx
    0x2c47dfe: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2c47e03: mov    ebp,eax
    0x2c47e05: xor    r13d,r13d
    0x2c47e08: jmp    2c47f14
    0x2c47e0d: nop    DWORD PTR [rax]
    0x2c47e10: lea    r15,[rsp+0x78]
    0x2c47e15: mov    rdi,r15
    0x2c47e18: mov    rsi,QWORD PTR [rsp+0x48]
    0x2c47e1d: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2c47e22: mov    r15d,ebp
    0x2c47e25: lea    rbp,[rsp+0x8]
    0x2c47e2a: mov    rdi,rbp
    0x2c47e2d: mov    rsi,rbx
    0x2c47e30: mov    rdx,r13
    0x2c47e33: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x2c47e38: mov    rdi,rbp
    0x2c47e3b: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2c47e40: mov    rdi,QWORD PTR [rsp+0x40]
    0x2c47e45: lea    rsi,[rsp+0x78]
    0x2c47e4a: mov    edx,eax
    0x2c47e4c: mov    ecx,r15d
    0x2c47e4f: call   1e32ec0 <GameCore::Map::IInstance::GetPlotFromDelta(GameCore::PlotCoord, int, int) const@plt>
    0x2c47e54: test   rax,rax
    0x2c47e57: je     2c47f8d
    0x2c47e5d: mov    rdi,rax
    0x2c47e60: call   1f21ed0 <GameCore::Map::Plot::Instance::GetTerrainType() const@plt>
    0x2c47e65: mov    rdi,QWORD PTR [rsp+0x30]
    0x2c47e6a: mov    esi,eax
    0x2c47e6c: call   1e2bcd0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::At(unsigned int) const@plt>
    0x2c47e71: mov    rdi,rax
    0x2c47e74: call   1e08560 <GameCore::Definition::Terrain::GetSightModifier() const@plt>
    0x2c47e79: cmp    DWORD PTR [rsp+0x1c],eax
    0x2c47e7d: jge    2c47f6f
    0x2c47e83: lea    rbp,[rsp+0xb0]
    0x2c47e8b: mov    rdi,rbp
    0x2c47e8e: mov    rsi,QWORD PTR [rsp+0x48]
    0x2c47e93: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2c47e98: lea    rbx,[rsp+0x8]
    0x2c47e9d: mov    rdi,rbx
    0x2c47ea0: lea    rsi,[rsp+0x10]
    0x2c47ea5: lea    rdx,[rsp+0x28]
    0x2c47eaa: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x2c47eaf: mov    rdi,rbx
    0x2c47eb2: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2c47eb7: mov    rdi,QWORD PTR [rsp+0x40]
    0x2c47ebc: mov    rsi,rbp
    0x2c47ebf: mov    edx,r14d
    0x2c47ec2: mov    ecx,eax
    0x2c47ec4: call   1e32ec0 <GameCore::Map::IInstance::GetPlotFromDelta(GameCore::PlotCoord, int, int) const@plt>
    0x2c47ec9: test   rax,rax
    0x2c47ecc: je     2c47f6f
    0x2c47ed2: mov    rdi,rax
    0x2c47ed5: call   1f21ed0 <GameCore::Map::Plot::Instance::GetTerrainType() const@plt>
    0x2c47eda: mov    rdi,QWORD PTR [rsp+0x30]
    0x2c47edf: mov    esi,eax
    0x2c47ee1: call   1e2bcd0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::At(unsigned int) const@plt>
    0x2c47ee6: mov    rdi,rax
    0x2c47ee9: call   1e08560 <GameCore::Definition::Terrain::GetSightModifier() const@plt>
    0x2c47eee: cmp    DWORD PTR [rsp+0x1c],eax
    0x2c47ef2: setl   r13b
    0x2c47ef6: test   r13b,r13b
    0x2c47ef9: je     2c47f6f
    0x2c47efb: jmp    2c47f8d
    0x2c47f00: mov    r13b,0x1
    0x2c47f03: test   r12b,0x1
    0x2c47f07: jne    2c47da1
    0x2c47f0d: jmp    2c47f6a
    0x2c47f0f: test   r13b,r13b
    0x2c47f12: jne    2c47f6a
    0x2c47f14: lea    rbx,[rsp+0xa0]
    0x2c47f1c: mov    rdi,rbx
    0x2c47f1f: mov    rsi,QWORD PTR [rsp+0x48]
    0x2c47f24: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2c47f29: mov    rdi,QWORD PTR [rsp+0x40]
    0x2c47f2e: mov    rsi,rbx
    0x2c47f31: mov    edx,r14d
    0x2c47f34: mov    ecx,ebp
    0x2c47f36: call   1e32ec0 <GameCore::Map::IInstance::GetPlotFromDelta(GameCore::PlotCoord, int, int) const@plt>
    0x2c47f3b: test   rax,rax
    0x2c47f3e: je     2c47f8d
    0x2c47f40: mov    rdi,rax
    0x2c47f43: call   1f21ed0 <GameCore::Map::Plot::Instance::GetTerrainType() const@plt>
    0x2c47f48: mov    rdi,QWORD PTR [rsp+0x30]
    0x2c47f4d: mov    esi,eax
    0x2c47f4f: call   1e2bcd0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::At(unsigned int) const@plt>
    0x2c47f54: mov    rdi,rax
    0x2c47f57: call   1e08560 <GameCore::Definition::Terrain::GetSightModifier() const@plt>
    0x2c47f5c: mov    cl,0x1
    0x2c47f5e: cmp    DWORD PTR [rsp+0x1c],eax
    0x2c47f62: jl     2c47f67
    0x2c47f64: mov    ecx,r13d
    0x2c47f67: mov    r13d,ecx
    0x2c47f6a: test   r13b,r13b
    0x2c47f6d: jne    2c47f8d
    0x2c47f6f: add    r12d,0x1
    0x2c47f73: cmp    r12d,DWORD PTR [rsp+0x6c]
    0x2c47f78: lea    r13,[rsp+0x50]
    0x2c47f7d: lea    rbx,[rsp+0x18]
    0x2c47f82: jl     2c47d00
    0x2c47f88: mov    r14b,0x1
    0x2c47f8b: jmp    2c47f90
    0x2c47f8d: xor    r14d,r14d
    0x2c47f90: mov    eax,r14d
    0x2c47f93: add    rsp,0xb8
    0x2c47f9a: pop    rbx
    0x2c47f9b: pop    r12
    0x2c47f9d: pop    r13
    0x2c47f9f: pop    r14
    0x2c47fa1: pop    r15
    0x2c47fa3: pop    rbp
    0x2c47fa4: ret
    */
    ::xp2::unimplemented(0x2c47a60);
}

// XP2 pending 0x2c38670
void PlotEntry::Construct() {
    /* XP2 assembly
    0x2c38670: ret
    */
    ::xp2::unimplemented(0x2c38670);
}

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
