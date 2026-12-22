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

// Linux XP2 RVA 0x2c45a30
void Manager::UpdateMap(GameCore::Unit::Instance* pkInstance, const GameCore::PlotCoord& kLoc, bool bAddToMap) {
    PlotArray kTempSightPlotsArray;
    if (bAddToMap) {
        const int iSightRange = pkInstance->m_kSightModifiers.get().GetSightRange();
        if (iSightRange > 0) {
            kTempSightPlotsArray.reserve(GetSightPlotBufferSize(iSightRange));
            GetSightPlots(pkInstance->GetOwner(), iSightRange, kLoc.x, kLoc.y,
                          pkInstance->CanSeeThroughFeatures(), pkInstance->CanSeeThroughTerrain(),
                          kTempSightPlotsArray);
            DoUpdateMap(pkInstance, kLoc, kTempSightPlotsArray, true);

            const PlotArray& kSightPlotsArray = pkInstance->m_kSightPlots.get();
            if (kSightPlotsArray.size() != 0) {
                const GameCore::PlotCoord kPrevLoc =
                    GameCore::Map::GetInstance().GetPlotXY(kSightPlotsArray.front().m_uiIndex);
                DoUpdateMap(pkInstance, kPrevLoc, kSightPlotsArray, false);
            }

            pkInstance->m_kSightPlots.edit().clear();
            if (kTempSightPlotsArray.size() != 0) {
                pkInstance->m_kSightPlots.edit().reserve(GetSightPlotBufferSize(iSightRange));
                for (const GameCore::Unit::Sight::PlotEntry& kEntry : kTempSightPlotsArray) {
                    pkInstance->m_kSightPlots.edit().push_back(kEntry);
                }
            }
            return;
        }
    }

    const PlotArray& kSightPlotsArray = pkInstance->m_kSightPlots.get();
    if (kSightPlotsArray.size() != 0) {
        const GameCore::PlotCoord kPrevLoc = GameCore::Map::GetInstance().GetPlotXY(kSightPlotsArray.front().m_uiIndex);
        DoUpdateMap(pkInstance, kPrevLoc, kSightPlotsArray, false);
    }

    pkInstance->m_kSightPlots.edit().clear();
}

// Linux XP2 RVA 0x2c45c40
void Manager::DoUpdateMap(GameCore::Unit::Instance* pkInstance, const GameCore::PlotCoord& kLoc,
                          const PlotArray& kSightPlotsArray, bool bAddToMap) {
    const int iSightRange = pkInstance->m_kSightModifiers.get().GetSightRange();
    const GameCore::Map::Instance* pkMap = Context::Globals::GetMap();
    GameCore::Map::Player::Visibility::Manager& kPlayerVisibilityManager =
        Context::Globals::EditPlayerVisibility();
    const GameCore::HiddenVisibilityTypes eHiddenType = pkInstance->GetSightModifiers().GetSeeHiddenType();
    const GameCore::PlayerTypes eOwner = pkInstance->GetOwner();
    const int iSourceCenter = pkMap->GetPlotIndex(kLoc);
    const GameCore::Map::Player::Visibility::Instance& kPlayerVisibility =
        kPlayerVisibilityManager.GetVisibility(eOwner);
    const GameCore::Player::Instance& kPlayer = Context::Globals::GetPlayer(eOwner);
    const GameCore::DomainTypes eDomain = pkInstance->GetDomain();
    const GameCore::Player::UnitID kUnitID = pkInstance->GetComponentID();

    const int iChange = 2 * bAddToMap - 1;
    for (PlotArray::const_iterator itr = kSightPlotsArray.begin(); itr != kSightPlotsArray.end(); ++itr) {
        const GameCore::Unit::Sight::PlotEntry& kEntry = *itr;
        const GameCore::Map::Plot::Instance* pkPlot = pkMap->GetPlotUnchecked(static_cast<int>(kEntry.m_uiIndex));
        const GameCore::HiddenVisibilityTypes eHiddenVisibilityForPlot = pkPlot->IsWater()
            ? (eDomain == GameCore::DomainTypes::DOMAIN_SEA ? eHiddenType : static_cast<GameCore::HiddenVisibilityTypes>(-1))
            : (eDomain == GameCore::DomainTypes::DOMAIN_LAND ? eHiddenType : static_cast<GameCore::HiddenVisibilityTypes>(-1));
        const int iPlotIndex = pkPlot->GetIndex();
        const bool bNaturalWonderRevealedBefore = kPlayer.GetRevealedFeature(pkPlot->GetFeatureType());
        const bool bFirstReveal = kPlayerVisibility.IsRevealed(kEntry.m_uiIndex);
        const GameCore::Map::Player::Visibility::VisibilityChangeResult eResult =
            kPlayerVisibilityManager.ChangeVisibilityCount(eOwner, iPlotIndex, iChange,
                eHiddenVisibilityForPlot, true, kEntry.m_iRing < 2, iSourceCenter, iSightRange, kUnitID);
        if (eResult != GameCore::Map::Player::Visibility::VISIBILITY_CHANGE_TO_VISIBLE) continue;

        if (!bNaturalWonderRevealedBefore && !bFirstReveal &&
            kPlayer.GetRevealedFeature(pkPlot->GetFeatureType())) {
            const char* promotionClass = pkInstance->GetDefinition()->GetPromotionClass();
            if (promotionClass && std::strcmp(promotionClass, "PROMOTION_CLASS_RECON") == 0) {
                const int iExperienceFromNatWonder =
                    Context::Globals::GetParameters()->EXPERIENCE_REVEAL_NATURAL_WONDER();
                const GameCore::FixedPoint xModifiedXP =
                    pkInstance->GetExperience().GetExperienceModifier(false) * GameCore::FixedPoint(iExperienceFromNatWonder);
                pkInstance->EditExperience().ChangeExperience(xModifiedXP.AsInt());
            }
        }

        GameCore::Rules::Players::Get().OnPlotVisibilityChanged(
            pkPlot, &kPlayer, kUnitID, static_cast<GameCore::PlayerTypes>(-1), !bFirstReveal);
        GameCore::Game::Instance* pkGame = Context::Globals::GetGame();
        pkGame->GetSignals().OnPlotRevealed.Dispatch(pkInstance, pkPlot);
    }
}

// Linux XP2 RVA 0x2c46af0
void Manager::PolulateSight(GameCore::Unit::Instance* pkInstance, const GameCore::PlotCoord& kLoc) {
    const int iSightRange = pkInstance->m_kSightModifiers.get().GetSightRange();
    if (iSightRange <= 0) return;
    if (pkInstance->m_kSightPlots.get().size() != 0) return;

    pkInstance->m_kSightPlots.edit().reserve(GetSightPlotBufferSize(iSightRange));
    const GameCore::PlayerTypes eOwner = pkInstance->GetOwner();
    const int iCenterX = kLoc.x;
    const int iCenterY = kLoc.y;
    const bool bSeeThroughFeatures = pkInstance->CanSeeThroughFeatures();
    const bool bSeeThroughTerrain = pkInstance->CanSeeThroughTerrain();
    GetSightPlots(eOwner, iSightRange, iCenterX, iCenterY,
                  bSeeThroughFeatures, bSeeThroughTerrain, pkInstance->m_kSightPlots.edit());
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
    if (!destination) return true;
    const int iHexDistanceBetweenPlots = pkMap->GetPlotDistance(origin->GetLocation(), destination->GetLocation());
    const GameCore::FixedPoint fHexDistanceBetweenPlots(iHexDistanceBetweenPlots);
    if (iHexDistanceBetweenPlots <= 1) return true;

    const int fromLevel = terrains.At(static_cast<uint>(origin->GetTerrainType()))->GetSightModifier();
    const GameCore::FixedPoint fDeltaXPerStep = GameCore::FixedPoint(dX) / fHexDistanceBetweenPlots;
    const GameCore::FixedPoint fDeltaYPerStep = GameCore::FixedPoint(dY) / fHexDistanceBetweenPlots;
    const GameCore::FixedPoint absDeltaXPerStep = fDeltaXPerStep.Abs();
    const GameCore::FixedPoint absDeltaYPerStep = fDeltaYPerStep.Abs();
    GameCore::FixedPoint epsilon;
    epsilon.SetRaw(1);
    const GameCore::FixedPoint half(0.5f);
    const bool bSpecialCaseX = absDeltaXPerStep > -(epsilon - half) && absDeltaXPerStep < epsilon + half;
    const bool bSpecialCaseY = absDeltaYPerStep > -(epsilon - half) && absDeltaYPerStep < epsilon + half;

    GameCore::FixedPoint fThisStepX(0);
    GameCore::FixedPoint fThisStepY(0);
    for (int iThisStep = 1; iThisStep < iHexDistanceBetweenPlots; ++iThisStep) {
        fThisStepX += fDeltaXPerStep;
        fThisStepY += fDeltaYPerStep;
        const bool bOdd = (iThisStep & 1) != 0;
        bool bBlocked = false;

        if (bOdd && bSpecialCaseX && bSpecialCaseY) {
            const GameCore::Map::Plot::Instance* passThroughPlot =
                pkMap->GetPlotFromDelta(origin->GetLocation(), (fThisStepX + fDeltaXPerStep).AsInt(), fThisStepY.AsInt());
            if (!passThroughPlot) return false;
            else {
                const int passThroughLevel =
                    terrains.At(static_cast<uint>(passThroughPlot->GetTerrainType()))->GetSightModifier();
                if (passThroughLevel > fromLevel) {
                    const GameCore::Map::Plot::Instance* otherPassThroughPlot =
                        pkMap->GetPlotFromDelta(origin->GetLocation(), fThisStepX.AsInt(),
                                                (fThisStepY + fDeltaYPerStep).AsInt());
                    if (otherPassThroughPlot) {
                        const int otherPassThroughLevel =
                            terrains.At(static_cast<uint>(otherPassThroughPlot->GetTerrainType()))->GetSightModifier();
                        bBlocked = otherPassThroughLevel > fromLevel;
                    }
                    if (bBlocked) return false;
                }
            }
        } else {
            const GameCore::Map::Plot::Instance* passThroughPlot =
                pkMap->GetPlotFromDelta(origin->GetLocation(), fThisStepX.AsInt(), fThisStepY.AsInt());
            if (passThroughPlot) {
                const int passThroughLevel =
                    terrains.At(static_cast<uint>(passThroughPlot->GetTerrainType()))->GetSightModifier();
                if (passThroughLevel > fromLevel) continue;
            } else {
                bBlocked = true;
            }
            if (!bBlocked) continue;
            if (!bOdd || (!bSpecialCaseX && !bSpecialCaseY)) return false;

            const GameCore::Map::Plot::Instance* otherPassThroughPlot = pkMap->GetPlotFromDelta(
                origin->GetLocation(), bSpecialCaseX ? (fThisStepX + fDeltaXPerStep).AsInt() : fThisStepX.AsInt(),
                bSpecialCaseY ? (fThisStepY + fDeltaYPerStep).AsInt() : fThisStepY.AsInt());
            if (!otherPassThroughPlot) return false;
            const int otherPassThroughLevel =
                terrains.At(static_cast<uint>(otherPassThroughPlot->GetTerrainType()))->GetSightModifier();
            if (otherPassThroughLevel > fromLevel) return false;
        }
    }
    return true;
}

// Linux XP2 RVA 0x2c45f70
void Manager::GetSightPlots(GameCore::PlayerTypes ePlayer, int iRange, int iCenterX, int iCenterY,
                            bool bSeeThroughFeatures, bool bSeeThroughTerrain, PlotArray& aPlotArray) {
    aPlotArray.clear();
    const GameCore::PlotCoord kCenterPlot(iCenterX, iCenterY);
    const int iCenterLevel = GetSightDistanceModifier(ePlayer, iCenterX, iCenterY);
    const GameCore::Map::Instance* pkMap = Context::Globals::GetMap();
    const int iMapWidth = pkMap->GetGridWidth();
    const int iMapHeight = pkMap->GetGridHeight();
    const bool bWrapX = pkMap->IsWrapX();
    const bool bWrapY = pkMap->IsWrapY();
    const size_t scratchPadSize = static_cast<size_t>(iMapWidth) * static_cast<size_t>(iMapHeight) * sizeof(int);
    int* scratchPad = static_cast<int*>(__builtin_alloca(scratchPadSize));
    std::memset(scratchPad, 0, scratchPadSize);
    const GameCore::FixedPoint xConstHalf(0.5f);
    const GameCore::FixedPoint xConstCloseDelta(0.05f);
    if (iRange < -1 || !pkMap->IsPlot(kCenterPlot)) return;

    const int iRangeWithOneExtraRing = iRange + 1;
    const int iCenterIndex = iMapWidth * iCenterY + iCenterX;
    const int INVALID_RING = -1;
    const int HALF_BLOCKED = 0x1000000;
    scratchPad[iCenterIndex] = 0;
    aPlotArray.push_back(GameCore::Unit::Sight::PlotEntry(static_cast<uint>(iCenterIndex), 0));

    int iDX = 0;
    int iDY = 0;
    for (int thisRing = 1; thisRing <= iRangeWithOneExtraRing; ++thisRing) {
        int eDirectionOfNextTileToCheck = 1;
        ++iDY;
        const int iMaxPlotNumberOnThisRing = 6 * thisRing;
        for (int iPlotCounter = 0; iPlotCounter < iMaxPlotNumberOnThisRing; ++iPlotCounter) {
            if (iPlotCounter != 0) {
                if (GameCore::Map::Hexspace::Distance(
                        iDX + GameCore::Map::Hexspace::Direction::X()[eDirectionOfNextTileToCheck],
                        iDY + GameCore::Map::Hexspace::Direction::Y()[eDirectionOfNextTileToCheck]) > thisRing) {
                    eDirectionOfNextTileToCheck = (eDirectionOfNextTileToCheck + 1) % 6;
                }
                iDX += GameCore::Map::Hexspace::Direction::X()[eDirectionOfNextTileToCheck];
                iDY += GameCore::Map::Hexspace::Direction::Y()[eDirectionOfNextTileToCheck];
            }

            const int iNextDX = GameCore::Map::Hexspace::PlotXToX(kCenterPlot) + iDX;
            const int iNextDY = iCenterY + iDY;
            const int iPlotX = GameCore::Map::CoordRange(
                GameCore::Map::Hexspace::XToPlotX(iNextDX, iNextDY), iMapWidth, bWrapX);
            const int iPlotY = GameCore::Map::CoordRange(iNextDY, iMapHeight, bWrapY);
            if (iPlotX < 0 || iPlotX >= iMapWidth || iPlotY < 0 || iPlotY >= iMapHeight) continue;

            const GameCore::PlotCoord kPlotToCheck(iPlotX, iPlotY);
            const int kPlotToCheckIndex = iMapWidth * iPlotY + iPlotX;
            GameCore::PlotCoord kFirstInwardPlot;
            GameCore::PlotCoord kSecondInwardPlot;
            switch (eDirectionOfNextTileToCheck) {
                case 0:
                    kFirstInwardPlot = GameCore::Map::GetAdjacentPlotCoord(kPlotToCheck, static_cast<GameCore::DirectionTypes>(1), iMapWidth, iMapHeight, bWrapX, bWrapY);
                    kSecondInwardPlot = GameCore::Map::GetAdjacentPlotCoord(kPlotToCheck, static_cast<GameCore::DirectionTypes>(2), iMapWidth, iMapHeight, bWrapX, bWrapY);
                    break;
                case 1:
                    kFirstInwardPlot = GameCore::Map::GetAdjacentPlotCoord(kPlotToCheck, static_cast<GameCore::DirectionTypes>(3), iMapWidth, iMapHeight, bWrapX, bWrapY);
                    kSecondInwardPlot = GameCore::Map::GetAdjacentPlotCoord(kPlotToCheck, static_cast<GameCore::DirectionTypes>(2), iMapWidth, iMapHeight, bWrapX, bWrapY);
                    break;
                case 2:
                    kFirstInwardPlot = GameCore::Map::GetAdjacentPlotCoord(kPlotToCheck, static_cast<GameCore::DirectionTypes>(3), iMapWidth, iMapHeight, bWrapX, bWrapY);
                    kSecondInwardPlot = GameCore::Map::GetAdjacentPlotCoord(kPlotToCheck, static_cast<GameCore::DirectionTypes>(4), iMapWidth, iMapHeight, bWrapX, bWrapY);
                    break;
                case 3:
                    kFirstInwardPlot = GameCore::Map::GetAdjacentPlotCoord(kPlotToCheck, static_cast<GameCore::DirectionTypes>(4), iMapWidth, iMapHeight, bWrapX, bWrapY);
                    kSecondInwardPlot = GameCore::Map::GetAdjacentPlotCoord(kPlotToCheck, static_cast<GameCore::DirectionTypes>(5), iMapWidth, iMapHeight, bWrapX, bWrapY);
                    break;
                case 4:
                    kFirstInwardPlot = GameCore::Map::GetAdjacentPlotCoord(kPlotToCheck, static_cast<GameCore::DirectionTypes>(5), iMapWidth, iMapHeight, bWrapX, bWrapY);
                    kSecondInwardPlot = GameCore::Map::GetAdjacentPlotCoord(kPlotToCheck, static_cast<GameCore::DirectionTypes>(0), iMapWidth, iMapHeight, bWrapX, bWrapY);
                    break;
                default:
                    kFirstInwardPlot = GameCore::Map::GetAdjacentPlotCoord(kPlotToCheck, static_cast<GameCore::DirectionTypes>(0), iMapWidth, iMapHeight, bWrapX, bWrapY);
                    kSecondInwardPlot = GameCore::Map::GetAdjacentPlotCoord(kPlotToCheck, static_cast<GameCore::DirectionTypes>(1), iMapWidth, iMapHeight, bWrapX, bWrapY);
                    break;
            }

            int iRingOfFirstInwardPlot = INVALID_RING;
            int iRingOfSecondInwardPlot = INVALID_RING;
            int iFirstInwardLevel = INVALID_RING;
            int iSecondInwardLevel = INVALID_RING;
            bool bFirstHalfBlocked = false;
            bool bSecondHalfBlocked = false;
            if (kFirstInwardPlot.IsValid()) {
                iRingOfFirstInwardPlot = GameCore::Map::GetPlotDistance(
                    kCenterPlot, kFirstInwardPlot, iMapWidth, iMapHeight, bWrapX, bWrapY);
                if (iRingOfFirstInwardPlot == thisRing - 1) {
                    const int iFirstInwardIndex = iMapWidth * kFirstInwardPlot.y + kFirstInwardPlot.x;
                    const int iStoredLevel = scratchPad[iFirstInwardIndex];
                    bFirstHalfBlocked = iStoredLevel >= HALF_BLOCKED;
                    iFirstInwardLevel = bFirstHalfBlocked ? iStoredLevel - HALF_BLOCKED : iStoredLevel;
                }
            }
            if (kSecondInwardPlot.IsValid()) {
                iRingOfSecondInwardPlot = GameCore::Map::GetPlotDistance(
                    kCenterPlot, kSecondInwardPlot, iMapWidth, iMapHeight, bWrapX, bWrapY);
                if (iRingOfSecondInwardPlot == thisRing - 1) {
                    const int iSecondInwardIndex = iMapWidth * kSecondInwardPlot.y + kSecondInwardPlot.x;
                    const int iStoredLevel = scratchPad[iSecondInwardIndex];
                    bSecondHalfBlocked = iStoredLevel >= HALF_BLOCKED;
                    iSecondInwardLevel = bSecondHalfBlocked ? iStoredLevel - HALF_BLOCKED : iStoredLevel;
                }
            }

            const bool bIncludeFeatures = thisRing <= iRange && !bSeeThroughFeatures;
            const bool bIncludeTerrain = thisRing <= iRange && !bSeeThroughTerrain;
            const int iThisPlotLevel = GetSightThroughDistanceModifer(
                iPlotX, iPlotY, bIncludeFeatures, bIncludeTerrain);
            int iHighestLevel = iThisPlotLevel;
            int iHighestInwardLevel = -1;
            int iLowestInwardLevel = -1;
            int iHighestLowestLevel = iThisPlotLevel;
            bool bHalfBlocked = false;
            int iObstructionLevel = INVALID_RING;
            const bool bBothInwardPlotsValid = iFirstInwardLevel != INVALID_RING && iSecondInwardLevel != INVALID_RING;

            if (bBothInwardPlotsValid && iFirstInwardLevel != iSecondInwardLevel &&
                !bFirstHalfBlocked && !bSecondHalfBlocked) {
                GameCore::FixedPoint fP0X(iCenterX);
                if ((iCenterY & 1) != 0) fP0X += xConstHalf;
                const GameCore::FixedPoint fP0Y(kCenterPlot.y);
                GameCore::FixedPoint fP1X(iPlotX);
                if ((iPlotY & 1) != 0) fP1X += xConstHalf;
                const GameCore::FixedPoint fP1Y(kPlotToCheck.y);
                const GameCore::FixedPoint a = fP0Y - fP1Y;
                const GameCore::FixedPoint b = fP1X - fP0X;
                const GameCore::FixedPoint c = fP0X * fP1Y - fP1X * fP0Y;
                GameCore::FixedPoint fFirstInwardX(kFirstInwardPlot.x);
                if ((kFirstInwardPlot.y & 1) != 0) fFirstInwardX += xConstHalf;
                const GameCore::FixedPoint fFirstInwardY(kFirstInwardPlot.y);
                const GameCore::FixedPoint fFirstDist =
                    (a * fFirstInwardX + b * fFirstInwardY + c).Abs();
                GameCore::FixedPoint fSecondInwardX(kSecondInwardPlot.x);
                if ((kSecondInwardPlot.y & 1) != 0) fSecondInwardX += xConstHalf;
                const GameCore::FixedPoint fSecondInwardY(kSecondInwardPlot.y);
                const GameCore::FixedPoint fSecondDist =
                    (a * fSecondInwardX + b * fSecondInwardY + c).Abs();
                if (fFirstDist - fSecondDist > xConstCloseDelta) {
                    iObstructionLevel = iSecondInwardLevel;
                } else if (fSecondDist - fFirstDist > xConstCloseDelta) {
                    iObstructionLevel = iFirstInwardLevel;
                } else {
                    iHighestInwardLevel = std::max(iFirstInwardLevel, iSecondInwardLevel);
                    iLowestInwardLevel = std::min(iFirstInwardLevel, iSecondInwardLevel);
                    iHighestLevel = std::max(iHighestInwardLevel, iThisPlotLevel);
                    iHighestLowestLevel = std::max(iLowestInwardLevel, iThisPlotLevel);
                    bHalfBlocked = iHighestLevel > iThisPlotLevel;
                    iObstructionLevel = iLowestInwardLevel;
                }
            } else if (!bFirstHalfBlocked && iFirstInwardLevel != INVALID_RING) {
                iObstructionLevel = iFirstInwardLevel;
            } else if (!bSecondHalfBlocked && iSecondInwardLevel != INVALID_RING) {
                iObstructionLevel = iSecondInwardLevel;
            } else {
                iObstructionLevel = iFirstInwardLevel == INVALID_RING ? iSecondInwardLevel : iFirstInwardLevel;
            }

            if (iObstructionLevel == INVALID_RING) {
                scratchPad[kPlotToCheckIndex] = iThisPlotLevel;
                continue;
            }
            if (!bHalfBlocked || iHighestInwardLevel == -1) {
                iHighestLowestLevel = std::max(iThisPlotLevel, iObstructionLevel);
            }
            scratchPad[kPlotToCheckIndex] = iHighestLowestLevel + (bHalfBlocked ? HALF_BLOCKED : 0);
            if (iThisPlotLevel > iObstructionLevel || (thisRing <= iRange && iCenterLevel >= iObstructionLevel)) {
                aPlotArray.push_back(GameCore::Unit::Sight::PlotEntry(static_cast<uint>(kPlotToCheckIndex), thisRing));
            }
        }
    }
}

// Linux XP2 RVA 0x2c46cf0
bool Manager::IsInSightPlots(GameCore::PlayerTypes ePlayer, int iRange, int iCenterX, int iCenterY,
                             bool bSeeThroughFeatures, int iTargetPlot) {
    const GameCore::PlotCoord kCenterPlot(iCenterX, iCenterY);
    const int iCenterLevel = GetSightDistanceModifier(ePlayer, iCenterX, iCenterY);
    const GameCore::Map::Instance* pkMap = Context::Globals::GetMap();
    const int iMapWidth = pkMap->GetGridWidth();
    const int iMapHeight = pkMap->GetGridHeight();
    const bool bWrapX = pkMap->IsWrapX();
    const bool bWrapY = pkMap->IsWrapY();
    const size_t scratchPadSize = static_cast<size_t>(iMapWidth) * static_cast<size_t>(iMapHeight) * sizeof(int);
    int* scratchPad = static_cast<int*>(__builtin_alloca(scratchPadSize));
    std::memset(scratchPad, 0, scratchPadSize);
    const GameCore::FixedPoint xConstHalf(0.5f);
    const GameCore::FixedPoint xConstCloseDelta(0.05f);
    if (iRange < -1 || !pkMap->IsPlot(kCenterPlot)) return false;

    const int iRangeWithOneExtraRing = iRange + 1;
    const int iCenterIndex = iMapWidth * iCenterY + iCenterX;
    const int INVALID_RING = -1;
    const int HALF_BLOCKED = 0x1000000;
    scratchPad[iCenterIndex] = 0;
    if (iCenterIndex == iTargetPlot) return true;

    int iDX = 0;
    int iDY = 0;
    for (int thisRing = 1; thisRing <= iRangeWithOneExtraRing; ++thisRing) {
        int eDirectionOfNextTileToCheck = 1;
        ++iDY;
        const int iMaxPlotNumberOnThisRing = 6 * thisRing;
        for (int iPlotCounter = 0; iPlotCounter < iMaxPlotNumberOnThisRing; ++iPlotCounter) {
            if (iPlotCounter != 0) {
                if (GameCore::Map::Hexspace::Distance(
                        iDX + GameCore::Map::Hexspace::Direction::X()[eDirectionOfNextTileToCheck],
                        iDY + GameCore::Map::Hexspace::Direction::Y()[eDirectionOfNextTileToCheck]) > thisRing) {
                    eDirectionOfNextTileToCheck = (eDirectionOfNextTileToCheck + 1) % 6;
                }
                iDX += GameCore::Map::Hexspace::Direction::X()[eDirectionOfNextTileToCheck];
                iDY += GameCore::Map::Hexspace::Direction::Y()[eDirectionOfNextTileToCheck];
            }

            const int iNextDX = GameCore::Map::Hexspace::PlotXToX(kCenterPlot) + iDX;
            const int iNextDY = iCenterY + iDY;
            const int iPlotX = GameCore::Map::CoordRange(
                GameCore::Map::Hexspace::XToPlotX(iNextDX, iNextDY), iMapWidth, bWrapX);
            const int iPlotY = GameCore::Map::CoordRange(iNextDY, iMapHeight, bWrapY);
            if (iPlotX < 0 || iPlotX >= iMapWidth || iPlotY < 0 || iPlotY >= iMapHeight) continue;

            const GameCore::PlotCoord kPlotToCheck(iPlotX, iPlotY);
            const int kPlotToCheckIndex = iMapWidth * iPlotY + iPlotX;
            GameCore::PlotCoord kFirstInwardPlot;
            GameCore::PlotCoord kSecondInwardPlot;
            switch (eDirectionOfNextTileToCheck) {
                case 0:
                    kFirstInwardPlot = GameCore::Map::GetAdjacentPlotCoord(kPlotToCheck, static_cast<GameCore::DirectionTypes>(1), iMapWidth, iMapHeight, bWrapX, bWrapY);
                    kSecondInwardPlot = GameCore::Map::GetAdjacentPlotCoord(kPlotToCheck, static_cast<GameCore::DirectionTypes>(2), iMapWidth, iMapHeight, bWrapX, bWrapY);
                    break;
                case 1:
                    kFirstInwardPlot = GameCore::Map::GetAdjacentPlotCoord(kPlotToCheck, static_cast<GameCore::DirectionTypes>(3), iMapWidth, iMapHeight, bWrapX, bWrapY);
                    kSecondInwardPlot = GameCore::Map::GetAdjacentPlotCoord(kPlotToCheck, static_cast<GameCore::DirectionTypes>(2), iMapWidth, iMapHeight, bWrapX, bWrapY);
                    break;
                case 2:
                    kFirstInwardPlot = GameCore::Map::GetAdjacentPlotCoord(kPlotToCheck, static_cast<GameCore::DirectionTypes>(3), iMapWidth, iMapHeight, bWrapX, bWrapY);
                    kSecondInwardPlot = GameCore::Map::GetAdjacentPlotCoord(kPlotToCheck, static_cast<GameCore::DirectionTypes>(4), iMapWidth, iMapHeight, bWrapX, bWrapY);
                    break;
                case 3:
                    kFirstInwardPlot = GameCore::Map::GetAdjacentPlotCoord(kPlotToCheck, static_cast<GameCore::DirectionTypes>(4), iMapWidth, iMapHeight, bWrapX, bWrapY);
                    kSecondInwardPlot = GameCore::Map::GetAdjacentPlotCoord(kPlotToCheck, static_cast<GameCore::DirectionTypes>(5), iMapWidth, iMapHeight, bWrapX, bWrapY);
                    break;
                case 4:
                    kFirstInwardPlot = GameCore::Map::GetAdjacentPlotCoord(kPlotToCheck, static_cast<GameCore::DirectionTypes>(5), iMapWidth, iMapHeight, bWrapX, bWrapY);
                    kSecondInwardPlot = GameCore::Map::GetAdjacentPlotCoord(kPlotToCheck, static_cast<GameCore::DirectionTypes>(0), iMapWidth, iMapHeight, bWrapX, bWrapY);
                    break;
                default:
                    kFirstInwardPlot = GameCore::Map::GetAdjacentPlotCoord(kPlotToCheck, static_cast<GameCore::DirectionTypes>(0), iMapWidth, iMapHeight, bWrapX, bWrapY);
                    kSecondInwardPlot = GameCore::Map::GetAdjacentPlotCoord(kPlotToCheck, static_cast<GameCore::DirectionTypes>(1), iMapWidth, iMapHeight, bWrapX, bWrapY);
                    break;
            }

            int iRingOfFirstInwardPlot = INVALID_RING;
            int iRingOfSecondInwardPlot = INVALID_RING;
            int iFirstInwardLevel = INVALID_RING;
            int iSecondInwardLevel = INVALID_RING;
            bool bFirstHalfBlocked = false;
            bool bSecondHalfBlocked = false;
            if (kFirstInwardPlot.IsValid()) {
                iRingOfFirstInwardPlot = GameCore::Map::GetPlotDistance(
                    kCenterPlot, kFirstInwardPlot, iMapWidth, iMapHeight, bWrapX, bWrapY);
                if (iRingOfFirstInwardPlot == thisRing - 1) {
                    const int iFirstInwardIndex = iMapWidth * kFirstInwardPlot.y + kFirstInwardPlot.x;
                    const int iStoredLevel = scratchPad[iFirstInwardIndex];
                    bFirstHalfBlocked = iStoredLevel >= HALF_BLOCKED;
                    iFirstInwardLevel = bFirstHalfBlocked ? iStoredLevel - HALF_BLOCKED : iStoredLevel;
                }
            }
            if (kSecondInwardPlot.IsValid()) {
                iRingOfSecondInwardPlot = GameCore::Map::GetPlotDistance(
                    kCenterPlot, kSecondInwardPlot, iMapWidth, iMapHeight, bWrapX, bWrapY);
                if (iRingOfSecondInwardPlot == thisRing - 1) {
                    const int iSecondInwardIndex = iMapWidth * kSecondInwardPlot.y + kSecondInwardPlot.x;
                    const int iStoredLevel = scratchPad[iSecondInwardIndex];
                    bSecondHalfBlocked = iStoredLevel >= HALF_BLOCKED;
                    iSecondInwardLevel = bSecondHalfBlocked ? iStoredLevel - HALF_BLOCKED : iStoredLevel;
                }
            }

            const bool bIncludeFeatures = thisRing <= iRange && !bSeeThroughFeatures;
            const bool bIncludeTerrain = true;
            const int iThisPlotLevel = GetSightThroughDistanceModifer(
                iPlotX, iPlotY, bIncludeFeatures, bIncludeTerrain);
            int iHighestLevel = iThisPlotLevel;
            int iHighestInwardLevel = -1;
            int iLowestInwardLevel = -1;
            int iHighestLowestLevel = iThisPlotLevel;
            bool bHalfBlocked = false;
            int iObstructionLevel = INVALID_RING;
            const bool bBothInwardPlotsValid = iFirstInwardLevel != INVALID_RING && iSecondInwardLevel != INVALID_RING;

            if (bBothInwardPlotsValid && iFirstInwardLevel != iSecondInwardLevel &&
                !bFirstHalfBlocked && !bSecondHalfBlocked) {
                GameCore::FixedPoint fP0X(iCenterX);
                if ((iCenterY & 1) != 0) fP0X += xConstHalf;
                const GameCore::FixedPoint fP0Y(kCenterPlot.y);
                GameCore::FixedPoint fP1X(iPlotX);
                if ((iPlotY & 1) != 0) fP1X += xConstHalf;
                const GameCore::FixedPoint fP1Y(kPlotToCheck.y);
                const GameCore::FixedPoint a = fP0Y - fP1Y;
                const GameCore::FixedPoint b = fP1X - fP0X;
                const GameCore::FixedPoint c = fP0X * fP1Y - fP1X * fP0Y;
                GameCore::FixedPoint fFirstInwardX(kFirstInwardPlot.x);
                if ((kFirstInwardPlot.y & 1) != 0) fFirstInwardX += xConstHalf;
                const GameCore::FixedPoint fFirstInwardY(kFirstInwardPlot.y);
                const GameCore::FixedPoint fFirstDist =
                    (a * fFirstInwardX + b * fFirstInwardY + c).Abs();
                GameCore::FixedPoint fSecondInwardX(kSecondInwardPlot.x);
                if ((kSecondInwardPlot.y & 1) != 0) fSecondInwardX += xConstHalf;
                const GameCore::FixedPoint fSecondInwardY(kSecondInwardPlot.y);
                const GameCore::FixedPoint fSecondDist =
                    (a * fSecondInwardX + b * fSecondInwardY + c).Abs();
                if (fFirstDist - fSecondDist > xConstCloseDelta) {
                    iObstructionLevel = iSecondInwardLevel;
                } else if (fSecondDist - fFirstDist > xConstCloseDelta) {
                    iObstructionLevel = iFirstInwardLevel;
                } else {
                    iHighestInwardLevel = std::max(iFirstInwardLevel, iSecondInwardLevel);
                    iLowestInwardLevel = std::min(iFirstInwardLevel, iSecondInwardLevel);
                    iHighestLevel = std::max(iHighestInwardLevel, iThisPlotLevel);
                    iHighestLowestLevel = std::max(iLowestInwardLevel, iThisPlotLevel);
                    bHalfBlocked = iHighestLevel > iThisPlotLevel;
                    iObstructionLevel = iLowestInwardLevel;
                }
            } else if (!bFirstHalfBlocked && iFirstInwardLevel != INVALID_RING) {
                iObstructionLevel = iFirstInwardLevel;
            } else if (!bSecondHalfBlocked && iSecondInwardLevel != INVALID_RING) {
                iObstructionLevel = iSecondInwardLevel;
            } else {
                iObstructionLevel = iFirstInwardLevel == INVALID_RING ? iSecondInwardLevel : iFirstInwardLevel;
            }

            if (iObstructionLevel == INVALID_RING) {
                scratchPad[kPlotToCheckIndex] = iThisPlotLevel;
                continue;
            }
            if (!bHalfBlocked || iHighestInwardLevel == -1) {
                iHighestLowestLevel = std::max(iThisPlotLevel, iObstructionLevel);
            }
            scratchPad[kPlotToCheckIndex] = iHighestLowestLevel + (bHalfBlocked ? HALF_BLOCKED : 0);
            if (iThisPlotLevel > iObstructionLevel || (thisRing <= iRange && iCenterLevel >= iObstructionLevel)) {
                if (kPlotToCheckIndex == iTargetPlot) return true;
            }
        }
    }
    return false;
}

} // namespace GameCore::Unit::Sight
