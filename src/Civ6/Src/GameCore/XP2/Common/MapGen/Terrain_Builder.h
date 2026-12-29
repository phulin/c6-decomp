#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_Array.h"

using ContinentTypesArray = ::Types::ArrayWrapper<GameCore::ContinentTypes>;

namespace GameCore::Map::Terrain {

struct LandmassContinentPair {
    int m_iLandmassID;
    GameCore::ContinentTypes m_eContinentType;
};

using PlotIndexArray = eastl::vector<int, eastl::allocator>;

using TerrainTypesArray = eastl::vector<GameCore::TerrainTypes, eastl::allocator>;

} // namespace GameCore::Map::Terrain

namespace GameCore::City { class Instance; }
namespace GameCore::Map::Landmass { class Instance; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Map::Terrain { struct LandmassContinentPair; }
namespace GameCore::Player { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace GameCore { class Random; }
namespace GameCore::Unit { class Instance; }
namespace GameCore::Unit { class Placement; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Map::Terrain {

class Builder {
    friend class GameCore::Unit::Placement;
public:
    struct FeatureParam;
    struct FeatureCheckOptions;
private:
    enum class WaterSearchOptions : uint { Ocean = 1, Lake = 2, AnyWater = 3, Shallow = 4, Deep = 8, AnyDepth = 12, AnyWaterAnyDepth = 15, FavorOcean = 16, FavorLake = 32, AnyWaterAnyDepthFavorOcean = 31, };
public:
    struct FeatureParam {
        GameCore::FeatureTypes eFeature;
        GameCore::DirectionTypes eDirection;
        // XP2 declaration 0x2d45630
        FeatureParam();
        // XP2 declaration 0x2cce650
        FeatureParam(GameCore::FeatureTypes feature);
        // XP2 declaration 0x2cce680
        FeatureParam(GameCore::FeatureTypes feature, GameCore::DirectionTypes direction);
    };
    struct FeatureCheckOptions {
        class CheckMultiTiled;
        class IgnoreExistingFeature;
        class CheckMultiTiled {
            enum class Value : bool { False = 0, True = static_cast<bool>(-1), };
        public:
            GameCore::Map::Terrain::Builder::FeatureCheckOptions::CheckMultiTiled::Value bValue;
            // XP2 declaration 0x2cce6d0
            CheckMultiTiled(GameCore::Map::Terrain::Builder::FeatureCheckOptions::CheckMultiTiled::Value eValue);
            // XP2 declaration 0x2d19c90
            operator bool() const;
            // XP2 declaration 0x2cce670
            GameCore::Map::Terrain::Builder::FeatureCheckOptions::CheckMultiTiled & operator=(bool bState);
        };
        class IgnoreExistingFeature {
            enum class Value : bool { False = 0, True = static_cast<bool>(-1), };
        public:
            GameCore::Map::Terrain::Builder::FeatureCheckOptions::IgnoreExistingFeature::Value bValue;
            // XP2 declaration 0x2cce6e0
            IgnoreExistingFeature(GameCore::Map::Terrain::Builder::FeatureCheckOptions::IgnoreExistingFeature::Value eValue);
            // XP2 declaration 0x2d19bb0
            operator bool() const;
            // XP2 declaration 0x2cce660
            GameCore::Map::Terrain::Builder::FeatureCheckOptions::IgnoreExistingFeature & operator=(bool bState);
        };
        GameCore::Map::Terrain::Builder::FeatureCheckOptions::CheckMultiTiled eCheckMultiTiled;
        GameCore::Map::Terrain::Builder::FeatureCheckOptions::IgnoreExistingFeature eIgnoreExistingFeature;
        // XP2 declaration 0x2cce690
        FeatureCheckOptions();
        // XP2 declaration 0x2d73af0
        FeatureCheckOptions(GameCore::Map::Terrain::Builder::FeatureCheckOptions::CheckMultiTiled checkMultiTiled);
        FeatureCheckOptions(GameCore::Map::Terrain::Builder::FeatureCheckOptions::IgnoreExistingFeature);
        // XP2 declaration 0x2d19ba0
        FeatureCheckOptions(GameCore::Map::Terrain::Builder::FeatureCheckOptions::CheckMultiTiled checkMultiTiled, GameCore::Map::Terrain::Builder::FeatureCheckOptions::IgnoreExistingFeature ignoreExistingFeature);
    };
    // XP2 declaration 0x2d14690
    GameCore::Random & GetRandom();
    // XP2 declaration 0x2d146a0
    void SetTerrainType(int iX, int iY, GameCore::TerrainTypes eNewValue);
    // XP2 declaration 0x2d146e0
    void SetTerrainType(GameCore::Map::Plot::Instance * pkPlot, GameCore::TerrainTypes eNewValue);
    // XP2 declaration 0x2d15910
    void SetTerrainType(int iX, int iY, GameCore::TerrainTypes eNewValue, GameCore::ContinentTypes eNewContinentValue);
    // XP2 declaration 0x2d15950
    void SetTerrainType(GameCore::Map::Plot::Instance * pkPlot, GameCore::TerrainTypes eNewValue, GameCore::ContinentTypes eNewContinentValue);
    // XP2 declaration 0x2d15af0
    bool SetFeatureType(int iX, int iY, GameCore::FeatureTypes eNewValue, GameCore::DirectionTypes eDirection);
    // XP2 declaration 0x2d15b30
    bool SetFeatureType(GameCore::Map::Plot::Instance * pkPlot, GameCore::FeatureTypes eNewValue, GameCore::DirectionTypes eDirection);
    // XP2 declaration 0x2d15e60
    bool SetFeatureType(int iX, int iY, GameCore::Map::Terrain::Builder::FeatureParam kFeature);
    // XP2 declaration 0x2d15ea0
    bool SetFeatureType(GameCore::Map::Plot::Instance * pkPlot, GameCore::Map::Terrain::Builder::FeatureParam kFeature);
    // XP2 declaration 0x2d16610
    bool SetMultiTiledFeatureType(const GameCore::Map::Terrain::PlotIndexArray & aPlots, GameCore::Map::Terrain::Builder::FeatureParam kFeature);
    // XP2 declaration 0x2d161c0
    bool GetFeaturePlacementPlotList(int iX, int iY, GameCore::Map::Terrain::Builder::FeatureParam kFeature, GameCore::Map::Terrain::Builder::FeatureCheckOptions kOptions, GameCore::Map::Terrain::PlotIndexArray & aPlots) const;
    // XP2 declaration 0x2d16210
    bool GetFeaturePlacementPlotList(const GameCore::Map::Plot::Instance * pkPlot, GameCore::Map::Terrain::Builder::FeatureParam kFeature, GameCore::Map::Terrain::Builder::FeatureCheckOptions kOptions, GameCore::Map::Terrain::PlotIndexArray & aPlots) const;
    // XP2 declaration 0x2d16520
    bool GetFeaturePlotList(int iX, int iY, GameCore::Map::Terrain::PlotIndexArray & aPlots) const;
    // XP2 declaration 0x2d16550
    bool GetFeaturePlotList(const GameCore::Map::Plot::Instance * pkPlot, GameCore::Map::Terrain::PlotIndexArray & aPlots) const;
    // XP2 declaration 0x2d17660
    bool CanHaveFeature(const GameCore::Map::Plot::Instance * pkPlot, GameCore::FeatureTypes eFeature) const;
    // XP2 declaration 0x2d176c0
    bool CanHaveFeature(const GameCore::Map::Plot::Instance * pkPlot, GameCore::Map::Terrain::Builder::FeatureParam kFeature, GameCore::Map::Terrain::Builder::FeatureCheckOptions kOptions) const;
    // XP2 declaration 0x2d16800
    const GameCore::Map::Plot::Instance * GetInlandCorner(const GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x2d16920
    bool HasCoastAtSECorner(const GameCore::Map::Plot::Instance * pkPlot) const;
    // XP2 declaration 0x2d17ee0
    bool IsNearFeature(const GameCore::Map::Plot::Instance * pkPlot, GameCore::FeatureTypes eNearToFeature) const;
    // XP2 declaration 0x2d17d50
    bool NaturalWonderDistanceCheck(const GameCore::Map::Plot::Instance * pkPlot, GameCore::FeatureTypes eFeature) const;
    // XP2 declaration 0x2d169c0
    void SetNEOfRiver(GameCore::Map::Plot::Instance * pkPlot, bool bNewValue, GameCore::FlowDirectionTypes eRiverDir);
    // XP2 declaration 0x2d16b50
    void SetWOfRiver(GameCore::Map::Plot::Instance * pkPlot, bool bNewValue, GameCore::FlowDirectionTypes eRiverDir);
    // XP2 declaration 0x2d16c50
    void SetNWOfRiver(GameCore::Map::Plot::Instance * pkPlot, bool bNewValue, GameCore::FlowDirectionTypes eRiverDir);
    // XP2 declaration 0x2d16d50
    void SetNEOfCliff(GameCore::Map::Plot::Instance * pkPlot, bool bNewValue);
    // XP2 declaration 0x2d16e80
    void SetWOfCliff(GameCore::Map::Plot::Instance * pkPlot, bool bNewValue);
    // XP2 declaration 0x2d16f20
    void SetNWOfCliff(GameCore::Map::Plot::Instance * pkPlot, bool bNewValue);
    // XP2 declaration 0x2d16fc0
    void SetCliffOnEdge(GameCore::Map::Plot::Instance * pkPlot, GameCore::DirectionTypes eDirection, bool bNewValue);
    // XP2 declaration 0x2d159f0
    void SetContinentType(GameCore::Map::Plot::Instance * pkPlot, GameCore::ContinentTypes eType);
    // XP2 declaration 0x2d17090
    GameCore::ContinentTypes GetClosestContinentType(GameCore::PlotCoord kLocation) const;
    // XP2 declaration 0x2d17170
    GameCore::PlotCoord GetClosestWater(GameCore::PlotCoord kLocation, GameCore::Map::Terrain::Builder::WaterSearchOptions eOptions, int iRange) const;
    // XP2 declaration 0x2d17390
    int GetFractalFlags() const;
    // XP2 declaration 0x2d173c0
    void AnalyzeChokepoints();
    // XP2 declaration 0x2d173e0
    void StampContinents();
    // XP2 declaration 0x2d18040
    bool CanCityRemoveFeature(const GameCore::Map::Plot::Instance * pkPlot, const GameCore::City::Instance & kCity, bool bIgnorePlotOwner) const;
    // XP2 declaration 0x2d188e0
    bool CanUnitRemoveFeature(const GameCore::Map::Plot::Instance * pkPlot, const GameCore::Unit::Instance * pkUnit, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x2d18950
    bool CanUnitAddFeature(GameCore::FeatureTypes eFeature, const GameCore::Map::Plot::Instance * pkPlot, const GameCore::Unit::Instance * pkUnit, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;
private:
    // XP2 declaration 0x2d180d0
    bool CanPlayerRemoveFeature(const GameCore::Map::Plot::Instance * pkPlot, const GameCore::Player::Instance & kPlayer, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x2d189f0
    bool CanPlayerAddFeature(GameCore::FeatureTypes eFeature, const GameCore::Map::Plot::Instance * pkPlot, const GameCore::Player::Instance & kPlayer, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x2d17620
    void StampContinentsByArea(int iDesiredNumContinents, int iMinContinentSize, const ContinentTypesArray aSelectedContinentTypes);
    // XP2 declaration 0x2d17e70
    bool CanHaveMultiTiled(const GameCore::Map::Plot::Instance * pkPlot, GameCore::Map::Terrain::Builder::FeatureParam kFeature, GameCore::Map::Terrain::Builder::FeatureCheckOptions kOptions) const;
    // XP2 declaration 0x2d162b0
    bool GetMultiTileFeaturePlotList(const GameCore::Map::Plot::Instance * pkPlot, GameCore::Map::Terrain::Builder::FeatureParam kFeature, GameCore::Map::Terrain::Builder::FeatureCheckOptions kOptions, GameCore::Map::Terrain::PlotIndexArray & aOutputPlots) const;
    // XP2 declaration 0x2d18b10
    bool GetMultiTileFeaturePlotList_Shape_TwoAdjacent(GameCore::PlotCoord kAnchorLocation, const GameCore::Definition::FeatureReference pkFeature, GameCore::Map::Terrain::Builder::FeatureParam kFeature, GameCore::Map::Terrain::Builder::FeatureCheckOptions kOptions, GameCore::Map::Terrain::PlotIndexArray & aOutputPlots) const;
    // XP2 declaration 0x2d18c70
    bool GetMultiTileFeaturePlotList_Shape_ThreeAdjacent(GameCore::PlotCoord kAnchorLocation, const GameCore::Definition::FeatureReference pkFeature, GameCore::Map::Terrain::Builder::FeatureParam kFeature, GameCore::Map::Terrain::Builder::FeatureCheckOptions kOptions, GameCore::Map::Terrain::PlotIndexArray & aOutputPlots) const;
    // XP2 declaration 0x2d18e40
    bool GetMultiTileFeaturePlotList_Shape_ThreeTriangle(GameCore::PlotCoord kAnchorLocation, const GameCore::Definition::FeatureReference pkFeature, GameCore::Map::Terrain::Builder::FeatureParam kFeature, GameCore::Map::Terrain::Builder::FeatureCheckOptions kOptions, GameCore::Map::Terrain::PlotIndexArray & aOutputPlots) const;
    // XP2 declaration 0x2d19020
    bool GetMultiTileFeaturePlotList_Shape_FourL(GameCore::PlotCoord kAnchorLocation, const GameCore::Definition::FeatureReference pkFeature, GameCore::Map::Terrain::Builder::FeatureParam kFeature, GameCore::Map::Terrain::Builder::FeatureCheckOptions kOptions, GameCore::Map::Terrain::PlotIndexArray & aOutputPlots) const;
    // XP2 declaration 0x2d19260
    bool GetMultiTileFeaturePlotList_Shape_FourParallelogram(GameCore::PlotCoord kAnchorLocation, const GameCore::Definition::FeatureReference pkFeature, GameCore::Map::Terrain::Builder::FeatureParam kFeature, GameCore::Map::Terrain::Builder::FeatureCheckOptions kOptions, GameCore::Map::Terrain::PlotIndexArray & aOutputPlots) const;
    // XP2 declaration 0x2d15eb0
    bool SetMultiTiledFeatureType(GameCore::Map::Plot::Instance * pkPlot, GameCore::Map::Terrain::Builder::FeatureParam kFeature);
    // XP2 declaration 0x2d15b60
    bool _SetFeatureType(GameCore::Map::Plot::Instance * pkPlot, GameCore::Map::Terrain::Builder::FeatureParam kFeature, uint uiMultiTileIndex);
    // XP2 declaration 0x2d15f60
    void RemoveFeature(GameCore::Map::Plot::Instance * pkPlot, uint uiMultiTileIndex);
    // XP2 declaration 0x2d14770
    bool _SetTerrainType(GameCore::Map::Plot::Instance * pkPlot, GameCore::TerrainTypes eNewValue);
    // XP2 declaration 0x2d15250
    void OnTerrainOrFeatureChanged(GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x2d194c0
    GameCore::ContinentTypes FindClosestPrimaryContinent(GameCore::Map::Landmass::Instance * pkLandmass, eastl::vector<GameCore::Map::Terrain::LandmassContinentPair, eastl::allocator> & aLargestLandmasses);
    // XP2 declaration 0x2d16ac0
    static void SendRiverChangedEvent(const GameCore::Map::Plot::Instance * pkPlot, GameCore::DirectionTypes eEdge, bool bAdded);
    // XP2 declaration 0x2d16df0
    static void SendCliffChangedEvent(const GameCore::Map::Plot::Instance * pkPlot, GameCore::DirectionTypes eEdge, bool bAdded);
};

} // namespace GameCore::Map::Terrain

namespace GameCore::Map {

// Linux XP2 RVA 0x2cce690
inline Terrain::Builder::FeatureCheckOptions::FeatureCheckOptions()
    : eCheckMultiTiled(decltype(CheckMultiTiled::bValue)::True),
      eIgnoreExistingFeature(decltype(IgnoreExistingFeature::bValue)::False) {}

// Linux XP2 RVA 0x2d73af0
inline Terrain::Builder::FeatureCheckOptions::FeatureCheckOptions(CheckMultiTiled checkMultiTiled)
    : eCheckMultiTiled(checkMultiTiled), eIgnoreExistingFeature(decltype(IgnoreExistingFeature::bValue)::False) {}

// Linux XP2 RVA 0x2cce650
inline Terrain::Builder::FeatureParam::FeatureParam(GameCore::FeatureTypes feature) : eFeature(feature), eDirection(DirectionTypes::NO_DIRECTION) {}

// Linux XP2 RVA 0x2cce680
inline Terrain::Builder::FeatureParam::FeatureParam(GameCore::FeatureTypes feature, GameCore::DirectionTypes direction) : eFeature(feature), eDirection(direction) {}

// Linux XP2 RVA 0x2d19c90
inline Terrain::Builder::FeatureCheckOptions::CheckMultiTiled::operator bool() const {
    return static_cast<bool>(bValue);
}

// Linux XP2 RVA 0x2d19bb0
inline Terrain::Builder::FeatureCheckOptions::IgnoreExistingFeature::operator bool() const {
    return static_cast<bool>(bValue);
}

} // namespace GameCore::Map

#include "Civ6/Src/GameCore/Core/Common/Map_FeaturePlots.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCoreTypes_Conversion.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_Remove.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/Core/Common/Feature_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
namespace GameCore::Map::Terrain {
inline bool Builder::GetFeaturePlotList(int iX, int iY, PlotIndexArray & aPlots) const {
    return GetFeaturePlotList(Map::Get().GetPlot(iX, iY), aPlots);
}
}
namespace GameCore::Map::Terrain {
inline bool Builder::GetFeaturePlotList(const Map::Plot::Instance * pkPlot, PlotIndexArray & aPlots) const {
    aPlots.clear();
    if (pkPlot->GetFeatureType() == static_cast<FeatureTypes>(-1)) return false;
    const auto feature = pkPlot->GetFeature();
    const auto* layout = feature.GetLayout();
    if (!layout) {
        aPlots.push_back(pkPlot->GetIndex());
        return true;
    }
    const auto& plots = layout->GetPlots();
    for (auto plot = plots.begin(), end = plots.end(); plot != end; ++plot)
        aPlots.push_back(static_cast<int>(*plot));
    return true;
}
}

namespace GameCore::Map::Terrain {
inline void Builder::SetTerrainType(int iX, int iY, TerrainTypes eNewValue) {
    SetTerrainType(Context::Globals::EditMap()->EditPlot(iX, iY), eNewValue);
}
}
namespace GameCore::Map::Terrain {
inline void Builder::SetTerrainType(int iX, int iY, TerrainTypes eNewValue, ContinentTypes eNewContinentValue) {
    SetTerrainType(Context::Globals::EditMap()->EditPlot(iX, iY), eNewValue, eNewContinentValue);
}
}
namespace GameCore::Map::Terrain {
inline bool Builder::SetFeatureType(int iX, int iY, FeatureTypes eNewValue, DirectionTypes eDirection) {
    return SetFeatureType(Map::EditInstance().EditPlot(iX, iY), eNewValue, eDirection);
}
}
namespace GameCore::Map::Terrain {
inline bool Builder::SetFeatureType(int iX, int iY, Builder::FeatureParam kFeature) {
    return SetFeatureType(Map::EditInstance().EditPlot(iX, iY), kFeature);
}
}
