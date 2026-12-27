#include "GameCore/Unit/Operations/XP2/SpyBreachDam.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.inl"
#include "GameCore/Rules/Espionage/Functions.hpp"
#include "GameCore/Rules/Espionage/Instance.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/Unit/Instance.inl"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/ProcessingData.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitOperation.inl"
#include "GameCore/Definitions/GetUnitDefinitions.hpp"
#include "GameCore/Definitions/GetUnitOperationDefinitions.hpp"
#include "GameCore/District/Instance.inl"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Diplomacy.inl"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/NameManager.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "GameCore/Message/Signal.inl"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "Platform/Memory.hpp"
#include "Types/LinearAlloc/DefaultInline.hpp"
#include "Types/Vector.hpp"
#include "Types/Vector.inl"
#include "au/GameCore/Unit/Operations/XP2/SpyBreachDam.cpp.h"

namespace GameCore::Unit::Operations::XP2 {

// Linux XP2 RVA 0x2dc8cf0
void SpyBreachDam::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dc8d20
SpyBreachDam * SpyBreachDam::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP2/UnitOperations/XP2_Unit_Operations_SpyBreachDam.cpp",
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
    auto &diplomacy = Context::Globals::EditPlayer(pkUnit->GetOwner()).EditDiplomacy();
    diplomacy.RecheckVisibilityOn(pkUnit->GetPlot()->GetOwner());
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
    if (!pkUnit) return false;

    const auto *pkUnitInfo = Definitions::GetUnitDefinitions().At(
        static_cast<uint>(pkUnit->GetType()));
    if (pkUnitInfo && !pkUnitInfo->IsSpy()) return false;
    if (!pkUnit->GetLocation().IsValid()) return false;
    if (!pkPlot->GetLocation().IsValid()) return false;
    if (pkPlot->GetOwner() == pkUnit->GetOwner()) return false;
    if (!pkPlot->IsCity()) return false;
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

    if (pkUnit->GetEspionage().GetOperationEndTurn() >
            Context::Globals::GetGame()->GetCurrentGameTurn()) return false;
    ResolveOperation(pkUnit);
    return true;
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
            Reporting::Notification::Type(0x4d5dfadau), pkUnit->GetComponentID(),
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
            Reporting::Notification::Type(0x5def5a4fu), pkUnit->GetLocation(),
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
            Reporting::Notification::Type(0x4d5dfadau), pkUnit->GetComponentID(),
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
            Reporting::Notification::Type(0x5def5a4fu), pkUnit->GetLocation(),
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
    if (!pkCity) return;

    const auto &kOperations = Definitions::GetUnitOperationDefinitions();
    const auto *rOperationDef = kOperations.Find(GetHash());
    const auto pDistrict = rOperationDef->GetTargetDistrictReference();
    auto &pkDistricts = pkCity->EditDistricts();
    pkDistricts.SetPillaged(
        static_cast<DistrictTypes>(pDistrict->GetCollectionIndex()), pkUnit->GetLocation(), true,
        static_cast<PlayerTypes>(-1), static_cast<CityTransferTypes>(-1));

    auto *pkMap = Context::Globals::GetMap();
    const int iPlotIndex = pkMap->GetPlot(pkUnit->GetLocation())->GetIndex();
    auto aRivers = Map::River::Manager::Get().GetRiverTypes(iPlotIndex);
    for (const auto &eRiver : aRivers)
        Map::River::Manager::Edit().DamageAllStructures(eRiver);
}

// Linux XP2 RVA 0x2dc9dc0
bool SpyBreachDam::HasDamToBreach(const Unit::Instance *pkUnit,
        const City::Instance *pkCity) const {
    const auto &kOperations = Definitions::GetUnitOperationDefinitions();
    const auto *rOperationDef = kOperations.Find(GetHash());
    if (!rOperationDef) return false;

    const auto pDistrict = rOperationDef->GetTargetDistrictReference();
    const auto *pkDistrict = pkCity->GetDistricts().GetDistrict(
        static_cast<DistrictTypes>(pDistrict->GetCollectionIndex()), true);
    if (!pkDistrict) return false;
    if (Rules::Espionage::Get().IsRequiredDistrictContaminated(pkCity,
            static_cast<DistrictTypes>(pDistrict->GetCollectionIndex()))) return false;
    if (pkCity->GetDistricts().IsPillaged(
            static_cast<DistrictTypes>(pDistrict->GetCollectionIndex()), pkDistrict->GetLocation()))
        return false;
    return pkCity->GetDistricts().IsComplete(
        static_cast<DistrictTypes>(pDistrict->GetCollectionIndex()), pkDistrict->GetLocation());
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

} // namespace GameCore::Unit::Operations::XP2
