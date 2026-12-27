#include "FAutoVariableAccess.inl"
#include "FixedPointT.inl"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Functions.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Instance.inl"
#include "GameCore/Definition/Building.inl"
#include "GameCore/Definition/BuildingRegionalRange.inl"
#include "GameCore/Definition/Building_YieldChange.hpp"
#include "GameCore/Definition/Building_YieldChangeBonusWithPower.hpp"
#include "GameCore/Definition/Building_YieldPerEra.hpp"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definitions/GetBuildingDefinitions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/IndexList.inl"
#include "au/GameCore/City/BuildingYields.cpp.h"

namespace GameCore { extern int NUM_YIELD_TYPES; }

namespace GameCore::City {

// Linux XP2 RVA 0x2897840
void Instance::GetCityBuildingYields(GameCore::City::Instance::CityBuildingYieldsArray& rOut) const {
    const uint uiNumBuildingTypes = Definitions::GetBuildingDefinitions().GetCount();
    rOut.clear();
    rOut.reserve(uiNumBuildingTypes);
    for (uint uiBuildingType = 0; uiBuildingType < uiNumBuildingTypes; ++uiBuildingType) {
        const GameCore::BuildingTypes eBuildingType = GameCore::BuildingTypes(uiBuildingType);
        if (!m_kBuildings.get().HasBuilding(eBuildingType)) continue;
        rOut.emplace_back();
        GameCore::City::Instance::BuildingYields& rBuildingYields = rOut.back();
        rBuildingYields.m_eBuildingType = eBuildingType;
        rBuildingYields.m_axYields.Reset(FixedPoint(0));
        for (int uiYield = 0; uiYield < GameCore::NUM_YIELD_TYPES; ++uiYield) {
            rBuildingYields.m_axYields[uiYield] =
                CalculateYieldFromOwnedBuilding(eBuildingType, GameCore::YieldTypes(uiYield));
        }
    }
    rOut.shrink_to_fit();
}

// Linux XP2 RVA 0x28979d0
void Instance::GetCityBuildingPotentialYields(
    GameCore::City::Instance::CityBuildingYieldsArray& rOut, bool bWithCityPower) const {
    const uint uiNumBuildingTypes = Definitions::GetBuildingDefinitions().GetCount();
    rOut.clear();
    rOut.reserve(uiNumBuildingTypes);
    const GameCore::City::Districts& thisCityDistricts = m_kDistricts.get();
    const GameCore::City::Buildings& thisCityBuildings = m_kBuildings.get();
    for (uint uiBuildingType = 0; uiBuildingType < uiNumBuildingTypes; ++uiBuildingType) {
        rOut.emplace_back();
        GameCore::City::Instance::BuildingYields& rBuildingYields = rOut.back();
        const GameCore::BuildingTypes eBuildingType = GameCore::BuildingTypes(uiBuildingType);
        rBuildingYields.m_eBuildingType = eBuildingType;
        rBuildingYields.m_axYields.Reset(FixedPoint(0));
        const GameCore::Definition::Building* const pkBuildingType =
            Definitions::GetBuildingDefinitions().At(uiBuildingType);
        if (!pkBuildingType) continue;

        const GameCore::District::Instance* pkRegionalYieldDistrict = nullptr;
        if (pkBuildingType->GetRegionalRange() > 0) {
            const GameCore::Definition::DistrictReference pkDistrictType =
                pkBuildingType->GetPrereqDistrictReference();
            if (pkDistrictType) {
                const GameCore::DistrictTypes eDistrictType =
                    GameCore::DistrictTypes(pkDistrictType->GetCollectionIndex());
                pkRegionalYieldDistrict = thisCityDistricts.GetDistrict(eDistrictType, false);
            }
        }
        if (pkRegionalYieldDistrict) {
            for (int uiYield = 0; uiYield < GameCore::NUM_YIELD_TYPES; ++uiYield) {
                const GameCore::YieldTypes eYield = GameCore::YieldTypes(uiYield);
                int iPowerYield = 0;
                if (bWithCityPower) iPowerYield = GetYieldChangesBonusWithPowerModifier(eYield);
                const FixedPoint xBaseYield = GameCore::City::CalculateYieldFromBuildingType(
                    pkBuildingType, eYield, bWithCityPower, iPowerYield);
                const FixedPoint xBuildingYield = GameCore::City::ApplyYieldModifiers(
                    xBaseYield, eYield, eBuildingType, thisCityBuildings);
                rBuildingYields.m_axYields[uiYield] = xBuildingYield +
                    FixedPoint(pkRegionalYieldDistrict->GetExtraRegionalYield(eYield));
            }
        } else {
            for (int uiYield = 0; uiYield < GameCore::NUM_YIELD_TYPES; ++uiYield) {
                const GameCore::YieldTypes eYield = GameCore::YieldTypes(uiYield);
                int iPowerYield = 0;
                if (bWithCityPower) iPowerYield = GetYieldChangesBonusWithPowerModifier(eYield);
                const FixedPoint xBaseYield = GameCore::City::CalculateYieldFromBuildingType(
                    pkBuildingType, eYield, bWithCityPower, iPowerYield);
                const FixedPoint xBuildingYield = GameCore::City::ApplyYieldModifiers(
                    xBaseYield, eYield, eBuildingType, thisCityBuildings);
                rBuildingYields.m_axYields[uiYield] = xBuildingYield;
            }
        }
    }
    rOut.shrink_to_fit();
}

// Linux XP2 RVA 0x28969f0
GameCore::FixedPoint CalculateYieldFromBuildingType(
    const GameCore::Definition::BuildingReference& pkBuildingType,
    GameCore::YieldTypes eYield, bool bCityIsPowered, int iModifiedPowerYield) {
    if (!pkBuildingType) return FixedPoint(0);

    FixedPoint xYield(0);

    for (const auto* pkYieldChange : pkBuildingType->GetYieldChanges()) {
        if (pkYieldChange && pkYieldChange->GetYieldReference()->GetCollectionIndex() == int(eYield)) {
            xYield += FixedPoint(pkYieldChange->GetYieldChange());
        }
    }
    if (bCityIsPowered) {
        for (auto* const pkYieldChange : Definitions::GetBuilding_YieldChangeBonusWithPowerDefinitions()) {
            if (pkYieldChange->GetBuildingTypeHash() == pkBuildingType->GetBuildingTypeHash() &&
                pkYieldChange->GetYieldReference()) {
                const GameCore::YieldTypes ePoweredYieldType = static_cast<GameCore::YieldTypes>(
                    pkYieldChange->GetYieldReference()->GetCollectionIndex());
                if (ePoweredYieldType != GameCore::YieldTypes(-1) && ePoweredYieldType == eYield) {
                    xYield += FixedPoint(pkYieldChange->GetYieldChange());
                    xYield += FixedPoint(iModifiedPowerYield);
                }
            }
        }
    }
    return xYield;
}

// Linux XP2 RVA 0x2897020
GameCore::FixedPoint Instance::CalculateYieldFromOwnedBuilding(
    GameCore::BuildingTypes eBuildingType, GameCore::YieldTypes eYield) const {
    if (m_kBuildings.get().HasBuilding(eBuildingType) &&
        !m_kBuildings.get().IsPillaged(eBuildingType)) {
        const auto* const pkBuildingType = Definitions::GetBuildingDefinitions().At(unsigned(eBuildingType));
        if (pkBuildingType) {
            const bool bPowered = GetPower().IsFullyPowered();
            const int iPowerYield = GetYieldChangesBonusWithPowerModifier(eYield);
            FixedPoint xBaseYield = GameCore::City::CalculateYieldFromBuildingType(
                pkBuildingType, eYield, bPowered, iPowerYield);
            const GameCore::City::Buildings& thisCityBuildings = GetBuildings();
            int iErasSinceConstruction = int(GameCore::Game::Eras::Get().GetCurrentEra()) -
                int(thisCityBuildings.GetEraCreated(eBuildingType));
            if (iErasSinceConstruction > 0) {
                const auto& kBuildingDefs = Definitions::GetBuildingDefinitions();
                const auto& kEraDefs = Definitions::GetBuilding_YieldPerEraDefinitions();
                for (auto* kDef : kEraDefs) {
                    if (!kBuildingDefs.Find(kDef->GetBuildingTypeHash()) ||
                        kBuildingDefs.Find(kDef->GetBuildingTypeHash())->GetCollectionIndex() != int(eBuildingType)) continue;
                    const GameCore::YieldTypes eLoopYield =
                        GameCore::Definition::Utility::NameToYieldType(kDef->GetYieldTypeHash());
                    if (eLoopYield != eYield) continue;
                    const int iYieldPerEra = kDef->GetYieldChange() * iErasSinceConstruction;
                    xBaseYield = xBaseYield + FixedPoint(iYieldPerEra);
                }
            }
            FixedPoint xBuildingYield = GameCore::City::ApplyYieldModifiers(
                xBaseYield, eYield, eBuildingType, m_kBuildings.get());
            if (pkBuildingType->GetRegionalRange() > 0) {
                const int iPlotIndex = m_kBuildings.get().GetBuildingLocation(eBuildingType);
                const GameCore::District::Instance* pkPlotDistrict = GameCore::City::CManager::GetDistrictAt(iPlotIndex);
                if (pkPlotDistrict) xBuildingYield += FixedPoint(pkPlotDistrict->GetExtraRegionalYield(eYield));
            }
            return xBuildingYield;
        }
    }
    return FixedPoint(0);
}

} // namespace GameCore::City
