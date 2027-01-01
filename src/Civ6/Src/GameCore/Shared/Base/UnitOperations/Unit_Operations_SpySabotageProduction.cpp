#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SpySabotageProduction.h"

#include "CivTech/Libs/DataVariant/Data_Variant.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Rules_Espionage.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"

#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_NameManager.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"

#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"

#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

#include "CivTech/Libs/Types/Types_Vector.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/Shared/Utilities.h"

#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"

#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"

#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"

#include "Civ6/Src/GameCore/Shared/Optional.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"

#include "Civ6/Src/GameCore/Shared/Random.h"

#include "Civ6/Src/GameCore/Shared/SharedParameters.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"

#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"

#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"

#include "CivTech/Libs/Types/Types_BaseMath.h"

#include "CivTech/Libs/Types/Types_FastDelegate.h"

#include "CivTech/Libs/AutoVariable/FAutoArchive.h"

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"

#include "CivTech/Libs/Types/Types_HashTable.h"

#include "CivTech/Libs/Types/Types_Array.h"

#include "CivTech/Libs/Types/Types_Pair.h"

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"

#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"

#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"

#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"

#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"

#include "CivTech/Libs/Database/include/Database_Interfaces.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"

#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"

#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2db2550
UnitOperationTypes SpySabotageProduction::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2db24b0
void SpySabotageProduction::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2db24e0
SpySabotageProduction * SpySabotageProduction::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SpySabotageProduction.cpp",
        35, 51, 0) SpySabotageProduction();
}

// Linux XP2 RVA 0x2db2580
SpySabotageProduction::SpySabotageProduction() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2db25b0
bool SpySabotageProduction::CanStart(const Unit::Instance *pkUnit, const Operation &,
        const Map::Plot::Instance *pkPlot, bool, ResultsType *pkResults) const {
    if (pkUnit) {
        const auto *unitDefinition = Definitions::GetUnitDefinitions().At(
            static_cast<uint>(pkUnit->GetType()));
        if (!unitDefinition || unitDefinition->IsSpy()) {
            if (pkUnit->GetLocation().IsValid()) {
                if (pkPlot->GetLocation().IsValid()) {
                    if (pkPlot->GetOwner() != pkUnit->GetOwner()) {
                        if (pkPlot->IsCity()) {
                            if (!Context::Globals::GetPlayer(pkPlot->GetOwner()).GetDiplomacy().HasAllied( pkUnit->GetOwner())) {

                                const auto *pkCity = City::CManager::GetCity(pkPlot->GetCityAttributes().GetOwningCity());
                                if (HasBuildingToPillage(pkUnit, pkCity)) {
                                    using DestinationFixedArray = ::Types::Vector<unsigned int,
                                        ::Types::LinearAlloc::DefaultInline<unsigned int, 128, 51, 0>>;
                                    DestinationFixedArray kDestinations;
                                    const auto &kOperations = Definitions::GetUnitOperationDefinitions();
                                    const auto *rOperationDef = kOperations.Find(GetHash());
                                    if (rOperationDef) {
                                        const auto pDistrict = rOperationDef->GetTargetDistrictReference();
                                        const auto *pkDistrict = pkCity->GetDistricts().GetDistrict(
                                            static_cast<DistrictTypes>(pDistrict->GetCollectionIndex()), true);
                                        if (pkDistrict) {
                                            if (Rules::Espionage::Get().IsRequiredDistrictContaminated(pkCity,
                                                    static_cast<DistrictTypes>(pDistrict->GetCollectionIndex()))) return false;
                                            if (pkResults) {
                                                kDestinations.push_back(static_cast<unsigned int>(pkDistrict->GetPlot()->GetIndex()));
                                                pkResults->SetVariant(0x7341ab55u, kDestinations.begin(), kDestinations.size());
                                            }
                                            return true;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x2db2800
void SpySabotageProduction::Start(Unit::Instance *pkUnit, const Node &kNode, StartData &kCallerData) {
    const auto & kOperations = Definitions::GetUnitOperationDefinitions();
    const UnitOperationTypes eOperation = static_cast<UnitOperationTypes>(GetHash());
    const Definition::UnitOperation * rOperationDef = kOperations.Find(GetHash());
    if (rOperationDef) {
        const auto * const pDistrict = rOperationDef->GetTargetDistrictReference();
        const int iTurns = Rules::Espionage::Get().GetTimeToComplete(eOperation, pkUnit);
        pkUnit->EditEspionage().SetOperation(eOperation);
        pkUnit->EditEspionage().SetOperationEndTurn(Context::Globals::GetGame()->GetCurrentGameTurn() + iTurns);
        Rules::Espionage::Get().JumpToDistrict(pkUnit, static_cast<DistrictTypes>(pDistrict->GetCollectionIndex()));
#ifdef _MSC_VER
        if (pkUnit->IsDelayedDeath()) {
            kCallerData.bDelete = true;
            return;
        }
#endif
        pkUnit->FinishMoves();
        Context::Globals::EditPlayer(pkUnit->GetOwner()).EditDiplomacy().RecheckVisibilityOn(pkUnit->GetPlot()->GetOwner());
        kCallerData.bAction = true;
        Reporting::Event::Send(Reporting::Event::Type(0x3d4006f2u, GetHash()), pkUnit->GetComponentID(), 0);
    } else {
        kCallerData.bDelete = true;
    }
}

// Linux XP2 RVA 0x2db2960
bool SpySabotageProduction::Update(Unit::Instance * pkUnit, const Node & kNode, ProcessingData & kCallerData) {
    pkUnit->FinishMoves();
    kCallerData.bDone = false;
    return false;
}

// Linux XP2 RVA 0x2db2980
bool SpySabotageProduction::CheckComplete(Unit::Instance * pkUnit, const Node & kNode, ProcessingData & kCallerData) {
    kCallerData.bDone = false;
    return true;
}

// Linux XP2 RVA 0x2db2990
bool SpySabotageProduction::TurnStartCheck(Unit::Instance *pkUnit) {
    const auto *pkCity = City::CManager::GetCity(
        pkUnit->GetPlot()->GetCityAttributes().GetOwningCity());
    if (!pkUnit) return false;
    if (!pkCity) return false;
    if (Context::Globals::GetPlayer(pkUnit->GetOwner()).GetDiplomacy().HasAllied(pkCity->GetOwner())) {
        const auto operation = static_cast<UnitOperationTypes>(GetHash());
        Rules::Espionage::Get().AbortMission(operation, pkUnit);
        return true;
    }
    if (!HasBuildingToPillage(pkUnit, pkCity)) {
        const auto operation = static_cast<UnitOperationTypes>(GetHash());
        Rules::Espionage::Get().AbortMission(operation, pkUnit);
        return true;
    }
    if (pkUnit->GetEspionage().GetOperationEndTurn() <= Context::Globals::GetGame()->GetCurrentGameTurn()) {
        ResolveOperation(pkUnit);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2db2a90
int SpySabotageProduction::GetTimeToComplete(Unit::Instance * pkUnit) const {
    const auto type = static_cast<UnitOperationTypes>(GetHash());
    return Rules::Espionage::Get().GetTimeToComplete(type, pkUnit);
}

// Linux XP2 RVA 0x2db2ac0
Localization::String SpySabotageProduction::GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const {
    const Localization::String text = Localization::Lookup("LOC_ESPIONAGE_SABOTAGE_REWARD");
    return Rules::Espionage::Get().BuildOperationConfirmationText(static_cast<GameCore::UnitOperationTypes>(GetHash()), pkUnit, text);
}

// Linux XP2 RVA 0x2db2b80
Localization::String SpySabotageProduction::GetOperationDetailText(
    GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const {
    return Localization::String("");
}

// Linux XP2 RVA 0x2db2ba0
void SpySabotageProduction::ResolveOperation(Unit::Instance *pkUnit) {
    const auto operation = static_cast<UnitOperationTypes>(GetHash());
    auto *counterSpy = Rules::Espionage::Get().GetCounterSpy(pkUnit->GetLocation());
    auto *city = City::CManager::EditCity(pkUnit->GetPlot()->GetCityAttributes().GetOwningCity());
    const int plotIndex = pkUnit->GetPlot()->GetIndex();

    if (!city) {
        Manager::Edit().SetActivityType(pkUnit, UnitActivityTypes::ACTIVITY_AWAKE);
        pkUnit->EditEspionage().SetOperation(UnitOperationTypes::NO_OPERATION);
        pkUnit->EditEspionage().SetOperationEndTurn(0);
        return;
    }

    const auto result = Rules::Espionage::Get().GetEspionageResult(operation, pkUnit, counterSpy);
    switch (result) {
    case Rules::EspionageResultTypes::ESPIONAGE_KILLED:
        Rules::Espionage::Get().AwardCounterYield(pkUnit, city->GetOwner());
        Rules::Espionage::Get().KillSpy(operation, pkUnit, counterSpy);
        if (counterSpy) Rules::Espionage::Get().RewardCounterSpy(operation, result, counterSpy);
        break;
    case Rules::EspionageResultTypes::ESPIONAGE_CAPTURED:
        Rules::Espionage::Get().AwardCounterYield(pkUnit, city->GetOwner());
        Rules::Espionage::Get().CaptureSpy(operation, pkUnit, counterSpy);
        if (counterSpy) Rules::Espionage::Get().RewardCounterSpy(operation, result, counterSpy);
        break;
    case Rules::EspionageResultTypes::ESPIONAGE_FAIL_MUST_ESCAPE:
        pkUnit->EditEspionage().SetIsEscaping(true);
        Manager::Edit().SetActivityType(pkUnit, UnitActivityTypes::ACTIVITY_SLEEP);
        Context::Globals::EditPlayer(pkUnit->GetOwner()).EditEspionage().CheckNotifications();
        break;
    case Rules::EspionageResultTypes::ESPIONAGE_FAIL_UNDETECTED:
        Rules::Espionage::Get().ResetFailedSpy(operation, pkUnit);
        break;
    case Rules::EspionageResultTypes::ESPIONAGE_SUCCESS_UNDETECTED: {
        PillageAllBuildingsInTile(pkUnit);
        Context::Globals::GetGame()->GetSignals().OnSpySabotageProduction.Dispatch(
            pkUnit->GetOwner(), city, false);
        Rules::Espionage::Get().JumpToCityCenter(pkUnit, UnitOperationTypes::NO_OPERATION);
        Rules::Espionage::Get().LevelUpSpy(pkUnit);
        Rules::Espionage::Get().ResetSpyData(pkUnit);
        Manager::Edit().SetActivityType(pkUnit, UnitActivityTypes::ACTIVITY_AWAKE);

        Localization::String summary;
        {
            const Localization::String text = Localization::Lookup(
                "LOC_NOTIFICATION_SPY_SABOTAGED_PRODUCTION_SUMMARY");
            summary = text;
        }
        summary << pkUnit->GetName();
        summary << city->GetName();
        Localization::String message;
        {
            const Localization::String text = Localization::Lookup(
                "LOC_NOTIFICATION_SPY_SABOTAGED_PRODUCTION_MESSAGE");
            message = text;
        }
        Reporting::Notification::Send(pkUnit->GetOwner(),
            0x85bb9ff0u, pkUnit->GetComponentID(), message, summary);

        {
            const Localization::String text = Localization::Lookup(
                "LOC_NOTIFICATION_SPY_ENEMY_SABOTAGED_PRODUCTION_SUMMARY");
            summary = text;
        }
        summary << city->GetName();
        {
            const Localization::String text = Localization::Lookup(
                "LOC_NOTIFICATION_SPY_ENEMY_SABOTAGED_PRODUCTION_MESSAGE");
            message = text;
        }
        Reporting::Notification::Send(city->GetOwner(),
            0xb59013a5u, pkUnit->GetLocation(), message, summary);
        break;
    }
    case Rules::EspionageResultTypes::ESPIONAGE_SUCCESS_MUST_ESCAPE: {
        PillageAllBuildingsInTile(pkUnit);
        Context::Globals::GetGame()->GetSignals().OnSpySabotageProduction.Dispatch(
            pkUnit->GetOwner(), city, true);
        Rules::Espionage::Get().LevelUpSpy(pkUnit);

        Localization::String summary;
        {
            const Localization::String text = Localization::Lookup(
                "LOC_NOTIFICATION_SPY_SABOTAGED_PRODUCTION_SUMMARY");
            summary = text;
        }
        summary << pkUnit->GetName();
        summary << city->GetName();
        Localization::String message;
        {
            const Localization::String text = Localization::Lookup(
                "LOC_NOTIFICATION_SPY_SABOTAGED_PRODUCTION_MESSAGE");
            message = text;
        }
        Reporting::Notification::Send(pkUnit->GetOwner(),
            0x85bb9ff0u, pkUnit->GetComponentID(), message, summary);

        {
            const Localization::String text = Localization::Lookup(
                "LOC_NOTIFICATION_SPY_ENEMY_SABOTAGED_PRODUCTION_SUMMARY");
            summary = text;
        }
        summary << city->GetName();
        {
            const Localization::String text = Localization::Lookup(
                "LOC_NOTIFICATION_SPY_ENEMY_SABOTAGED_PRODUCTION_MESSAGE");
            message = text;
        }
        Reporting::Notification::Send(city->GetOwner(),
            0xb59013a5u, pkUnit->GetLocation(), message, summary);

        pkUnit->EditEspionage().SetIsEscaping(true);
        Manager::Edit().SetActivityType(pkUnit, UnitActivityTypes::ACTIVITY_SLEEP);
        Context::Globals::EditPlayer(pkUnit->GetOwner()).EditEspionage().CheckNotifications();
        break;
    }
    default:
        break;
    }

    if (!pkUnit->GetEspionage().IsEscapingSpy()) {
        pkUnit->EditEspionage().SetOperation(UnitOperationTypes::NO_OPERATION);
    }
    pkUnit->EditEspionage().SetOperationEndTurn(0);

    const auto owner = pkUnit->GetOwner();
    auto &nameManager = Context::Globals::GetPlayer(owner).GetNameManager();
    const auto nameIndex = nameManager.GetIndexFromCitizenName(pkUnit->GetName());
    const auto level = pkUnit->GetExperience().GetLevel() + pkUnit->GetExperience().CanPromote();
    auto &playerEspionage = Context::Globals::EditPlayer(pkUnit->GetOwner()).EditEspionage();
    playerEspionage.AddSpyMission(nameIndex, operation, city->GetOwner(), plotIndex, city->GetID(),
        result, level, -1);
}

// Linux XP2 RVA 0x2db3420
bool SpySabotageProduction::HasBuildingToPillage(const Unit::Instance *, const City::Instance *city) const {
    if (!city) return false;

    const auto &definitions = Definitions::GetUnitOperationDefinitions();
    const auto *operationDefinition = definitions.Find(GetHash());
    const auto *targetDistrict = operationDefinition->GetTargetDistrictReference();
    if (targetDistrict) {
        const auto districtType = static_cast<DistrictTypes>(targetDistrict->GetCollectionIndex());
        if (!city->GetDistricts().HasDistrict(districtType, true, true)) return false;
        const auto *district = city->GetDistricts().GetDistrict(districtType, true);
        return district->GetFirstPillagableBuilding() != static_cast<BuildingTypes>(-1);
    }
    return false;
}

// Linux XP2 RVA 0x2db34b0
void SpySabotageProduction::PillageAllBuildingsInTile(Unit::Instance *pkUnit) {
    auto *district = City::CManager::EditDistrictAt(pkUnit->GetPlot()->GetLocation());
    if (!district) return;

    auto building = district->GetFirstPillagableBuilding();
    while (building != static_cast<BuildingTypes>(-1)) {
        district->EditCity()->EditBuildings().SetPillaged(
            building, true, false, static_cast<PlayerTypes>(-1));
        building = district->GetFirstPillagableBuilding();
    }
}

// Linux XP2 RVA 0x2db3520
bool SpySabotageProduction::Deactivate(Unit::Instance * pkUnit, const Node & kNode) {
    if (!pkUnit->GetEspionage().IsEscapingSpy()) {
        Rules::Espionage::Get().JumpToCityCenter(pkUnit, UnitOperationTypes::NO_OPERATION);
        Manager::Edit().SetActivityType(pkUnit, UnitActivityTypes::ACTIVITY_AWAKE);
        Rules::Espionage::Get().ResetSpyData(pkUnit);
    }
    return BaseHandler::Deactivate(pkUnit, kNode);
}

} // namespace GameCore::Unit::Operations
