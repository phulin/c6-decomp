#pragma once

#include "GameCore/PlotCoord.hpp"
#include "Localization/String.hpp"

#include <EASTL/vector.h>

namespace Serialization { class IStream; class OStream; }
namespace GameCore {
enum class FeatureTypes : int;
enum class TerrainClassTypes : int;
namespace AI { struct ValueManager; }
namespace Map { struct IInstance; }
}

namespace GameCore::Map::Territory {

struct Boundaries {
    Boundaries();
    int north, south, east, west;
    bool operator==(const Boundaries&) const = default;
};

struct Instance {
    Instance();
    Instance(const Instance&);
    ~Instance();
    void Initialize(unsigned id, TerrainClassTypes);
    void Reset();
    void Uninitialize();
    [[nodiscard]] int GetID() const;
    [[nodiscard]] TerrainClassTypes GetPrimaryTerrainClass() const;
    void ChangeCentroid(const PlotCoord&);
    [[nodiscard]] const PlotCoord& GetCentroid() const;
    [[nodiscard]] int GetPlotCount() const;
    void ChangePlotCount(int);
    void ChangeCoastalPlotCount(int);
    void ChangeCoastalHillMountainCount(int);
    [[nodiscard]] int GetRiverEdgeCount() const;
    void ChangeRiverEdgeCount(int);
    [[nodiscard]] int GetTotalNaturalWonders() const;
    void ChangeNaturalWonderCount(int);
    [[nodiscard]] int GetFeatureCount(FeatureTypes) const;
    [[nodiscard]] int GetTotalFeatures() const;
    void ChangeFeatureCount(FeatureTypes, int);
    [[nodiscard]] bool IsLake() const;
    void SetIsLake(bool);
    [[nodiscard]] bool IsSea() const;
    void SetIsSea(bool);
    [[nodiscard]] const Boundaries& GetBoundaries() const;
    void SetBoundaries(const Boundaries&);
    void GetTopAndBottomLatitudes(int* top, int* bottom) const;
    [[nodiscard]] int GetMaxLatitude() const;
    [[nodiscard]] int GetMinLatitude() const;
    [[nodiscard]] const Localization::String& GetName() const;
    void SetName(const Localization::String&);
    bool Read(Serialization::IStream&);
    bool Write(Serialization::OStream&) const;

    int id = -1;
    TerrainClassTypes primary{-1};
    int plots = 0, coastal = 0, coastal_rough = 0, river_edges = 0;
    int natural_wonders = 0, total_features = 0;
    bool lake = false, sea = false;
    eastl::vector<int> feature_counts;
    Boundaries boundaries;
    PlotCoord sum = PlotCoord::Default(), centroid = PlotCoord::Default();
    Localization::String name;

    // Standalone maps supply the services XP2 obtains from the current context.
    const AI::ValueManager* definitions = nullptr;
    const IInstance* geometry = nullptr;

private:
    unsigned FeatureCount() const;
    unsigned FeatureIndex(FeatureTypes) const;
};

} // namespace GameCore::Map::Territory
