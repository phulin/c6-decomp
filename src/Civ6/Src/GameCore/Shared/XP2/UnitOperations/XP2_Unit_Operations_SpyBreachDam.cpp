#include "Civ6/Src/GameCore/Shared/XP2/UnitOperations/XP2_Unit_Operations_SpyBreachDam.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"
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
#include "CivTech/Libs/DataVariant/Data_Variant.h"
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
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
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
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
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
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"

namespace GameCore::Unit::Operations::XP2 {

// Linux XP2 RVA 0x2dc8cf0
void SpyBreachDam::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dc9020
void SpyBreachDam::Start(Unit::Instance *pkUnit, const Node &kNode, StartData &kCallerData) {
    const auto &definitions = Definitions::GetUnitOperationDefinitions();
    const auto operation = static_cast<UnitOperationTypes>(GetHash());
    const auto *definition = definitions.Find(GetHash());
    if (!definition) {
        kCallerData.bDelete = true;
        return;
    }
    const auto *district = definition->GetTargetDistrictReference();
    const int turns = Rules::Espionage::Get().GetTimeToComplete(operation, pkUnit);
    pkUnit->EditEspionage().SetOperation(operation);
    pkUnit->EditEspionage().SetOperationEndTurn(Context::Globals::GetGame()->GetCurrentGameTurn() + turns);
    Rules::Espionage::Get().JumpToDistrict(pkUnit, static_cast<DistrictTypes>(district->GetCollectionIndex()));
    pkUnit->FinishMoves();
    Context::Globals::EditPlayer(pkUnit->GetOwner()).EditDiplomacy().RecheckVisibilityOn(pkUnit->GetPlot()->GetOwner());
    kCallerData.bAction = true;
    Reporting::Event::Send(Reporting::Event::Type(0x3d4006f2u, GetHash()), pkUnit->GetComponentID(), 0);
}

// Linux XP2 RVA 0x2dc9180
bool SpyBreachDam::Update(Unit::Instance * pkUnit, const Node & kNode, ProcessingData & kCallerData) {
    pkUnit->FinishMoves();
    kCallerData.bDone = false;
    return false;
}

// Linux XP2 RVA 0x2dc91a0
bool SpyBreachDam::CheckComplete(Unit::Instance * pkUnit, const Node & kNode, ProcessingData & kCallerData) {
    kCallerData.bDone = false;
    return true;
}

// Linux XP2 RVA 0x2dc9260
int SpyBreachDam::GetTimeToComplete(Unit::Instance * pkUnit) const {
    const auto type = static_cast<UnitOperationTypes>(GetHash());
    return Rules::Espionage::Get().GetTimeToComplete(type, pkUnit);
}

// Linux XP2 RVA 0x2dc9d40
bool SpyBreachDam::Deactivate(Unit::Instance * pkUnit, const Node & kNode) {
    if (!pkUnit->GetEspionage().IsEscapingSpy()) {
        Rules::Espionage::Get().JumpToCityCenter(pkUnit, UnitOperationTypes::NO_OPERATION);
        Manager::Edit().SetActivityType(pkUnit, UnitActivityTypes::ACTIVITY_AWAKE);
        Rules::Espionage::Get().ResetSpyData(pkUnit);
    }
    return BaseHandler::Deactivate(pkUnit, kNode);
}

// Linux XP2 RVA 0x2dc8df0
bool SpyBreachDam::CanStart(const Unit::Instance *pkUnit, const Operation &,
        const Map::Plot::Instance *pkPlot, bool, ResultsType *pkResults) const {
    if (pkUnit) {
        const auto *pkUnitInfo = Definitions::GetUnitDefinitions().At(
            static_cast<uint>(pkUnit->GetType()));
        if (!pkUnitInfo || pkUnitInfo->IsSpy()) {
            if (pkUnit->GetLocation().IsValid()) {
                if (pkPlot->GetLocation().IsValid()) {
                    if (pkPlot->GetOwner() != pkUnit->GetOwner()) {
                        if (pkPlot->IsCity()) {
                            if (!Context::Globals::GetPlayer(pkPlot->GetOwner()).GetDiplomacy().HasAllied(
                                    pkUnit->GetOwner())) {
                                const auto *pkCity = City::CManager::GetCity(
                                    pkPlot->GetCityAttributes().GetOwningCity());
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
                                        if (!HasDamToBreach(pkUnit, pkCity)) return false;
                                        if (pkResults) {
                                            kDestinations.push_back(
                                                static_cast<unsigned int>(pkDistrict->GetPlot()->GetIndex()));
                                            pkResults->SetVariant(0x7341ab55u, kDestinations.begin(),
                                                kDestinations.size());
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
    return false;
}

// Linux XP2 RVA 0x2dc91b0
bool SpyBreachDam::TurnStartCheck(Unit::Instance *pkUnit) {
    const auto *pkCity = City::CManager::GetCity(
        pkUnit->GetPlot()->GetCityAttributes().GetOwningCity());
    if (!HasDamToBreach(pkUnit, pkCity)) {
        const auto eOperation = static_cast<UnitOperationTypes>(GetHash());
        Rules::Espionage::Get().AbortMission(eOperation, pkUnit);
        return true;
    }

    if (pkUnit->GetEspionage().GetOperationEndTurn() <=
            Context::Globals::GetGame()->GetCurrentGameTurn()) {
        ResolveOperation(pkUnit);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2dc9370
void SpyBreachDam::ResolveOperation(Unit::Instance *pkUnit) {
    const auto eOperation = static_cast<UnitOperationTypes>(GetHash());
    auto *pkCounterSpy = Rules::Espionage::Get().GetCounterSpy(pkUnit->GetLocation());
    auto *pkCity = City::CManager::EditCity(
        pkUnit->GetPlot()->GetCityAttributes().GetOwningCity());
    const int iPlotIndex = pkUnit->GetPlot()->GetIndex();
    if (!pkCity) {
        Manager::Edit().SetActivityType(pkUnit, UnitActivityTypes::ACTIVITY_AWAKE);
        pkUnit->EditEspionage().SetOperation(UnitOperationTypes::NO_OPERATION);
        pkUnit->EditEspionage().SetOperationEndTurn(0);
        return;
    }

    const auto eResult = Rules::Espionage::Get().GetEspionageResult(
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
        ResolveBreachDam(pkUnit, pkCity);
        Context::Globals::GetGame()->GetSignals().OnSpyBreachDam.Dispatch(
            pkUnit->GetOwner(), pkCity, false);
        Rules::Espionage::Get().JumpToCityCenter(pkUnit, UnitOperationTypes::NO_OPERATION);
        Rules::Espionage::Get().LevelUpSpy(pkUnit);
        Rules::Espionage::Get().ResetSpyData(pkUnit);
        Manager::Edit().SetActivityType(pkUnit, UnitActivityTypes::ACTIVITY_AWAKE);

        Localization::String szSummary;
        {
            const Localization::String text = Localization::Lookup(
                "LOC_NOTIFICATION_SPY_BREACH_DAM_SUMMARY");
            szSummary = text;
        }
        szSummary << pkUnit->GetName();
        szSummary << pkCity->GetName();
        Localization::String szMessage;
        {
            const Localization::String text = Localization::Lookup(
                "LOC_NOTIFICATION_SPY_BREACH_DAM_MESSAGE");
            szMessage = text;
        }
        Reporting::Notification::Send(pkUnit->GetOwner(),
            0x4d5dfadau, pkUnit->GetComponentID(),
            szMessage, szSummary);

        {
            const Localization::String text = Localization::Lookup(
                "LOC_NOTIFICATION_SPY_ENEMY_BREACH_DAM_SUMMARY");
            szSummary = text;
        }
        szSummary << pkCity->GetName();
        {
            const Localization::String text = Localization::Lookup(
                "LOC_NOTIFICATION_SPY_ENEMY_BREACH_DAM_MESSAGE");
            szMessage = text;
        }
        Reporting::Notification::Send(pkCity->GetOwner(),
            0x5def5a4fu, pkUnit->GetLocation(),
            szMessage, szSummary);
        break;
    }
    case Rules::EspionageResultTypes::ESPIONAGE_SUCCESS_MUST_ESCAPE: {
        ResolveBreachDam(pkUnit, pkCity);
        Context::Globals::GetGame()->GetSignals().OnSpyBreachDam.Dispatch(
            pkUnit->GetOwner(), pkCity, true);
        Rules::Espionage::Get().LevelUpSpy(pkUnit);

        Localization::String szSummary;
        {
            const Localization::String text = Localization::Lookup(
                "LOC_NOTIFICATION_SPY_BREACH_DAM_SUMMARY");
            szSummary = text;
        }
        szSummary << pkUnit->GetName();
        szSummary << pkCity->GetName();
        Localization::String szMessage;
        {
            const Localization::String text = Localization::Lookup(
                "LOC_NOTIFICATION_SPY_BREACH_DAM_MESSAGE");
            szMessage = text;
        }
        Reporting::Notification::Send(pkUnit->GetOwner(),
            0x4d5dfadau, pkUnit->GetComponentID(),
            szMessage, szSummary);

        {
            const Localization::String text = Localization::Lookup(
                "LOC_NOTIFICATION_SPY_ENEMY_BREACH_DAM_SUMMARY");
            szSummary = text;
        }
        szSummary << pkCity->GetName();
        {
            const Localization::String text = Localization::Lookup(
                "LOC_NOTIFICATION_SPY_ENEMY_BREACH_DAM_MESSAGE");
            szMessage = text;
        }
        Reporting::Notification::Send(pkCity->GetOwner(),
            0x5def5a4fu, pkUnit->GetLocation(),
            szMessage, szSummary);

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
    const int iNameIndex = Context::Globals::GetPlayer(pkUnit->GetOwner()).GetNameManager().
        GetIndexFromCitizenName(pkUnit->GetName());
    const int iLevel = pkUnit->GetExperience().GetLevel() + pkUnit->GetExperience().CanPromote();
    Context::Globals::EditPlayer(pkUnit->GetOwner()).EditEspionage().AddSpyMission(
        iNameIndex, eOperation, pkCity->GetOwner(), iPlotIndex, pkCity->GetID(), eResult,
        iLevel, -1);
}

// Linux XP2 RVA 0x2dc9c00
void SpyBreachDam::ResolveBreachDam(Unit::Instance *pkUnit, City::Instance *pkCity) {
    if (pkCity) {
        const auto & kOperations = Definitions::GetUnitOperationDefinitions();
        const UnitOperationTypes eOperation = static_cast<UnitOperationTypes>(GetHash());
        const auto * const pDistrict = kOperations.Find(static_cast<uint>(eOperation))->GetTargetDistrictReference();
        pkCity->EditDistricts().SetPillaged(static_cast<DistrictTypes>(pDistrict->GetCollectionIndex()), pkUnit->GetLocation(), true,
            static_cast<PlayerTypes>(-1), static_cast<CityTransferTypes>(-1));
        const int iPlotIndex = Context::Globals::GetMap()->GetPlot(pkUnit->GetLocation())->GetIndex();
        auto aRivers = Map::River::Manager::Get().GetRiverTypes(iPlotIndex);
        for (auto & eRiver : aRivers) {
            Map::River::Manager::Edit().DamageAllStructures(eRiver);
        }
    }
}

// Linux XP2 RVA 0x2dc9dc0
bool SpyBreachDam::HasDamToBreach(const Unit::Instance *pkUnit,
        const City::Instance *pkCity) const {
    const auto &kOperations = Definitions::GetUnitOperationDefinitions();
    const auto *rOperationDef = kOperations.Find(GetHash());
    if (rOperationDef) {
        const auto pDistrict = rOperationDef->GetTargetDistrictReference();
        const auto *pkDistrict = pkCity->GetDistricts().GetDistrict(
            static_cast<DistrictTypes>(pDistrict->GetCollectionIndex()), true);
        if (pkDistrict) {
            if (Rules::Espionage::Get().IsRequiredDistrictContaminated(pkCity,
            static_cast<DistrictTypes>(pDistrict->GetCollectionIndex()))) return false;
            if (pkCity->GetDistricts().IsPillaged(
                    static_cast<DistrictTypes>(pDistrict->GetCollectionIndex()), pkDistrict->GetLocation())) return false;
            if (!pkCity->GetDistricts().IsComplete(
                    static_cast<DistrictTypes>(pDistrict->GetCollectionIndex()), pkDistrict->GetLocation())) return false;
            return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2dc9290
Localization::String SpyBreachDam::GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const {
    const Localization::String text = Localization::Lookup("LOC_ESPIONAGE_BREACH_DAM_REWARD");
    return Rules::Espionage::Get().BuildOperationConfirmationText(static_cast<GameCore::UnitOperationTypes>(GetHash()), pkUnit, text);
}

// Linux XP2 RVA 0x2dc9350
Localization::String SpyBreachDam::GetOperationDetailText(
    GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const {
    return Localization::String("");
}

// Linux XP2 RVA 0x2dc8d20
SpyBreachDam * SpyBreachDam::Create() {
    return new (Platform::GetMemBlockType(),
        C6_GAME_FILE(R"(Shared\XP2\UnitOperations\XP2_Unit_Operations_SpyBreachDam.cpp)", "Shared/XP2/UnitOperations/XP2_Unit_Operations_SpyBreachDam.cpp"),
        37, 51, 0) SpyBreachDam();
}

// Linux XP2 RVA 0x2dc8d90
UnitOperationTypes SpyBreachDam::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dc8dc0
SpyBreachDam::SpyBreachDam() {
    m_uiOperationTypeHash = GetOperationHash();
}

} // namespace GameCore::Unit::Operations::XP2

#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"

// Linux XP2 RVA 0x2053660
namespace Platform {
template void StaticHeapAllocator<51, 0>::StaticFree(void*);
}
