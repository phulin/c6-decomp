#include "GameCore/Unit/Operations/XP1/SpyFomentUnrest.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/CulturalIdentity.hpp"
#include "GameCore/City/Instance.inl"
#include "GameCore/Definitions/GetUnitDefinitions.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Rules/Espionage/Functions.hpp"
#include "GameCore/Rules/Espionage/Instance.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/Unit/Instance.inl"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/ProcessingData.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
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
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "FixedPointT.inl"
#include "GameCore/Message/Signal.inl"
#include "Platform/Memory.hpp"
#include "au/GameCore/Unit/Operations/XP1/SpyFomentUnrest.cpp.h"

namespace GameCore::Unit::Operations::XP1 {

// Linux XP2 RVA 0x2dbcea0
void SpyFomentUnrest::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dbced0
SpyFomentUnrest * SpyFomentUnrest::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP1/UnitOperations/XP1_Unit_Operations_SpyFomentUnrest.cpp",
        36, 51, 0) SpyFomentUnrest();
}

// Linux XP2 RVA 0x2dbcf40
UnitOperationTypes SpyFomentUnrest::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dbcf70
SpyFomentUnrest::SpyFomentUnrest() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2dbcfa0
bool SpyFomentUnrest::CanStart(const Unit::Instance *pkUnit, const Operation &, const Map::Plot::Instance *pkPlot, bool, ResultsType *) const {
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

    return !Rules::Espionage::Get().DoesPlayerHaveMissionUnderwayAt(pkUnit->GetOwner(), GetOperationType(), pkPlot->GetLocation());
}

// Linux XP2 RVA 0x2dbd0f0
void SpyFomentUnrest::Start(Unit::Instance *pkUnit, const Node &kNode, StartData &kCallerData) {
    const auto operation = static_cast<UnitOperationTypes>(GetHash());
    const int turns = Rules::Espionage::Get().GetTimeToComplete(operation, pkUnit);
    pkUnit->EditEspionage().SetOperation(operation);
    pkUnit->EditEspionage().SetOperationEndTurn(Context::Globals::GetGame()->GetCurrentGameTurn() + turns);
    auto &diplomacy = Context::Globals::EditPlayer(pkUnit->GetOwner()).EditDiplomacy();
    diplomacy.RecheckVisibilityOn(pkUnit->GetPlot()->GetOwner());
    kCallerData.bAction = true;
    Reporting::Event::Send(Reporting::Event::Type(0x3d4006f2u, GetHash()), pkUnit->GetComponentID(), 0);
}

// Linux XP2 RVA 0x2dbd1e0
bool SpyFomentUnrest::Update(Unit::Instance * pkUnit, const Node & kNode, ProcessingData & kCallerData) {
    pkUnit->FinishMoves();
    kCallerData.bDone = false;
    return false;
}

// Linux XP2 RVA 0x2dbd200
bool SpyFomentUnrest::CheckComplete(Unit::Instance * pkUnit, const Node & kNode, ProcessingData & kCallerData) {
    kCallerData.bDone = false;
    return true;
}

// Linux XP2 RVA 0x2dbd210
bool SpyFomentUnrest::TurnStartCheck(Unit::Instance *pkUnit) {
    City::CManager::GetCity(pkUnit->GetPlot()->GetCityAttributes().GetOwningCity());
    if (pkUnit->GetEspionage().GetOperationEndTurn() > Context::Globals::GetGame()->GetCurrentGameTurn()) return false;
    ResolveOperation(pkUnit);
    return true;
}

// Linux XP2 RVA 0x2dbd290
int SpyFomentUnrest::GetTimeToComplete(Unit::Instance * pkUnit) const {
    const auto type = static_cast<UnitOperationTypes>(GetHash());
    return Rules::Espionage::Get().GetTimeToComplete(type, pkUnit);
}

// Linux XP2 RVA 0x2dbd410
void SpyFomentUnrest::ResolveOperation(Unit::Instance *pkUnit) {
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
        ResolveFomentUnrest(pkUnit, city);
        Context::Globals::GetGame()->GetSignals().OnSpyFomentUnrest.Dispatch(pkUnit->GetOwner(), city, false);
        Rules::Espionage::Get().JumpToCityCenter(pkUnit, UnitOperationTypes::NO_OPERATION);
        Rules::Espionage::Get().LevelUpSpy(pkUnit);
        Rules::Espionage::Get().ResetSpyData(pkUnit);
        Manager::Edit().SetActivityType(pkUnit, UnitActivityTypes::ACTIVITY_AWAKE);

        Localization::String summary;
        {
            const Localization::String text = Localization::Lookup("LOC_NOTIFICATION_SPY_FOMENT_UNREST_SUMMARY");
            summary = text;
        }
        summary << pkUnit->GetName();
        summary << city->GetName();
        Localization::String message;
        {
            const Localization::String text = Localization::Lookup("LOC_NOTIFICATION_SPY_FOMENT_UNREST_MESSAGE");
            message = text;
        }
        Reporting::Notification::Send(pkUnit->GetOwner(), Reporting::Notification::Type(0x898b452au), pkUnit->GetComponentID(), message, summary);

        {
            const Localization::String text = Localization::Lookup("LOC_NOTIFICATION_SPY_ENEMY_FOMENT_UNREST_SUMMARY");
            summary = text;
        }
        summary << city->GetName();
        {
            const Localization::String text = Localization::Lookup("LOC_NOTIFICATION_SPY_ENEMY_FOMENT_UNREST_MESSAGE");
            message = text;
        }
        Reporting::Notification::Send(city->GetOwner(), Reporting::Notification::Type(0xf93b5168u), pkUnit->GetLocation(), message, summary);
        break;
    }
    case Rules::EspionageResultTypes::ESPIONAGE_SUCCESS_MUST_ESCAPE: {
        ResolveFomentUnrest(pkUnit, city);
        Context::Globals::GetGame()->GetSignals().OnSpyFomentUnrest.Dispatch(pkUnit->GetOwner(), city, true);
        Rules::Espionage::Get().LevelUpSpy(pkUnit);

        Localization::String summary;
        {
            const Localization::String text = Localization::Lookup("LOC_NOTIFICATION_SPY_FOMENT_UNREST_SUMMARY");
            summary = text;
        }
        summary << pkUnit->GetName();
        summary << city->GetName();
        Localization::String message;
        {
            const Localization::String text = Localization::Lookup("LOC_NOTIFICATION_SPY_FOMENT_UNREST_MESSAGE");
            message = text;
        }
        Reporting::Notification::Send(pkUnit->GetOwner(), Reporting::Notification::Type(0x898b452au), pkUnit->GetComponentID(), message, summary);

        {
            const Localization::String text = Localization::Lookup("LOC_NOTIFICATION_SPY_ENEMY_FOMENT_UNREST_SUMMARY");
            summary = text;
        }
        summary << city->GetName();
        {
            const Localization::String text = Localization::Lookup("LOC_NOTIFICATION_SPY_ENEMY_FOMENT_UNREST_MESSAGE");
            message = text;
        }
        Reporting::Notification::Send(city->GetOwner(), Reporting::Notification::Type(0xf93b5168u), pkUnit->GetLocation(), message, summary);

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
    playerEspionage.AddSpyMission(nameIndex, operation, city->GetOwner(), plotIndex, city->GetID(), result, level, -1);
}

// Linux XP2 RVA 0x2dbdca0
void SpyFomentUnrest::ResolveFomentUnrest(Unit::Instance *pkUnit, City::Instance *pkCity) {
    if (!pkCity) return;

    const int baseLoyaltyChange = Context::Globals::GetParameters()->ESPIONAGE_FOMENT_UNREST_BASE_LOYALTY_CHANGE();
    const int levelLoyaltyChange = Context::Globals::GetParameters()->ESPIONAGE_FOMENT_UNREST_LEVEL_LOYALTY_CHANGE();
    const int loyaltyChange = baseLoyaltyChange + pkUnit->GetExperience().GetLevel() * levelLoyaltyChange;
    const FixedPoint loyalty(loyaltyChange);

    const int baseIdentityChange = Context::Globals::GetParameters()->ESPIONAGE_FOMENT_UNREST_BASE_IDENTITY_CHANGE();
    const int levelIdentityChange = Context::Globals::GetParameters()->ESPIONAGE_FOMENT_UNREST_LEVEL_IDENTITY_CHANGE();
    const int identityChange = baseIdentityChange + pkUnit->GetExperience().GetLevel() * levelIdentityChange;
    const FixedPoint identity(identityChange);

    pkCity->EditCulturalIdentity().ChangeLoyalty(loyalty);
    pkCity->EditCulturalIdentity().ChangeAccumulatedIdentity(pkUnit->GetOwner(), identity);
}

// Linux XP2 RVA 0x2dbddb0
bool SpyFomentUnrest::Deactivate(Unit::Instance * pkUnit, const Node & kNode) {
    if (!pkUnit->GetEspionage().IsEscapingSpy()) {
        Rules::Espionage::Get().JumpToCityCenter(pkUnit, UnitOperationTypes::NO_OPERATION);
        Manager::Edit().SetActivityType(pkUnit, UnitActivityTypes::ACTIVITY_AWAKE);
        Rules::Espionage::Get().ResetSpyData(pkUnit);
    }
    return BaseHandler::Deactivate(pkUnit, kNode);
}

// Linux XP2 RVA 0x2dbd2c0
Localization::String SpyFomentUnrest::GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const {
    const Localization::String text = Localization::Lookup("LOC_ESPIONAGE_FOMENT_UNREST_REWARD");
    return Rules::Espionage::Get().BuildOperationConfirmationText(static_cast<GameCore::UnitOperationTypes>(GetHash()), pkUnit, text);
}

// Linux XP2 RVA 0x2dbd380
Localization::String SpyFomentUnrest::GetOperationDetailText(
    GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const {
    const int iBase = Context::Globals::GetParameters()->ESPIONAGE_FOMENT_UNREST_BASE_LOYALTY_CHANGE();
    const FixedPoint fLoyalty(iBase + Context::Globals::GetParameters()->ESPIONAGE_FOMENT_UNREST_LEVEL_LOYALTY_CHANGE() *
        pkUnit->GetExperience().GetLevel());
    Localization::String text = Localization::Lookup("LOC_ESPIONAGE_FOMENT_UNREST_ESTIMATE");
    text << fLoyalty.AsInt();
    return text;
}

} // namespace GameCore::Unit::Operations::XP1
