#pragma once

// What the map scripts ask of the game: the bound Lua calls through Game,
// and the GameInfo rows, GlobalParameters and configuration through Rules.
// Plots are map indices and None stands for nil. NativeGame.cpp implements
// this over GameCore. Tests supply a small map.

#include <memory>
#include <optional>
#include <string>
#include <vector>

namespace Host::Scripting::Maps {

constexpr int None = -1;
// A GameInfo index the script looked up by name and did not find. It equals
// no index and no "none" value, as nil does.
constexpr int Missing = -2;

enum Direction { NorthEast, East, SouthEast, SouthWest, West, NorthWest, DirectionCount };

enum Flow { FlowNorth, FlowNorthEast, FlowSouthEast, FlowSouth, FlowSouthWest, FlowNorthWest, FlowCount };

// The plot edges which hold rivers and cliffs, named as in SetWOfRiver.
enum class Edge { NEOf, WOf, NWOf };

enum class Is {
    Water, Lake, Hills, Mountain, Impassable, NaturalWonder, River, RiverAdjacent,
    CoastalLand, FreshWater, StartingPlot,
    NEOfRiver, WOfRiver, NWOfRiver, NEOfCliff, WOfCliff, NWOfCliff,
};

enum class Value {
    Terrain, Feature, Continent, Resource, ResourceHash, ResourceCount, Improvement, Food, Production,
};

struct Area {
    int plotCount;
    int riverEdgeCount;
    bool hasNoFlatCoast;
};

namespace FractalFlag {
constexpr int Polar = 8;
}

class Fractal {
public:
    virtual ~Fractal() = default;
    virtual int Height(int x, int y) = 0;
    virtual int HeightFromPercent(int percent) = 0;
    virtual void BuildRidges(int count, int flags, int ridgeWeight, int fractalWeight) = 0;
};

enum class ResourceClass { Bonus, Luxury, Strategic, Artifact, LeyLine, Other };

struct Rules {
    struct Resource {
        std::string type;
        int hash;
        ResourceClass resourceClass;
        int frequency;
        int seaFrequency;
        int revealedEra;
        // Its TypeTags rows tagged CLASS_FOOD and CLASS_PRODUCTION.
        int foodTags;
        int productionTags;
    };
    struct Feature {
        std::string type;
        bool naturalWonder;
        bool lake;
        std::string customPlacement; // empty for NULL
    };
    struct Improvement {
        bool goody;
        std::optional<int> tilesPerGoody;
        std::optional<int> goodyRange;
    };
    struct MapSize {
        int defaultPlayers;
        int continents;
        int naturalWonders;
    };
    // Resource_SeaLuxuries and Resource_SeaStrategics, Duel to Huge.
    struct SeaResources {
        int mapArgument;
        int count[6];
    };
    struct Distribution {
        int continents, scarce, average, plentiful, percentAdjusted;
    };
    // A StartBias row. The target is the index of its resource, feature or
    // terrain, or Missing. Rivers have none.
    struct StartBias {
        std::string civilization;
        int target;
        int tier;
    };
    // The map values from the game setup.
    struct Configuration {
        std::optional<int> temperature, worldAge, seaLevel, rainfall, resources, start;
        bool noGoodyHuts = false;
        std::vector<std::string> excludedNaturalWonders;
    };
    // GlobalParameters, with the scripts' own fallbacks as defaults.
    struct Parameters {
        int riverSourceRange = 4;
        int riverPlotsPerEdge = 12;
        int lakePlotRandom = 25;
        int iceTilesPercent = 0;
        int coastalLowlandsPercent = 35;
        int minorNaturalWonderDistance = 3;
        int majorNaturalWonderDistance = 3;
        int majorDistance = 9;
        int majorDistanceRange = 0;
        int minorMajorDistance = 6;
        int minorDistance = 5;
        int continentalDivideWeight = 250;
        int luxuryWeight = 250;
        int bonusWeight = 75;
        int legendaryBonus = 2;
        int legendaryLuxury = 1;
    };

    int width = 0;
    int height = 0;
    int mapSize = 0;
    bool megadisasters = false;
    // The start era's ChronologyIndex, if GameInfo.Eras has the start era.
    std::optional<int> startEra;
    Configuration configuration;
    Parameters parameters;

    // GameInfo rows in index order.
    std::vector<std::string> terrains;
    std::vector<Feature> features;
    std::vector<Resource> resources;
    std::vector<Improvement> improvements;
    std::vector<MapSize> maps;
    std::vector<SeaResources> seaLuxuries, seaStrategics;
    std::vector<Distribution> distributions;
    std::vector<StartBias> resourceBiases, featureBiases, terrainBiases, riverBiases;
    struct SeaLevelEvent {
        int index;
        int iceLoss;
    };
    std::vector<SeaLevelEvent> seaLevelEvents;
    // TypeTags rows whose Type is a resource.
    int resourceTags = 0;
};

class Game {
public:
    virtual ~Game() = default;

    // TerrainBuilder.GetRandomNumber(maximum, reason)
    virtual int Random(int maximum, const char* reason) = 0;
    virtual int FractalFlags() const = 0;
    virtual std::unique_ptr<Fractal> CreateFractal(
        int width, int height, int grain, int flags, Fractal* rifts, int xExponent, int yExponent) = 0;

    // Map
    virtual bool Is(int plot, Maps::Is property) const = 0;
    virtual int Get(int plot, Value value) const = 0;
    virtual int Adjacent(int x, int y, int direction) const = 0;
    virtual int PlotXY(int x, int y, int dx, int dy) const = 0;
    virtual int PlotXYInRange(int x, int y, int dx, int dy, int range) const = 0;
    virtual int Distance(int first, int second) const = 0;
    virtual bool FindWater(int plot, int range, bool fresh) const = 0;
    virtual bool FindSecondContinent(int plot, int range) const = 0;
    virtual std::vector<int> ContinentsInUse() const = 0;
    virtual std::vector<int> ContinentPlots(int continent) const = 0;
    virtual Area AreaOf(int plot) const = 0;
    // Areas.FindBiggestArea(false)
    virtual Area BiggestLandArea() const = 0;
    virtual void RecalculateAreas() = 0;

    // TerrainBuilder
    virtual void SetTerrain(int plot, int terrain) = 0;
    virtual void SetFeature(int plot, int feature) = 0;
    virtual void SetMultiPlotFeature(const std::vector<int>& plots, int feature) = 0;
    // The third Lua argument means the opposite: true ignores the other tiles.
    virtual bool CanHaveFeature(int plot, int feature, bool checkMultiTiled) const = 0;
    virtual int AdjacentFeatureCount(int plot, int feature) const = 0;
    virtual int InlandCorner(int plot) const = 0;
    virtual void SetRiver(int plot, Edge edge, int flow, int river) = 0;
    virtual void SetCliff(int plot, Edge edge) = 0;
    virtual void GenerateFloodplains(bool riversStartInland, int minimum, int maximum) = 0;
    virtual void AddIce(int plot, int randomEvent) = 0;
    virtual void AddCoastalLowland(int plot, int elevation) = 0;
    virtual void AnalyzeChokepoints() = 0;
    virtual void StampContinents() = 0;

    // ResourceBuilder and ImprovementBuilder. A resource is its hash.
    virtual bool CanHaveResource(int plot, int resourceHash) const = 0;
    virtual void SetResource(int plot, int resourceHash, int count) = 0;
    virtual void RemoveResource(int plot) = 0;
    virtual int AdjacentResourceCount(int plot) const = 0;
    virtual bool CanHaveImprovement(int plot, int improvement, int player) const = 0;
    virtual void SetImprovement(int plot, int improvement, int player) = 0;

    // StartPositioner. An absent start region is nullopt.
    virtual void DivideIntoMajorRegions(int civs, int majorFertility, int minorFertility, bool largestLandmass) = 0;
    virtual void DivideIntoMinorRegions(int civs) = 0;
    virtual std::optional<std::vector<int>> MajorStartPlots(int region) const = 0;
    virtual std::optional<std::vector<int>> MinorStartPlots(int region) const = 0;
    virtual int MinorStartCount() const = 0;
    virtual void MarkMajorRegionUsed(int region) = 0;
    virtual int Fertility(int plot, int major, bool checkOthers) const = 0;
    virtual int OceanStartCandidates(bool waterMap) const = 0;
    virtual int PlaceOceanStarts(bool waterMap, int civs, const std::vector<int>& landStarts) = 0;
    virtual int OceanStartPlot(int index) const = 0;

    // Players
    virtual std::vector<int> AliveMajors() const = 0;
    virtual std::vector<int> AliveMinors() const = 0;
    virtual int EverAliveCount() const = 0;
    virtual bool WasEverAlive(int player) const = 0;
    virtual std::string Civilization(int player) const = 0;
    virtual bool StartsInOcean(int player) const = 0;
    virtual int StartingPlot(int player) const = 0;
    virtual void SetStartingPlot(int player, int plot) = 0;
};

} // namespace Host::Scripting::Maps
