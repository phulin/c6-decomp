#include "GameCore/Unit/Operations/XP1/SpyRecruitPartisans.hpp"
#include "FixedPointT.inl"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/CulturalIdentity.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/DistrictReference.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitReference.hpp"
#include "GameCore/Definition/UnitOperation.inl"
#include "GameCore/Definition/UnitOperationCollection.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/NameManager.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "GameCore/Rules/Espionage/Functions.hpp"
#include "GameCore/Rules/Espionage/Instance.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Instance.inl"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Types/TypeHash.hpp"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "GameCore/Message/Signal.inl"
#include "Platform/Memory.hpp"
#include "Types/Vector.hpp"
#include "Types/Vector.inl"
#include "au/GameCore/Unit/Operations/XP1/SpyRecruitPartisans.cpp.h"

namespace GameCore::Unit::Operations::XP1 {

// Linux XP2 RVA 0x2dbf9e0
void SpyRecruitPartisans::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dbfa10
SpyRecruitPartisans * SpyRecruitPartisans::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP1/UnitOperations/XP1_Unit_Operations_SpyRecruitPartisans.cpp",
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
            Reporting::Notification::Type(0xfb13594au), pkUnit->GetComponentID(),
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
            Reporting::Notification::Type(0x65e11dd4u), pkUnit->GetLocation(),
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
            Reporting::Notification::Type(0xfb13594au), pkUnit->GetComponentID(),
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
            Reporting::Notification::Type(0x65e11dd4u), pkUnit->GetLocation(),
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
