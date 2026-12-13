#pragma once

#include "c6/map_analysis.hpp"
#include "c6/movement.hpp"
#include "c6/wonders.hpp"

#include <memory>
#include <span>

namespace c6::terrain { struct Builder; }

namespace c6::regions {

struct Container;

struct Instance {
    Id id = none;
    Int plots = 0;
    bool chokepoint = false;
    Id area = none;
    std::vector<Id> links{};
    Int continent = -1;

    Instance();
    void Initialize(Id);
    void Uninitialize();
    [[nodiscard]] Id GetID() const;
    [[nodiscard]] Id GetArea() const;
    [[nodiscard]] Int GetPlotCount() const;
    void ChangePlotCount(Int);
    void SetArea(Id);
    [[nodiscard]] bool IsChokepoint(const Container&, PlotCoord) const;
    void JoinTo(Id);
    void BreakLinkTo(Id);
    [[nodiscard]] Id GetLink(Id index) const;

#if 0 // XP2 scaffold
// GameCore::Map::Region::Instance
public:
    // XP2 declaration 0x2d0a2f0
    Instance(const GameCore::Map::Region::Instance &);
    // XP2 declaration 0x2d029e0
    ~Instance();
    // XP2 declaration 0x2d02890
    void Reset();
    // No separate body
    void SetID(GameCore::IDType);
    // No separate body
    uint NumLinks() const;
    // No separate body
    void SetContinentType(GameCore::ContinentTypes);
    // No separate body
    GameCore::ContinentTypes GetContinentType();
    // No separate body
    c6::regions::Instance::iterator begin();
    // XP2 declaration 0x2127e90
    c6::regions::Instance::const_iterator begin() const;
    // No separate body
    c6::regions::Instance::iterator end();
    // XP2 declaration 0x2127ea0
    c6::regions::Instance::const_iterator end() const;
#endif // XP2 scaffold
};

void RoundArray(std::span<Cube> output, std::span<const Cube> input);
Cube Round(const Cube&);

struct Chokepoint {
    bool initialized = false;
    Id id = none;
    std::vector<PlotCoord> endpoints{}, points{};
    std::vector<Id> regions{};

    Chokepoint();
    void Initialize(Id, PlotCoord start, PlotCoord end);
    void Uninitialize();
    void SetID(Id);
    [[nodiscard]] Id GetID() const;
    [[nodiscard]] const PlotCoord& GetStart() const;
    [[nodiscard]] const PlotCoord& GetEnd() const;
    [[nodiscard]] Id GetFront() const;
    [[nodiscard]] Id GetBack() const;
    [[nodiscard]] Id NumRegions() const;
    [[nodiscard]] bool Contains(PlotCoord) const;
    bool JoinRegion(Id);

#if 0 // XP2 scaffold
// GameCore::Map::Region::Chokepoint
public:
    // XP2 declaration 0x2d02bd0
    ~Chokepoint();
    // XP2 declaration 0x2d02970
    void Reset();
    // No separate body
    uint GetSize() const;
#endif // XP2 scaffold
};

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

struct Container {
    const Map& map;
    Slots<Instance> instances{};
    Slots<Chokepoint> chokepoints{};

    explicit Container(const Map&);
    void Initialize();
    void Uninitialize();
    void Clear();
    [[nodiscard]] Id GetCount() const;
    [[nodiscard]] Int GetCountOfSize(Int minimum, bool) const;
    [[nodiscard]] const Instance* Get(Int) const;
    [[nodiscard]] Instance* Get(Int);
    Instance* Add();
    void Remove(Int);
    [[nodiscard]] const Chokepoint* GetChokepoint(Int) const;
    [[nodiscard]] Chokepoint* GetChokepoint(Int);
    Chokepoint* AddChokepoint();
    void RemoveChokepoint(Int);
    [[nodiscard]] const Slots<Chokepoint>& GetChokepoints() const;
    Slots<Chokepoint>& EditChokepoints();

#if 0 // XP2 scaffold
// GameCore::Map::Region::Container
public:
    // XP2 declaration 0x2d09920
    ~Container();
    // XP2 declaration 0x2d06470
    c6::regions::Container::iterator begin();
    // XP2 declaration 0x2127a30
    c6::regions::Container::const_iterator begin() const;
    // XP2 declaration 0x2d06480
    c6::regions::Container::iterator end();
    // XP2 declaration 0x2127a40
    c6::regions::Container::const_iterator end() const;
    // No separate body
    const GameCore::Map::Region::RegionArray & GetRegions() const;
    // No separate body
    GameCore::Map::Region::RegionArray & EditRegions();
#endif // XP2 scaffold
};

struct Area {
    Id id;
    Int plots;
    bool water, mountains = false, canyons = false;
};

struct Builder : movement::PathCallbacks {
    explicit Builder(const wonders::World&);
    // Install synchronous hooks and copy the current area sizes to terrain.
    void Bind(terrain::Builder&);
    Builder(const Builder&) = delete;
    Builder& operator=(const Builder&) = delete;

    const wonders::World& land;
    const Map& map;
    Container container;
    std::vector<Instance*> owners;
    std::vector<Area> areas{}; // Area container order, including water
    Instance* current = nullptr;
    bool initialized = false;
    std::unique_ptr<movement::TwoLayer> finder{};
    Analysis analysis{};
    std::function<void(Analysis&)> analyze_whole_map{}; // Optional fixture override
    std::function<void(const Map::Plot&, Int)> set_continent_type{};

    void Initialize();
    void Uninitialize();
    bool PathDest(PlotCoord) const override;
    bool RegionValid(movement::PathNode* parent, movement::PathNode& child);
    bool JoinRegion(movement::PathNode& node, Int event);
    bool PathValid(movement::PathNode* p, movement::PathNode& c) override { return RegionValid(p, c); }
    bool PathNodeAdd(movement::PathNode& n, Int event) override { return JoinRegion(n, event); }
    void Recalculate();
    void Calculate();
    Int BuildContinents(Int count, Int minimum, std::span<const Int> types);

    [[nodiscard]] Id area(Int i) const { return land.builder.tiles.at(i).area; }
    [[nodiscard]] bool water(Int i) const {
        const auto& y = land.builder.yields;
        return y.plots.at(i).IsWater(y.defs);
    }
    [[nodiscard]] bool impassable(Int i) const { return land.builder.yields.plots.at(i).impassable; }
    [[nodiscard]] Int continent(Int i) const { return land.builder.yields.plots.at(i).continent; }

#if 0 // XP2 scaffold
// GameCore::Map::Region::Builder
public:
    // XP2 declaration 0x2d04570
    ~Builder();
#endif // XP2 scaffold
};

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

struct RegionSplitter {
    using Mark = std::uint8_t;
    using Grid = std::vector<Mark>;
    using Markings = std::vector<ContinentMarking>;
    using Types = std::span<const Int>;
    struct ContinentData {
        Id count;
        PlotCoord seed;
    };
    static bool SmallerContinent(const ContinentData&, const ContinentData&);
    static constexpr Mark blank = 254, ground = 255;
    Builder& builder;
    const Map& map;
    Grid marks, work, scratch;
    std::vector<PlotCoord> queue;

    explicit RegionSplitter(Builder&);
    static PlotCoord ToHexFromGrid(PlotCoord);
    Id MarkPassableAreaTiles(Id area, Grid&, Mark);
    Id MarkPassableAreaTiles_Padded(Id area, Grid&, Mark);
    Id MarkContinentTiles(Int type, Grid&, Mark);
    Id MarkContinentListTiles(Grid&, Types);
    bool FindMark(PlotCoord& hex, const Grid&, Mark) const;
    static Id CountMark(const Grid&, Id);
    static void CopyMarkGrid(Grid& dst, const Grid& src);
    void SetFloodfillSeedLocation(Id index, PlotCoord hex, Grid&, Mark);
    Id AppendFloodfillSeedLocationsFromMarkBoundary(Id first, Mark source, Mark border, Grid&, Mark);
    Id ExecuteFloodfill(Grid&, Id seeds, Mark target);
    void FloodfillFromSingularPoints(Grid&, std::span<ContinentData>);
    void BuildContinentFromMark(Markings&, Types, const Grid&, Mark);
    void BuildContinentFromArea(Markings&, Id area, Types);
    void SplitAreaIntoContinents(Markings&, Id area, Id splits, Id minimum, Types);
    void AssignAreasToContinents(std::span<AreaContinentPair>, const Markings&);
    void FillRemainingLandTiles(Types);

private:
    Int index(PlotCoord hex) const;
    bool borders(PlotCoord hex, const Grid&, Mark) const;

#if 0 // XP2 scaffold
// GameCore::Map::Region::RegionSplitter
public:
    // XP2 declaration 0x2d07140
    ~RegionSplitter();
#endif // XP2 scaffold
};

} // namespace c6::regions

#if 0 // XP2 scaffold
// GameCore::Map::Region::RegionSplitter::ContinentData
namespace GameCore::Map::Region {
struct RegionSplitter::ContinentData {
public:
    // XP2 declaration 0x2d07cd0
    ContinentData();
    // XP2 declaration 0x2d08ab0
    ContinentData(const GameCore::Map::Region::RegionSplitter::ContinentData &);
    // XP2 declaration 0x2d08b30
    ContinentData(GameCore::Map::Region::RegionSplitter::ContinentData &&);
    uint nPlots;  // offset 0x0
    HEXVec_i hiSingularPoint;  // offset 0x4
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Region::RegionSplitter::MarkData
namespace GameCore::Map::Region {
struct RegionSplitter::MarkData {
public:
    // XP2 declaration 0x2d075e0
    MarkData();
    // XP2 declaration 0x2d090a0
    MarkData(uint8 m);
    uint8 mMark;  // offset 0x0
};
}
#endif // XP2 scaffold
