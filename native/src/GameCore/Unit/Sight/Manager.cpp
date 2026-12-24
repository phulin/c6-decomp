#include "GameCore/Unit/SightModifiers.inl"
#include "FAutoVariableAccess.inl"
#include "FixedPointT.inl"
#include "Types/Vector.inl"
#include "GameCore/Unit/Sight/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Instance.inl"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Functions.inl"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Manager.hpp"
#include "GameCore/Map/Hexspace/Direction.hpp"
#include "GameCore/Map/Hexspace/Functions.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definitions/GetTerrainDefinitions.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Rules/Players/Functions.hpp"
#include "GameCore/Rules/Players/Instance.hpp"
#include "GameCore/Unit/CInstance.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/IInstance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Sight/PlotEntry.hpp"
#include "GameCore/Unit/SightModifiers.hpp"

#include <algorithm>
#include <cstddef>
#include <cstring>

namespace GameCore::Unit::Sight {

// Linux XP2 RVA 0x2c459f0
uint Manager::GetSightPlotBufferSize(int iSightRange) {
    uint count = 1;
    for (uint ring = 1; ring <= static_cast<uint>(iSightRange); ++ring) count += 6 * ring;
    return count;
}

// Linux XP2 RVA 0x2c45a30
void Manager::UpdateMap(GameCore::Unit::Instance* pkInstance, const GameCore::PlotCoord& kLoc, bool bAddToMap) {
    PlotArray kTempSightPlotsArray;
    if (!bAddToMap) {
        if (pkInstance->m_kSightPlots.get().size() != 0) {
            const GameCore::PlotCoord kPrevLoc = GameCore::Map::GetInstance().GetPlotXY(pkInstance->m_kSightPlots.get().front().m_uiIndex);
            DoUpdateMap(pkInstance, kPrevLoc, pkInstance->m_kSightPlots.get(), false);
            pkInstance->m_kSightPlots.edit().clear();
        }
    } else {
        int iSightRange = pkInstance->m_kSightModifiers.get().GetSightRange();
        if (iSightRange > 0) {
            kTempSightPlotsArray.reserve(GetSightPlotBufferSize(iSightRange));
            PlayerTypes eOwner = pkInstance->GetOwner();
            GetSightPlots(eOwner, iSightRange, kLoc.x, kLoc.y,
                          pkInstance->CanSeeThroughFeatures(), pkInstance->CanSeeThroughTerrain(),
                          kTempSightPlotsArray);
            DoUpdateMap(pkInstance, kLoc, kTempSightPlotsArray, true);
        }

        if (pkInstance->m_kSightPlots.get().size() != 0) {
            const GameCore::PlotCoord kPrevLoc =
                GameCore::Map::GetInstance().GetPlotXY(pkInstance->m_kSightPlots.get().front().m_uiIndex);
            DoUpdateMap(pkInstance, kPrevLoc, pkInstance->m_kSightPlots.get(), false);
        }

        pkInstance->m_kSightPlots.edit().clear();
        if (kTempSightPlotsArray.size() != 0) {
            pkInstance->m_kSightPlots.edit().reserve(GetSightPlotBufferSize(iSightRange));
            for (const GameCore::Unit::Sight::PlotEntry& kEntry : kTempSightPlotsArray) {
                pkInstance->m_kSightPlots.edit().push_back(kEntry);
            }
        }
    }
}

// Linux XP2 RVA 0x2c45c40
void Manager::DoUpdateMap(GameCore::Unit::Instance* pkInstance, const GameCore::PlotCoord& kLoc,
                          const PlotArray& kSightPlotsArray, bool bAddToMap) {
    int iSightRange = pkInstance->m_kSightModifiers.get().GetSightRange();
    const GameCore::Map::Instance* pkMap = Context::Globals::GetMap();
    GameCore::Map::Player::Visibility::Manager& kPlayerVisibilityManager =
        Context::Globals::EditPlayerVisibility();
    int iChange = bAddToMap ? 1 : -1;
    GameCore::HiddenVisibilityTypes eHiddenType = pkInstance->GetSightModifiers().GetSeeHiddenType();
    GameCore::PlayerTypes eOwner = pkInstance->GetOwner();
    int iSourceCenter = pkMap->GetPlotIndex(kLoc);
    const GameCore::Map::Player::Visibility::Instance& kPlayerVisibility =
        kPlayerVisibilityManager.GetVisibility(eOwner);
    const GameCore::Player::Instance& kPlayer = Context::Globals::GetPlayer(eOwner);
    GameCore::DomainTypes eDomain = pkInstance->GetDomain();
    GameCore::Player::UnitID kUnitID = pkInstance->GetComponentID();

    for (PlotArray::const_iterator itr = kSightPlotsArray.begin(); itr != kSightPlotsArray.end(); ++itr) {
        const GameCore::Unit::Sight::PlotEntry& kEntry = *itr;
        const GameCore::Map::Plot::Instance* pkPlot = pkMap->GetPlotUnchecked(static_cast<int>(kEntry.m_uiIndex));
        const int iPlotIndex = pkPlot->GetIndex();
        (void)iPlotIndex;
        GameCore::HiddenVisibilityTypes eHiddenVisibilityForPlot = pkPlot->IsWater()
            ? (eDomain == GameCore::DomainTypes::DOMAIN_SEA ? eHiddenType : static_cast<GameCore::HiddenVisibilityTypes>(-1))
            : (eDomain == GameCore::DomainTypes::DOMAIN_LAND ? eHiddenType : static_cast<GameCore::HiddenVisibilityTypes>(-1));
        bool bNaturalWonderRevealedBefore = kPlayer.GetRevealedFeature(pkPlot->GetFeatureType());
        bool bFirstReveal = !kPlayerVisibility.IsRevealed(kEntry.m_uiIndex);
        GameCore::Map::Player::Visibility::VisibilityChangeResult eResult =
            kPlayerVisibilityManager.ChangeVisibilityCount(eOwner, kEntry.m_uiIndex, iChange,
                eHiddenVisibilityForPlot, true, kEntry.m_iRing < 2, iSourceCenter, iSightRange, kUnitID);
        if (eResult != GameCore::Map::Player::Visibility::VISIBILITY_CHANGE_TO_VISIBLE) continue;

        bool bNaturalWonderRevealedNow = kPlayer.GetRevealedFeature(pkPlot->GetFeatureType());
        if (bFirstReveal && !bNaturalWonderRevealedBefore && bNaturalWonderRevealedNow) {
            const char* promotionClass = pkInstance->GetDefinition()->GetPromotionClass();
            if (promotionClass && std::strcmp(promotionClass, "PROMOTION_CLASS_RECON") == 0) {
                int iExperienceFromNatWonder =
                    Context::Globals::GetParameters()->EXPERIENCE_REVEAL_NATURAL_WONDER();
                GameCore::FixedPoint xModifiedXP =
                    pkInstance->GetExperience().GetExperienceModifier(false) * GameCore::FixedPoint(iExperienceFromNatWonder);
                pkInstance->EditExperience().ChangeExperience(xModifiedXP.AsInt());
            }
        }

        GameCore::Rules::Players::Get().OnPlotVisibilityChanged(
            pkPlot, &kPlayer, kUnitID, static_cast<GameCore::PlayerTypes>(-1), bFirstReveal);
        GameCore::Game::Instance* pkGame = Context::Globals::GetGame();
        pkGame->GetSignals().OnPlotRevealed.Dispatch(pkInstance, pkPlot);
    }
}

// Linux XP2 RVA 0x2c45f70
void Manager::GetSightPlots(GameCore::PlayerTypes ePlayer, int iRange, int iCenterX, int iCenterY,
                            bool bSeeThroughFeatures, bool bSeeThroughTerrain, PlotArray& aPlotArray) {
    aPlotArray.clear();
    const int iRangeWithOneExtraRing = iRange + 1;
    int thisRing = 0;
    DirectionTypes direction = DirectionTypes::DIRECTION_NORTHWEST;
    const GameCore::PlotCoord kCenterPlot(iCenterX, iCenterY);
    int iDX = 0;
    int iDY = 0;
    const int iCenterLevel = GetSightDistanceModifier(ePlayer, iCenterX, iCenterY);
    // Both counters are cumulative, including off-map steps on unwrapped edges.
    int iPlotCounter = 0;
    int iMaxPlotNumberOnThisRing = 0;
    const auto* pkMap = Context::Globals::GetMap();
    const uint iMapWidth = pkMap->GetGridWidth();
    const uint iMapHeight = pkMap->GetGridHeight();
    const bool bWrapX = pkMap->IsWrapX();
    const bool bWrapY = pkMap->IsWrapY();
    if (static_cast<uint>(iCenterX) >= iMapWidth || static_cast<uint>(iCenterY) >= iMapHeight) return;
    const size_t scratchPadSize = size_t(iMapWidth) * iMapHeight * sizeof(int);
    int* scratchPad = static_cast<int*>(__builtin_alloca(scratchPadSize));
    std::memset(scratchPad, 0, scratchPadSize);
    GameCore::PlotCoord kPlotToCheck(iCenterX, iCenterY);
    uint kPlotToCheckIndex = iMapWidth * kPlotToCheck.y + kPlotToCheck.x;
    const GameCore::FixedPoint xConstHalf(0.5f);
    const GameCore::FixedPoint xConstCloseDelta(0.05f);

    while (thisRing <= iRangeWithOneExtraRing) {
        if (kPlotToCheck.IsValid()) {
            if (thisRing != 0) {
                GameCore::PlotCoord kFirstInwardPlot;
                GameCore::PlotCoord kSecondInwardPlot;
                switch (direction) {
                    case DirectionTypes::DIRECTION_NORTHEAST:
                        kFirstInwardPlot = Map::GetAdjacentPlotCoord(
                            kPlotToCheck, DirectionTypes::DIRECTION_EAST, iMapWidth, iMapHeight, bWrapX, bWrapY);
                        kSecondInwardPlot = Map::GetAdjacentPlotCoord(
                            kPlotToCheck, DirectionTypes::DIRECTION_SOUTHEAST, iMapWidth, iMapHeight, bWrapX, bWrapY);
                        break;
                    case DirectionTypes::DIRECTION_EAST:
                        kFirstInwardPlot = Map::GetAdjacentPlotCoord(
                            kPlotToCheck, DirectionTypes::DIRECTION_SOUTHWEST, iMapWidth, iMapHeight, bWrapX, bWrapY);
                        kSecondInwardPlot = Map::GetAdjacentPlotCoord(
                            kPlotToCheck, DirectionTypes::DIRECTION_SOUTHEAST, iMapWidth, iMapHeight, bWrapX, bWrapY);
                        break;
                    case DirectionTypes::DIRECTION_SOUTHEAST:
                        kFirstInwardPlot = Map::GetAdjacentPlotCoord(
                            kPlotToCheck, DirectionTypes::DIRECTION_SOUTHWEST, iMapWidth, iMapHeight, bWrapX, bWrapY);
                        kSecondInwardPlot = Map::GetAdjacentPlotCoord(
                            kPlotToCheck, DirectionTypes::DIRECTION_WEST, iMapWidth, iMapHeight, bWrapX, bWrapY);
                        break;
                    case DirectionTypes::DIRECTION_SOUTHWEST:
                        kFirstInwardPlot = Map::GetAdjacentPlotCoord(
                            kPlotToCheck, DirectionTypes::DIRECTION_WEST, iMapWidth, iMapHeight, bWrapX, bWrapY);
                        kSecondInwardPlot = Map::GetAdjacentPlotCoord(
                            kPlotToCheck, DirectionTypes::DIRECTION_NORTHWEST, iMapWidth, iMapHeight, bWrapX, bWrapY);
                        break;
                    case DirectionTypes::DIRECTION_WEST:
                        kFirstInwardPlot = Map::GetAdjacentPlotCoord(
                            kPlotToCheck, DirectionTypes::DIRECTION_NORTHWEST, iMapWidth, iMapHeight, bWrapX, bWrapY);
                        kSecondInwardPlot = Map::GetAdjacentPlotCoord(
                            kPlotToCheck, DirectionTypes::DIRECTION_NORTHEAST, iMapWidth, iMapHeight, bWrapX, bWrapY);
                        break;
                    case DirectionTypes::DIRECTION_NORTHWEST:
                        kFirstInwardPlot = Map::GetAdjacentPlotCoord(
                            kPlotToCheck, DirectionTypes::DIRECTION_EAST, iMapWidth, iMapHeight, bWrapX, bWrapY);
                        kSecondInwardPlot = Map::GetAdjacentPlotCoord(
                            kPlotToCheck, DirectionTypes::DIRECTION_NORTHEAST, iMapWidth, iMapHeight, bWrapX, bWrapY);
                        break;
                    default:
                        break;
                }

                constexpr int INVALID_RING = -1;
                constexpr int HALF_BLOCKED = 0x1000000;
                int iFirstInwardLevel = INVALID_RING;
                int iSecondInwardLevel = INVALID_RING;
                bool bFirstHalfBlocked = false;
                bool bSecondHalfBlocked = false;
                if (kFirstInwardPlot.IsValid()) {
                    const int iRingOfFirstInwardPlot = GameCore::Map::GetPlotDistance(
                        kCenterPlot, kFirstInwardPlot, iMapWidth, iMapHeight, bWrapX, bWrapY);
                    if (iRingOfFirstInwardPlot == thisRing - 1) {
                        const uint iFirstInwardIndex = iMapWidth * kFirstInwardPlot.y + kFirstInwardPlot.x;
                        const int iStoredLevel = scratchPad[iFirstInwardIndex];
                        bFirstHalfBlocked = iStoredLevel >= HALF_BLOCKED;
                        iFirstInwardLevel = bFirstHalfBlocked ? iStoredLevel - HALF_BLOCKED : iStoredLevel;
                    }
                }
                if (kSecondInwardPlot.IsValid()) {
                    const int iRingOfSecondInwardPlot = GameCore::Map::GetPlotDistance(
                        kCenterPlot, kSecondInwardPlot, iMapWidth, iMapHeight, bWrapX, bWrapY);
                    if (iRingOfSecondInwardPlot == thisRing - 1) {
                        const uint iSecondInwardIndex = iMapWidth * kSecondInwardPlot.y + kSecondInwardPlot.x;
                        const int iStoredLevel = scratchPad[iSecondInwardIndex];
                        bSecondHalfBlocked = iStoredLevel >= HALF_BLOCKED;
                        iSecondInwardLevel = bSecondHalfBlocked ? iStoredLevel - HALF_BLOCKED : iStoredLevel;
                    }
                }

                const bool bIncludeFeatures = thisRing != iRangeWithOneExtraRing && !bSeeThroughFeatures;
                const bool bIncludeTerrain = thisRing != iRangeWithOneExtraRing && !bSeeThroughTerrain;
                const int iThisPlotLevel = GetSightThroughDistanceModifer(
                    kPlotToCheck.x, kPlotToCheck.y, bIncludeFeatures, bIncludeTerrain);
                // Prefer the nearer inward plot. Near ties can leave one half of the sight line blocked.
                if (iFirstInwardLevel != INVALID_RING && iSecondInwardLevel != INVALID_RING &&
                    iFirstInwardLevel != iSecondInwardLevel && !bFirstHalfBlocked && !bSecondHalfBlocked) {
                    GameCore::FixedPoint fP0X(iCenterX);
                    const GameCore::FixedPoint fP0Y(iCenterY);
                    GameCore::FixedPoint fP1X(kPlotToCheck.x);
                    const GameCore::FixedPoint fP1Y(kPlotToCheck.y);
                    if ((iCenterY & 1) != 0) fP0X += xConstHalf;
                    if ((kPlotToCheck.y & 1) != 0) fP1X += xConstHalf;
                    const GameCore::FixedPoint a = fP1Y - fP0Y;
                    const GameCore::FixedPoint b = fP0X - fP1X;
                    const GameCore::FixedPoint c = fP0Y * fP1X - fP1Y * fP0X;
                    GameCore::FixedPoint fFirstInwardX(kFirstInwardPlot.x);
                    const GameCore::FixedPoint fFirstInwardY(kFirstInwardPlot.y);
                    if ((kFirstInwardPlot.y & 1) != 0) fFirstInwardX += xConstHalf;
                    GameCore::FixedPoint fFirstDist =
                        (a * fFirstInwardX + b * fFirstInwardY + c);
                    fFirstDist = fFirstDist.Abs();
                    GameCore::FixedPoint fSecondInwardX(kSecondInwardPlot.x);
                    const GameCore::FixedPoint fSecondInwardY(kSecondInwardPlot.y);
                    if ((kSecondInwardPlot.y & 1) != 0) fSecondInwardX += xConstHalf;
                    GameCore::FixedPoint fSecondDist =
                        (a * fSecondInwardX + b * fSecondInwardY + c);
                    fSecondDist = fSecondDist.Abs();
                    if (fFirstDist - fSecondDist > xConstCloseDelta) {
                        scratchPad[kPlotToCheckIndex] = std::max(iSecondInwardLevel, iThisPlotLevel);
                        if (iThisPlotLevel > iSecondInwardLevel || (thisRing <= iRange && iCenterLevel >= iSecondInwardLevel)) {
                            aPlotArray.push_back(PlotEntry(kPlotToCheckIndex, thisRing));
                        }
                    } else if (fSecondDist - fFirstDist > xConstCloseDelta) {
                        scratchPad[kPlotToCheckIndex] = std::max(iFirstInwardLevel, iThisPlotLevel);
                        if (iThisPlotLevel > iFirstInwardLevel || (thisRing <= iRange && iCenterLevel >= iFirstInwardLevel)) {
                            aPlotArray.push_back(PlotEntry(kPlotToCheckIndex, thisRing));
                        }
                    } else {
                        const int iHighestInwardLevel = std::max(iFirstInwardLevel, iSecondInwardLevel);
                        const int iLowestInwardLevel = std::min(iFirstInwardLevel, iSecondInwardLevel);
                        const int iHighestLevel = std::max(iHighestInwardLevel, iThisPlotLevel);
                        const int iHighestLowestLevel = std::max(iLowestInwardLevel, iThisPlotLevel);
                        scratchPad[kPlotToCheckIndex] = iHighestLevel > iThisPlotLevel
                            ? iHighestLowestLevel + HALF_BLOCKED : iThisPlotLevel;
                        if (iThisPlotLevel > iLowestInwardLevel || (thisRing <= iRange && iCenterLevel >= iLowestInwardLevel)) {
                            aPlotArray.push_back(PlotEntry(kPlotToCheckIndex, thisRing));
                        }
                    }
                } else if (iFirstInwardLevel != INVALID_RING && !bFirstHalfBlocked) {
                    const int iHighestLevel = std::max(iFirstInwardLevel, iThisPlotLevel);
                    scratchPad[kPlotToCheckIndex] = iHighestLevel;
                    if (iThisPlotLevel > iFirstInwardLevel || (thisRing <= iRange && iCenterLevel >= iFirstInwardLevel)) {
                        aPlotArray.push_back(PlotEntry(kPlotToCheckIndex, thisRing));
                    }
                } else if (iSecondInwardLevel != INVALID_RING && !bSecondHalfBlocked) {
                    const int iHighestLevel = std::max(iSecondInwardLevel, iThisPlotLevel);
                    scratchPad[kPlotToCheckIndex] = iHighestLevel;
                    if (iThisPlotLevel > iSecondInwardLevel || (thisRing <= iRange && iCenterLevel >= iSecondInwardLevel)) {
                        aPlotArray.push_back(PlotEntry(kPlotToCheckIndex, thisRing));
                    }
                } else if (iFirstInwardLevel != INVALID_RING) {
                    const int iHighestLevel = std::max(iFirstInwardLevel, iThisPlotLevel);
                    scratchPad[kPlotToCheckIndex] = iHighestLevel;
                    if (iThisPlotLevel > iFirstInwardLevel || (thisRing <= iRange && iCenterLevel >= iFirstInwardLevel)) {
                        aPlotArray.push_back(PlotEntry(kPlotToCheckIndex, thisRing));
                    }
                } else if (iSecondInwardLevel != INVALID_RING) {
                    const int iHighestLevel = std::max(iSecondInwardLevel, iThisPlotLevel);
                    scratchPad[kPlotToCheckIndex] = iHighestLevel;
                    if (iThisPlotLevel > iSecondInwardLevel || (thisRing <= iRange && iCenterLevel >= iSecondInwardLevel)) {
                        aPlotArray.push_back(PlotEntry(kPlotToCheckIndex, thisRing));
                    }
                } else {
                    scratchPad[kPlotToCheckIndex] = iThisPlotLevel;
                }
            } else {
                aPlotArray.push_back(PlotEntry(kPlotToCheckIndex, thisRing));
                scratchPad[kPlotToCheckIndex] = 0;
            }
        }

        using GameCore::Map::Hexspace::Direction;
        int iNextDX;
        int iNextDY;
        if (iPlotCounter >= iMaxPlotNumberOnThisRing) {
            iNextDX = iDX + Direction::X()[static_cast<int>(DirectionTypes::DIRECTION_NORTHEAST)];
            iNextDY = iDY + Direction::Y()[static_cast<int>(DirectionTypes::DIRECTION_NORTHEAST)];
            ++thisRing;
            iMaxPlotNumberOnThisRing += 6 * thisRing;
            direction = DirectionTypes::DIRECTION_EAST;
        } else {
            iNextDX = iDX + Direction::X()[static_cast<int>(direction)];
            iNextDY = iDY + Direction::Y()[static_cast<int>(direction)];
            if (GameCore::Map::Hexspace::Distance(iNextDX, iNextDY) > thisRing) {
                direction = Direction::TurnRight(static_cast<int>(direction));
                iNextDX = iDX + Direction::X()[static_cast<int>(direction)];
                iNextDY = iDY + Direction::Y()[static_cast<int>(direction)];
            }
        }
        iDX = iNextDX;
        iDY = iNextDY;
        if (GameCore::Map::Hexspace::Distance(iDX, iDY) <= iRangeWithOneExtraRing) {
            const int x = GameCore::Map::Hexspace::PlotXToX(iCenterX, iCenterY) + iDX;
            const int y = iCenterY + iDY;
            const int plotX = GameCore::Map::CoordRange(GameCore::Map::Hexspace::XToPlotX(x, y), iMapWidth, bWrapX);
            const int plotY = GameCore::Map::CoordRange(y, iMapHeight, bWrapY);
            kPlotToCheck = plotX >= 0 && plotX < int(iMapWidth) && plotY >= 0 && plotY < int(iMapHeight)
                ? GameCore::PlotCoord(plotX, plotY) : GameCore::PlotCoord();
            kPlotToCheckIndex = iMapWidth * kPlotToCheck.y + kPlotToCheck.x;
        } else {
            kPlotToCheck.set(GameCore::PlotCoord::INVALID_COORD, GameCore::PlotCoord::INVALID_COORD);
        }
        ++iPlotCounter;
    }
}

// Linux XP2 RVA 0x2c46af0
void Manager::PolulateSight(GameCore::Unit::Instance* pkInstance, const GameCore::PlotCoord& kLoc) {
    int iSightRange = pkInstance->m_kSightModifiers.get().GetSightRange();
    if (iSightRange <= 0) return;
    if (pkInstance->m_kSightPlots.get().size() != 0) return;

    pkInstance->m_kSightPlots.edit().reserve(GetSightPlotBufferSize(iSightRange));
    GameCore::PlayerTypes eOwner = pkInstance->GetOwner();
    const int iCenterX = kLoc.x;
    const int iCenterY = kLoc.y;
    const bool bSeeThroughFeatures = pkInstance->CanSeeThroughFeatures();
    const bool bSeeThroughTerrain = pkInstance->CanSeeThroughTerrain();
    GetSightPlots(eOwner, iSightRange, iCenterX, iCenterY,
                  bSeeThroughFeatures, bSeeThroughTerrain, pkInstance->m_kSightPlots.edit());
}

// Linux XP2 RVA 0x2c46bb0
int Manager::GetSightDistanceModifier(PlayerTypes ePlayer, int iPlotX, int iPlotY) {
    const auto* plot = Context::Globals::GetMap()->GetPlot(iPlotX, iPlotY);
    if (!plot) return 0;
    int modifier = 0;
    if (plot->GetTerrainType() != TerrainTypes::NO_TERRAIN) {
        const auto& terrains = Definitions::GetTerrainDefinitions();
        modifier = terrains.At(static_cast<uint>(plot->GetTerrainType()))->GetSightModifier();
    }
    const auto* district = City::CManager::GetDistrictAt(plot->GetIndex());
    if (district) {
        const bool bDefensible = district->IsDefensible();
        modifier = bDefensible ? 1 : modifier;
    }
    return modifier;
}


// Linux XP2 RVA 0x2c46c40
int Manager::GetSightThroughDistanceModifer(int iPlotX, int iPlotY, bool bIncludeFeatures, bool bIncludeTerrain) {
    const auto* plot = Context::Globals::GetMap()->GetPlot(iPlotX, iPlotY);
    if (!plot) return 0;
    int modifier = 0;
    if (bIncludeTerrain && plot->GetTerrainType() != TerrainTypes::NO_TERRAIN) {
        const auto& terrains = Definitions::GetTerrainDefinitions();
        modifier = terrains.At(static_cast<uint>(plot->GetTerrainType()))->GetSightThroughModifier();
    }
    if (bIncludeFeatures && plot->GetFeatureType() != FeatureTypes::NO_FEATURE) {
        const auto& features = Definitions::GetFeatureDefinitions();
        modifier += features.At(static_cast<uint>(plot->GetFeatureType()))->GetSightThroughModifier();
    }
    return modifier;
}

// Linux XP2 RVA 0x2c46cf0
bool Manager::IsInSightPlots(GameCore::PlayerTypes ePlayer, int iRange, int iCenterX, int iCenterY,
                             bool bSeeThroughFeatures, int iTargetPlot) {
    const int iRangeWithOneExtraRing = iRange + 1;
    int thisRing = 0;
    DirectionTypes direction = DirectionTypes::DIRECTION_NORTHWEST;
    const GameCore::PlotCoord kCenterPlot(iCenterX, iCenterY);
    int iDX = 0;
    int iDY = 0;
    const int iCenterLevel = GetSightDistanceModifier(ePlayer, iCenterX, iCenterY);
    // Both counters are cumulative, including off-map steps on unwrapped edges.
    int iPlotCounter = 0;
    int iMaxPlotNumberOnThisRing = 0;
    const auto* pkMap = Context::Globals::GetMap();
    const uint iMapWidth = pkMap->GetGridWidth();
    const uint iMapHeight = pkMap->GetGridHeight();
    const bool bWrapX = pkMap->IsWrapX();
    const bool bWrapY = pkMap->IsWrapY();
    if (static_cast<uint>(iCenterX) >= iMapWidth || static_cast<uint>(iCenterY) >= iMapHeight) return false;
    const size_t scratchPadSize = size_t(iMapWidth) * iMapHeight * sizeof(int);
    int* scratchPad = static_cast<int*>(__builtin_alloca(scratchPadSize));
    std::memset(scratchPad, 0, scratchPadSize);
    GameCore::PlotCoord kPlotToCheck(iCenterX, iCenterY);
    uint kPlotToCheckIndex = iMapWidth * kPlotToCheck.y + kPlotToCheck.x;
    const GameCore::FixedPoint xConstHalf(0.5f);
    const GameCore::FixedPoint xConstCloseDelta(0.05f);

    while (thisRing <= iRangeWithOneExtraRing) {
        if (kPlotToCheck.IsValid()) {
            if (thisRing != 0) {
                GameCore::PlotCoord kFirstInwardPlot;
                GameCore::PlotCoord kSecondInwardPlot;
                switch (direction) {
                    case DirectionTypes::DIRECTION_NORTHEAST:
                        kFirstInwardPlot = Map::GetAdjacentPlotCoord(
                            kPlotToCheck, DirectionTypes::DIRECTION_EAST, iMapWidth, iMapHeight, bWrapX, bWrapY);
                        kSecondInwardPlot = Map::GetAdjacentPlotCoord(
                            kPlotToCheck, DirectionTypes::DIRECTION_SOUTHEAST, iMapWidth, iMapHeight, bWrapX, bWrapY);
                        break;
                    case DirectionTypes::DIRECTION_EAST:
                        kFirstInwardPlot = Map::GetAdjacentPlotCoord(
                            kPlotToCheck, DirectionTypes::DIRECTION_SOUTHWEST, iMapWidth, iMapHeight, bWrapX, bWrapY);
                        kSecondInwardPlot = Map::GetAdjacentPlotCoord(
                            kPlotToCheck, DirectionTypes::DIRECTION_SOUTHEAST, iMapWidth, iMapHeight, bWrapX, bWrapY);
                        break;
                    case DirectionTypes::DIRECTION_SOUTHEAST:
                        kFirstInwardPlot = Map::GetAdjacentPlotCoord(
                            kPlotToCheck, DirectionTypes::DIRECTION_SOUTHWEST, iMapWidth, iMapHeight, bWrapX, bWrapY);
                        kSecondInwardPlot = Map::GetAdjacentPlotCoord(
                            kPlotToCheck, DirectionTypes::DIRECTION_WEST, iMapWidth, iMapHeight, bWrapX, bWrapY);
                        break;
                    case DirectionTypes::DIRECTION_SOUTHWEST:
                        kFirstInwardPlot = Map::GetAdjacentPlotCoord(
                            kPlotToCheck, DirectionTypes::DIRECTION_WEST, iMapWidth, iMapHeight, bWrapX, bWrapY);
                        kSecondInwardPlot = Map::GetAdjacentPlotCoord(
                            kPlotToCheck, DirectionTypes::DIRECTION_NORTHWEST, iMapWidth, iMapHeight, bWrapX, bWrapY);
                        break;
                    case DirectionTypes::DIRECTION_WEST:
                        kFirstInwardPlot = Map::GetAdjacentPlotCoord(
                            kPlotToCheck, DirectionTypes::DIRECTION_NORTHWEST, iMapWidth, iMapHeight, bWrapX, bWrapY);
                        kSecondInwardPlot = Map::GetAdjacentPlotCoord(
                            kPlotToCheck, DirectionTypes::DIRECTION_NORTHEAST, iMapWidth, iMapHeight, bWrapX, bWrapY);
                        break;
                    case DirectionTypes::DIRECTION_NORTHWEST:
                        kFirstInwardPlot = Map::GetAdjacentPlotCoord(
                            kPlotToCheck, DirectionTypes::DIRECTION_EAST, iMapWidth, iMapHeight, bWrapX, bWrapY);
                        kSecondInwardPlot = Map::GetAdjacentPlotCoord(
                            kPlotToCheck, DirectionTypes::DIRECTION_NORTHEAST, iMapWidth, iMapHeight, bWrapX, bWrapY);
                        break;
                    default:
                        break;
                }

                constexpr int INVALID_RING = -1;
                constexpr int HALF_BLOCKED = 0x1000000;
                int iFirstInwardLevel = INVALID_RING;
                int iSecondInwardLevel = INVALID_RING;
                bool bFirstHalfBlocked = false;
                bool bSecondHalfBlocked = false;
                if (kFirstInwardPlot.IsValid()) {
                    const int iRingOfFirstInwardPlot = GameCore::Map::GetPlotDistance(
                        kCenterPlot, kFirstInwardPlot, iMapWidth, iMapHeight, bWrapX, bWrapY);
                    if (iRingOfFirstInwardPlot == thisRing - 1) {
                        const uint iFirstInwardIndex = iMapWidth * kFirstInwardPlot.y + kFirstInwardPlot.x;
                        const int iStoredLevel = scratchPad[iFirstInwardIndex];
                        bFirstHalfBlocked = iStoredLevel >= HALF_BLOCKED;
                        iFirstInwardLevel = bFirstHalfBlocked ? iStoredLevel - HALF_BLOCKED : iStoredLevel;
                    }
                }
                if (kSecondInwardPlot.IsValid()) {
                    const int iRingOfSecondInwardPlot = GameCore::Map::GetPlotDistance(
                        kCenterPlot, kSecondInwardPlot, iMapWidth, iMapHeight, bWrapX, bWrapY);
                    if (iRingOfSecondInwardPlot == thisRing - 1) {
                        const uint iSecondInwardIndex = iMapWidth * kSecondInwardPlot.y + kSecondInwardPlot.x;
                        const int iStoredLevel = scratchPad[iSecondInwardIndex];
                        bSecondHalfBlocked = iStoredLevel >= HALF_BLOCKED;
                        iSecondInwardLevel = bSecondHalfBlocked ? iStoredLevel - HALF_BLOCKED : iStoredLevel;
                    }
                }

                const bool bIncludeFeatures = thisRing != iRangeWithOneExtraRing && !bSeeThroughFeatures;
                const bool bIncludeTerrain = true;
                const int iThisPlotLevel = GetSightThroughDistanceModifer(
                    kPlotToCheck.x, kPlotToCheck.y, bIncludeFeatures, bIncludeTerrain);
                // Prefer the nearer inward plot. Near ties can leave one half of the sight line blocked.
                if (iFirstInwardLevel != INVALID_RING && iSecondInwardLevel != INVALID_RING &&
                    iFirstInwardLevel != iSecondInwardLevel && !bFirstHalfBlocked && !bSecondHalfBlocked) {
                    GameCore::FixedPoint fP0X(iCenterX);
                    const GameCore::FixedPoint fP0Y(iCenterY);
                    GameCore::FixedPoint fP1X(kPlotToCheck.x);
                    const GameCore::FixedPoint fP1Y(kPlotToCheck.y);
                    if ((iCenterY & 1) != 0) fP0X += xConstHalf;
                    if ((kPlotToCheck.y & 1) != 0) fP1X += xConstHalf;
                    const GameCore::FixedPoint a = fP1Y - fP0Y;
                    const GameCore::FixedPoint b = fP0X - fP1X;
                    const GameCore::FixedPoint c = fP0Y * fP1X - fP1Y * fP0X;
                    GameCore::FixedPoint fFirstInwardX(kFirstInwardPlot.x);
                    const GameCore::FixedPoint fFirstInwardY(kFirstInwardPlot.y);
                    if ((kFirstInwardPlot.y & 1) != 0) fFirstInwardX += xConstHalf;
                    GameCore::FixedPoint fFirstDist =
                        (a * fFirstInwardX + b * fFirstInwardY + c);
                    fFirstDist = fFirstDist.Abs();
                    GameCore::FixedPoint fSecondInwardX(kSecondInwardPlot.x);
                    const GameCore::FixedPoint fSecondInwardY(kSecondInwardPlot.y);
                    if ((kSecondInwardPlot.y & 1) != 0) fSecondInwardX += xConstHalf;
                    GameCore::FixedPoint fSecondDist =
                        (a * fSecondInwardX + b * fSecondInwardY + c);
                    fSecondDist = fSecondDist.Abs();
                    if (fFirstDist - fSecondDist > xConstCloseDelta) {
                        scratchPad[kPlotToCheckIndex] = std::max(iSecondInwardLevel, iThisPlotLevel);
                        if (iThisPlotLevel > iSecondInwardLevel || (thisRing <= iRange && iCenterLevel >= iSecondInwardLevel)) {
                            if (kPlotToCheckIndex == static_cast<uint>(iTargetPlot)) return true;
                        }
                    } else if (fSecondDist - fFirstDist > xConstCloseDelta) {
                        scratchPad[kPlotToCheckIndex] = std::max(iFirstInwardLevel, iThisPlotLevel);
                        if (iThisPlotLevel > iFirstInwardLevel || (thisRing <= iRange && iCenterLevel >= iFirstInwardLevel)) {
                            if (kPlotToCheckIndex == static_cast<uint>(iTargetPlot)) return true;
                        }
                    } else {
                        const int iHighestInwardLevel = std::max(iFirstInwardLevel, iSecondInwardLevel);
                        const int iLowestInwardLevel = std::min(iFirstInwardLevel, iSecondInwardLevel);
                        const int iHighestLevel = std::max(iHighestInwardLevel, iThisPlotLevel);
                        const int iHighestLowestLevel = std::max(iLowestInwardLevel, iThisPlotLevel);
                        scratchPad[kPlotToCheckIndex] = iHighestLevel > iThisPlotLevel
                            ? iHighestLowestLevel + HALF_BLOCKED : iThisPlotLevel;
                        if (iThisPlotLevel > iLowestInwardLevel || (thisRing <= iRange && iCenterLevel >= iLowestInwardLevel)) {
                            if (kPlotToCheckIndex == static_cast<uint>(iTargetPlot)) return true;
                        }
                    }
                } else if (iFirstInwardLevel != INVALID_RING && !bFirstHalfBlocked) {
                    const int iHighestLevel = std::max(iFirstInwardLevel, iThisPlotLevel);
                    scratchPad[kPlotToCheckIndex] = iHighestLevel;
                    if (iThisPlotLevel > iFirstInwardLevel || (thisRing <= iRange && iCenterLevel >= iFirstInwardLevel)) {
                        if (kPlotToCheckIndex == static_cast<uint>(iTargetPlot)) return true;
                    }
                } else if (iSecondInwardLevel != INVALID_RING && !bSecondHalfBlocked) {
                    const int iHighestLevel = std::max(iSecondInwardLevel, iThisPlotLevel);
                    scratchPad[kPlotToCheckIndex] = iHighestLevel;
                    if (iThisPlotLevel > iSecondInwardLevel || (thisRing <= iRange && iCenterLevel >= iSecondInwardLevel)) {
                        if (kPlotToCheckIndex == static_cast<uint>(iTargetPlot)) return true;
                    }
                } else if (iFirstInwardLevel != INVALID_RING) {
                    const int iHighestLevel = std::max(iFirstInwardLevel, iThisPlotLevel);
                    scratchPad[kPlotToCheckIndex] = iHighestLevel;
                    if (iThisPlotLevel > iFirstInwardLevel || (thisRing <= iRange && iCenterLevel >= iFirstInwardLevel)) {
                        if (kPlotToCheckIndex == static_cast<uint>(iTargetPlot)) return true;
                    }
                } else if (iSecondInwardLevel != INVALID_RING) {
                    const int iHighestLevel = std::max(iSecondInwardLevel, iThisPlotLevel);
                    scratchPad[kPlotToCheckIndex] = iHighestLevel;
                    if (iThisPlotLevel > iSecondInwardLevel || (thisRing <= iRange && iCenterLevel >= iSecondInwardLevel)) {
                        if (kPlotToCheckIndex == static_cast<uint>(iTargetPlot)) return true;
                    }
                } else {
                    scratchPad[kPlotToCheckIndex] = iThisPlotLevel;
                }
            } else {
                if (kPlotToCheckIndex == static_cast<uint>(iTargetPlot)) return true;
                scratchPad[kPlotToCheckIndex] = 0;
            }
        }

        using GameCore::Map::Hexspace::Direction;
        int iNextDX;
        int iNextDY;
        if (iPlotCounter >= iMaxPlotNumberOnThisRing) {
            iNextDX = iDX + Direction::X()[static_cast<int>(DirectionTypes::DIRECTION_NORTHEAST)];
            iNextDY = iDY + Direction::Y()[static_cast<int>(DirectionTypes::DIRECTION_NORTHEAST)];
            ++thisRing;
            iMaxPlotNumberOnThisRing += 6 * thisRing;
            direction = DirectionTypes::DIRECTION_EAST;
        } else {
            iNextDX = iDX + Direction::X()[static_cast<int>(direction)];
            iNextDY = iDY + Direction::Y()[static_cast<int>(direction)];
            if (GameCore::Map::Hexspace::Distance(iNextDX, iNextDY) > thisRing) {
                direction = Direction::TurnRight(static_cast<int>(direction));
                iNextDX = iDX + Direction::X()[static_cast<int>(direction)];
                iNextDY = iDY + Direction::Y()[static_cast<int>(direction)];
            }
        }
        iDX = iNextDX;
        iDY = iNextDY;
        if (GameCore::Map::Hexspace::Distance(iDX, iDY) <= iRangeWithOneExtraRing) {
            const int x = GameCore::Map::Hexspace::PlotXToX(iCenterX, iCenterY) + iDX;
            const int y = iCenterY + iDY;
            const int plotX = GameCore::Map::CoordRange(GameCore::Map::Hexspace::XToPlotX(x, y), iMapWidth, bWrapX);
            const int plotY = GameCore::Map::CoordRange(y, iMapHeight, bWrapY);
            kPlotToCheck = plotX >= 0 && plotX < int(iMapWidth) && plotY >= 0 && plotY < int(iMapHeight)
                ? GameCore::PlotCoord(plotX, plotY) : GameCore::PlotCoord();
            kPlotToCheckIndex = iMapWidth * kPlotToCheck.y + kPlotToCheck.x;
        } else {
            kPlotToCheck.set(GameCore::PlotCoord::INVALID_COORD, GameCore::PlotCoord::INVALID_COORD);
        }
        ++iPlotCounter;
    }
    return false;
}

// Linux XP2 RVA 0x2c47940
bool Manager::CanSeePlot(const GameCore::Unit::Instance* pkUnit, GameCore::PlayerTypes ePlayer, int iRange,
                         const GameCore::PlotCoord& origin, const GameCore::PlotCoord& destination) {
    const GameCore::Map::Instance* pkMap = &GameCore::Map::GetInstance();
    const GameCore::Map::Plot::Instance* pkDestination = pkMap->GetPlot(destination);
    if (!pkDestination) return false;
    const int desiredPlot = pkDestination->GetIndex();

    if (pkUnit) {
        if (pkUnit->GetLocation() == origin && pkUnit->GetSightRange() >= iRange) {
            const PlotArray& sightPlots = pkUnit->GetSightPlots();
            const auto itr = std::find_if(sightPlots.begin(), sightPlots.end(),
                [desiredPlot](const GameCore::Unit::Sight::PlotEntry& kEntry) {
                    return kEntry.m_uiIndex == static_cast<uint>(desiredPlot);
                });
            return itr != sightPlots.end();
        }
    }
    int iCenterX;
    int iCenterY;
    bool bSeeThroughFeatures;
    if (pkUnit) {
        ePlayer = pkUnit->GetOwner();
        iCenterX = origin.x;
        iCenterY = origin.y;
        bSeeThroughFeatures = pkUnit->CanSeeThroughFeatures();
    } else {
        iCenterX = origin.x;
        iCenterY = origin.y;
        bSeeThroughFeatures = false;
    }
    return IsInSightPlots(ePlayer, iRange, iCenterX, iCenterY,
                          bSeeThroughFeatures, desiredPlot);
}

// Linux XP2 RVA 0x2c47a60
bool Manager::CanSeeDisplacedPlot(GameCore::PlayerTypes, const GameCore::Map::Plot::Instance* origin,
                                  const GameCore::Map::Plot::Instance* destination, int dX, int dY,
                                  bool, bool) {
    const GameCore::Map::Instance* pkMap = Context::Globals::GetMap();
    const auto& terrains = Definitions::GetTerrainDefinitions();
    if (destination) {
        int iHexDistanceBetweenPlots = pkMap->GetPlotDistance(origin->GetLocation(), destination->GetLocation());
        GameCore::FixedPoint fHexDistanceBetweenPlots(iHexDistanceBetweenPlots);
        if (iHexDistanceBetweenPlots <= 1) return true;

        int fromLevel = terrains.At(static_cast<uint>(origin->GetTerrainType()))->GetSightModifier();
        GameCore::FixedPoint fDeltaXPerStep = GameCore::FixedPoint(dX) / fHexDistanceBetweenPlots;
        GameCore::FixedPoint fDeltaYPerStep = GameCore::FixedPoint(dY) / fHexDistanceBetweenPlots;
        GameCore::FixedPoint absDeltaXPerStep = fDeltaXPerStep.Abs();
        GameCore::FixedPoint absDeltaYPerStep = fDeltaYPerStep.Abs();
        GameCore::FixedPoint epsilon;
        epsilon.SetRaw(1);
        bool bSpecialCaseX = absDeltaXPerStep > -(epsilon - GameCore::FixedPoint(0.5f)) &&
            absDeltaXPerStep < epsilon + GameCore::FixedPoint(0.5f);
        bool bSpecialCaseY = absDeltaYPerStep > -(epsilon - GameCore::FixedPoint(0.5f)) &&
            absDeltaYPerStep < epsilon + GameCore::FixedPoint(0.5f);

        GameCore::FixedPoint fThisStepX(0);
        GameCore::FixedPoint fThisStepY(0);
        for (int iThisStep = 1; iThisStep < iHexDistanceBetweenPlots; ++iThisStep) {
            fThisStepX += fDeltaXPerStep;
            fThisStepY += fDeltaYPerStep;
            int iNextDX = fThisStepX.AsInt();
            int iNextDY = fThisStepY.AsInt();
            const bool bOdd = (iThisStep & 1) != 0;
            bool bBlocked = false;

            if (bSpecialCaseX && bSpecialCaseY && bOdd) {
                const GameCore::Map::Plot::Instance* passThroughPlot =
                    pkMap->GetPlotFromDelta(origin->GetLocation(), (fThisStepX + fDeltaXPerStep).AsInt(), iNextDY);
                if (passThroughPlot) {
                    const int passThroughLevel =
                        terrains.At(static_cast<uint>(passThroughPlot->GetTerrainType()))->GetSightModifier();
                    if (fromLevel < passThroughLevel) {
                        const auto* otherPassThroughPlot = pkMap->GetPlotFromDelta(
                            origin->GetLocation(), iNextDX, (fThisStepY + fDeltaYPerStep).AsInt());
                        if (otherPassThroughPlot) {
                            const int otherPassThroughLevel =
                                terrains.At(static_cast<uint>(otherPassThroughPlot->GetTerrainType()))->GetSightModifier();
                            if (fromLevel < otherPassThroughLevel) bBlocked = true;
                        }
                    }
                } else {
                    bBlocked = true;
                }
            } else {
                const auto* passThroughPlot = pkMap->GetPlotFromDelta(origin->GetLocation(), iNextDX, iNextDY);
                if (passThroughPlot) {
                    const int passThroughLevel =
                        terrains.At(static_cast<uint>(passThroughPlot->GetTerrainType()))->GetSightModifier();
                    if (fromLevel < passThroughLevel) bBlocked = true;
                } else {
                    bBlocked = true;
                }
                if (bBlocked && bOdd) {
                    if (bSpecialCaseX) {
                        bBlocked = false;
                        iNextDX = (fThisStepX + fDeltaXPerStep).AsInt();
                    }
                    if (bSpecialCaseY) {
                        bBlocked = false;
                        iNextDY = (fThisStepY + fDeltaYPerStep).AsInt();
                    }
                    if (!bBlocked) {
                        const auto* alternate = pkMap->GetPlotFromDelta(origin->GetLocation(), iNextDX, iNextDY);
                        if (alternate) {
                            const int passThroughLevel =
                                terrains.At(static_cast<uint>(alternate->GetTerrainType()))->GetSightModifier();
                            if (fromLevel < passThroughLevel) bBlocked = true;
                        } else {
                            bBlocked = true;
                        }
                    }
                }
            }
            if (bBlocked) return false;
        }
    }
    return true;
}

} // namespace GameCore::Unit::Sight
