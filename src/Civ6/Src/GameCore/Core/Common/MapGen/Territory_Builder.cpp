#include "CivTech/Libs/Platform/Common/Platform_dprintf.h"

#include "CivTech/Libs/Math/Common/Math_Hex.h"

#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Territory_Builder.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"

#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"

#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.h"

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Map_FeaturePlots.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Landmass_Container.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Landmass.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Territory_Container.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Territory.h"

#include <cstddef>

#include <cstdint>

#include <cstring>

namespace GameCore::Map {

 class IInstance;

} // namespace GameCore::Map

namespace GameCore::Map::Territory {

 class Builder;

} // namespace GameCore::Map::Territory

#include "CivTech/Libs/Math/Common/Math_HexGrid.h"

#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"

#include "CivTech/Libs/Types/Types_Array.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Map::Territory {

class OceanSplitter {
    struct MarkData;
public:
    struct FloodFillNode;
private:
    using MarkGrid = ::Hex::HexGridData<GameCore::Map::Territory::OceanSplitter::MarkData, ::Hex::SquareGridPolicyX_OptionalWrapX>;
    using DynamicMarkGrid = ::Hex::DynamicHexGrid<::Hex::HexGridData<GameCore::Map::Territory::OceanSplitter::MarkData, ::Hex::SquareGridPolicyX_OptionalWrapX>, ::Platform::HeapAllocator<0, 0> >;
    struct MarkData {
        uint8 mMark;
        // XP2 declaration 0x2d1cf70
        MarkData();
        // XP2 declaration 0x2d1d090
        MarkData(uint8 m);
    };
    GameCore::Map::Territory::Builder * m_pBuilder;
    GameCore::Map::IInstance * m_pMap;
    GameCore::Map::Territory::OceanSplitter::DynamicMarkGrid m_kTerrainGrid;
    GameCore::Map::Territory::OceanSplitter::DynamicMarkGrid m_kTempGridA;
    GameCore::Map::Territory::OceanSplitter::DynamicMarkGrid m_kTempGridB;
public:
    struct FloodFillNode {
        HEXVec_i hiPos;
        int iDistance;
    };
private:
    ::Types::DynamicArray<GameCore::Map::Territory::OceanSplitter::FloodFillNode, ::Platform::HeapAllocator<0, 0>, false> m_aStack;
    ::Types::DynamicArray<GameCore::Map::Territory::OceanSplitter::FloodFillNode, ::Platform::HeapAllocator<0, 0>, false> m_aSingularPoints;
public:
    // XP2 declaration 0x2d1bfc0
    OceanSplitter(GameCore::Map::Territory::Builder * pBuilder);
    // XP2 declaration 0x2d1cca0
    ~OceanSplitter();
    // XP2 declaration 0x2d1c140
    bool SubdivideLandmassIntoTerritories(int iLandmassID);
private:
    // XP2 declaration 0x2d1d1b0
    uint AppendFloodfillSeedLocationsFromMarkBoundary(uint nStartPosition, uint8 mFirstMark, uint8 mSecondMark, GameCore::Map::Territory::OceanSplitter::MarkGrid & kGrid, uint8 mMark);
    // XP2 declaration 0x2d1d600
    void SetFloodfillSeedLocation(uint nPosition, HEXVec_i hiSeed, GameCore::Map::Territory::OceanSplitter::MarkGrid & kGrid, uint8 mMark);
    // XP2 declaration 0x2d1d660
    uint ExecuteFloodfill(GameCore::Map::Territory::OceanSplitter::MarkGrid & kGrid, uint nSeedLocations, uint8 mOld);
    // XP2 declaration 0x2d1d390
    uint ExecuteFloodfillWithRange(GameCore::Map::Territory::OceanSplitter::MarkGrid & kGrid, uint nSeedLocations, int iMaxDistance, uint8 mOld);
    // XP2 declaration 0x2d1db60
    uint FindSingularPoints(GameCore::Map::Territory::OceanSplitter::MarkGrid & kGrid, uint nSeedLocations, uint8 mOld);
    // XP2 declaration 0x2d1d540
    bool FindMark(HEXVec_i & hOut, const GameCore::Map::Territory::OceanSplitter::MarkGrid & kGrid, uint8 mMark);
    // XP2 declaration 0x2d1da10
    uint CountMark(const GameCore::Map::Territory::OceanSplitter::MarkGrid & kGrid, uint mMark);
    // XP2 declaration 0x2d1d160
    void CopyMarkGrid(GameCore::Map::Territory::OceanSplitter::MarkGrid & kDst, GameCore::Map::Territory::OceanSplitter::MarkGrid & kSrc);
    // XP2 declaration 0x2d1d950
    uint ReplaceMark(GameCore::Map::Territory::OceanSplitter::MarkGrid & kGrid, uint8 mOldMark, uint8 mNewMark);
    // XP2 declaration 0x2d1d820
    void BuildTerritoryFromMark(const GameCore::Map::Territory::OceanSplitter::MarkGrid & kGrid, uint8 mMark, bool bIsSea);
    // XP2 declaration 0x2d1d0a0
    // XP2 declaration 0x2d1dab0
    template<class MethodT0>
    uint MarkTiles(GameCore::Map::Territory::OceanSplitter::MarkGrid & kGrid, uint8 mOutMark, const MethodT0 kPredicate);
};

} // namespace GameCore::Map::Territory

#include "CivTech/Libs/Platform/Common/Platform_Assert.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCoreTypes_Conversion.h"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"

#include "EASTL/sort.h"

#include "CivTech/Libs/Types/Types_FastDelegate.h"

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

#include "CivTech/Libs/Platform/Common/Platform_Time.h"

#include "CivTech/Libs/Types/Types_Vector.h"

#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"

#include "CivTech/Libs/DataVariant/Data_Variant.h"

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"

#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"

#include "Civ6/Src/GameCore/Shared/Optional.h"

#include "Civ6/Src/GameCore/Core/Common/Pathfinder_NodeVector.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "Civ6/Src/GameCore/Shared/Random.h"

#include "Civ6/Src/GameCore/Shared/SharedParameters.h"

#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"

#include "Civ6/Src/GameCore/Shared/GameAttribute.h"

#include "CivTech/Libs/AutoVariable/FAutoArchive.h"

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"

#include "CivTech/Libs/Types/Types_BlockAllocator.h"

#include "CivTech/Libs/Types/Types_Pair.h"

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"

#include "CivTech/Libs/Types/Types_BaseMath.h"

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"

#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

namespace Platform {

void* memcpy(void* destination, const void* source, size_t bytes);

} // namespace Platform

inline void GameCore::Map::Territory::OceanSplitter::SetFloodfillSeedLocation(
    uint nPosition, HEXVec_i hiSeed, MarkGrid& kGrid, uint8 mMark) {
    m_aStack[nPosition].hiPos = hiSeed;
    m_aStack[nPosition].iDistance = 0;
    kGrid.GetValue(hiSeed).mMark = mMark;
}

inline uint GameCore::Map::Territory::OceanSplitter::ReplaceMark(
    MarkGrid& kGrid, uint8 mOldMark, uint8 mNewMark) {
    const FGXInt2 dimensions = m_pMap->GetGridDimensions();
    uint count = 0;
    for (int y = 0; y < dimensions.j; ++y) {
        for (int x = 0; x < dimensions.i; ++x) {
            if (kGrid.GetValueFromIndex(x, y).mMark != mOldMark) continue;
            kGrid.SetValueFromIndex(x, y, MarkData(mNewMark));
            ++count;
        }
    }
    return count;
}

// Linux XP2 RVA 0x2d1bfc0
inline GameCore::Map::Territory::OceanSplitter::OceanSplitter(GameCore::Map::Territory::Builder* pBuilder)
    : m_pBuilder(pBuilder), m_kTerrainGrid(), m_kTempGridA(), m_kTempGridB(),
      m_aStack(Platform::HeapAllocator<0, 0>()),
      m_aSingularPoints(Platform::HeapAllocator<0, 0>()) {
    m_pMap = &pBuilder->EditParent();
    const FGXInt2 dimensions = m_pMap->GetGridDimensions();
    const bool wrapX = m_pMap->IsWrapX();
    m_kTerrainGrid.Resize(dimensions);
    m_kTerrainGrid.SetWrapX(wrapX);
    m_kTempGridA.Resize(dimensions);
    m_kTempGridA.SetWrapX(wrapX);
    m_kTempGridB.Resize(dimensions);
    m_kTempGridB.SetWrapX(wrapX);
    m_aStack.resize(dimensions.i * dimensions.j);
    m_aSingularPoints.resize(dimensions.i * dimensions.j);
}

inline uint GameCore::Map::Territory::OceanSplitter::AppendFloodfillSeedLocationsFromMarkBoundary(
    uint nStartPosition, uint8 mFirstMark, uint8 mSecondMark, MarkGrid& kGrid, uint8 mMark) {
    const FGXInt2 dimensions = kGrid.GetDims();
    FGXInt2 position;
    position.j = 0;
    for (; position.j < dimensions.j; ++position.j) {
        position.i = 0;
        for (; position.i < dimensions.i; ++position.i) {
            if (kGrid.GetValue(position).mMark != mFirstMark) continue;
            HEXVec_i hex = kGrid.ToHexFromGrid(position);
            for (uint direction = 0; direction < 6; ++direction) {
                const HEXVec_i& translation = HEXVec_i::TRANSLATIONS[direction];
                HEXVec_i neighbor(hex.i + translation.i, hex.j + translation.j,
                                  hex.k + translation.k);
                const FGXInt2 neighborPosition = kGrid.ToGridFromHex(neighbor);
                if (!kGrid.IsPositionValid(neighborPosition)) continue;
                if (kGrid.GetValue(neighborPosition).mMark != mSecondMark) continue;
                m_aStack[nStartPosition].hiPos = hex;
                m_aStack[nStartPosition].iDistance = 0;
                ++nStartPosition;
                kGrid.GetValue(position).mMark = mMark;
                break;
            }
        }
    }
    return nStartPosition;
}

inline bool GameCore::Map::Territory::OceanSplitter::FindMark(
    HEXVec_i& hOut, const MarkGrid& kGrid, uint8 mMark) {
    const FGXInt2 dimensions = kGrid.GetDims();
    FGXInt2 position;
    position.j = 0;
    for (; position.j < dimensions.j; ++position.j) {
        position.i = 0;
        for (; position.i < dimensions.i; ++position.i) {
            if (kGrid.GetValue(position).mMark == mMark) {
                hOut = kGrid.ToHexFromGrid(position);
                return true;
            }
        }
    }
    return false;
}

inline uint GameCore::Map::Territory::OceanSplitter::CountMark(const MarkGrid& kGrid, uint mMark) {
    const FGXInt2 dimensions = kGrid.GetDims();
    FGXInt2 position;
    position.j = 0;
    uint count = 0;
    for (; position.j < dimensions.j; ++position.j) {
        position.i = 0;
        for (; position.i < dimensions.i; ++position.i) {
            if (kGrid.GetValue(position).mMark == mMark) ++count;
        }
    }
    return count;
}

// Linux XP2 RVA 0x2d1d390
inline uint GameCore::Map::Territory::OceanSplitter::ExecuteFloodfillWithRange(
    MarkGrid& kGrid, uint nSeedLocations, int iMaxDistance, uint8 mOld) {
    uint iStart = 0;
    uint iEnd = nSeedLocations;
    while (iEnd > iStart) {
        const FloodFillNode& kCurr = m_aStack[iStart];
        const HEXVec_i hiCurr = kCurr.hiPos;
        FGXInt2 i2Curr = kGrid.ToGridFromHex(hiCurr);
        ++iStart;
        if (kCurr.iDistance + 1 >= iMaxDistance) break;
        for (uint i = 0; i < 6; ++i) {
            const HEXVec_i& translation = HEXVec_i::TRANSLATIONS[i];
            HEXVec_i hiNeighbor(hiCurr.i + translation.i, hiCurr.j + translation.j,
                                hiCurr.k + translation.k);
            FGXInt2 i2Neighbor = kGrid.ToGridFromHex(hiNeighbor);
            if (!kGrid.IsPositionValid(i2Neighbor)) continue;
            MarkData& kCell = kGrid.GetValue(i2Neighbor);
            if (kCell.mMark != mOld) continue;
            kCell.mMark = kGrid.GetValue(i2Curr).mMark;
            m_aStack[iEnd].hiPos = hiNeighbor;
            m_aStack[iEnd].iDistance = kCurr.iDistance + 1;
            ++iEnd;
        }
    }
    return iEnd;
}

// Linux XP2 RVA 0x2d1d660
inline uint GameCore::Map::Territory::OceanSplitter::ExecuteFloodfill(
    MarkGrid& kGrid, uint nSeedLocations, uint8 mOld) {
    uint iStart = 0;
    uint iEnd = nSeedLocations;
    while (iEnd > iStart) {
        const FloodFillNode& kCurr = m_aStack[iStart];
        const HEXVec_i hiCurr = kCurr.hiPos;
        FGXInt2 i2Curr = kGrid.ToGridFromHex(hiCurr);
        ++iStart;
        for (uint i = 0; i < 6; ++i) {
            const HEXVec_i& translation = HEXVec_i::TRANSLATIONS[i];
            HEXVec_i hiNeighbor(hiCurr.i + translation.i, hiCurr.j + translation.j,
                                hiCurr.k + translation.k);
            FGXInt2 i2Neighbor = kGrid.ToGridFromHex(hiNeighbor);
            if (!kGrid.IsPositionValid(i2Neighbor)) continue;
            MarkData& kCell = kGrid.GetValue(i2Neighbor);
            if (kCell.mMark != mOld) continue;
            kCell.mMark = kGrid.GetValue(i2Curr).mMark;
            m_aStack[iEnd].hiPos = hiNeighbor;
            m_aStack[iEnd].iDistance = kCurr.iDistance + 1;
            ++iEnd;
        }
    }
    return iEnd;
}

// Linux XP2 RVA 0x2d1db60
inline uint GameCore::Map::Territory::OceanSplitter::FindSingularPoints(
    MarkGrid& kGrid, uint nSeedLocations, uint8 mOld) {
    uint iSingularPoints = 0;
    uint iStart = 0;
    uint iEnd = nSeedLocations;
    while (iEnd > iStart) {
        const FloodFillNode& kCurr = m_aStack[iStart];
        const HEXVec_i hiCurr = kCurr.hiPos;
        FGXInt2 i2Curr = kGrid.ToGridFromHex(hiCurr);
        ++iStart;
        uint iAddedNeighbors = 0;
        for (uint i = 0; i < 6; ++i) {
            const HEXVec_i& translation = HEXVec_i::TRANSLATIONS[i];
            HEXVec_i hiNeighbor(hiCurr.i + translation.i, hiCurr.j + translation.j,
                                hiCurr.k + translation.k);
            FGXInt2 i2Neighbor = kGrid.ToGridFromHex(hiNeighbor);
            if (!kGrid.IsPositionValid(i2Neighbor)) continue;
            MarkData& kCell = kGrid.GetValue(i2Neighbor);
            if (kCell.mMark != mOld) continue;
            kCell.mMark = kGrid.GetValue(i2Curr).mMark;
            m_aStack[iEnd].hiPos = hiNeighbor;
            m_aStack[iEnd].iDistance = kCurr.iDistance + 1;
            ++iEnd;
            ++iAddedNeighbors;
        }
        if (!iAddedNeighbors && kCurr.iDistance > 0) {
            m_aSingularPoints[iSingularPoints] = kCurr;
            ++iSingularPoints;
        }
    }
    return iSingularPoints;
}

inline void GameCore::Map::Territory::OceanSplitter::BuildTerritoryFromMark(
    const MarkGrid& kGrid, uint8 mMark, bool bIsSea) {
    const GameCore::TerrainClassTypes terrainClass =
        GameCore::Types::GetIndex(GameCore::TerrainClassTypes::TERRAIN_CLASS_WATER);
    GameCore::Map::Territory::Container& container =
        GameCore::Map::Territory::Container::Edit(m_pMap);
    GameCore::Map::Territory::Instance* territory = container.Add();
    territory->Initialize(territory->GetID(), terrainClass);
    territory->SetIsSea(bIsSea);
    const FGXInt2 dimensions = m_pMap->GetGridDimensions();
    for (int y = 0; y < dimensions.j; ++y) {
        for (int x = 0; x < dimensions.i; ++x) {
            if (kGrid.GetValueFromIndex(x, y).mMark != mMark) continue;
            GameCore::PlotCoord plot(x, y);
            m_pBuilder->AddPlotToTerritory(&container, territory, plot);
        }
    }
}

namespace GameCore::Map::Territory {

inline OceanSplitter::~OceanSplitter() {}

} // namespace GameCore::Map::Territory

// Use the existing instantiation in Platform/StaticHeapAllocator.cpp for the water region vector.

// Linux XP2 RVA 0x2d1a340
void GameCore::Map::Territory::Builder::RegisterComponent(
    const char * pszComponentID, GameCore::Map::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = GameCore::Map::EditInstance().RegisterComponent(pszComponentID, kFunc);
}

namespace GameCore::Map::Territory {

// Linux XP2 RVA 0x2d1a3b0
GameCore::Map::Territory::Builder * Builder::CreateComponent(GameCore::Map::IInstance * owner) {
    return new (Platform::GetMemBlockType(),
        C6_GAME_FILE(R"(Core\Common\MapGen\Territory_Builder.cpp)", "Core/Common/MapGen/Territory_Builder.cpp"),
        29, 0x33, 0) Builder(owner);
}

// Linux XP2 RVA 0x2d1a430
Builder::Builder(GameCore::Map::IInstance * owner)
    : IInstance(owner), m_pkTerritoryFinder(nullptr) {}

// Linux XP2 RVA 0x2d1a4e0
void Builder::Initialize(GameCore::Map::IInstance * pkParent) {
    m_pkParent = pkParent;
    if (!GetParent().GetPlotCount()) return;

    if (m_pkTerritoryFinder) {
        if (m_pkTerritoryFinder->GetWidth() != m_pkParent->GetGridWidth() ||
            m_pkTerritoryFinder->GetHeight() != m_pkParent->GetGridHeight()) {
            delete m_pkTerritoryFinder;
            m_pkTerritoryFinder = nullptr;
        } else {
            m_pkTerritoryFinder->SetWrap(m_pkParent->IsWrapX(), m_pkParent->IsWrapY());
            m_pkTerritoryFinder->ForceReset();
        }
    }

    if (!m_pkTerritoryFinder) {
        m_pkTerritoryFinder = new GameCore::Pathfinder::Instance;
        GameCore::Pathfinder::InitializationParameters kParams;
        kParams.iColumns = m_pkParent->GetGridWidth();
        kParams.iRows = m_pkParent->GetGridHeight();
        kParams.bWrapX = m_pkParent->IsWrapX();
        kParams.bWrapY = m_pkParent->IsWrapY();
        kParams.IsPathDestDelegate = fastdelegate::MakeDelegate(this, &Builder::PathDest);
        kParams.ValidDelegate = fastdelegate::MakeDelegate(this, &Builder::TerritoryValid);
        kParams.NotifyListDelegate = fastdelegate::MakeDelegate(this, &Builder::JoinTerritory);
        m_pkTerritoryFinder->Initialize(kParams);
    }

    m_MapGenerationCompleteSignal.Unsubscribe();
    m_MapGenerationCompleteSignal = EditParent().GetGame()->GetSignals().OnMapGenerationComplete.Subscribe(
        GameCore::Message::Slot<Builder, void, GameCore::Configuration::MapSourceTypes>(
            this, &Builder::OnMapGenerationComplete));
}

} // namespace GameCore::Map::Territory

namespace GameCore::Map {

// Linux XP2 RVA 0x2d1a8f0
void Territory::Builder::Uninitialize() {
    m_MapGenerationCompleteSignal.Unsubscribe();
}

} // namespace GameCore::Map

// Linux XP2 RVA 0x2d1a900
void GameCore::Map::Territory::Builder::Reset() {
}

namespace GameCore::Map::Territory {

// Linux XP2 RVA 0x2d1a910
void Builder::Recalculate() {
    Container::Edit(EditParent()).Reset();
    Calculate();
}

// Linux XP2 RVA 0x2d1a940
void Builder::Calculate() {
    {
        Platform::SimpleTimer kTimer;
        BuildBodiesOfWater();
        Platform::dprintf("Territory::Builder::BuildBodiesOfWater() took %0.3fms\n", kTimer.Peek() * 1000.0);
    }

    const int iPlotCount = m_pkParent->GetPlotCount();
    m_pkTerritoryFinder->SetValidDelegate(fastdelegate::MakeDelegate(this, &Builder::TerritoryValid));
    m_pkTerritoryFinder->SetNotifyListDelegate(fastdelegate::MakeDelegate(this, &Builder::JoinTerritory));
    GameCore::Map::Territory::Container & kTerritoryContainer = Container::Edit(EditParent());

    for (int iI = 0; iI < iPlotCount; ++iI) {
        GameCore::Map::Plot::Instance * pLoopPlot = m_pkParent->EditPlotUnchecked(iI);
        if (!pLoopPlot) continue;

        GameCore::Map::Territory::Instance * pTerritory = kTerritoryContainer.EditAtPlot(iI);
        if (!pTerritory) {
            pTerritory = kTerritoryContainer.Add();
            pTerritory->Initialize(pTerritory->GetID(), pLoopPlot->GetTerrainClassType());
            kTerritoryContainer.SetAtPlot(iI, pTerritory);
            m_pkBuildTerritory = pTerritory;
            m_pkTerritoryFinder->GeneratePath(pLoopPlot->GetX(), pLoopPlot->GetY(), -1, -1, 0, false);
            GameCore::Map::Territory::Boundaries boundaries;
            boundaries.m_iEastEdge = pLoopPlot->GetX();
            boundaries.m_iWestEdge = pLoopPlot->GetX();
            boundaries.m_iNorthEdge = pLoopPlot->GetY();
            boundaries.m_iSouthEdge = pLoopPlot->GetY();
            pTerritory->SetBoundaries(boundaries);
        } else {
            GameCore::Map::Territory::Boundaries boundaries = pTerritory->GetBoundaries();
            const int iX = pLoopPlot->GetX();
            const int iY = pLoopPlot->GetY();
            if (iX < boundaries.m_iWestEdge) boundaries.m_iWestEdge = iX;
            else if (iX > boundaries.m_iEastEdge) boundaries.m_iEastEdge = iX;
            else if (iY < boundaries.m_iSouthEdge) boundaries.m_iSouthEdge = iY;
            else if (iY > boundaries.m_iNorthEdge) boundaries.m_iNorthEdge = iY;
            pTerritory->SetBoundaries(boundaries);
        }
    }
}

// Linux XP2 RVA 0x3c00594
uint Builder::ms_uiComponentIndex = ~0u;

} // namespace GameCore::Map::Territory

// Linux XP2 RVA 0x2d1cf70
inline GameCore::Map::Territory::OceanSplitter::MarkData::MarkData() : mMark(0) {}

// Linux XP2 RVA 0x2d1d090
inline GameCore::Map::Territory::OceanSplitter::MarkData::MarkData(uint8 mark) : mMark(mark) {}

// Linux XP2 RVA 0x2d1c140
inline bool GameCore::Map::Territory::OceanSplitter::SubdivideLandmassIntoTerritories(int iLandmassID) {
    const uint8 water = 0xff;
    const uint8 outside = 0xfe;
    const uint8 fringe = 0xfd;
    const uint8 deep = 0xfc;
    const uint8 margin = 0xfb;
    const uint8 shallow = 0xfa;
    m_kTerrainGrid.SetAll(MarkData(outside));
    // Linux XP2 RVA 0x2d1de30
    if (MarkTiles(m_kTerrainGrid, water, [this, iLandmassID](int x, int y) { const GameCore::Map::Plot::Instance* plot = m_pMap->GetPlotUnchecked(x, y); return plot->GetLandmass()->GetID() == iLandmassID; })) {
        MarkGrid& grid = m_kTempGridA;
        CopyMarkGrid(grid, m_kTerrainGrid);

        uint seeds = AppendFloodfillSeedLocationsFromMarkBoundary(0, water, outside, grid, fringe);
        ExecuteFloodfillWithRange(grid, seeds, 3, water);
        for (;;) {
            HEXVec_i hex;
            if (!FindMark(hex, grid, water)) break;
            SetFloodfillSeedLocation(0, hex, grid, deep);
            if (ExecuteFloodfill(grid, 1, water) <= 4) {
                SetFloodfillSeedLocation(0, hex, grid, fringe);
                ExecuteFloodfill(grid, 1, deep);
            }
        }
        seeds = AppendFloodfillSeedLocationsFromMarkBoundary(0, fringe, deep, grid, margin);
        ExecuteFloodfillWithRange(grid, seeds, 3, fringe);
        seeds = AppendFloodfillSeedLocationsFromMarkBoundary(0, margin, fringe, grid, water);
        ExecuteFloodfillWithRange(grid, seeds, 2, fringe);
        for (;;) {
            HEXVec_i hex;
            if (!FindMark(hex, grid, fringe)) break;
            SetFloodfillSeedLocation(0, hex, grid, shallow);
            if (ExecuteFloodfill(grid, 1, fringe) <= 4) {
                SetFloodfillSeedLocation(0, hex, grid, water);
                ExecuteFloodfill(grid, 1, shallow);
            }
        }

        seeds = AppendFloodfillSeedLocationsFromMarkBoundary(0, margin, water, grid, margin);
        seeds = AppendFloodfillSeedLocationsFromMarkBoundary(seeds, shallow, water, grid, shallow);
        ExecuteFloodfill(grid, seeds, water);
        AppendFloodfillSeedLocationsFromMarkBoundary(0, shallow, outside, grid, fringe);
        uint seas = 0;
        for (;;) {
            HEXVec_i hex;
            if (!FindMark(hex, grid, shallow)) break;
            SetFloodfillSeedLocation(0, hex, grid, static_cast<uint8>(seas));
            if (ExecuteFloodfill(grid, 1, shallow) <= 2) {
                SetFloodfillSeedLocation(0, hex, grid, fringe);
                ExecuteFloodfill(grid, 1, static_cast<uint8>(seas));
                continue;
            }
            ++seas;
            if (seas > 0xf8) break;
        }
        seeds = 0;
        for (uint8 mark = 0; mark < seas; ++mark)
            seeds = AppendFloodfillSeedLocationsFromMarkBoundary(seeds, mark, fringe, grid, mark);
        ExecuteFloodfill(grid, seeds, fringe);
        for (uint8 mark = 0; mark < seas; ++mark) {
            HEXVec_i hex;
            if (!FindMark(hex, grid, mark)) continue;
            BuildTerritoryFromMark(grid, mark, true);
            SetFloodfillSeedLocation(0, hex, grid, outside);
            const uint tiles = ExecuteFloodfill(grid, 1, mark);
            Platform::dprintf("Created sea %u with %u tiles\n", mark, tiles);
        }
        for (;;) {
            HEXVec_i hex;
            if (!FindMark(hex, grid, fringe)) break;
            SetFloodfillSeedLocation(0, hex, grid, 0);
            const uint tiles = ExecuteFloodfill(grid, 1, fringe);
            BuildTerritoryFromMark(grid, 0, true);
            Platform::dprintf("Reclaimed sea with %u tiles\n", tiles);
            SetFloodfillSeedLocation(0, hex, grid, outside);
            ExecuteFloodfill(grid, 1, 0);
        }

        ReplaceMark(grid, deep, water);
        ReplaceMark(grid, margin, water);
        CountMark(grid, outside);
        CountMark(grid, water);
        CopyMarkGrid(m_kTerrainGrid, grid);
        // Linux XP2 RVA 0x2d1de90
        MarkTiles(grid, 1, [this](int x, int y) {
            if (m_kTempGridA.GetValueFromIndex(x, y).mMark == 0xfe) return false;
            return m_pMap->GetPlotUnchecked(x, y)->IsImpassable();
        });
        seeds = AppendFloodfillSeedLocationsFromMarkBoundary(0, water, outside, grid, 0);
        seeds = AppendFloodfillSeedLocationsFromMarkBoundary(seeds, water, 1, grid, 0);
        const uint points = FindSingularPoints(grid, seeds, water);
        if (!points) {
            BuildTerritoryFromMark(grid, 0, true);
            Platform::dprintf("Region is too small\n");
            return true;
        }

        CopyMarkGrid(grid, m_kTerrainGrid);
        for (uint i = 0; i < points; ++i) {
            const FloodFillNode& point = m_aSingularPoints[i];
            if (point.iDistance >= 4) grid.SetValue(point.hiPos, MarkData(0));
        }
        uint8 limit = 1;
        for (;;) {
            HEXVec_i hex;
            if (!FindMark(hex, grid, 0)) break;
            SetFloodfillSeedLocation(0, hex, grid, limit);
            ExecuteFloodfill(grid, 1, 0);
            ++limit;
        }
        FGXInt2 position;
        const FGXInt2 dimensions = m_pMap->GetGridDimensions();
        seeds = 0;
        for (position.j = 0; position.j < dimensions.j; ++position.j) {
            for (position.i = 0; position.i < dimensions.i; ++position.i) {
                if (grid.GetValue(position).mMark < limit) {
                    m_aStack[seeds].hiPos = grid.ToHexFromGrid(position);
                    m_aStack[seeds].iDistance = 0;
                    ++seeds;
                }
            }
        }
        Platform::dprintf("===========================================================\n");
        Platform::dprintf("FloodFilling %u potential ocean regions\n", limit - 1);
        const uint ends = FindSingularPoints(grid, seeds, water);
        for (uint mark = 1; mark < limit; ++mark) {
            const uint tiles = CountMark(grid, mark);
            if (tiles) Platform::dprintf("Ocean[%u]: %u tiles\n", mark, tiles);
        }
        Platform::dprintf("===========================================================\n");
        Platform::dprintf("Merging close ocean regions\n");
        for (uint i = 0; i < ends; ++i) {
            const FloodFillNode& point = m_aSingularPoints[i];
            if (point.iDistance > 2) break;
            const uint8& mark = grid.GetValue(point.hiPos).mMark;
            if (mark < limit) {
                for (int direction = 0; direction < 6; ++direction) {
                    const HEXVec_i& translation = HEXVec_i::TRANSLATIONS_CLOCKWISE[direction];
                    HEXVec_i neighbor(point.hiPos.i + translation.i, point.hiPos.j + translation.j,
                                      point.hiPos.k + translation.k);
                    if (grid.IsPositionValid(neighbor)) {
                        const uint8& neighborMark = grid.GetValue(neighbor).mMark;
                        if (neighborMark < limit && mark != neighborMark) {
                            Platform::dprintf("Merging %u -> %u\n", neighborMark, mark);
                            SetFloodfillSeedLocation(0, point.hiPos, grid, mark);
                            ExecuteFloodfill(grid, 1, neighborMark);
                        }
                    }
                }
            }
        }
        Platform::dprintf("===========================================================\n");
        Platform::dprintf("Ocean generation complete\n");
        uint oceans = 0;
        for (uint mark = 1; mark < limit; ++mark) {
            const uint tiles = CountMark(grid, mark);
            if (tiles) {
                BuildTerritoryFromMark(grid, static_cast<uint8>(mark), false);
                Platform::dprintf("Ocean[%u]: %u tiles\n", ++oceans, tiles);
            }
        }
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2d1d160
inline void GameCore::Map::Territory::OceanSplitter::CopyMarkGrid(MarkGrid& kDst, MarkGrid& kSrc) {
    MarkData* destination = kDst.m_pData;
    MarkData* source = kSrc.m_pData;
    const std::int64_t width = kDst.GetDims().i;
    const std::int64_t height = kDst.GetDims().j;
    const size_t count = static_cast<size_t>(width * height);
    Platform::memcpy(destination, source, count);
}

// Linux XP2 RVA 0x2d1d0a0
// Linux XP2 RVA 0x2d1dab0
template<class MethodT0>
uint GameCore::Map::Territory::OceanSplitter::MarkTiles(MarkGrid& kGrid, uint8 mOutMark,
                                                        const MethodT0 kPredicate) {
    const FGXInt2 dimensions = m_pMap->GetGridDimensions();
    uint count = 0;
    for (int y = 0; y < dimensions.j; ++y) {
        for (int x = 0; x < dimensions.i; ++x) {
            if (kPredicate(x, y)) {
                kGrid.SetValueFromIndex(x, y, MarkData(mOutMark));
                ++count;
            }
        }
    }
    return count;
}

namespace GameCore::Map::Territory {

// Linux XP2 RVA 0x2d1abc0
void Builder::BuildBodiesOfWater() {
    struct CachedPlotData {
        int iLandmassID;
    };
    using DynamicCachedPlotGrid = Hex::DynamicHexGrid<
        Hex::HexGridData<CachedPlotData, Hex::SquareGridPolicyX_OptionalWrapX>, Platform::HeapAllocator<0, 0>>;
    struct WaterRegion {
        int iLandmassID;
        int iPlotCount;
    };

    const FGXInt2 i2Dims = m_pkParent->GetGridDimensions();
    DynamicCachedPlotGrid kPlotCache;
    kPlotCache.Resize(i2Dims);
    kPlotCache.SetWrapX(m_pkParent->IsWrapX());

    {
        FGXInt2 i2Curr;
        for (i2Curr.j = 0; i2Curr.j < i2Dims.j; ++i2Curr.j) {
            for (i2Curr.i = 0; i2Curr.i < i2Dims.i; ++i2Curr.i) {
                const HEXVec_i hiPos = kPlotCache.ToHexFromGrid(i2Curr);
                const auto * pPlot = m_pkParent->GetPlot(hiPos);
                if (pPlot->IsWater()) {
                    const GameCore::Map::Landmass::Instance * pLandmass = pPlot->GetLandmass();
                    CachedPlotData & rValue = kPlotCache.GetValue(i2Curr);
                    rValue.iLandmassID = pLandmass->GetID();
                } else {
                    CachedPlotData & rValue = kPlotCache.GetValue(i2Curr);
                    rValue.iLandmassID = -1;
                }
            }
        }
    }

    ::Types::Vector<WaterRegion, ::Types::LinearAlloc::DefaultInline<WaterRegion, 16, 1, 0>> aWaterRegions;
    {
        GameCore::Map::IInstance * pMap = &EditParent();
        const GameCore::Map::Landmass::Container & kLandmasses = pMap->GetLandmasses();
        for (const GameCore::Map::Landmass::Instance & kLandmass : kLandmasses.GetLandmasses()) {
            if (kLandmass.IsWater()) {
                if (kLandmass.IsLake()) {
                    const int iLandmassID = kLandmass.GetID();
                    const GameCore::TerrainClassTypes eWaterClassType =
                        GameCore::Types::GetIndex(GameCore::TerrainClassTypes::TERRAIN_CLASS_WATER);
                    GameCore::Map::Territory::Container & kTerritoryContainer = Container::Edit(pMap);
                    GameCore::Map::Territory::Instance * pNewTerritory = kTerritoryContainer.Add();
                    pNewTerritory->Initialize(pNewTerritory->GetID(), eWaterClassType);
                    pNewTerritory->SetIsLake(true);
                    const FGXInt2 i2Dims = pMap->GetGridDimensions();
                    for (int j = 0; j < i2Dims.j; ++j) {
                        for (int i = 0; i < i2Dims.i; ++i) {
                            if (kPlotCache.GetValueFromIndex(i, j).iLandmassID != iLandmassID) continue;
                            const GameCore::PlotCoord kPlotCoord(i, j);
                            AddPlotToTerritory(&kTerritoryContainer, pNewTerritory, kPlotCoord);
                        }
                    }
                } else {
                    WaterRegion & rNewRegion = aWaterRegions.emplace_back();
                    rNewRegion.iLandmassID = kLandmass.GetID();
                    rNewRegion.iPlotCount = kLandmass.GetPlotCount();
                }
            }
        }

        const auto kComparator = [](const WaterRegion & lhs, const WaterRegion & rhs) {
            return lhs.iPlotCount > rhs.iPlotCount;
        };
        eastl::sort(aWaterRegions.begin(), aWaterRegions.end(), kComparator);
        for (const WaterRegion & kWaterRegion : aWaterRegions)
            Platform::dprintf("[BuildBodiesOfWater] WaterRegion %i has %i plots\n",
                              kWaterRegion.iLandmassID, kWaterRegion.iPlotCount);
    }

    GameCore::Map::Territory::OceanSplitter kSplitter(this);
    for (const WaterRegion & kWaterRegion : aWaterRegions) {
        const bool bSuccess = kSplitter.SubdivideLandmassIntoTerritories(kWaterRegion.iLandmassID);
        if (!bSuccess) {
            GameCore::Map::IInstance * pMap = &EditParent();
            const int iLandmassID = kWaterRegion.iLandmassID;
            const GameCore::TerrainClassTypes eWaterClassType =
                GameCore::Types::GetIndex(GameCore::TerrainClassTypes::TERRAIN_CLASS_WATER);
            GameCore::Map::Territory::Container & kTerritoryContainer = Container::Edit(pMap);
            GameCore::Map::Territory::Instance * pNewTerritory = kTerritoryContainer.Add();
            pNewTerritory->Initialize(pNewTerritory->GetID(), eWaterClassType);
            pNewTerritory->SetIsSea(true);
            const FGXInt2 i2Dims = pMap->GetGridDimensions();
            for (int j = 0; j < i2Dims.j; ++j) {
                for (int i = 0; i < i2Dims.i; ++i) {
                    if (kPlotCache.GetValueFromIndex(i, j).iLandmassID != iLandmassID) continue;
                    const GameCore::PlotCoord kPlotCoord(i, j);
                    AddPlotToTerritory(&kTerritoryContainer, pNewTerritory, kPlotCoord);
                }
            }
        }
    }
}

// Linux XP2 RVA 0x2d1b300
void Builder::AddPlotToTerritory(GameCore::Map::Territory::Container * pContainer,
                                 GameCore::Map::Territory::Instance * pTerritory,
                                 GameCore::PlotCoord kPlotCoord) const {
    if (pContainer->GetAtPlot(kPlotCoord)) return;
    pContainer->SetAtPlot(kPlotCoord, pTerritory);
    pTerritory->ChangePlotCount(1);
    pTerritory->ChangeCentroid(kPlotCoord);

    const GameCore::Map::Plot::Instance * pkPlot = m_pkParent->GetPlotUnchecked(kPlotCoord);
    if (pkPlot->IsCoastalLand(-1)) {
        pTerritory->ChangeCoastalPlotCount(1);
        if (pkPlot->IsHills() || pkPlot->IsMountain())
            pTerritory->ChangeCoastalHillMountainCount(1);
    }
    if (pkPlot->IsNEOfRiver() || pkPlot->IsWOfRiver() || pkPlot->IsNWOfRiver())
        pTerritory->ChangeRiverEdgeCount(1);

    if (pkPlot->IsNaturalWonder()) {
        const GameCore::Map::FeatureLayout * pkFeatureLayout = pkPlot->GetFeatureLayout();
        if (!pkFeatureLayout || pkPlot->GetIndex() == pkFeatureLayout->GetLowestPlotIndex()) {
            pTerritory->ChangeNaturalWonderCount(1);
            pTerritory->ChangeFeatureCount(pkPlot->GetFeatureType(), 1);
        }
    } else {
        const GameCore::FeatureTypes eFeature = pkPlot->GetFeatureType();
        if (eFeature != GameCore::FeatureTypes::NO_FEATURE)
            pTerritory->ChangeFeatureCount(eFeature, 1);
    }

    GameCore::Map::Territory::Boundaries kBoundaries = pTerritory->GetBoundaries();
    kBoundaries.m_iNorthEdge = kBoundaries.m_iNorthEdge > kPlotCoord.y ? kBoundaries.m_iNorthEdge : kPlotCoord.y;
    kBoundaries.m_iSouthEdge = kBoundaries.m_iSouthEdge < kPlotCoord.y ? kBoundaries.m_iSouthEdge : kPlotCoord.y;
    kBoundaries.m_iEastEdge = kBoundaries.m_iEastEdge > kPlotCoord.x ? kBoundaries.m_iEastEdge : kPlotCoord.x;
    kBoundaries.m_iWestEdge = kBoundaries.m_iWestEdge < kPlotCoord.x ? kBoundaries.m_iWestEdge : kPlotCoord.x;
    pTerritory->SetBoundaries(kBoundaries);
}

// Linux XP2 RVA 0x2d1a770
int Builder::TerritoryValid(GameCore::Pathfinder::WorkingNode * parent,
                            GameCore::Pathfinder::WorkingNode * node,
                            int,
                            const void *,
                            GameCore::Pathfinder::Instance *) {
    const GameCore::PlotCoord kPlotCoord(node->m_iX, node->m_iY);
    const GameCore::Map::Territory::Container & kTerritoryContainer = Container::Get(GetParent());
    if (kTerritoryContainer.GetAtPlot(kPlotCoord)) return 0;
    if (!parent) return 1;

    const GameCore::Map::Instance & kMap = GetParent();
    const GameCore::TerrainClassTypes eParentType =
        kMap.GetPlotUnchecked(parent->m_iX, parent->m_iY)->GetTerrainClassType();
    const GameCore::TerrainClassTypes eChildType =
        kMap.GetPlotUnchecked(node->m_iX, node->m_iY)->GetTerrainClassType();
    return eParentType == eChildType;
}

// Linux XP2 RVA 0x2d1a830
int Builder::JoinTerritory(GameCore::Pathfinder::WorkingNode *,
                           GameCore::Pathfinder::WorkingNode * node,
                           int data,
                           const void *,
                           GameCore::Pathfinder::Instance *) {
    if (data == 3) {
        const GameCore::PlotCoord kPlotCoord(node->m_iX, node->m_iY);
        GameCore::Map::Territory::Container & kTerritoryContainer = Container::Edit(EditParent());
        AddPlotToTerritory(&kTerritoryContainer, m_pkBuildTerritory, kPlotCoord);
    }
    return 1;
}

// Linux XP2 RVA 0x2d1a730
int Builder::PathDest(int iToX, int iToY, const void *, GameCore::Pathfinder::Instance * pkFinder) {
    if (pkFinder->GetDestX() == iToX) {
        if (pkFinder->GetDestY() == iToY) return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2d1a8b0
void Builder::OnMapGenerationComplete(GameCore::Configuration::MapSourceTypes eSourceType) {
    if (eSourceType != static_cast<GameCore::Configuration::MapSourceTypes>(0x1386bf43) &&
        eSourceType != static_cast<GameCore::Configuration::MapSourceTypes>(0x19a71e52)) return;
    GameCore::Map::Territory::Container & kTerritories = Container::Edit(EditParent());
    if (kTerritories.GetCount() == 0) Recalculate();
}

Builder::~Builder() {
    delete m_pkTerritoryFinder;
}

} // namespace GameCore::Map::Territory

namespace GameCore::Map {

const GameCore::Map::Territory::Builder & Territory::Builder::Get() {
    return *static_cast<const Territory::Builder*>(Map::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

const GameCore::Map::Territory::Builder & Territory::Builder::Get(const GameCore::Map::IInstance * pkParent) {
    return *static_cast<const Territory::Builder*>(pkParent->GetComponentByIndex(ms_uiComponentIndex));
}

const GameCore::Map::Territory::Builder & Territory::Builder::Get(const GameCore::Map::IInstance & kParent) {
    return *static_cast<const Territory::Builder*>(kParent.GetComponentByIndex(ms_uiComponentIndex));
}

GameCore::Map::Territory::Builder & Territory::Builder::Edit() {
    return *static_cast<Territory::Builder*>(Map::EditInstance().EditComponentByIndex(ms_uiComponentIndex));
}

GameCore::Map::Territory::Builder & Territory::Builder::Edit(GameCore::Map::IInstance * pkParent) {
    return *static_cast<Territory::Builder*>(pkParent->EditComponentByIndex(ms_uiComponentIndex));
}

GameCore::Map::Territory::Builder & Territory::Builder::Edit(GameCore::Map::IInstance & kParent) {
    return *static_cast<Territory::Builder*>(kParent.EditComponentByIndex(ms_uiComponentIndex));
}

} // namespace GameCore::Map
