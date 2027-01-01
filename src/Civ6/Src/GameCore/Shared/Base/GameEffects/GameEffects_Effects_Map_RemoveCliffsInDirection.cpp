#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_Map_RemoveCliffsInDirection.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"

#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"

#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AddBelief.h"

#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AddUpgradeMilitaryFormationOnCityConquest.h"

#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustAccumulatingBonus.h"

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustActiveBuildingProduction.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustAnyonePlunderFavor.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustAnyoneTradeToFavor.h"

#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustBonusRate.h"

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustCityProperty.h"

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustCultureBombConvertsCity.h"

#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustDisablePatronage.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustGovernorUseFavor.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustPlayerBanPolicy.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustPlayerBanUnitProductionYield.h"

#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustPlayerEraScore.h"

#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustPlayerGainTilesEnRoute.h"

#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustPlayerImmediateTradingPost.h"

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustPlayerImprovedRouteLevel.h"

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustPlayerNoOccupationPenalties.h"

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustPlayerProperty.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustPlayerScienceVP.h"

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustPlayerValidUnitBuild.h"

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustValidFeaturesWonders.h"

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AssignPlayerProperty.h"

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_CityGrantHero.h"

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_CityRemoveOtherReligions.h"

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_GrantCityOwnerInfluenceTokenWonder.h"

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_GrantYieldPerResourceTypeInCity.h"

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_PlayerDiscoverHero.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.h"

namespace GameEffects::Effects {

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

} // namespace GameEffects::Effects

// Linux XP2 RVA 0x236fc00
static GameCore::PlotCoord GetAdjacentPlotAtDistance(
    int iX, int iY, GameCore::DirectionTypes eDirection, int iDistance,
    int iMapWidth, int iMapHeight, bool bWrapX, bool bWrapY) {
    iX = GameCore::Map::Hexspace::PlotXToX(iX, iY);
    iX += (GameCore::Map::Hexspace::Direction::X(eDirection) * iDistance);
    iY += (GameCore::Map::Hexspace::Direction::Y(eDirection) * iDistance);

    iX = GameCore::Map::Hexspace::XToPlotX(iX, iY);
    iX = GameCore::Map::CoordRange(iX, iMapWidth, bWrapX);
    iY = GameCore::Map::CoordRange(iY, iMapHeight, bWrapY);
    return GameCore::PlotCoord(iX, iY);
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236f9f0
bool MapRemoveCliffsInDirection::Apply(const GameEffects::ModifierObjectReference & object, int) {
    auto * plotInterface = object->QueryInterface<GameEffects::IPlotInterface>();
    if (plotInterface) {
        GameCore::Map::Plot::Instance * const ownerPlot = plotInterface->GetPlot();
        if (ownerPlot) {
            GameCore::Map::Instance & map = GameCore::Map::EditInstance();
            const GameCore::PlotCoord center = ownerPlot->GetLocation();
            GameCore::Map::Terrain::Builder & terrain = map.GetTerrainBuilder();
            const int mapWidth = map.GetGridWidth();
            const int mapHeight = map.GetGridHeight();
            const bool wrapX = map.IsWrapX();
            const bool wrapY = map.IsWrapY();
            const uint directionMask = m_uiDirectionMask;
            const int maxRadius = m_iRadius;
            for (int direction = 0; direction < 6; ++direction) {
                if ((directionMask & (1 << direction)) != 0) {
                    const GameCore::DirectionTypes oppositeDirection =
                        GameCore::Map::Hexspace::Direction::TurnAround(direction);
                    for (int forward = 1; forward <= maxRadius; ++forward) {
                        const GameCore::PlotCoord forwardLocation = GetAdjacentPlotAtDistance(center.x, center.y,
                            static_cast<GameCore::DirectionTypes>(direction), forward, mapWidth, mapHeight, wrapX, wrapY);
                        GameCore::Map::Plot::Instance * forwardPlot = map.EditPlot(forwardLocation);
                        if (forwardPlot == nullptr) break;
                        if (!forwardPlot->IsWater()) {
                            if (forwardPlot->IsCliffCrossing(oppositeDirection) == true) {
                                for (int backward = 1; backward <= maxRadius; ++backward) {
                                    const GameCore::PlotCoord backwardLocation = GetAdjacentPlotAtDistance(center.x, center.y,
                                        oppositeDirection, backward, mapWidth, mapHeight, wrapX, wrapY);
                                    GameCore::Map::Plot::Instance * backwardPlot = map.EditPlot(backwardLocation);
                                    if (backwardPlot == nullptr) break;
                                    if (!backwardPlot->IsWater()) {
                                        terrain.SetCliffOnEdge(forwardPlot, oppositeDirection, false);
                                        break;
                                    }
                                }
                            }
                            break;
                        }
                    }
                }
            }
        }
    }
    return true;
}

// Linux XP2 RVA 0x236fc90
bool MapRemoveCliffsInDirection::Remove(const GameEffects::ModifierObjectReference & object, int modifierId) { return false; }

} // namespace GameEffects::Effects

namespace {

GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::MapRemoveCliffsInDirection>> autoregMapRemoveCliffsInDirection;

} // namespace
