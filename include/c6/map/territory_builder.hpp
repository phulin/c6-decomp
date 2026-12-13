#pragma once

#include "c6/terrain.hpp"
#include "c6/movement.hpp"

namespace c6::map {

struct TerritoryBuilder : movement::PathCallbacks {
    explicit TerritoryBuilder(Instance&);
    ~TerritoryBuilder() override;
    static const TerritoryBuilder& Get(const Instance*);
    static const TerritoryBuilder& Get(const Instance&);
    static TerritoryBuilder& Edit(Instance*);
    static TerritoryBuilder& Edit(Instance&);
    [[nodiscard]] const Instance& GetParent() const;
    Instance& EditParent();
    void Initialize(Instance&);
    void Uninitialize();
    void Reset();
    void Recalculate();
    void Calculate();
    void BuildBodiesOfWater();
    void AddPlotToTerritory(terrain::Territories&, terrain::Territory&, PlotCoord) const;
    bool PathDest(PlotCoord) const override;
    bool TerritoryValid(movement::PathNode*, movement::PathNode&);
    bool JoinTerritory(movement::PathNode&, builder::Id);
    bool PathValid(movement::PathNode* from, movement::PathNode& to) override {
        return TerritoryValid(from, to);
    }
    bool PathNodeAdd(movement::PathNode& to, builder::Id event) override {
        return JoinTerritory(to, event);
    }
    void OnMapGenerationComplete(builder::Hash source);

    Instance* parent;
    terrain::Territory* current = nullptr;
    std::unique_ptr<movement::TwoLayer> finder{};
    std::function<void()> unsubscribe{};
};

struct OceanSplitter {
    using Mark = std::uint8_t;
    struct MarkData {
        MarkData();
        explicit MarkData(Mark);
        Mark mark;
    };
    using MarkGrid = std::vector<MarkData>;
    struct FloodFillNode {
        FloodFillNode();
        PlotCoord axial;
        int distance = 0;
    };

    explicit OceanSplitter(TerritoryBuilder&);
    ~OceanSplitter();
    bool SubdivideLandmassIntoTerritories(builder::Id);
    unsigned MarkLandmass(MarkGrid&, Mark, builder::Id) const;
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

    TerritoryBuilder& builder;
    Instance& map;
    MarkGrid terrain, temp_a, temp_b;
    std::vector<FloodFillNode> stack, singular_points;

private:
    PlotCoord axial_at(int index) const;
    int index_at(PlotCoord axial) const;
    unsigned flood(MarkGrid&, unsigned seeds, Mark old, int range, bool collect);
};

} // namespace c6::map

#if 0 // XP2 scaffold
// GameCore::Map::Territory::Builder
namespace GameCore::Map::Territory {
class Builder : public GameCore::Map::Component::IInstance {
public:
    // XP2 declaration 0x2d1a280
    static const GameCore::Map::Territory::Builder & Get();
    // XP2 declaration 0x2d1a2e0
    static GameCore::Map::Territory::Builder & Edit();
protected:
    static uint ms_uiComponentIndex;
public:
    // XP2 declaration 0x2d1a340
    static void RegisterComponent(const char * pszComponentID, GameCore::Map::CreateComponentFunc kFunc);
    // XP2 declaration 0x2d1a3b0
    static GameCore::Map::Territory::Builder * CreateComponent(GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2d1a4c0
    virtual ~Builder();  // virtual slot 0
    // No separate body
    GameCore::Pathfinder::Instance * GetPathfinder();
protected:
    GameCore::Map::Territory::Instance * m_pkBuildTerritory;  // offset 0x18
    GameCore::Pathfinder::Instance * m_pkTerritoryFinder;  // offset 0x20
    GameCore::Message::Handle m_MapGenerationCompleteSignal;  // offset 0x28
};
}
#endif // XP2 scaffold
