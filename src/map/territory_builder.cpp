#include "c6/map_instance.hpp"
#include "c6/player_events.hpp"
#include "c6/stats.hpp"
#include "../map_generation_sort.hpp"

#include <algorithm>
#include <stdexcept>

namespace c6::map {

using terrain::Territories;
using terrain::Territory;
using terrain::TerrainClass;

// Linux XP2 RVA 0x2d1a2a0
const TerritoryBuilder& TerritoryBuilder::Get(const Instance* map) { return map->territory_builder; }

// Linux XP2 RVA 0x2d1a2c0
const TerritoryBuilder& TerritoryBuilder::Get(const Instance& map) { return map.territory_builder; }

// Linux XP2 RVA 0x2d1a300
TerritoryBuilder& TerritoryBuilder::Edit(Instance* map) { return map->territory_builder; }

// Linux XP2 RVA 0x2d1a320
TerritoryBuilder& TerritoryBuilder::Edit(Instance& map) { return map.territory_builder; }

// Linux XP2 RVA 0x2d1bf00
const Instance& TerritoryBuilder::GetParent() const { return *parent; }

// Linux XP2 RVA 0x2d1bf30
Instance& TerritoryBuilder::EditParent() { return *parent; }

// Linux XP2 RVA 0x2d1a430
TerritoryBuilder::TerritoryBuilder(Instance& map) : parent(&map) {}

// Linux XP2 RVA 0x2d1a480
TerritoryBuilder::~TerritoryBuilder() {
    finder.reset();
    Uninitialize();
}

// Linux XP2 RVA 0x2d1a4e0
void TerritoryBuilder::Initialize(Instance& map) {
    parent = &map;
    const auto& grid = GetParent().grid;
    if (!grid.GetPlotCount()) return;
    movement::Grid dimensions{grid.GetGridWidth(), grid.GetGridHeight(), grid.IsWrapX(), grid.IsWrapY()};
    if (finder && (finder->GetWidth() != dimensions.width || finder->GetHeight() != dimensions.height))
        finder.reset();
    if (finder) {
        finder->SetWrap(dimensions.wrap_x, dimensions.wrap_y);
        finder->ForceReset();
    } else {
        finder = std::make_unique<movement::TwoLayer>(dimensions, movement::TwoLayer::Execution{}, this);
    }
    Uninitialize();
    if (map.game.signals)
        unsubscribe = map.game.GetSignals().map_generation_complete.Subscribe(
            [this](Hash source) { OnMapGenerationComplete(source); });
}

// Linux XP2 RVA 0x2d1a8f0
void TerritoryBuilder::Uninitialize() {
    if (unsubscribe) unsubscribe();
    unsubscribe = {};
}

// Linux XP2 RVA 0x2d1a900
void TerritoryBuilder::Reset() {}

// Linux XP2 RVA 0x2d1a8b0
void TerritoryBuilder::OnMapGenerationComplete(Hash source) {
    if (source != 0x19a71e52 && source != 0x1386bf43) return;
    if (Territories::Edit(EditParent()).GetCount() == 0) Recalculate();
}

// Linux XP2 RVA 0x2d1a730
bool TerritoryBuilder::PathDest(PlotCoord to) const {
    return finder->GetDestX() == to.x && finder->GetDestY() == to.y;
}

// Linux XP2 RVA 0x2d1a770
bool TerritoryBuilder::TerritoryValid(movement::PathNode* from, movement::PathNode& to) {
    const auto& map = GetParent();
    if (Territories::Get(map).GetAtPlot(to.location())) return false;
    if (!from) return true;
    const auto type = [&](PlotCoord p) {
        return map.View(map.grid.GetPlotIndex(p)).GetTerrainClassType(map.terrain_classes);
    };
    const auto previous = type(from->location());
    return previous == type(to.location());
}

// Linux XP2 RVA 0x2d1a830
bool TerritoryBuilder::JoinTerritory(movement::PathNode& node, Id event) {
    if (event == 3) AddPlotToTerritory(Territories::Edit(EditParent()), *current, node.location());
    return true;
}

// Linux XP2 RVA 0x2d1b300
void TerritoryBuilder::AddPlotToTerritory(Territories& sites, Territory& t, PlotCoord p) const {
    if (sites.GetAtPlot(p)) return;
    sites.SetAtPlot(p, t);
    t.ChangePlotCount(1);
    t.ChangeCentroid(p);
    const auto i = parent->grid.GetPlotIndex(p);
    const auto view = parent->View(i);
    const auto& rules = parent->build.yields;
    const auto& plot = rules.plots.at(i);
    if (parent->build.game.IsCoastalLand(view.plot, -1)) {
        t.ChangeCoastalPlotCount(1);
        if (plot.IsHills(rules.defs) || stats::IsMountain(plot))
            t.ChangeCoastalHillMountainCount(1);
    }
    if (view.IsNEOfRiver() || view.IsWOfRiver() || view.IsNWOfRiver())
        t.ChangeRiverEdgeCount(1);
    if (plot.IsNaturalWonder(rules.defs)) {
        const auto* layout = view.GetFeatureLayout();
        if (!layout || GetLowestPlotIndex(*layout) == i) {
            t.ChangeNaturalWonderCount(1);
            t.ChangeFeatureCount(plot.feature, 1);
        }
    } else if (plot.feature != -1) {
        t.ChangeFeatureCount(plot.feature, 1);
    }
    auto bounds = t.GetBoundaries();
    bounds.north = std::max(bounds.north, p.y);
    bounds.south = std::min(bounds.south, p.y);
    bounds.east = std::max(bounds.east, p.x);
    bounds.west = std::min(bounds.west, p.x);
    t.SetBoundaries(bounds);
}

// Linux XP2 RVA 0x2d1abc0
void TerritoryBuilder::BuildBodiesOfWater() {
    auto& map = EditParent();
    const auto& rules = map.build.yields;
    std::vector<Id> water(map.grid.GetPlotCount(), -1);
    for (Id i = 0; i < Id(water.size()); ++i) {
        if (!rules.plots.at(i).IsWater(rules.defs)) continue;
        const auto* mass = map.landmasses.Get(map.build.game.plots.at(i).landmass);
        if (!mass) throw std::logic_error("water plot requires a landmass");
        water[i] = mass->GetID();
    }

    const auto build = [&](Id id, bool lake) {
        auto& sites = Territories::Edit(parent);
        auto* t = sites.Add();
        t->Initialize(t->GetID(), TerrainClass::water, rules.defs);
        if (lake) t->SetIsLake(true);
        else t->SetIsSea(true);
        for (Id i = 0; i < Id(water.size()); ++i)
            if (water[i] == id) AddPlotToTerritory(sites, *t, map.grid.GetPlotXY(i));
    };
    struct WaterRegion { Id id, plots; };
    std::vector<WaterRegion> seas;
    for (const auto& mass : map.GetLandmasses().GetLandmasses().entries) {
        if (!mass || !mass->IsWater()) continue;
        if (map.terrain.land.LandmassIsLake(true, mass->GetPlotCount())) build(mass->GetID(), true);
        else seas.push_back({mass->GetID(), mass->GetPlotCount()});
    }
    map_generation::sort_map_rows(seas, [](const WaterRegion& a, const WaterRegion& b) {
        return a.plots > b.plots;
    });
    for (auto region : seas) {
        if (!subdivide) throw std::logic_error("ocean subdivision requires an OceanSplitter binding");
        if (!subdivide(*this, region.id)) build(region.id, false);
    }
}

// Linux XP2 RVA 0x2d1a910
void TerritoryBuilder::Recalculate() {
    Territories::Edit(EditParent()).Reset();
    Calculate();
}

// Linux XP2 RVA 0x2d1a940
void TerritoryBuilder::Calculate() {
    BuildBodiesOfWater();
    const auto count = Id(parent->grid.GetPlotCount());
    auto delegates = movement::BindCallbacks(*this);
    finder->SetValidDelegate(std::move(delegates.valid));
    finder->SetNotifyListDelegate(std::move(delegates.notify_list));
    auto& sites = Territories::Edit(EditParent());
    for (Id i = 0; i < count; ++i) {
        const auto* p = parent->grid.GetPlot(i);
        if (!p) continue;
        auto* t = sites.EditAtPlot(i);
        if (!t) {
            t = sites.Add();
            const auto type = parent->View(i).GetTerrainClassType(parent->terrain_classes);
            t->Initialize(t->GetID(), TerrainClass(type), parent->build.yields.defs);
            // Already assigned when the seed closes, so it contributes no counts.
            sites.SetAtPlot(i, *t);
            current = t;
            finder->GenerateInstancePath(nullptr, p->location, {-1, -1}, 0, false);
            terrain::TerritoryBoundaries bounds;
            bounds.east = bounds.west = p->GetX();
            bounds.north = bounds.south = p->GetY();
            t->SetBoundaries(bounds);
        } else {
            auto bounds = t->GetBoundaries();
            if (p->GetX() < bounds.west) bounds.west = p->GetX();
            else if (p->GetX() > bounds.east) bounds.east = p->GetX();
            else if (p->GetY() < bounds.south) bounds.south = p->GetY();
            else if (p->GetY() > bounds.north) bounds.north = p->GetY();
            t->SetBoundaries(bounds);
        }
    }
}

} // namespace c6::map

#if 0 // XP2 scaffold
// GameCore::Map::Territory::Builder
// XP2 pending 0x2d1a280
const GameCore::Map::Territory::Builder & GameCore::Map::Territory::Builder::Get() {
    throw "TODO: reconstruct 0x2d1a280";
}
// XP2 pending 0x2d1a2e0
GameCore::Map::Territory::Builder & GameCore::Map::Territory::Builder::Edit() {
    throw "TODO: reconstruct 0x2d1a2e0";
}
// XP2 pending 0x2d1a340
void GameCore::Map::Territory::Builder::RegisterComponent(const char * pszComponentID, GameCore::Map::CreateComponentFunc kFunc) {
    throw "TODO: reconstruct 0x2d1a340";
}
// XP2 pending 0x2d1a3b0
GameCore::Map::Territory::Builder * GameCore::Map::Territory::Builder::CreateComponent(GameCore::Map::IInstance * pkParent) {
    throw "TODO: reconstruct 0x2d1a3b0";
}
// XP2 pending 0x2d1a4c0
GameCore::Map::Territory::Builder::~Builder() {
    throw "TODO: reconstruct 0x2d1a4c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Territory::OceanSplitter
// XP2 pending 0x2d1bfc0
GameCore::Map::Territory::OceanSplitter::OceanSplitter(GameCore::Map::Territory::Builder * pBuilder) {
    throw "TODO: reconstruct 0x2d1bfc0";
}
// XP2 pending 0x2d1cca0
GameCore::Map::Territory::OceanSplitter::~OceanSplitter() {
    throw "TODO: reconstruct 0x2d1cca0";
}
// XP2 pending 0x2d1c140
bool GameCore::Map::Territory::OceanSplitter::SubdivideLandmassIntoTerritories(int iLandmassID) {
    throw "TODO: reconstruct 0x2d1c140";
}
// XP2 pending 0x2d1d1b0
uint GameCore::Map::Territory::OceanSplitter::AppendFloodfillSeedLocationsFromMarkBoundary(uint nStartPosition, uint8 mFirstMark, uint8 mSecondMark, GameCore::Map::Territory::OceanSplitter::MarkGrid & kGrid, uint8 mMark) {
    throw "TODO: reconstruct 0x2d1d1b0";
}
// XP2 pending 0x2d1d600
void GameCore::Map::Territory::OceanSplitter::SetFloodfillSeedLocation(uint nPosition, HEXVec_i hiSeed, GameCore::Map::Territory::OceanSplitter::MarkGrid & kGrid, uint8 mMark) {
    throw "TODO: reconstruct 0x2d1d600";
}
// XP2 pending 0x2d1d660
uint GameCore::Map::Territory::OceanSplitter::ExecuteFloodfill(GameCore::Map::Territory::OceanSplitter::MarkGrid & kGrid, uint nSeedLocations, uint8 mOld) {
    throw "TODO: reconstruct 0x2d1d660";
}
// XP2 pending 0x2d1d390
uint GameCore::Map::Territory::OceanSplitter::ExecuteFloodfillWithRange(GameCore::Map::Territory::OceanSplitter::MarkGrid & kGrid, uint nSeedLocations, int iMaxDistance, uint8 mOld) {
    throw "TODO: reconstruct 0x2d1d390";
}
// XP2 pending 0x2d1db60
uint GameCore::Map::Territory::OceanSplitter::FindSingularPoints(GameCore::Map::Territory::OceanSplitter::MarkGrid & kGrid, uint nSeedLocations, uint8 mOld) {
    throw "TODO: reconstruct 0x2d1db60";
}
// XP2 pending 0x2d1d540
bool GameCore::Map::Territory::OceanSplitter::FindMark(HEXVec_i & hOut, const GameCore::Map::Territory::OceanSplitter::MarkGrid & kGrid, uint8 mMark) {
    throw "TODO: reconstruct 0x2d1d540";
}
// XP2 pending 0x2d1da10
uint GameCore::Map::Territory::OceanSplitter::CountMark(const GameCore::Map::Territory::OceanSplitter::MarkGrid & kGrid, uint mMark) {
    throw "TODO: reconstruct 0x2d1da10";
}
// XP2 pending 0x2d1d160
void GameCore::Map::Territory::OceanSplitter::CopyMarkGrid(GameCore::Map::Territory::OceanSplitter::MarkGrid & kDst, GameCore::Map::Territory::OceanSplitter::MarkGrid & kSrc) {
    throw "TODO: reconstruct 0x2d1d160";
}
// XP2 pending 0x2d1d950
uint GameCore::Map::Territory::OceanSplitter::ReplaceMark(GameCore::Map::Territory::OceanSplitter::MarkGrid & kGrid, uint8 mOldMark, uint8 mNewMark) {
    throw "TODO: reconstruct 0x2d1d950";
}
// XP2 pending 0x2d1d820
void GameCore::Map::Territory::OceanSplitter::BuildTerritoryFromMark(const GameCore::Map::Territory::OceanSplitter::MarkGrid & kGrid, uint8 mMark, bool bIsSea) {
    throw "TODO: reconstruct 0x2d1d820";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Territory::OceanSplitter::FloodFillNode
// XP2 pending 0x2d1d050
GameCore::Map::Territory::OceanSplitter::FloodFillNode::FloodFillNode() {
    throw "TODO: reconstruct 0x2d1d050";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Territory::OceanSplitter::MarkData
// XP2 pending 0x2d1cf70
GameCore::Map::Territory::OceanSplitter::MarkData::MarkData() {
    throw "TODO: reconstruct 0x2d1cf70";
}
// XP2 pending 0x2d1d090
GameCore::Map::Territory::OceanSplitter::MarkData::MarkData(uint8 m) {
    throw "TODO: reconstruct 0x2d1d090";
}
#endif // XP2 scaffold
