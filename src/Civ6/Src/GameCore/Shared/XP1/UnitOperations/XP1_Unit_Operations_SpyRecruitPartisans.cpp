#include "Civ6/Src/GameCore/Shared/XP1/UnitOperations/XP1_Unit_Operations_SpyRecruitPartisans.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_NameManager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Reconstruction/inc/GameCore/Rules/Espionage/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitOperations.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_Array.h"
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
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"

namespace GameCore::Unit::Operations::XP1 {

// Linux XP2 RVA 0x2dbf9e0
void SpyRecruitPartisans::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dbfae0
bool SpyRecruitPartisans::CanStart(const Unit::Instance *pkUnit, const Operation &,
        const Map::Plot::Instance *pkPlot, bool, ResultsType *pkResults) const {
    if (!pkUnit) return false;
    const Definition::UnitReference pkUnitInfo = Definitions::GetUnitDefinitions().At(
        static_cast<uint>(pkUnit->GetType()));
    if (pkUnitInfo && !pkUnitInfo->IsSpy()) return false;
    if (!pkUnit->GetLocation().IsValid()) return false;
    if (pkPlot->GetOwner() == pkUnit->GetOwner()) return false;
    if (!pkPlot->IsCity()) return false;
    if (Context::Globals::GetPlayer(pkPlot->GetOwner()).GetDiplomacy().HasAllied(
            pkUnit->GetOwner())) return false;
    if (pkUnit->GetEspionage().GetOperation() != UnitOperationTypes::NO_OPERATION) return false;
    if (Context::Globals::GetPlayer(pkPlot->GetOwner()).GetLevel() ==
            CivilizationLevelTypes::CIVILIZATION_LEVEL_CITY_STATE) return false;

    if (!pkPlot->GetLocation().IsValid()) return false;
    const auto *pkCity = City::CManager::GetCity(
        pkPlot->GetCityAttributes().GetOwningCity());
    const Definition::UnitOperationCollection &kOperations =
        Definitions::GetUnitOperationDefinitions();
    const Definition::UnitOperation *rOperationDef = kOperations.Find(GetHash());
    if (rOperationDef) {
        const Definition::DistrictReference pDistrict =
            rOperationDef->GetTargetDistrictReference();
        if (pDistrict) {
            const DistrictTypes eDistrict =
                static_cast<DistrictTypes>(pDistrict->GetCollectionIndex());
            if (HasDistrictsToRecruit(pkCity)) {
                if (pkResults) {
                    using DestinationFixedArray = ::Types::Vector<unsigned int,
                        ::Types::LinearAlloc::DefaultInline<unsigned int, 128, 51, 0>>;
                    DestinationFixedArray kDestinations;
                    const District::Instance *pkDistrict =
                        pkCity->GetDistricts().GetDistrict(eDistrict, true);
                    if (Rules::Espionage::Get().DoesPlayerHaveMissionUnderwayAt(
                            pkUnit->GetOwner(), GetOperationType(), pkDistrict->GetLocation()))
                        return false;
                    kDestinations.push_back(pkDistrict->GetPlot()->GetIndex());
                    pkResults->SetVariant(0x7341ab55u, kDestinations.begin(),
                        kDestinations.size());
                }
                return true;
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x2dbfda0
void SpyRecruitPartisans::ResolveOperation(Unit::Instance *pkUnit) {
    UnitOperationTypes eOperation = static_cast<UnitOperationTypes>(GetHash());
    Unit::Instance *pkCounterSpy = Rules::Espionage::Get().GetCounterSpy(pkUnit->GetLocation());
    City::Instance *pkCity = City::CManager::EditCity(
        pkUnit->GetPlot()->GetCityAttributes().GetOwningCity());
    int iPlotIndex = pkUnit->GetPlot()->GetIndex();
    if (!pkCity) {
        Manager::Edit().SetActivityType(pkUnit, UnitActivityTypes::ACTIVITY_AWAKE);
        pkUnit->EditEspionage().SetOperation(UnitOperationTypes::NO_OPERATION);
        pkUnit->EditEspionage().SetOperationEndTurn(0);
        return;
    }

    const bool originalOwner = pkCity->GetOwner() == pkCity->GetOriginalOwner();
    const int iMaxLoyalty = Context::Globals::GetParameters()->LOYALTY_MAXIMUM();
    int iRebellionLevel = 2 - originalOwner +
        (pkCity->GetCulturalIdentity().GetLoyalty() < FixedPointT<8u>(iMaxLoyalty / 2));
    Rules::EspionageResultTypes eResult = Rules::Espionage::Get().GetEspionageResult(
        eOperation, pkUnit, pkCounterSpy);

    switch (eResult) {
    case Rules::EspionageResultTypes::ESPIONAGE_KILLED:
        Rules::Espionage::Get().AwardCounterYield(pkUnit, pkCity->GetOwner());
        Rules::Espionage::Get().KillSpy(eOperation, pkUnit, pkCounterSpy);
        if (pkCounterSpy)
            Rules::Espionage::Get().RewardCounterSpy(eOperation, eResult, pkCounterSpy);
        break;
    case Rules::EspionageResultTypes::ESPIONAGE_CAPTURED:
        Rules::Espionage::Get().AwardCounterYield(pkUnit, pkCity->GetOwner());
        Rules::Espionage::Get().CaptureSpy(eOperation, pkUnit, pkCounterSpy);
        if (pkCounterSpy)
            Rules::Espionage::Get().RewardCounterSpy(eOperation, eResult, pkCounterSpy);
        break;
    case Rules::EspionageResultTypes::ESPIONAGE_FAIL_MUST_ESCAPE:
        pkUnit->EditEspionage().SetIsEscaping(true);
        Manager::Edit().SetActivityType(pkUnit, UnitActivityTypes::ACTIVITY_SLEEP);
        Context::Globals::EditPlayer(pkUnit->GetOwner()).EditEspionage().CheckNotifications();
        break;
    case Rules::EspionageResultTypes::ESPIONAGE_FAIL_UNDETECTED:
        Rules::Espionage::Get().ResetFailedSpy(eOperation, pkUnit);
        break;
    case Rules::EspionageResultTypes::ESPIONAGE_SUCCESS_UNDETECTED: {
        pkCity->EditCulturalIdentity().SpawnRebelPartisans(iRebellionLevel, pkUnit->GetPlot());
        const Definition::UnitOperationCollection &kOperations =
            Definitions::GetUnitOperationDefinitions();
        const Definition::UnitOperation *rOperationDef = kOperations.Find(
            static_cast<uint>(eOperation));
        const Definition::DistrictReference pDistrict =
            rOperationDef->GetTargetDistrictReference();
        PillageAllBuildingsInTile(pkUnit);
        District::Instance *pkDistrict = City::CManager::EditDistrictAt(pkUnit->GetLocation());
        if (pkDistrict) {
            pkCity->EditDistricts().SetPillaged(
                static_cast<DistrictTypes>(pDistrict->GetCollectionIndex()),
                pkDistrict->GetLocation(), true, PlayerTypes::NO_PLAYER,
                CityTransferTypes::NO_TRANSFER_TYPE);
        }
        Context::Globals::GetGame()->GetSignals().OnSpyRecruitPartisans.Dispatch(
            pkUnit->GetOwner(), pkCity, false);
        Rules::Espionage::Get().JumpToCityCenter(pkUnit, UnitOperationTypes::NO_OPERATION);
        Rules::Espionage::Get().LevelUpSpy(pkUnit);
        Manager::Edit().SetActivityType(pkUnit, UnitActivityTypes::ACTIVITY_AWAKE);
        Rules::Espionage::Get().ResetSpyData(pkUnit);

        Localization::String summary;
        {
            const Localization::String text = Localization::Lookup(
                "LOC_NOTIFICATION_SPY_RECRUITED_PARTISANS_SUMMARY");
            summary = text;
        }
        summary << pkUnit->GetName();
        summary << pkCity->GetName();
        Localization::String message;
        {
            const Localization::String text = Localization::Lookup(
                "LOC_NOTIFICATION_SPY_RECRUITED_PARTISANS_MESSAGE");
            message = text;
        }
        Reporting::Notification::Send(pkUnit->GetOwner(),
            0xfb13594au, pkUnit->GetComponentID(),
            message, summary);

        {
            const Localization::String text = Localization::Lookup(
                "LOC_NOTIFICATION_SPY_ENEMY_RECRUITED_PARTISANS_SUMMARY");
            summary = text;
        }
        summary << pkCity->GetName();
        {
            const Localization::String text = Localization::Lookup(
                "LOC_NOTIFICATION_SPY_ENEMY_RECRUITED_PARTISANS_MESSAGE");
            message = text;
        }
        Reporting::Notification::Send(pkCity->GetOwner(),
            0x65e11dd4u, pkUnit->GetLocation(),
            message, summary);
        break;
    }
    case Rules::EspionageResultTypes::ESPIONAGE_SUCCESS_MUST_ESCAPE: {
        pkCity->EditCulturalIdentity().SpawnRebelPartisans(iRebellionLevel, pkUnit->GetPlot());
        const Definition::UnitOperationCollection &kOperations =
            Definitions::GetUnitOperationDefinitions();
        const Definition::UnitOperation *rOperationDef = kOperations.Find(
            static_cast<uint>(eOperation));
        const Definition::DistrictReference pDistrict =
            rOperationDef->GetTargetDistrictReference();
        PillageAllBuildingsInTile(pkUnit);
        District::Instance *pkDistrict = City::CManager::EditDistrictAt(pkUnit->GetLocation());
        if (pkDistrict) {
            pkCity->EditDistricts().SetPillaged(
                static_cast<DistrictTypes>(pDistrict->GetCollectionIndex()),
                pkDistrict->GetLocation(), true, PlayerTypes::NO_PLAYER,
                CityTransferTypes::NO_TRANSFER_TYPE);
        }
        Context::Globals::GetGame()->GetSignals().OnSpyRecruitPartisans.Dispatch(
            pkUnit->GetOwner(), pkCity, true);
        Rules::Espionage::Get().LevelUpSpy(pkUnit);

        Localization::String summary;
        {
            const Localization::String text = Localization::Lookup(
                "LOC_NOTIFICATION_SPY_RECRUITED_PARTISANS_SUMMARY");
            summary = text;
        }
        summary << pkUnit->GetName();
        summary << pkCity->GetName();
        Localization::String message;
        {
            const Localization::String text = Localization::Lookup(
                "LOC_NOTIFICATION_SPY_RECRUITED_PARTISANS_MESSAGE");
            message = text;
        }
        Reporting::Notification::Send(pkUnit->GetOwner(),
            0xfb13594au, pkUnit->GetComponentID(),
            message, summary);

        {
            const Localization::String text = Localization::Lookup(
                "LOC_NOTIFICATION_SPY_ENEMY_RECRUITED_PARTISANS_SUMMARY");
            summary = text;
        }
        summary << pkCity->GetName();
        {
            const Localization::String text = Localization::Lookup(
                "LOC_NOTIFICATION_SPY_ENEMY_RECRUITED_PARTISANS_MESSAGE");
            message = text;
        }
        Reporting::Notification::Send(pkCity->GetOwner(),
            0x65e11dd4u, pkUnit->GetLocation(),
            message, summary);

        pkUnit->EditEspionage().SetIsEscaping(true);
        Manager::Edit().SetActivityType(pkUnit, UnitActivityTypes::ACTIVITY_SLEEP);
        Context::Globals::EditPlayer(pkUnit->GetOwner()).EditEspionage().CheckNotifications();
        break;
    }
    default:
        break;
    }

    if (!pkUnit->GetEspionage().IsEscapingSpy())
        pkUnit->EditEspionage().SetOperation(UnitOperationTypes::NO_OPERATION);
    pkUnit->EditEspionage().SetOperationEndTurn(0);

    auto &nameManager = Context::Globals::GetPlayer(pkUnit->GetOwner()).GetNameManager();
    const auto nameIndex = nameManager.GetIndexFromCitizenName(pkUnit->GetName());
    const auto level = pkUnit->GetExperience().GetLevel() + pkUnit->GetExperience().CanPromote();
    auto &playerEspionage = Context::Globals::EditPlayer(pkUnit->GetOwner()).EditEspionage();
    playerEspionage.AddSpyMission(nameIndex, eOperation, pkCity->GetOwner(), iPlotIndex,
        pkCity->GetID(), eResult, level, -1);
}

// Linux XP2 RVA 0x2dbfa10
SpyRecruitPartisans * SpyRecruitPartisans::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_XP1_UNIT_OPERATIONS("XP1_Unit_Operations_SpyRecruitPartisans.cpp"),
        35, 51, 0) SpyRecruitPartisans();
}

// Linux XP2 RVA 0x2dbfa80
UnitOperationTypes SpyRecruitPartisans::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dbfab0
SpyRecruitPartisans::SpyRecruitPartisans() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2dc0830
void SpyRecruitPartisans::PillageAllBuildingsInTile(Unit::Instance *pkUnit) {
    auto *district = City::CManager::EditDistrictAt(pkUnit->GetPlot()->GetLocation());
    if (!district) return;

    auto building = district->GetFirstPillagableBuilding();
    while (building != static_cast<BuildingTypes>(-1)) {
        district->EditCity()->EditBuildings().SetPillaged(
            building, true, false, PlayerTypes::NO_PLAYER);
        building = district->GetFirstPillagableBuilding();
    }
}

} // namespace GameCore::Unit::Operations::XP1
