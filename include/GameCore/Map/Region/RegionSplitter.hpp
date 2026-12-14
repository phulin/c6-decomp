#pragma once

#include "XP2/Types.hpp"
#include "Hex/DynamicHexGrid.hpp"

#include "GameCore/Map/MapAnalysis.hpp"
#include "GameCore/Unit/Movement.hpp"
#include "GameCore/City/BuildQueue/Wonders.hpp"

#include <memory>
#include <span>

namespace GameCore::Map::Terrain { struct Builder; }

namespace GameCore::Map::Region {

struct Container;

struct Instance {
    Simulation::Regions::Id id = Simulation::Regions::none;
    Simulation::Regions::Int plots = 0;
    bool chokepoint = false;
    Simulation::Regions::Id area = Simulation::Regions::none;
    std::vector<Simulation::Regions::Id> links{};
    Simulation::Regions::Int continent = -1;

    Instance();
    void Initialize(Simulation::Regions::Id);
    void Uninitialize();
    [[nodiscard]] Simulation::Regions::Id GetID() const;
    [[nodiscard]] Simulation::Regions::Id GetArea() const;
    [[nodiscard]] Simulation::Regions::Int GetPlotCount() const;
    void ChangePlotCount(Simulation::Regions::Int);
    void SetArea(Simulation::Regions::Id);
    [[nodiscard]] bool IsChokepoint(const Container&, Simulation::PlotCoord) const;
    void JoinTo(Simulation::Regions::Id);
    void BreakLinkTo(Simulation::Regions::Id);
    [[nodiscard]] Simulation::Regions::Id GetLink(Simulation::Regions::Id index) const;

public:
    // XP2 declaration 0x2127e90
    // DWARF: GameCore::Map::Region::Instance::const_iterator begin() const;
    ::xp2::Type<"GameCore::Map::Region::Instance::const_iterator"> begin() const;
    // XP2 declaration 0x2127ea0
    // DWARF: GameCore::Map::Region::Instance::const_iterator end() const;
    ::xp2::Type<"GameCore::Map::Region::Instance::const_iterator"> end() const;
    void Reset();
    // XP2 declaration 0x2d029e0
    void Destruct();
    // XP2 declaration 0x2d0a2f0
    static void Construct(const GameCore::Map::Region::Instance &);
};

} // namespace GameCore::Map::Region

namespace Simulation::Regions {

void RoundArray(std::span<Cube> output, std::span<const Cube> input);
Cube Round(const Cube&);

}

namespace GameCore::Map::Region {

struct Chokepoint {
    bool initialized = false;
    Simulation::Regions::Id id = Simulation::Regions::none;
    std::vector<Simulation::PlotCoord> endpoints{}, points{};
    std::vector<Simulation::Regions::Id> regions{};

    Chokepoint();
    void Initialize(Simulation::Regions::Id, Simulation::PlotCoord start, Simulation::PlotCoord end);
    void Uninitialize();
    void Reset();
    void SetID(Simulation::Regions::Id);
    [[nodiscard]] Simulation::Regions::Id GetID() const;
    [[nodiscard]] const Simulation::PlotCoord& GetStart() const;
    [[nodiscard]] const Simulation::PlotCoord& GetEnd() const;
    [[nodiscard]] Simulation::Regions::Id GetFront() const;
    [[nodiscard]] Simulation::Regions::Id GetBack() const;
    [[nodiscard]] Simulation::Regions::Id NumRegions() const;
    [[nodiscard]] bool Contains(Simulation::PlotCoord) const;
    bool JoinRegion(Simulation::Regions::Id);

public:
    // XP2 declaration 0x2d02bd0
    void Destruct();
};

} // namespace GameCore::Map::Region

namespace Simulation::Regions {

// Each pool has its own high-word counter. Pointers stay stable during growth.
template<class T>
struct Slots {
    std::vector<std::unique_ptr<T>> entries{};
    std::vector<Id> free{};
    Id serial = 0;

    T* find(Id id) const {
        auto slot = id & 0xffff;
        return id != none && slot < entries.size() ? entries[slot].get() : nullptr;
    }
    std::pair<T*, Id> add() {
        if (free.empty()) entries.emplace_back();
        const Id slot = free.empty() ? entries.size() - 1 : free.back();
        if (!free.empty()) free.pop_back();
        entries[slot] = std::make_unique<T>();
        serial += 0x10000u;
        return {entries[slot].get(), serial | slot};
    }
    void remove(Id id) {
        auto slot = id & 0xffff;
        if (slot >= entries.size() || !entries[slot]) return;
        entries[slot].reset();
        free.push_back(slot);
    }
    void clear() {
        entries.clear();
        free.clear();
        serial = 0;
    }
};

}

namespace GameCore::Map::Region {

struct Container {
    const GameCore::Map::IInstance& map;
    Simulation::Regions::Slots<Instance> instances{};
    Simulation::Regions::Slots<Chokepoint> chokepoints{};

    explicit Container(const GameCore::Map::IInstance&);
    void Initialize();
    void Uninitialize();
    void Clear();
    [[nodiscard]] Simulation::Regions::Id GetCount() const;
    [[nodiscard]] Simulation::Regions::Int GetCountOfSize(Simulation::Regions::Int minimum, bool) const;
    [[nodiscard]] const Instance* Get(Simulation::Regions::Int) const;
    [[nodiscard]] Instance* Get(Simulation::Regions::Int);
    Instance* Add();
    void Remove(Simulation::Regions::Int);
    [[nodiscard]] const Chokepoint* GetChokepoint(Simulation::Regions::Int) const;
    [[nodiscard]] Chokepoint* GetChokepoint(Simulation::Regions::Int);
    Chokepoint* AddChokepoint();
    void RemoveChokepoint(Simulation::Regions::Int);
    [[nodiscard]] const Simulation::Regions::Slots<Chokepoint>& GetChokepoints() const;
    Simulation::Regions::Slots<Chokepoint>& EditChokepoints();

public:
    // XP2 declaration 0x2127a30
    // DWARF: GameCore::Map::Region::Container::const_iterator begin() const;
    ::xp2::Type<"GameCore::Map::Region::Container::const_iterator"> begin() const;
    // XP2 declaration 0x2127a40
    // DWARF: GameCore::Map::Region::Container::const_iterator end() const;
    ::xp2::Type<"GameCore::Map::Region::Container::const_iterator"> end() const;
    // XP2 declaration 0x2d06470
    // DWARF: GameCore::Map::Region::Container::iterator begin();
    ::xp2::Type<"GameCore::Map::Region::Container::iterator"> begin();
    // XP2 declaration 0x2d06480
    // DWARF: GameCore::Map::Region::Container::iterator end();
    ::xp2::Type<"GameCore::Map::Region::Container::iterator"> end();
    // XP2 declaration 0x2d09920
    void Destruct();
};

} // namespace GameCore::Map::Region

namespace Simulation::Regions {

struct Area {
    Id id;
    Int plots;
    bool water, mountains = false, canyons = false;
};

}

namespace GameCore::Map::Region {

struct Builder : Simulation::Movement::PathCallbacks {
    explicit Builder(const Simulation::Wonders::World&);
    // Install synchronous hooks and copy the current area sizes to terrain.
    void Bind(GameCore::Map::Terrain::Builder&);
    Builder(const Builder&) = delete;
    Builder& operator=(const Builder&) = delete;

    const Simulation::Wonders::World& land;
    const GameCore::Map::IInstance& map;
    Container container;
    std::vector<Instance*> owners;
    std::vector<Simulation::Regions::Area> areas{}; // Area container order, including water
    Instance* current = nullptr;
    bool initialized = false;
    std::unique_ptr<GameCore::Pathfinder::TwoLayer> finder{};
    GameCore::Map::MapAnalysis analysis{};
    std::function<void(GameCore::Map::MapAnalysis&)> analyze_whole_map{}; // Optional fixture override
    std::function<void(const GameCore::Map::IInstance::Plot&, Simulation::Regions::Int)> set_continent_type{};

    void Initialize();
    void Uninitialize();
    bool PathDest(Simulation::PlotCoord) const override;
    bool RegionValid(GameCore::Pathfinder::WorkingNode* parent, GameCore::Pathfinder::WorkingNode& child);
    bool JoinRegion(GameCore::Pathfinder::WorkingNode& node, Simulation::Regions::Int event);
    bool PathValid(GameCore::Pathfinder::WorkingNode* p, GameCore::Pathfinder::WorkingNode& c) override { return RegionValid(p, c); }
    bool PathNodeAdd(GameCore::Pathfinder::WorkingNode& n, Simulation::Regions::Int event) override { return JoinRegion(n, event); }
    void Recalculate();
    void Calculate();
    Simulation::Regions::Int BuildContinents(Simulation::Regions::Int count, Simulation::Regions::Int minimum, std::span<const Simulation::Regions::Int> types);

    [[nodiscard]] Simulation::Regions::Id area(Simulation::Regions::Int i) const { return land.builder.tiles.at(i).area; }
    [[nodiscard]] bool water(Simulation::Regions::Int i) const {
        const auto& y = land.builder.yields;
        return y.plots.at(i).IsWater(y.defs);
    }
    [[nodiscard]] bool impassable(Simulation::Regions::Int i) const { return land.builder.yields.plots.at(i).impassable; }
    [[nodiscard]] Simulation::Regions::Int continent(Simulation::Regions::Int i) const { return land.builder.yields.plots.at(i).continent; }

public:
    // XP2 declaration 0x2d04570
    void Destruct();
};

} // namespace GameCore::Map::Region

namespace Simulation::Regions {

struct AreaSplits {
    Id area;
    Int splits, plots;
    AreaSplits(Id area, Int plots, Int minimum);
    bool operator<(const AreaSplits&) const;
};

const AreaSplits& Median(const AreaSplits&, const AreaSplits&, const AreaSplits&);
std::size_t Partition(std::span<AreaSplits>, AreaSplits pivot);

struct ContinentMarking {
    PlotCoord center; // Grid coordinates
    Int count, type;
};

struct AreaContinentPair {
    Id area;
    Int type = -1;
    PlotCoord center{}; // Axial coordinates
    Int count = 0;
};

}

namespace GameCore::Map::Region {

struct RegionSplitter {
    using Mark = std::uint8_t;
    struct MarkData {
        MarkData();
        MarkData(Mark);
        Mark mMark;
    };
    using Grid = Hex::DynamicHexGrid<Hex::HexGridData<MarkData>>;
    using Markings = std::vector<Simulation::Regions::ContinentMarking>;
    using Types = std::span<const Simulation::Regions::Int>;
    struct ContinentData {
        Simulation::Regions::Id count;
        Simulation::PlotCoord seed;

    public:
        // XP2 declaration 0x2d07cd0
        static void Construct();
        // XP2 declaration 0x2d08ab0
        static void Construct(const RegionSplitter::ContinentData &);
        // XP2 declaration 0x2d08b30
        static void Construct(RegionSplitter::ContinentData &&);
    };
    static bool SmallerContinent(const ContinentData&, const ContinentData&);
    static constexpr Mark blank = 254, ground = 255;
    Builder& builder;
    const GameCore::Map::IInstance& map;
    Grid marks, work, scratch;
    std::vector<Simulation::PlotCoord> queue;

    explicit RegionSplitter(Builder&);
    ~RegionSplitter();
    Simulation::PlotCoord ToHexFromGrid(Simulation::PlotCoord) const;
    Simulation::Regions::Id MarkPassableAreaTiles(Simulation::Regions::Id area, Grid&, Mark);
    Simulation::Regions::Id MarkPassableAreaTiles_Padded(Simulation::Regions::Id area, Grid&, Mark);
    Simulation::Regions::Id MarkContinentTiles(Simulation::Regions::Int type, Grid&, Mark);
    Simulation::Regions::Id MarkContinentListTiles(Grid&, Types);
    bool FindMark(Simulation::PlotCoord& hex, const Grid&, Mark) const;
    static Simulation::Regions::Id CountMark(const Grid&, Simulation::Regions::Id);
    static void CopyMarkGrid(Grid& dst, const Grid& src);
    void SetFloodfillSeedLocation(Simulation::Regions::Id index, Simulation::PlotCoord hex, Grid&, Mark);
    Simulation::Regions::Id AppendFloodfillSeedLocationsFromMarkBoundary(Simulation::Regions::Id first, Mark source, Mark border, Grid&, Mark);
    Simulation::Regions::Id ExecuteFloodfill(Grid&, Simulation::Regions::Id seeds, Mark target);
    void FloodfillFromSingularPoints(Grid&, std::span<ContinentData>);
    void BuildContinentFromMark(Markings&, Types, const Grid&, Mark);
    void BuildContinentFromArea(Markings&, Simulation::Regions::Id area, Types);
    void SplitAreaIntoContinents(Markings&, Simulation::Regions::Id area, Simulation::Regions::Id splits, Simulation::Regions::Id minimum, Types);
    void AssignAreasToContinents(std::span<Simulation::Regions::AreaContinentPair>, const Markings&);
    void FillRemainingLandTiles(Types);

private:
    Simulation::Regions::Int index(Simulation::PlotCoord hex) const;
    bool borders(Simulation::PlotCoord hex, const Grid&, Mark) const;
};

} // namespace GameCore::Map::Region
