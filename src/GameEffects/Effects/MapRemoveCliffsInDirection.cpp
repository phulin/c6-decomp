#include "FixedPointT.inl"
#include "GameCore/PlotCoordXY.inl"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/MapRemoveCliffsInDirection.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlotInterface.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Game/Archaeology.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/Hexspace/Direction.hpp"
#include "GameCore/Map/Hexspace/Functions.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Effects/AddBelief.hpp"
#include "GameEffects/Effects/AddUpgradeMilitaryFormationOnCityConquest.hpp"
#include "GameEffects/Effects/AdjustAccumulatingBonus.hpp"
#include "GameEffects/Effects/AdjustActiveBuildingProduction.hpp"
#include "GameEffects/Effects/AdjustAnyonePlunderFavor.hpp"
#include "GameEffects/Effects/AdjustAnyoneTradeToFavor.hpp"
#include "GameEffects/Effects/AdjustBonusRate.hpp"
#include "GameEffects/Effects/AdjustCityProperty.hpp"
#include "GameEffects/Effects/AdjustCultureBombConvertsCity.hpp"
#include "GameEffects/Effects/AdjustDisablePatronage.hpp"
#include "GameEffects/Effects/AdjustGovernorUseFavor.hpp"
#include "GameEffects/Effects/AdjustPlayerBanPolicy.hpp"
#include "GameEffects/Effects/AdjustPlayerBanUnitProductionYield.hpp"
#include "GameEffects/Effects/AdjustPlayerEraScore.hpp"
#include "GameEffects/Effects/AdjustPlayerGainTilesEnRoute.hpp"
#include "GameEffects/Effects/AdjustPlayerImmediateTradingPost.hpp"
#include "GameEffects/Effects/AdjustPlayerImprovedRouteLevel.hpp"
#include "GameEffects/Effects/AdjustPlayerNoOccupationPenalties.hpp"
#include "GameEffects/Effects/AdjustPlayerProperty.hpp"
#include "GameEffects/Effects/AdjustPlayerScienceVP.hpp"
#include "GameEffects/Effects/AdjustPlayerValidUnitBuild.hpp"
#include "GameEffects/Effects/AdjustValidFeaturesWonders.hpp"
#include "GameEffects/Effects/AssignPlayerProperty.hpp"
#include "GameEffects/Effects/CityGrantHero.hpp"
#include "GameEffects/Effects/CityRemoveOtherReligions.hpp"
#include "GameEffects/Effects/GrantCityOwnerInfluenceTokenWonder.hpp"
#include "GameEffects/Effects/GrantYieldPerResourceTypeInCity.hpp"
#include "GameEffects/Effects/PlayerDiscoverHero.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/MapRemoveCliffsInDirection.cpp.h"

// Linux XP2 RVA 0x236fc00
static GameCore::PlotCoord GetAdjacentPlotAtDistance(
    int iX, int iY, GameCore::DirectionTypes eDirection, int iDistance,
    int iMapWidth, int iMapHeight, bool bWrapX, bool bWrapY) {
    const int iHexX = GameCore::Map::Hexspace::PlotXToX(iX, iY) +
        GameCore::Map::Hexspace::Direction::X(eDirection) * iDistance;
    const int iHexY = iY +
        GameCore::Map::Hexspace::Direction::Y(eDirection) * iDistance;
    const int iPlotX = GameCore::Map::Hexspace::XToPlotX(iHexX, iHexY);
    return GameCore::PlotCoord(
        GameCore::Map::CoordRange(iPlotX, iMapWidth, bWrapX),
        GameCore::Map::CoordRange(iHexY, iMapHeight, bWrapY));
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x24f4bb0
MapRemoveCliffsInDirection::MapRemoveCliffsInDirection() = default;

// Linux XP2 RVA 0x236f940
const char * MapRemoveCliffsInDirection::GetTypeName() { return "EFFECT_MAP_REMOVE_CLIFFS_IN_DIRECTION"; }

// Linux XP2 RVA 0x236f950
void MapRemoveCliffsInDirection::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x236f960
bool MapRemoveCliffsInDirection::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iRadius = args.GetNumericValue("Radius", 0).AsInt();
    m_uiDirectionMask = 0x3f;
    return true;
}

// Linux XP2 RVA 0x236f9f0
bool MapRemoveCliffsInDirection::Apply(const GameEffects::ModifierObjectReference & object, int) {
    auto * plotInterface = object->QueryInterface<GameEffects::IPlotInterface>();
    if (plotInterface == nullptr) return true;

    auto * sourcePlot = plotInterface->GetPlot();
    if (sourcePlot == nullptr) return true;

    GameCore::Map::Instance & map = GameCore::Map::EditInstance();
    const GameCore::PlotCoord location = sourcePlot->GetLocation();
    GameCore::Map::Terrain::Builder & terrain = map.GetTerrainBuilder();
    const int mapWidth = map.GetGridWidth();
    const int mapHeight = map.GetGridHeight();
    const bool wrapX = map.IsWrapX();
    const bool wrapY = map.IsWrapY();
    const uint directionMask = m_uiDirectionMask;
    const int radius = m_iRadius;

    for (int direction = 0; direction < 6; ++direction) {
        if (((directionMask >> direction) & 1u) == 0) continue;

        const GameCore::DirectionTypes oppositeDirection =
            GameCore::Map::Hexspace::Direction::TurnAround(direction);
        int forward = 0;
        while (forward < radius) {
            ++forward;
            GameCore::PlotCoord adjacentLocation = GetAdjacentPlotAtDistance(
                location.x, location.y, static_cast<GameCore::DirectionTypes>(direction),
                forward, mapWidth, mapHeight, wrapX, wrapY);
            auto * adjacentPlot = map.EditPlot(adjacentLocation);
            if (adjacentPlot == nullptr) break;
            if (!adjacentPlot->IsWater()) {
                if (adjacentPlot->IsCliffCrossing(oppositeDirection)) {
                    int backward = 0;
                    while (backward < radius) {
                        ++backward;
                        GameCore::PlotCoord searchLocation = GetAdjacentPlotAtDistance(
                            location.x, location.y, oppositeDirection, backward,
                            mapWidth, mapHeight, wrapX, wrapY);
                        auto * searchPlot = map.EditPlot(searchLocation);
                        if (searchPlot == nullptr) break;
                        if (searchPlot->IsWater()) continue;
                        terrain.SetCliffOnEdge(adjacentPlot, oppositeDirection, false);
                        break;
                    }
                }
                break;
            }
        }
    }
    return true;
}

// Linux XP2 RVA 0x236fc90
bool MapRemoveCliffsInDirection::Remove(const GameEffects::ModifierObjectReference & object, int modifierId) { return false; }

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/MapRemoveCliffsInDirection.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::MapRemoveCliffsInDirection>> autoregMapRemoveCliffsInDirection;
}
