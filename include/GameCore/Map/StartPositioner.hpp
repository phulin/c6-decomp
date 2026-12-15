#pragma once

#include "XP2/Types.hpp"
#include "Simulation/Initialization/Types.hpp"

#include "GameCore/Map/Generator.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"

namespace Simulation::Initialization {

struct ContinentStartInfo {
    Id continent, landmass;
    std::uint32_t fertility;
    Id plots;
    Terrain::Boundaries bounds;
    ContinentStartInfo();
};

}

namespace GameCore::Map::StartRegion {

struct Instance {
    Simulation::Initialization::Id id, landmass, plots, continent;
    std::uint32_t fertility;
    Simulation::Initialization::Id divisions;
    Simulation::Terrain::Boundaries bounds;
    bool used, north, south, east, west;

    Instance();
    void Initialize(Simulation::Initialization::Id id, bool);
    void ChangePlotCount(Simulation::Initialization::Id change);
    [[nodiscard]] Simulation::Initialization::Id GetContinentType() const;
    void SetContinentType(Simulation::Initialization::Id);
    [[nodiscard]] Simulation::Initialization::Id GetLandmassID() const;
    void SetLandmassID(Simulation::Initialization::Id);
    [[nodiscard]] std::uint32_t GetFertility() const;
    void SetFertility(std::uint32_t);
    [[nodiscard]] const Simulation::Terrain::Boundaries& GetBoundaries() const;
    void SetBoundaries(const Simulation::Terrain::Boundaries&);
    void SetUsed(bool);
    [[nodiscard]] Simulation::Initialization::Id GetNumDivisions() const;
    void SetNumDivisions(Simulation::Initialization::Id);
    void ChangeNumDivisions(Simulation::Initialization::Id);
    void SetChoppedNorthEdge(bool);
    void SetChoppedSouthEdge(bool);
    void SetChoppedEastEdge(bool);
    void SetChoppedWestEdge(bool);
    [[nodiscard]] bool WasChoppedNorthEdge() const;
    [[nodiscard]] bool WasChoppedSouthEdge() const;
    [[nodiscard]] bool WasChoppedEastEdge() const;
    [[nodiscard]] bool WasChoppedWestEdge() const;

public:
    // XP2 declaration 0x2d03de0
    void Destruct();
};

} // namespace GameCore::Map::StartRegion

namespace Simulation::Initialization {

struct FertilityParameters {
    Id gold_exchange = -1, bonus = -1, coast = -1, fresh_water = -1, luxury = -1;
    Id mountain_adjacent = -1, wonder_adjacent = -1, river = -1, snow_ice = -1;
    Id tundra_modifier = -1, strategic = -1, strategic_additional = -1, strategic_range = -1;
};

}

namespace GameCore::Map {

struct StartPositioner {
    using Plot = IInstance::Plot;
    using Regions = std::vector<GameCore::Map::StartRegion::Instance>;
    struct Landmass { Simulation::Initialization::Id id, plots; bool water; };
    struct OceanCandidate {
        Simulation::Initialization::Id plot, distance;

        static OceanCandidate* UninitializedMove(OceanCandidate*, OceanCandidate*, OceanCandidate*);
        static OceanCandidate* MoveBackward(OceanCandidate*, OceanCandidate*, OceanCandidate*);
        static OceanCandidate* MoveBackwardGeneric(OceanCandidate*, OceanCandidate*, OceanCandidate*);
        static OceanCandidate* MoveBackwardChooser(OceanCandidate*, OceanCandidate*, OceanCandidate*);
        static OceanCandidate* MoveBackwardImpl(OceanCandidate*, OceanCandidate*, OceanCandidate*);
    };

    const GameCore::Map::Terrain::Builder& terrain;
    const GameCore::Map::Improvement::Builder& build;
    const GameCore::Map::Improvement::Yields& yields;
    const IInstance& map;
    Simulation::Initialization::Initializer& game;
    // The host supplies global parameters and active landmasses in container order.
    Simulation::Initialization::FertilityParameters parameters{};
    Simulation::Initialization::Id major_distance = 0, exclusion_zone = 0;
    std::vector<Landmass> landmasses{};
    std::function<bool(const Plot&)> fresh_water;

    std::vector<Simulation::Initialization::ContinentStartInfo> areas;
    Regions majors, minors;
    Simulation::Initialization::Id requested;
    std::vector<Simulation::Initialization::Id> ocean;
    Simulation::Initialization::FertilityParameters weights{};
    Simulation::Initialization::Id ice = -1;
    std::uint32_t yield_count = 0;
    std::array<Simulation::Initialization::Id, 3> snow{}, tundra{-1, -1, -1};

    explicit StartPositioner(const GameCore::Map::Terrain::Builder&);
    void Uninitialize();
    void Initialize();
    [[nodiscard]] Regions& GetMajorStartRegions();
    [[nodiscard]] Regions& GetMinorStartRegions();
    void MarkMajorRegionUsed(Simulation::Initialization::Id index);
    [[nodiscard]] Simulation::Initialization::Id GetOceanStartTile(Simulation::Initialization::Id index) const;
    [[nodiscard]] Simulation::Initialization::Id GetTotalOceanStartCandidates(bool reduced) const;
    [[nodiscard]] Simulation::Initialization::Id FindNearestCiv(Simulation::Initialization::Id plot, std::span<const Simulation::Initialization::Id> land, std::span<const Simulation::Initialization::Id> sea) const;
    Simulation::Initialization::Id PlaceOceanStartCivs(bool reduced, Simulation::Initialization::Id count, std::span<const Simulation::Initialization::Id> land);

    [[nodiscard]] bool IsTooCloseToRegionEdge(const Plot&, Simulation::Initialization::Id region, Simulation::Initialization::Id distance) const;
    [[nodiscard]] Simulation::Initialization::Id GetRegionEdgePenalty(const Plot&, Simulation::Initialization::Id region) const;
    [[nodiscard]] Simulation::Initialization::Id GetTooCloseFertilityPenalty(const Plot&, Simulation::Initialization::Id region) const;
    [[nodiscard]] Simulation::Initialization::Id GetPlotFertility(const Plot&, Simulation::Initialization::Id region, bool penalize) const;
    void AddAreaInfo(const Plot&, std::uint32_t fertility);
    void ComputeTileFertilityValues();
    [[nodiscard]] Simulation::Initialization::Id FindLargestLandmass() const;
    void CreateMajorRegions(std::uint32_t major_min, std::uint32_t minor_min, Simulation::Initialization::Id landmass);
    [[nodiscard]] std::uint32_t GetTotalMapFertility() const;
    [[nodiscard]] std::uint32_t GetTotalMajorRegionFertility() const;
    [[nodiscard]] Simulation::Initialization::Id GetNumDivisionsPlanned(bool major) const;
    void ComputeNumMajorDivisionsNeeded(Simulation::Initialization::Id count);
    void ComputeNumMinorDivisionsNeeded(Simulation::Initialization::Id count);
    [[nodiscard]] Simulation::Initialization::Id ComputeRowFertility(Simulation::Initialization::Id continent, std::uint32_t landmass,
                                         Simulation::Initialization::Id west, Simulation::Initialization::Id east, Simulation::Initialization::Id south, Simulation::Initialization::Id north) const;
    void ChopIntoTwoRegions(bool horizontal, GameCore::Map::StartRegion::Instance&, GameCore::Map::StartRegion::Instance&, Simulation::Initialization::Id percent) const;
    void ChopIntoThreeRegions(bool horizontal, GameCore::Map::StartRegion::Instance&, GameCore::Map::StartRegion::Instance&, GameCore::Map::StartRegion::Instance&) const;
    void SubdivideRegion(GameCore::Map::StartRegion::Instance&, bool major);
    void DivideContinentIntoRegions(GameCore::Map::StartRegion::Instance&, bool major);
    void DivideMajorRegions();
    void DivideMinorRegions();
    void RecomputeRegionFertility();
    void DivideMapIntoMajorRegions(Simulation::Initialization::Id count, std::uint32_t major_min, std::uint32_t minor_min,
                                   bool largest_only);
    void DivideMapIntoMinorRegions(Simulation::Initialization::Id count);

    static bool SameArea(const Simulation::Initialization::ContinentStartInfo&, Simulation::Initialization::Id landmass, Simulation::Initialization::Id continent);
    static bool MatchesContinent(const GameCore::Map::Continent::Instance&, Simulation::Initialization::Id continent);
    static bool MoreFertileArea(const Simulation::Initialization::ContinentStartInfo&, const Simulation::Initialization::ContinentStartInfo&);
    static bool MajorDivisionPriority(const GameCore::Map::StartRegion::Instance&, const GameCore::Map::StartRegion::Instance&);
    static bool MinorDivisionPriority(const GameCore::Map::StartRegion::Instance&, const GameCore::Map::StartRegion::Instance&);
    static bool MoreFertileMajor(const GameCore::Map::StartRegion::Instance&, const GameCore::Map::StartRegion::Instance&);
    static bool MoreFertileMinor(const GameCore::Map::StartRegion::Instance&, const GameCore::Map::StartRegion::Instance&);
    static bool MoreDistant(const OceanCandidate&, const OceanCandidate&);

public:
    // XP2 declaration 0x2d0cf00
    void Destruct();
    Simulation::Initialization::StartPosInfo GetStartPosInfo(int iPlot) const;
    GameCore::Map::StartPosType GetStartPosType(int iPlot) const;
    // XP2 declaration 0x2d0f750
    bool RestoreVisualState();
};

} // namespace GameCore::Map
