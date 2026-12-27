#include "GameCore/Unit/Operations/XP1/SpyNeutralizeGovernor.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/IInstance.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definitions/GetUnitDefinitions.hpp"
#include "GameCore/Rules/Espionage/Functions.hpp"
#include "GameCore/Rules/Espionage/Instance.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Instance.inl"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/ProcessingData.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Governor/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Diplomacy.inl"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/NameManager.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "GameCore/Message/Signal.inl"
#include "String/BasicT.inl"
#include "FixedPointT.inl"
#include "Platform/Memory.hpp"
#include "au/GameCore/Unit/Operations/XP1/SpyNeutralizeGovernor.cpp.h"

// The ASCII pointer conversion is visible before the governor name is read.
// (conversion instantiation removed)

namespace GameCore::Unit::Operations::XP1 {

// Linux XP2 RVA 0x2dbe8d0
void SpyNeutralizeGovernor::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dbe900
SpyNeutralizeGovernor * SpyNeutralizeGovernor::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP1/UnitOperations/XP1_Unit_Operations_SpyNeutralizeGovernor.cpp",
        40, 51, 0) SpyNeutralizeGovernor();
}

// Linux XP2 RVA 0x2dbe970
UnitOperationTypes SpyNeutralizeGovernor::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dbe9a0
SpyNeutralizeGovernor::SpyNeutralizeGovernor() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2dbe9d0
bool SpyNeutralizeGovernor::CanStart(const Unit::Instance *pkUnit, const Operation &, const Map::Plot::Instance *pkPlot, bool, ResultsType *) const {
    if (!pkUnit) return false;

    const auto *unitDefinition = Definitions::GetUnitDefinitions().At(static_cast<uint>(pkUnit->GetType()));
    if (unitDefinition && !unitDefinition->IsSpy()) return false;
    if (!pkUnit->GetLocation().IsValid()) return false;
    if (!pkPlot->GetLocation().IsValid()) return false;
    if (pkPlot->GetOwner() == pkUnit->GetOwner()) return false;
    if (!pkPlot->IsCity()) return false;
    if (Context::Globals::GetPlayer(pkPlot->GetOwner()).GetDiplomacy().HasAllied(pkUnit->GetOwner())) return false;
    if (pkUnit->GetEspionage().GetOperation() != UnitOperationTypes::NO_OPERATION) return false;
    if (Context::Globals::GetPlayer(pkPlot->GetOwner()).GetLevel() == CivilizationLevelTypes::CIVILIZATION_LEVEL_CITY_STATE) return false;

    const auto *city = City::CManager::GetCity(pkPlot->GetCityAttributes().GetOwningCity());
    if (!GetEnemyGovernor(city) || Rules::Espionage::Get().IsCityCenterContaminated(city)) return false;
    return !Rules::Espionage::Get().DoesPlayerHaveMissionUnderwayAt(pkUnit->GetOwner(), GetOperationType(), pkPlot->GetLocation());
}

// Linux XP2 RVA 0x2dbeb80
void SpyNeutralizeGovernor::Start(Unit::Instance *pkUnit, const Node &kNode, StartData &kCallerData) {
    const auto operation = static_cast<UnitOperationTypes>(GetHash());
    const int turns = Rules::Espionage::Get().GetTimeToComplete(operation, pkUnit);
    pkUnit->EditEspionage().SetOperation(operation);
    pkUnit->EditEspionage().SetOperationEndTurn(Context::Globals::GetGame()->GetCurrentGameTurn() + turns);
    auto &diplomacy = Context::Globals::EditPlayer(pkUnit->GetOwner()).EditDiplomacy();
    diplomacy.RecheckVisibilityOn(pkUnit->GetPlot()->GetOwner());
    kCallerData.bAction = true;
    Reporting::Event::Send(Reporting::Event::Type(0x3d4006f2u, GetHash()), pkUnit->GetComponentID(), 0);
}

// Linux XP2 RVA 0x2dbec70
bool SpyNeutralizeGovernor::Update(Unit::Instance * pkUnit, const Node & kNode, ProcessingData & kCallerData) {
    pkUnit->FinishMoves();
    kCallerData.bDone = false;
    return false;
}

// Linux XP2 RVA 0x2dbec90
bool SpyNeutralizeGovernor::CheckComplete(Unit::Instance * pkUnit, const Node & kNode, ProcessingData & kCallerData) {
    kCallerData.bDone = false;
    return true;
}

// Linux XP2 RVA 0x2dbeca0
bool SpyNeutralizeGovernor::TurnStartCheck(Unit::Instance *pkUnit) {
    const auto *city = City::CManager::GetCity(pkUnit->GetPlot()->GetCityAttributes().GetOwningCity());
    if (GetEnemyGovernor(city) == nullptr) {
        const auto operation = static_cast<UnitOperationTypes>(GetHash());
        Rules::Espionage::Get().AbortMission(operation, pkUnit);
        return true;
    }
    if (pkUnit->GetEspionage().GetOperationEndTurn() > Context::Globals::GetGame()->GetCurrentGameTurn()) return false;
    ResolveOperation(pkUnit);
    return true;
}

// Linux XP2 RVA 0x2dbed50
int SpyNeutralizeGovernor::GetTimeToComplete(Unit::Instance * pkUnit) const {
    const auto type = static_cast<UnitOperationTypes>(GetHash());
    return Rules::Espionage::Get().GetTimeToComplete(type, pkUnit);
}

// Linux XP2 RVA 0x2dbee90
void SpyNeutralizeGovernor::ResolveOperation(Unit::Instance *pkUnit) {
    const auto operation = static_cast<UnitOperationTypes>(GetHash());
    auto *counterSpy = Rules::Espionage::Get().GetCounterSpy(pkUnit->GetLocation());
    auto *city = City::CManager::EditCity(pkUnit->GetPlot()->GetCityAttributes().GetOwningCity());
    const int duration = GetNeutralizationDuration(pkUnit);
    const int plotIndex = pkUnit->GetPlot()->GetIndex();

    if (!city) {
        Manager::Edit().SetActivityType(pkUnit, UnitActivityTypes::ACTIVITY_AWAKE);
        pkUnit->EditEspionage().SetOperation(UnitOperationTypes::NO_OPERATION);
        pkUnit->EditEspionage().SetOperationEndTurn(0);
        return;
    }

    const auto result = Rules::Espionage::Get().GetEspionageResult(operation, pkUnit, counterSpy);
    switch (result) {
    case Rules::EspionageResultTypes::ESPIONAGE_SUCCESS_UNDETECTED: {
        const auto *governor = NeutralizeGovernor(city, pkUnit, duration);
        Context::Globals::GetGame()->GetSignals().OnSpyNeutralizeGovernor.Dispatch(pkUnit->GetOwner(), city, false);
        Rules::Espionage::Get().JumpToCityCenter(pkUnit, UnitOperationTypes::NO_OPERATION);
        Rules::Espionage::Get().LevelUpSpy(pkUnit);
        Rules::Espionage::Get().ResetSpyData(pkUnit);
        Manager::Edit().SetActivityType(pkUnit, UnitActivityTypes::ACTIVITY_AWAKE);

        Localization::String summary;
        summary = Localization::Lookup("LOC_NOTIFICATION_SPY_NEUTRALIZE_GOVERNOR_SUMMARY");
        summary << pkUnit->GetName();
        summary << city->GetName();
        summary << duration;
        Localization::String message;
        message = Localization::Lookup("LOC_NOTIFICATION_SPY_NEUTRALIZE_GOVERNOR_MESSAGE");
        Reporting::Notification::Send(pkUnit->GetOwner(), Reporting::Notification::Type(0x7f306589u), pkUnit->GetComponentID(), message, summary);

        summary = Localization::Lookup("LOC_NOTIFICATION_SPY_ENEMY_NEUTRALIZE_GOVERNOR_SUMMARY");
        summary << governor->GetName().c_str();
        summary << city->GetName();
        summary << duration;
        message = Localization::Lookup("LOC_NOTIFICATION_SPY_ENEMY_NEUTRALIZE_GOVERNOR_MESSAGE");
        Reporting::Notification::Send(city->GetOwner(), Reporting::Notification::Type(0xe143d966u), pkUnit->GetLocation(), message, summary);
        break;
    }
    case Rules::EspionageResultTypes::ESPIONAGE_SUCCESS_MUST_ESCAPE: {
        const auto *governor = NeutralizeGovernor(city, pkUnit, duration);
        Context::Globals::GetGame()->GetSignals().OnSpyNeutralizeGovernor.Dispatch(pkUnit->GetOwner(), city, true);
        Rules::Espionage::Get().LevelUpSpy(pkUnit);

        Localization::String summary;
        summary = Localization::Lookup("LOC_NOTIFICATION_SPY_NEUTRALIZE_GOVERNOR_SUMMARY");
        summary << pkUnit->GetName();
        summary << city->GetName();
        summary << duration;
        Localization::String message;
        message = Localization::Lookup("LOC_NOTIFICATION_SPY_NEUTRALIZE_GOVERNOR_MESSAGE");
        Reporting::Notification::Send(pkUnit->GetOwner(), Reporting::Notification::Type(0x7f306589u), pkUnit->GetComponentID(), message, summary);

        summary = Localization::Lookup("LOC_NOTIFICATION_SPY_ENEMY_NEUTRALIZE_GOVERNOR_SUMMARY");
        summary << governor->GetName().c_str();
        summary << city->GetName();
        summary << duration;
        message = Localization::Lookup("LOC_NOTIFICATION_SPY_ENEMY_NEUTRALIZE_GOVERNOR_MESSAGE");
        Reporting::Notification::Send(city->GetOwner(), Reporting::Notification::Type(0xe143d966u), pkUnit->GetLocation(), message, summary);

        pkUnit->EditEspionage().SetIsEscaping(true);
        Manager::Edit().SetActivityType(pkUnit, UnitActivityTypes::ACTIVITY_SLEEP);
        Context::Globals::EditPlayer(pkUnit->GetOwner()).EditEspionage().CheckNotifications();
        break;
    }
    case Rules::EspionageResultTypes::ESPIONAGE_FAIL_UNDETECTED:
        Rules::Espionage::Get().ResetFailedSpy(operation, pkUnit);
        break;
    case Rules::EspionageResultTypes::ESPIONAGE_FAIL_MUST_ESCAPE:
        pkUnit->EditEspionage().SetIsEscaping(true);
        Manager::Edit().SetActivityType(pkUnit, UnitActivityTypes::ACTIVITY_SLEEP);
        Context::Globals::EditPlayer(pkUnit->GetOwner()).EditEspionage().CheckNotifications();
        break;
    case Rules::EspionageResultTypes::ESPIONAGE_CAPTURED:
        Rules::Espionage::Get().AwardCounterYield(pkUnit, city->GetOwner());
        Rules::Espionage::Get().CaptureSpy(operation, pkUnit, counterSpy);
        if (counterSpy) Rules::Espionage::Get().RewardCounterSpy(operation, result, counterSpy);
        break;
    case Rules::EspionageResultTypes::ESPIONAGE_KILLED:
        Rules::Espionage::Get().AwardCounterYield(pkUnit, city->GetOwner());
        Rules::Espionage::Get().KillSpy(operation, pkUnit, counterSpy);
        if (counterSpy) Rules::Espionage::Get().RewardCounterSpy(operation, result, counterSpy);
        break;
    default:
        break;
    }

    if (!pkUnit->GetEspionage().IsEscapingSpy()) {
        pkUnit->EditEspionage().SetOperation(UnitOperationTypes::NO_OPERATION);
    }
    pkUnit->EditEspionage().SetOperationEndTurn(0);

    const int nameIndex = Context::Globals::GetPlayer(pkUnit->GetOwner()).GetNameManager().
        GetIndexFromCitizenName(pkUnit->GetName());
    const int level = pkUnit->GetExperience().GetLevel() + pkUnit->GetExperience().CanPromote();
    Context::Globals::EditPlayer(pkUnit->GetOwner()).EditEspionage().AddSpyMission(
        nameIndex, operation, city->GetOwner(), plotIndex, city->GetID(), result, level, -1);
}

// Linux XP2 RVA 0x2dbf830
const Governor::Instance *SpyNeutralizeGovernor::NeutralizeGovernor(const City::Instance *pkCity, const Unit::Instance *, int iDuration) {
    if (!pkCity) return nullptr;
    auto &governors = Player::Governors::Edit(pkCity->GetOwner());
    const auto *governor = governors.GetAssignedGovernor(pkCity);
    if (governor) {
        const auto type = governor->GetType();
        if (iDuration > 0 && type != GovernorTypes::NO_GOVERNOR) {
            if (auto *editable = governors.EditGovernor(type)) {
                governors.UnassignGovernor(editable, false, true);
                editable->ChangeNeutralizedTurns(iDuration);
            }
        }
    }
    return governor;
}

// Linux XP2 RVA 0x2dbf8c0
const Governor::Instance *SpyNeutralizeGovernor::GetEnemyGovernor(const City::Instance *pkCity) const {
    if (!pkCity) return nullptr;
    return Player::Governors::Edit(pkCity->GetOwner()).GetAssignedGovernor(pkCity);
}

// Linux XP2 RVA 0x2dbf8f0
int SpyNeutralizeGovernor::GetNeutralizationDuration(const Unit::Instance *pkUnit) const {
    const int baseTurns = Context::Globals::GetParameters()->ESPIONAGE_NEUTRALIZE_GOVERNOR_BASE_TURNS();
    const int level = pkUnit->GetExperience().GetLevel();
    return Rules::Economic::Get().AdjustForGameSpeed(baseTurns + level);
}

// Linux XP2 RVA 0x2dbf940
bool SpyNeutralizeGovernor::Deactivate(Unit::Instance * pkUnit, const Node & kNode) {
    if (!pkUnit->GetEspionage().IsEscapingSpy()) {
        Rules::Espionage::Get().JumpToCityCenter(pkUnit, UnitOperationTypes::NO_OPERATION);
        Manager::Edit().SetActivityType(pkUnit, UnitActivityTypes::ACTIVITY_AWAKE);
        Rules::Espionage::Get().ResetSpyData(pkUnit);
    }
    return BaseHandler::Deactivate(pkUnit, kNode);
}

// Linux XP2 RVA 0x2dbed80
Localization::String SpyNeutralizeGovernor::GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const {
    const Localization::String text = Localization::Lookup("LOC_ESPIONAGE_NEUTRALIZE_GOVERNOR_REWARD");
    return Rules::Espionage::Get().BuildOperationConfirmationText(static_cast<GameCore::UnitOperationTypes>(GetHash()), pkUnit, text);
}

// Linux XP2 RVA 0x2dbee40
Localization::String SpyNeutralizeGovernor::GetOperationDetailText(
    GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const {
    const int iTurns = GetNeutralizationDuration(pkUnit);
    Localization::String text = Localization::Lookup("LOC_ESPIONAGE_NEUTRALIZE_GOVERNOR_ESTIMATE");
    text << iTurns;
    return text;
}

} // namespace GameCore::Unit::Operations::XP1
