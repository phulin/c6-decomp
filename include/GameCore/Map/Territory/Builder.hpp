#pragma once

#include "XP2/Types.hpp"
#include "Hex/DynamicHexGrid.hpp"

#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Unit/Movement.hpp"

namespace GameCore::Map::Territory {

struct Builder : Simulation::Movement::PathCallbacks {
    explicit Builder(GameCore::Map::Instance&);
    ~Builder() override;
    static const Builder& Get(const Simulation::Initialization::Initializer&);
    static const Builder& Get(const GameCore::Map::Instance*);
    static const Builder& Get(const GameCore::Map::Instance&);
    static Builder& Edit(Simulation::Initialization::Initializer&);
    static Builder& Edit(GameCore::Map::Instance*);
    static Builder& Edit(GameCore::Map::Instance&);
    [[nodiscard]] const GameCore::Map::Instance& GetParent() const;
    GameCore::Map::Instance& EditParent();
    void Initialize(GameCore::Map::Instance&);
    void Uninitialize();
    void Reset();
    void Recalculate();
    void Calculate();
    // Scoped to BuildBodiesOfWater in XP2. Named here for direct storage tests.
    struct CachedPlotData { int iLandmassID; };
    void BuildBodiesOfWater();
    void AddPlotToTerritory(Container&, Simulation::Terrain::Territory&, Simulation::PlotCoord) const;
    bool PathDest(Simulation::PlotCoord) const override;
    bool TerritoryValid(GameCore::Pathfinder::WorkingNode*, GameCore::Pathfinder::WorkingNode&);
    bool JoinTerritory(GameCore::Pathfinder::WorkingNode&, Simulation::Builder::Id);
    bool PathValid(GameCore::Pathfinder::WorkingNode* from, GameCore::Pathfinder::WorkingNode& to) override {
        return TerritoryValid(from, to);
    }
    bool PathNodeAdd(GameCore::Pathfinder::WorkingNode& to, Simulation::Builder::Id event) override {
        return JoinTerritory(to, event);
    }
    void OnMapGenerationComplete(Simulation::Builder::Hash source);

    GameCore::Map::Instance* parent;
    Simulation::Terrain::Territory* current = nullptr;
    std::unique_ptr<GameCore::Pathfinder::TwoLayer> finder{};
    std::function<void()> unsubscribe{};

public:
    // XP2 declaration 0x2d1a340
    static void RegisterComponent(const char * pszComponentID, GameCore::Map::CreateComponentFunc kFunc);
    // XP2 declaration 0x2d1a3b0
    static GameCore::Map::Territory::Builder * CreateComponent(GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2d1a4c0
    void Destruct();
};

} // namespace GameCore::Map::Territory

namespace Simulation::Map {

struct OceanSplitter {
    using Mark = std::uint8_t;
    struct MarkData {
        MarkData();
        explicit MarkData(Mark);
        Mark mark;
    };
    using MarkGrid = Hex::DynamicHexGrid<Hex::HexGridData<MarkData>>;
    struct FloodFillNode {
        FloodFillNode();
        PlotCoord axial;
        int distance = 0;
    };

    explicit OceanSplitter(GameCore::Map::Territory::Builder&);
    ~OceanSplitter();
    bool SubdivideLandmassIntoTerritories(Builder::Id);
    unsigned MarkLandmass(MarkGrid&, Mark, Builder::Id) const;
    unsigned MarkImpassable(MarkGrid&, Mark) const;
    unsigned AppendFloodfillSeedLocationsFromMarkBoundary(unsigned start, Mark first, Mark second,
                                                         MarkGrid&, Mark);
    void SetFloodfillSeedLocation(unsigned, PlotCoord axial, MarkGrid&, Mark);
    unsigned ExecuteFloodfill(MarkGrid&, unsigned seeds, Mark old);
    unsigned ExecuteFloodfillWithRange(MarkGrid&, unsigned seeds, int range, Mark old);
    unsigned FindSingularPoints(MarkGrid&, unsigned seeds, Mark old);
    bool FindMark(PlotCoord& axial, const MarkGrid&, Mark) const;
    unsigned CountMark(const MarkGrid&, unsigned) const;
    void CopyMarkGrid(MarkGrid& dst, const MarkGrid& src) const;
    unsigned ReplaceMark(MarkGrid&, Mark old, Mark replacement) const;
    void BuildTerritoryFromMark(const MarkGrid&, Mark, bool sea);

    GameCore::Map::Territory::Builder& builder;
    GameCore::Map::Instance& map;
    MarkGrid terrain, temp_a, temp_b;
    std::vector<FloodFillNode> stack, singular_points;

private:
    PlotCoord axial_at(int index) const;
    int index_at(PlotCoord axial) const;
    unsigned flood(MarkGrid&, unsigned seeds, Mark old, int range, bool collect);
};

} // namespace Simulation::Map
