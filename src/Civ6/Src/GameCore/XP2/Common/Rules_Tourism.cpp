#include <algorithm>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_RockbandResult_XP2.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Tourism.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_TourismBomb_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Civ6/Src/GameCore/XP2/Common/Requirement_Results.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include <limits>

namespace GameCore {
extern YieldTypes YIELD_PRODUCTION;
extern YieldTypes YIELD_FOOD;
extern YieldTypes YIELD_CULTURE;
extern YieldTypes YIELD_FAITH;
extern YieldTypes YIELD_GOLD;
extern YieldTypes YIELD_SCIENCE;
}

namespace GameCore::Rules {

static constexpr int iThreeDieSixProb[] = {
    0, 0, 0, 1, 3, 6, 10, 15, 21, 25, 27, 27, 25, 21, 15, 10, 6, 3, 1
};

// Linux XP2 RVA 0x2bf2450
bool Tourism::CanEverTourismBomb(const Unit::Instance * pkUnit) {
    if (!pkUnit) return false;
    const auto & kUnitDefinitions = Definitions::GetUnitDefinitions();
    const auto * pUnitInfo = kUnitDefinitions.Find(static_cast<uint>(pkUnit->GetType()));
    if (!pUnitInfo) return false;
    const auto & kUnitXP2Definitions = Definitions::GetUnit_XP2Definitions();
    const auto * pUnitXP2 = kUnitXP2Definitions.Find(pUnitInfo->GetTypeHash());
    return pUnitXP2 && pUnitXP2->IsTourismBombPossible();
}

// Linux XP2 RVA 0x2bf24c0
bool Tourism::CanTourismBomb(const Map::Plot::Instance * pkPlot, const Unit::Instance * pkUnit,
                             Requirements::Results & res) {
    if (!pkPlot || !pkUnit) {
        res.FullFailure = true;
        return false;
    }
    if (pkPlot->IsCity() || pkPlot->IsImpassable()) {
        res.FullFailure = true;
        return false;
    }
    {
        const PlotCoord kLocation = pkPlot->GetLocation();
        if (!Unit::Placement::IsValidLocation(pkUnit, kLocation, 0, nullptr, INT_MAX, {})) {
            res.FullFailure = true;
            return false;
        }
    }

    const auto & kUnitDefinitions = Definitions::GetUnitDefinitions();
    const auto * pUnitInfo = kUnitDefinitions.Find(static_cast<uint>(pkUnit->GetType()));
    if (!pUnitInfo) {
        res.FullFailure = true;
        return false;
    }
    const auto & kUnitXP2Definitions = Definitions::GetUnit_XP2Definitions();
    const auto * pUnitXP2 = kUnitXP2Definitions.Find(pUnitInfo->GetTypeHash());
    if (!pUnitXP2 || !CanEverTourismBomb(pkUnit)) {
        res.FullFailure = true;
        return false;
    }

    if (pkUnit->GetExperience().GetVeteranName().c_str()[0] == '\0') {
        res.NeedsUnitName = true;
        return false;
    }
    if (pkPlot->GetOwner() == static_cast<PlayerTypes>(-1) ||
        pkPlot->GetOwner() == pkUnit->GetOwner() ||
        !Context::Globals::GetPlayer(pkPlot->GetOwner()).IsMajor()) {
        res.NeedsDifferentOwnerTile = true;
        return false;
    }
    if (pkUnit->GetRockBand().GetRockBandPlayedAtPlot(pkPlot->GetIndex())) {
        res.NeedsNotPlayed = true;
        return false;
    }

    ::Types::Vector<BuildingTypes, ::Types::LinearAlloc::Default<1, 0>> kBuildingList;
    const auto * pkCity = City::CManager::GetCity(pkPlot->GetCityAttributes().GetOwningCity());
    if (!pkCity) {
        res.NeedsLocation = true;
        return false;
    }
    pkCity->GetBuildings().GetBuildingsAtLocation(pkPlot->GetIndex(), kBuildingList);
    pkCity->GetBuildings().GetBuildingsAtLocation(pkPlot->GetIndex(), kBuildingList);
    for (auto it = kBuildingList.begin(), end = kBuildingList.end(); it != end; ++it) {
        const BuildingTypes eBuilding = *it;
        if (!pkCity->GetBuildings().IsPillaged(eBuilding) && GetTourismBombValueBuilding(eBuilding) > 0) {
            res.MeetsRequirements = true;
            return true;
        }
    }

    const auto * pDistrict = pkCity->GetDistricts().GetDistrictAt(pkPlot->GetIndex());
    if (pDistrict && pDistrict->IsComplete() && !pDistrict->IsPillaged() &&
        pkUnit->GetRockBand().GetModifiedTourismBombValueDistrict(pDistrict->GetType()) > 0) {
        res.MeetsRequirements = true;
        return true;
    }
    const ImprovementTypes eImprovement = pkPlot->GetImprovementType();
    if (eImprovement != static_cast<ImprovementTypes>(-1) && !pkPlot->IsImprovementPillaged() &&
        pkUnit->GetRockBand().GetModifiedTourismBombValueImprovement(eImprovement) > 0) {
        res.MeetsRequirements = true;
        return true;
    }
    if (Game::NationalParks::Get().IsNationalPark(pkPlot->GetLocation()) &&
        pkUnit->GetRockBand().GetModifiedTourismBombValueNationalPark() > 0) {
        res.MeetsRequirements = true;
        return true;
    }
    if (pkPlot->IsNaturalWonder() && pkUnit->GetRockBand().GetModifiedTourismBombValueNaturalWonder() > 0) {
        res.MeetsRequirements = true;
        return true;
    }
    if (!pkPlot->GetCityAttributes().IsDistrictPillaged() && pkPlot->GetCityAttributes().IsWonderComplete() &&
        GetTourismBombValueWonders() > 0) {
        res.MeetsRequirements = true;
        return true;
    }
    res.NeedsLocation = true;
    return false;
}

// Linux XP2 RVA 0x2bf28a0
int Tourism::GetTourismBombValueBuilding(BuildingTypes type) {
    const auto* building = Definitions::GetBuildingDefinitions().Find(static_cast<uint>(type));
    if (!building) return 0;
    const auto* row = Definitions::GetBuilding_TourismBomb_XP2Definitions().Find(building->GetTypeHash());
    return row ? row->GetTourismBombValue() : 0;
}

// Linux XP2 RVA 0x2bf2900
int Tourism::GetTourismBombValueWonders() {
    return Context::Globals::GetParameters()->TOURISM_BOMB_WONDER_ADDITIONAL();
}

// Linux XP2 RVA 0x2bf2910
int Tourism::GetTourismBombValue(const Map::Plot::Instance * pkPlot, const Unit::Instance * pkUnit) {
    int iReturnValue = 0;
    if (!pkPlot || !pkUnit) return iReturnValue;
    const auto & kUnitDefinitions = Definitions::GetUnitDefinitions();
    const auto * pUnitInfo = kUnitDefinitions.Find(static_cast<uint>(pkUnit->GetType()));
    if (!pUnitInfo) return iReturnValue;
    const auto & kUnitXP2Definitions = Definitions::GetUnit_XP2Definitions();
    const auto * pUnitXP2 = kUnitXP2Definitions.Find(pUnitInfo->GetTypeHash());
    if (!pUnitXP2 || !pUnitXP2->IsTourismBombPossible()) return iReturnValue;
    iReturnValue = Definitions::GetUnit_XP2Definitions().Find(pUnitInfo->GetTypeHash())->GetTourismBomb();

    ::Types::Vector<BuildingTypes, ::Types::LinearAlloc::Default<1, 0>> kBuildingList;
    const auto * pkCity = City::CManager::GetCity(pkPlot->GetCityAttributes().GetOwningCity());
    if (pkCity) {
        pkCity->GetBuildings().GetBuildingsAtLocation(pkPlot->GetIndex(), kBuildingList);
        for (auto it = kBuildingList.begin(), end = kBuildingList.end(); it != end; ++it) {
            iReturnValue += GetTourismBombValueBuilding(*it);
        }
        const auto * pDistrict = pkCity->GetDistricts().GetDistrictAt(pkPlot->GetIndex());
        if (pDistrict && pDistrict->IsComplete()) {
            iReturnValue += pkUnit->GetRockBand().GetModifiedTourismBombValueDistrict(pDistrict->GetType());
        }
        const ImprovementTypes eImprovement = pkPlot->GetImprovementType();
        if (eImprovement != static_cast<ImprovementTypes>(-1) && !pkPlot->IsImprovementPillaged()) {
            iReturnValue += pkUnit->GetRockBand().GetModifiedTourismBombValueImprovement(eImprovement);
        }
        if (Game::NationalParks::Get().IsNationalPark(pkPlot->GetLocation())) {
            iReturnValue += pkUnit->GetRockBand().GetModifiedTourismBombValueNationalPark();
        }
        if (pkPlot->IsNaturalWonder()) {
            iReturnValue += pkUnit->GetRockBand().GetModifiedTourismBombValueNaturalWonder();
        }
        if (!pkPlot->GetCityAttributes().IsDistrictPillaged() && pkPlot->GetCityAttributes().IsWonderComplete()) {
            iReturnValue += GetTourismBombValueWonders();
        }
    }
    return iReturnValue;
}

// Linux XP2 RVA 0x2bf2b90
void Tourism::ResolveAdditionalTourismBombEffects(RockBandResultTypes eResult, Unit::Instance * pkUnit,
                                                   const PlotCoord & kLocation, int iTourism) {
    const auto & kResults = Definitions::GetUnit_RockbandResult_XP2Definitions();
    const auto * pRockBandResult = kResults.Find(static_cast<uint>(eResult));
    const auto * pkPlot = Context::Globals::GetMap()->GetPlot(pkUnit->GetLocation());
    if (!pRockBandResult || !pkPlot) return;

    if (pRockBandResult->GetAlbumSales() > 0) {
        pkUnit->EditRockBand().ChangeAlbumSales(pRockBandResult->GetAlbumSales());
    }
    if (pRockBandResult->IsExtraPromotion()) LevelUpRockBand(pkUnit);
    if (pRockBandResult->IsGainsLevel()) {
        const int iLevel = pkUnit->GetRockBand().GetLevel();
        const int iMaxLevel = Context::Globals::GetParameters()->ROCK_BAND_MAX_LEVEL();
        if (iLevel < iMaxLevel) pkUnit->EditRockBand().ChangeLevel(1);
        else pkUnit->EditRockBand().ChangeMaxLevel(true);
    }

    int iLoyaltyChange = pkUnit->GetRockBand().GetPostTourismBombForeignLoyalty();
    if (iLoyaltyChange) {
        auto * pkCity = City::CManager::EditCity(pkPlot->GetCityAttributes().GetOwningCity());
        if (pkCity) {
            pkCity->EditCulturalIdentity().ChangeLoyalty(FixedPoint(iLoyaltyChange));
            bool bVisible = Context::Globals::GetLocalPlayerVisibility().IsVisible(pkUnit->GetLocation());
            if (bVisible) {
                Localization::String szString;
                if (iLoyaltyChange > 0) {
                    {
                        const Localization::String szText = Localization::Lookup("LOC_POST_COMBAT_LOYALTY_PLUS");
                        szString = szText;
                    }
                    szString << iLoyaltyChange;
                } else {
                    {
                        const Localization::String szText = Localization::Lookup("LOC_POST_COMBAT_LOYALTY_MINUS");
                        szString = szText;
                    }
                    szString << iLoyaltyChange;
                }
                Reporting::Event::Send(0x45b517d6, pkUnit->GetComponentID(),
                                       pkUnit->GetLocation(), szString);
            }
        }
    }

    int iRange = pkUnit->GetRockBand().GetModifiedTourismBombPlayerRange();
    int iModifier = pkUnit->GetRockBand().GetModifiedTourismBombValueAtRange();
    if (iRange > 0) {
        const Player::List & kPlayers = Player::Manager::GetInstance().GetAliveMajors();
        auto it = kPlayers.begin();
        const auto end = kPlayers.end();
        if (it != end) {
            const int iModifiedTourism = ((iModifier + 100) * iTourism) / 100;
            for (; it != end; ++it) {
                const Player::Instance * pPlayer = *it;
                const PlayerTypes ePlayer = pPlayer->GetID();
                if (ePlayer == pkUnit->GetOwner() || pPlayer->GetID() == pkPlot->GetOwner()) continue;
                auto pCity = pPlayer->GetCities().Begin();
                bool bAddedTourism = false;
                while (pCity != pPlayer->GetCities().End()) {
                    if (!bAddedTourism) {
                        const Map::Instance * pkMap = Context::Globals::GetMap();
                        const auto * pkCity = pCity.operator->();
                        const int iDistance = pkMap->GetPlotDistance(kLocation, pkCity->GetLocation());
                        if (iDistance <= iRange) {
                            Player::Instance & kPlayerOwner = Context::Globals::GetPlayer(pkUnit->GetOwner());
                            kPlayerOwner.EditCulture().ChangeTourismOn(pPlayer->GetID(), FixedPoint(iModifiedTourism));
                            kPlayerOwner.EditCulture().RecomputeTourismOn(pPlayer->GetID());
                            bAddedTourism = true;
                        }
                    }
                    ++pCity;
                }
            }
        }
    }

    if (pkUnit->GetRockBand().IsTourismBombConvertCity() &&
        pkUnit->GetOwner() != static_cast<PlayerTypes>(-1)) {
        auto * pkCity = City::CManager::EditCity(pkPlot->GetCityAttributes().GetOwningCity());
        if (pkCity) {
            Player::Instance & kPlayer = Context::Globals::GetPlayer(pkUnit->GetOwner());
            if (kPlayer.GetReligion().HasCreatedReligion()) {
                const ReligionTypes eReligion = kPlayer.GetReligion().GetReligionTypeCreated();
                if (pkCity->GetReligion().GetMajorityReligion() != eReligion) {
                    const FixedPoint xPressure = pkCity->GetReligion().PressureNeededForMajority(eReligion);
                    pkCity->EditReligion().AddReligiousPressure(City::FOLLOWER_CHANGE_SCRIPT, eReligion,
                                                                 xPressure, static_cast<PlayerTypes>(-1));
                }
            }
        }
    }

    pkUnit->GetRockBand().GetModifiedYieldPerTourismBomb(YIELD_PRODUCTION);
    pkUnit->GetRockBand().GetModifiedYieldPerTourismBomb(YIELD_FOOD);
    Player::Instance & kPlayer = Context::Globals::GetPlayer(pkUnit->GetOwner());
    if (pkUnit->GetRockBand().GetModifiedYieldPerTourismBomb(YIELD_CULTURE)) {
        const int iAmount = CalculateTourismBonusYield(
            iTourism, pkUnit->GetRockBand().GetModifiedYieldPerTourismBomb(YIELD_CULTURE));
        kPlayer.EditCulture().ChangeCurrentCulturalProgress(FixedPoint(iAmount));
        if (iAmount > 0 && Context::Globals::ObserverCanSeePlayer(pkUnit->GetOwner())) {
            Localization::String szString = Localization::Lookup("LOC_KILL_CULTURE");
            szString << iAmount;
            Reporting::Event::Send(Reporting::Event::Type(0x45b517d6, static_cast<uint>(YIELD_CULTURE)),
                                   pkUnit->GetComponentID(), pkUnit->GetLocation(), szString);
        }
    }
    if (pkUnit->GetRockBand().GetModifiedYieldPerTourismBomb(YIELD_FAITH)) {
        const int iAmount = CalculateTourismBonusYield(
            iTourism, pkUnit->GetRockBand().GetModifiedYieldPerTourismBomb(YIELD_FAITH));
        kPlayer.EditReligion().ChangeFaithBalance(FixedPoint(iAmount));
        if (iAmount > 0 && Context::Globals::ObserverCanSeePlayer(pkUnit->GetOwner())) {
            Localization::String szString = Localization::Lookup("LOC_KILL_FAITH");
            szString << iAmount;
            Reporting::Event::Send(Reporting::Event::Type(0x45b517d6, static_cast<uint>(YIELD_FAITH)),
                                   pkUnit->GetComponentID(), pkUnit->GetLocation(), szString);
        }
    }
    if (pkUnit->GetRockBand().GetModifiedYieldPerTourismBomb(YIELD_GOLD)) {
        const int iAmount = CalculateTourismBonusYield(
            iTourism, pkUnit->GetRockBand().GetModifiedYieldPerTourismBomb(YIELD_GOLD));
        kPlayer.EditTreasury().ChangeGoldBalance(FixedPoint(iAmount));
        if (iAmount > 0 && Context::Globals::ObserverCanSeePlayer(pkUnit->GetOwner())) {
            Localization::String szString = Localization::Lookup("LOC_WORLD_GOLD_INCREASE_FLOATER");
            szString << iAmount;
            Reporting::Event::Send(Reporting::Event::Type(0x45b517d6, static_cast<uint>(YIELD_GOLD)),
                                   pkUnit->GetComponentID(), pkUnit->GetLocation(), szString);
        }
    }
    if (pkUnit->GetRockBand().GetModifiedYieldPerTourismBomb(YIELD_SCIENCE)) {
        const int iAmount = CalculateTourismBonusYield(
            iTourism, pkUnit->GetRockBand().GetModifiedYieldPerTourismBomb(YIELD_SCIENCE));
        kPlayer.EditTechs().ChangeCurrentResearchProgress(FixedPoint(iAmount));
        if (iAmount > 0 && Context::Globals::ObserverCanSeePlayer(pkUnit->GetOwner())) {
            Localization::String szString = Localization::Lookup("LOC_KILL_SCIENCE");
            szString << iAmount;
            Reporting::Event::Send(Reporting::Event::Type(0x45b517d6, static_cast<uint>(YIELD_SCIENCE)),
                                   pkUnit->GetComponentID(), pkUnit->GetLocation(), szString);
        }
    }
}

// Linux XP2 RVA 0x2bf3600
void Tourism::LevelUpRockBand(Unit::Instance * pkRockBand) {
    int iNeededExperience = pkRockBand->GetExperience().GetLevel();
    if (iNeededExperience < Context::Globals::GetParameters()->ROCK_BAND_MAX_PROMOTIONS()) {
        iNeededExperience = pkRockBand->GetExperience().GetExperienceForNextLevel();
        pkRockBand->EditExperience().ChangeExperience(iNeededExperience);
    } else {
        pkRockBand->EditRockBand().ChangeMaxPromotions(true);
    }
}

// Linux XP2 RVA 0x2bf3690
RockBandResultTypes Tourism::GetConcertResult(Unit::Instance * pkBand) {
    Game::Instance * pkGame = Context::Globals::GetGame();
    Random::RandomNumberDelegate rndFcn = fastdelegate::MakeDelegate(pkGame, &Game::Instance::GetRandNum);
    Utilities::WeightedVector<int, 1> aWeightedResults;
    eastl::vector<int> aResults = GetResultsArray(pkBand, PlotCoord(pkBand->GetLocation()));
    for (uint iI = 0; iI < Definitions::GetUnit_RockbandResult_XP2Definitions().GetCount(); ++iI) {
        aWeightedResults.push_back(static_cast<int>(iI), aResults[iI]);
    }
    return static_cast<RockBandResultTypes>(aWeightedResults.ChooseByWeight(&rndFcn, "Rolling Concert Result"));
}

// Linux XP2 RVA 0x2bf3a70
int Tourism::GetNumRollsForResult(int low, int high) {
    int sum = 0;
    for (int roll = low; roll <= high; ++roll) sum += iThreeDieSixProb[roll];
    return sum;
}

// Linux XP2 RVA 0x2bf3aa0
int Tourism::CalculateLevel(const Unit::Instance * pkBand, const PlotCoord & kLocation) {
    int iLevel = pkBand->GetRockBand().GetLevel();
    const auto * pkPlot = Context::Globals::GetMap()->GetPlot(kLocation);
    if (pkPlot->GetDistrictType() != static_cast<DistrictTypes>(-1)) {
        iLevel += pkBand->GetRockBand().GetModifiedRockbandLevelDistrict(pkPlot->GetDistrictType());
    }
    if (pkPlot->GetImprovementType() != static_cast<ImprovementTypes>(-1)) {
        iLevel += pkBand->GetRockBand().GetModifiedRockbandLevelImprovement(pkPlot->GetImprovementType());
    }
    if (Game::NationalParks::Get().IsNationalPark(pkPlot->GetLocation())) {
        iLevel += pkBand->GetRockBand().GetModifiedRockbandLevelNationaPark();
    }
    if (pkPlot->IsNaturalWonder()) {
        iLevel += pkBand->GetRockBand().GetModifiedRockbandLevelNaturalWonder();
    }
    return iLevel;
}

// Linux XP2 RVA 0x2bf37a0
eastl::vector<int> Tourism::GetResultsArray(const Unit::Instance* band, const PlotCoord& location) {
    const auto& results = Definitions::GetUnit_RockbandResult_XP2Definitions();
    eastl::vector<int> weights;
    weights.resize(results.GetCount(), 0);
    int iLastRollNeeded = 19;
    for (const auto& kResult : results) {
        const int iDRM = ComputeDieRollModifier(band, location);
        int iNeededDieRoll = static_cast<int>(static_cast<uint>(kResult->GetBaseProbability()) - iDRM);
        iNeededDieRoll = std::min(iNeededDieRoll, iLastRollNeeded - 1);
        iNeededDieRoll = std::max(iNeededDieRoll,
            static_cast<int>(2 + results.GetCount() - kResult->GetCollectionIndex()));
        weights[kResult->GetCollectionIndex()] = GetNumRollsForResult(iNeededDieRoll, iLastRollNeeded - 1);
        iLastRollNeeded = iNeededDieRoll;
    }
    return weights;
}

// Linux XP2 RVA 0x2bf38d0
int Tourism::GetProbabilityUnitDies(const Unit::Instance* band, const PlotCoord& location) {
    auto weights = GetResultsArray(band, location);
    const auto& results = Definitions::GetUnit_RockbandResult_XP2Definitions();
    FixedPoint survival(0);
    const int count = static_cast<int>(weights.size());
    for (int i = 0; i < count; ++i)
        if (!results.Find(static_cast<uint>(i))->IsDies()) survival += FixedPoint(weights[i]);
    survival = FixedPoint(100) - (survival / FixedPoint(216)) * FixedPoint(100);
    return survival.AsInt();
}

// Linux XP2 RVA 0x2bf3670
int Tourism::CalculateTourismBonusYield(int tourism, int modifier) {
    return static_cast<int>(static_cast<uint>(tourism) * (100u + modifier)) / 100;
}

// Linux XP2 RVA 0x2bf3a30
int Tourism::ComputeDieRollModifier(const Unit::Instance* band, const PlotCoord& location) {
    if (!band->GetPlot()) return 0;
    Context::Globals::GetPlayer(band->GetOwner());
    return CalculateLevel(band, location) - 1;
}

} // namespace GameCore::Rules
