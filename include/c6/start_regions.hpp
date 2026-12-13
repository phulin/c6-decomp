#pragma once

#include "c6/map_generation.hpp"
#include "c6/terrain.hpp"

namespace c6::initialization {

struct ContinentStartInfo {
    Id continent, landmass;
    std::uint32_t fertility;
    Id plots;
    terrain::Boundaries bounds;
    ContinentStartInfo();
};

struct StartRegion {
    Id id, landmass, plots, continent;
    std::uint32_t fertility;
    Id divisions;
    terrain::Boundaries bounds;
    bool used, north, south, east, west;

    StartRegion();
    void Initialize(Id id, bool);
    void ChangePlotCount(Id change);
    [[nodiscard]] Id GetContinentType() const;
    void SetContinentType(Id);
    [[nodiscard]] Id GetLandmassID() const;
    void SetLandmassID(Id);
    [[nodiscard]] std::uint32_t GetFertility() const;
    void SetFertility(std::uint32_t);
    [[nodiscard]] const terrain::Boundaries& GetBoundaries() const;
    void SetBoundaries(const terrain::Boundaries&);
    void SetUsed(bool);
    [[nodiscard]] Id GetNumDivisions() const;
    void SetNumDivisions(Id);
    void ChangeNumDivisions(Id);
    void SetChoppedNorthEdge(bool);
    void SetChoppedSouthEdge(bool);
    void SetChoppedEastEdge(bool);
    void SetChoppedWestEdge(bool);
    [[nodiscard]] bool WasChoppedNorthEdge() const;
    [[nodiscard]] bool WasChoppedSouthEdge() const;
    [[nodiscard]] bool WasChoppedEastEdge() const;
    [[nodiscard]] bool WasChoppedWestEdge() const;

#if 0 // XP2 scaffold
// GameCore::Map::StartRegion::Instance
public:
    // XP2 declaration 0x2d03de0
    ~StartRegion();
    // No separate body
    int GetID() const;
    // No separate body
    void SetID(int);
    // No separate body
    int GetPlotCount() const;
    // No separate body
    bool HasBeenUsed() const;
    // No separate body
    int GetTimesChopped() const;
#endif // XP2 scaffold
};

struct FertilityParameters {
    Id gold_exchange = -1, bonus = -1, coast = -1, fresh_water = -1, luxury = -1;
    Id mountain_adjacent = -1, wonder_adjacent = -1, river = -1, snow_ice = -1;
    Id tundra_modifier = -1, strategic = -1, strategic_additional = -1, strategic_range = -1;
};

struct StartRegions {
    using Plot = Map::Plot;
    using Regions = std::vector<StartRegion>;
    struct Landmass { Id id, plots; bool water; };
    struct OceanCandidate {
        Id plot, distance;

        static OceanCandidate* UninitializedMove(OceanCandidate*, OceanCandidate*, OceanCandidate*);
        static OceanCandidate* MoveBackward(OceanCandidate*, OceanCandidate*, OceanCandidate*);
        static OceanCandidate* MoveBackwardGeneric(OceanCandidate*, OceanCandidate*, OceanCandidate*);
        static OceanCandidate* MoveBackwardChooser(OceanCandidate*, OceanCandidate*, OceanCandidate*);
        static OceanCandidate* MoveBackwardImpl(OceanCandidate*, OceanCandidate*, OceanCandidate*);
    };

    const terrain::Builder& terrain;
    const builder::World& build;
    const plot_yield::Rules& yields;
    const Map& map;
    Initializer& game;
    // The host supplies global parameters and active landmasses in container order.
    FertilityParameters parameters{};
    Id major_distance = 0, exclusion_zone = 0;
    std::vector<Landmass> landmasses{};
    std::function<bool(const Plot&)> fresh_water;

    std::vector<ContinentStartInfo> areas;
    Regions majors, minors;
    Id requested;
    std::vector<Id> ocean;
    FertilityParameters weights{};
    Id ice = -1;
    std::uint32_t yield_count = 0;
    std::array<Id, 3> snow{}, tundra{-1, -1, -1};

    explicit StartRegions(const terrain::Builder&);
    void Uninitialize();
    void Initialize();
    [[nodiscard]] Regions& GetMajorStartRegions();
    [[nodiscard]] Regions& GetMinorStartRegions();
    void MarkMajorRegionUsed(Id index);
    [[nodiscard]] Id GetOceanStartTile(Id index) const;
    [[nodiscard]] Id GetTotalOceanStartCandidates(bool reduced) const;
    [[nodiscard]] Id FindNearestCiv(Id plot, std::span<const Id> land, std::span<const Id> sea) const;
    Id PlaceOceanStartCivs(bool reduced, Id count, std::span<const Id> land);

    [[nodiscard]] bool IsTooCloseToRegionEdge(const Plot&, Id region, Id distance) const;
    [[nodiscard]] Id GetRegionEdgePenalty(const Plot&, Id region) const;
    [[nodiscard]] Id GetTooCloseFertilityPenalty(const Plot&, Id region) const;
    [[nodiscard]] Id GetPlotFertility(const Plot&, Id region, bool penalize) const;
    void AddAreaInfo(const Plot&, std::uint32_t fertility);
    void ComputeTileFertilityValues();
    [[nodiscard]] Id FindLargestLandmass() const;
    void CreateMajorRegions(std::uint32_t major_min, std::uint32_t minor_min, Id landmass);
    [[nodiscard]] std::uint32_t GetTotalMapFertility() const;
    [[nodiscard]] std::uint32_t GetTotalMajorRegionFertility() const;
    [[nodiscard]] Id GetNumDivisionsPlanned(bool major) const;
    void ComputeNumMajorDivisionsNeeded(Id count);
    void ComputeNumMinorDivisionsNeeded(Id count);
    [[nodiscard]] Id ComputeRowFertility(Id continent, std::uint32_t landmass,
                                         Id west, Id east, Id south, Id north) const;
    void ChopIntoTwoRegions(bool horizontal, StartRegion&, StartRegion&, Id percent) const;
    void ChopIntoThreeRegions(bool horizontal, StartRegion&, StartRegion&, StartRegion&) const;
    void SubdivideRegion(StartRegion&, bool major);
    void DivideContinentIntoRegions(StartRegion&, bool major);
    void DivideMajorRegions();
    void DivideMinorRegions();
    void RecomputeRegionFertility();
    void DivideMapIntoMajorRegions(Id count, std::uint32_t major_min, std::uint32_t minor_min,
                                   bool largest_only);
    void DivideMapIntoMinorRegions(Id count);

    static bool SameArea(const ContinentStartInfo&, Id landmass, Id continent);
    static bool MatchesContinent(const terrain::Continent&, Id continent);
    static bool MoreFertileArea(const ContinentStartInfo&, const ContinentStartInfo&);
    static bool MajorDivisionPriority(const StartRegion&, const StartRegion&);
    static bool MinorDivisionPriority(const StartRegion&, const StartRegion&);
    static bool MoreFertileMajor(const StartRegion&, const StartRegion&);
    static bool MoreFertileMinor(const StartRegion&, const StartRegion&);
    static bool MoreDistant(const OceanCandidate&, const OceanCandidate&);

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Map::StartPositioner
public:
    // XP2 declaration 0x2d0cf00
    ~StartRegions();
    // XP2 declaration 0x2d0f550
    GameCore::Map::StartPosInfo GetStartPosInfo(int iPlot) const;
    // XP2 declaration 0x2d0f5b0
    GameCore::Map::StartPosType GetStartPosType(int iPlot) const;
    // No separate body
    bool IsStartPos(int) const;
    // No separate body
    int GetStartPosition(GameCore::PlayerTypes) const;
    // No separate body
    int GetStartPositionCount(GameCore::PlayerTypes) const;
    // No separate body
    int GetStartPositionByIndex(int, GameCore::PlayerTypes) const;
    // No separate body
    int GetStartPosition(GameCore::LeaderTypes) const;
    // No separate body
    int GetStartPosition(GameCore::CivilizationTypes) const;
    // XP2 declaration 0x2d0f750
    bool RestoreVisualState();
#endif // XP2 scaffold
};

} // namespace c6::initialization
