#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/TPlotCoord2.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/CoordRange.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/WrapCoordDifference.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TerrainClass.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Reconstruction/inc/GameCore/Reporting/ConfigurationEvent/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_ConfigurationEvent.h"
#include "CivTech/Libs/Math/Common/Math_Hex.h"

#include <EASTL/vector.h>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"
#include "Reconstruction/inc/GameCore/Cache/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVec.inl"
#include "au/GameCore/Map/Functions.cpp.h"

namespace GameCore::Map {

// Linux XP2 RVA 0x2a474d0
const GameCore::Map::Instance & GetInstance() {
    return *Context::Globals::GetMap();
}

// Linux XP2 RVA 0x2a474e0
const GameCore::Map::Instance & Get() {
    return *Context::Globals::GetMap();
}

// Linux XP2 RVA 0x2a47570
GameCore::Map::Instance & EditInstance() {
    return *Context::Globals::EditMap();
}

// Linux XP2 RVA 0x2a47580
GameCore::Map::Instance & Edit() {
    return *Context::Globals::EditMap();
}

} // namespace GameCore::Map

namespace GameCore::Map {

// XP2's terrain class lookup table is process-global and initialized with the
// terrain definitions before map plots ask for their class.
static eastl::vector<GameCore::TerrainClassTypes, eastl::allocator> ms_aTerrainTypeToTerrainClassType;

// Linux XP2 RVA 0x2a4f620
GameCore::TerrainClassTypes GetTerrainClassType(GameCore::TerrainTypes eType) {
    const uint uiIndex = static_cast<uint>(eType);
    if (uiIndex < ms_aTerrainTypeToTerrainClassType.size())
        return ms_aTerrainTypeToTerrainClassType[uiIndex];
    return static_cast<GameCore::TerrainClassTypes>(-1);
}

// Linux XP2 RVA 0x2a4f650
void InitializeUtilities() {
    const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>& kTerrainTypesDef =
        GameCore::Definitions::GetTerrainDefinitions();
    ms_aTerrainTypeToTerrainClassType.resize(kTerrainTypesDef.size());
    for (uint uiIndex = 0; uiIndex < ms_aTerrainTypeToTerrainClassType.size(); ++uiIndex) {
        const GameCore::Definition::Terrain* pTerrainDef = kTerrainTypesDef.At(uiIndex);
        const GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TerrainClass>& kClassDefs =
            pTerrainDef->GetTerrainClasses();
        const uint uiClassDefCount = kClassDefs.GetCount();
        if (uiClassDefCount == true) {
            const GameCore::Definition::TerrainClass* const pClassDef = kClassDefs.At(0);
            ms_aTerrainTypeToTerrainClassType[uiIndex] = GameCore::Types::GetIndex(
                static_cast<GameCore::TerrainClassTypes>(pClassDef->GetTypeHash()));
        }
    }
}

// Linux XP2 RVA 0x2cf0bc0
bool VertOrderLeft(const GameCore::PlotCoord& a, const GameCore::PlotCoord& b) {
    if (b.x == a.x) {
        if (a.y % 2 == b.y % 2) return b.y > a.y;
        return !(a.y % 2);
    }
    return a.x < b.x;
}

// Linux XP2 RVA 0x2cf0c00
GameCore::PlotCoord CoordToPlot(const FloatCoord& coord, FloatCoord& delta, bool findCenter) {
    int baseY = coord.y.Floor();
    int baseX = coord.x.Floor();
    GameCore::FixedPoint deltaX = coord.x - GameCore::FixedPoint(baseX);
    GameCore::FixedPoint deltaY = coord.y - GameCore::FixedPoint(baseY);
    baseX += baseY >= 0 ? (baseY >> 1) : (baseY - 1) / 2;
    if (findCenter) {
        if ((deltaY < GameCore::FixedPoint(0.3333f) && deltaX > GameCore::FixedPoint((1.0f - deltaY.AsFloat()) * 0.5f)) ||
            (deltaX >= deltaY && deltaY >= GameCore::FixedPoint(0.3333f) && deltaY < GameCore::FixedPoint(0.6667f) &&
             deltaY < GameCore::FixedPoint((2.0f - deltaX.AsFloat()) * 0.5f))) {
            ++baseX;
            deltaX -= GameCore::FixedPoint(1.0f);
        } else if ((deltaX < GameCore::FixedPoint(0.3333f) && deltaY > GameCore::FixedPoint((1.0f - deltaX.AsFloat()) * 0.5f)) ||
                   (deltaX < deltaY && deltaX >= GameCore::FixedPoint(0.3333f) && deltaY >= GameCore::FixedPoint(0.3333f) && deltaY < GameCore::FixedPoint(0.6667f) &&
                    deltaX < GameCore::FixedPoint((2.0f - deltaY.AsFloat()) * 0.5f))) {
            baseX += baseY % 2;
            ++baseY;
            deltaY -= GameCore::FixedPoint(1.0f);
        } else if (deltaX > GameCore::FixedPoint(0.5f) || deltaY > GameCore::FixedPoint(0.5f)) {
            baseX += baseY % 2 + 1;
            ++baseY;
            deltaX -= GameCore::FixedPoint(1.0f);
            deltaY -= GameCore::FixedPoint(1.0f);
        }
    }
    delta.x = deltaX;
    delta.y = deltaY;
    return {baseX, baseY};
}

// Linux XP2 RVA 0x2cf12b0
bool onSegment(const FloatCoord& a, const GameCore::PlotCoord& x, const GameCore::PlotCoord& y) {
    if ((a.x == GameCore::FixedPoint(x.x) && a.y == GameCore::FixedPoint(x.y)) ||
        (a.x == GameCore::FixedPoint(y.y) && a.y == GameCore::FixedPoint(y.y))) return false;
    if (a.x * GameCore::FixedPoint(2) + a.y <=
            GameCore::FixedPoint(2 * x.x + x.y > 2 * y.x + y.y ? 2 * x.x + x.y : 2 * y.x + y.y) &&
        a.x * GameCore::FixedPoint(2) + a.y >=
            GameCore::FixedPoint(2 * x.x + x.y < 2 * y.x + y.y ? 2 * x.x + x.y : 2 * y.x + y.y) &&
        a.y <= GameCore::FixedPoint(x.y > y.y ? x.y : y.y) &&
        a.y >= GameCore::FixedPoint(x.y < y.y ? x.y : y.y)) return true;
    return false;
}

// Linux XP2 RVA 0x2cf14b0
bool onSegment(const GameCore::PlotCoord& a, const FloatCoord& x, const FloatCoord& y) {
    return static_cast<float>(a.x) == x.x.AsFloat() && static_cast<float>(a.y) == x.y.AsFloat() || static_cast<float>(a.x) == y.y.AsFloat() && static_cast<float>(a.y) == y.y.AsFloat() ? false : static_cast<float>(2 * a.x + a.y) <=
               (x.x * GameCore::FixedPoint(2) + x.y > y.x * GameCore::FixedPoint(2) + y.y
                    ? x.x * GameCore::FixedPoint(2) + x.y : y.x * GameCore::FixedPoint(2) + y.y).AsFloat() &&
           static_cast<float>(2 * a.x + a.y) >=
               (x.x * GameCore::FixedPoint(2) + x.y < y.x * GameCore::FixedPoint(2) + y.y
                    ? x.x * GameCore::FixedPoint(2) + x.y : y.x * GameCore::FixedPoint(2) + y.y).AsFloat() &&
           static_cast<float>(a.y) <= (x.y > y.y ? x.y : y.y).AsFloat() &&
           static_cast<float>(a.y) >= (x.y < y.y ? x.y : y.y).AsFloat();
}

// Linux XP2 RVA 0x2cf9600
GameCore::FixedPoint DistToLineSq(const GameCore::PlotCoord& endA,
                                  const GameCore::PlotCoord& endB,
                                  const FloatCoord& point) {
    const GameCore::FixedPoint deltaX(
        static_cast<float>(endB.x - endA.x) + static_cast<float>(endB.y - endA.y) * 0.5f);
    const GameCore::FixedPoint rawDeltaY(static_cast<float>(endB.y - endA.y));
    const GameCore::FixedPoint pointX = point.x + point.y / GameCore::FixedPoint(2);
    const GameCore::FixedPoint rawPointY = point.y;
    const GameCore::FixedPoint rawNumerator =
        pointX * rawDeltaY - rawPointY * deltaX -
        GameCore::FixedPoint((static_cast<float>(endA.x) +
                              static_cast<float>(endA.y) * 0.5f) * static_cast<float>(endB.y)) +
        GameCore::FixedPoint((static_cast<float>(endB.x) +
                              static_cast<float>(endB.y) * 0.5f) * static_cast<float>(endA.y));
    return rawNumerator * rawNumerator * GameCore::FixedPoint(0.75f) /
        (deltaX * deltaX + rawDeltaY * rawDeltaY * GameCore::FixedPoint(0.75f));
}

} // namespace GameCore::Map

namespace GameCore::Configuration::Player {
extern ::Data::VariantKey Key_StartingPosition;
}

namespace GameCore::Map {

// Linux XP2 RVA 0x2d0f1d0
void SetPlayerStartPositionConfig(GameCore::PlayerTypes ePlayer, int iPlot) {
    GameCore::Player::Manager& kManager = GameCore::Player::Manager::GetInstance();
    if (!kManager.IsValidRange(ePlayer)) return;
    const GameCore::PlotCoord kLocation = GetInstance().IsPlot(iPlot) ? GetInstance().GetPlotXY(iPlot) : GameCore::PlotCoord();
    auto& kConfig = GameCore::Context::Globals::EditContext()->EditConfiguration()
        .EditPlayerConfiguration(static_cast<uint>(ePlayer));
    kConfig.SetStartingPosition(kLocation);
    if (kManager.IsValid(ePlayer)) {
        kManager.GetPlayer(ePlayer).EditStartingValues().SetLocation(
            kManager.GetPlayer(ePlayer), kLocation);
    }
    GameCore::Reporting::ConfigurationEvent::Type kType(
        0x6d134254u, GameCore::Configuration::Player::Key_StartingPosition);
    auto& kRootValues = GameCore::Context::Globals::EditContext()->EditConfiguration().EditRootValues();
    GameCore::Reporting::ConfigurationEvent::Send(kType, ePlayer, kRootValues);
}

} // namespace GameCore::Map
