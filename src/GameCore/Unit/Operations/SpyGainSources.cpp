#include "GameCore/Definitions/Functions.hpp"
#include "Localization/String.hpp"
#include "GameCore/Unit/Espionage.inl"
#include "GameCore/Unit/Operations/SpyGainSources.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitOperation.hpp"
#include "GameCore/Definitions/GetUnitDefinitions.hpp"
#include "GameCore/Definitions/GetUnitOperationDefinitions.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Rules/Espionage/Functions.hpp"
#include "GameCore/Rules/Espionage/Instance.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Unit/Operations/Operation.hpp"
#include "GameCore/Unit/Instance.inl"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/ProcessingData.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "Localization/Functions.hpp"
#include "Platform/Memory.hpp"
#include "String/BasicT.inl"
#include "au/GameCore/Unit/Operations/SpyGainSources.cpp.h"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2daf710
void SpyGainSources::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2daf740
SpyGainSources * SpyGainSources::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SpyGainSources.cpp",
        32, 51, 0) SpyGainSources();
}

// Linux XP2 RVA 0x2daf7b0
UnitOperationTypes SpyGainSources::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2daf7e0
SpyGainSources::SpyGainSources() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2daf810
bool SpyGainSources::CanStart(const Unit::Instance * pkUnit, const Operation &,
        const Map::Plot::Instance * pkPlot, bool, ResultsType *) const {
    bool bCanStart = true;
    if (pkUnit) {
        const auto * pkUnitDefinition = Definitions::GetUnitDefinitions().At(
            static_cast<uint>(pkUnit->GetType()));
        if (pkUnitDefinition && !pkUnitDefinition->IsSpy()) goto cannot_start;
        if (!pkUnit->GetLocation().IsValid()) goto cannot_start;
        if (!pkPlot->GetLocation().IsValid()) goto cannot_start;
        if (!pkPlot->IsCity()) goto cannot_start;
        if (pkPlot->GetOwner() == pkUnit->GetOwner()) goto cannot_start;
        if (Context::Globals::GetPlayer(pkPlot->GetOwner()).GetDiplomacy().HasAllied(
                pkUnit->GetOwner())) goto cannot_start;
        auto * pkCity = City::CManager::EditCity(pkPlot->GetCityAttributes().GetOwningCity());
        if (Context::Globals::GetPlayer(pkUnit->GetOwner()).GetEspionage().GetSourceTurnsRemaining(
                pkCity) > 0) goto cannot_start;
        if (Rules::Espionage::Get().IsCityCenterContaminated(pkCity)) goto cannot_start;
    }
    return bCanStart;

cannot_start:
    bCanStart = false;
    return bCanStart;
}

// Linux XP2 RVA 0x2daf960
void SpyGainSources::Start(Unit::Instance *pkUnit, const Node &kNode, StartData &kCallerData) {
    const auto operation = static_cast<UnitOperationTypes>(GetHash());
    const int turns = Rules::Espionage::Get().GetTimeToComplete(operation, pkUnit);
    pkUnit->EditEspionage().SetOperation(operation);
    pkUnit->EditEspionage().SetOperationEndTurn(Context::Globals::GetGame()->GetCurrentGameTurn() + turns);
    auto &diplomacy = Context::Globals::EditPlayer(pkUnit->GetOwner()).EditDiplomacy();
    diplomacy.RecheckVisibilityOn(pkUnit->GetPlot()->GetOwner());
    kCallerData.bAction = true;
    Reporting::Event::Send(Reporting::Event::Type(0x3d4006f2u, GetHash()), pkUnit->GetComponentID(), 0);
}

// Linux XP2 RVA 0x2dafa50
bool SpyGainSources::Update(Unit::Instance * pkUnit, const Node & kNode, ProcessingData & kCallerData) {
    pkUnit->FinishMoves();
    kCallerData.bDone = false;
    return false;
}

// Linux XP2 RVA 0x2dafa70
bool SpyGainSources::CheckComplete(Unit::Instance * pkUnit, const Node & kNode, ProcessingData & kCallerData) {
    kCallerData.bDone = false;
    return true;
}

// Linux XP2 RVA 0x2dafa80
bool SpyGainSources::TurnStartCheck(Unit::Instance * pkUnit) {
    if (!pkUnit) return false;

    const auto owningCity = pkUnit->GetPlot()->GetCityAttributes().GetOwningCity();
    const auto * pkCity = City::CManager::GetCity(owningCity);
    if (!pkCity) return false;

    if (Context::Globals::GetPlayer(pkUnit->GetOwner()).GetDiplomacy().HasAllied(pkCity->GetOwner())) {
        const auto operation = static_cast<UnitOperationTypes>(GetHash());
        Rules::Espionage::Get().AbortMission(operation, pkUnit);
    } else if (pkUnit->GetEspionage().GetOperationEndTurn() >
            Context::Globals::GetGame()->GetCurrentGameTurn()) {
        return false;
    } else {
        ResolveOperation(pkUnit);
    }
    return true;
}

// Linux XP2 RVA 0x2dafb60
int SpyGainSources::GetTimeToComplete(Unit::Instance * pkUnit) const {
    const auto type = static_cast<UnitOperationTypes>(GetHash());
    return Rules::Espionage::Get().GetTimeToComplete(type, pkUnit);
}

// Linux XP2 RVA 0x2dafd50
void SpyGainSources::ResolveOperation(Unit::Instance * pkUnit) {
    auto * pkCity = City::CManager::EditCity(
        pkUnit->GetPlot()->GetCityAttributes().GetOwningCity());
    const auto * pkDefinition = Definitions::GetUnitOperationDefinitions().Find(GetHash());
    Manager::Edit().SetActivityType(pkUnit, UnitActivityTypes::ACTIVITY_AWAKE);

    if (pkCity && pkDefinition) {
        const int bonus = Context::Globals::GetParameters()->ESPIONAGE_BONUS_GAIN_SOURCES();
        const int turns = pkDefinition->GetTurns();
        const int multiplier = Context::Globals::GetParameters()->ESPIONAGE_GAIN_SOURCES_DURATION_MULTIPLIER();
        const int durationBeforeGameSpeed = turns * multiplier;
        const int duration = Rules::Economic::Get().AdjustForGameSpeed(durationBeforeGameSpeed);
        Context::Globals::EditPlayer(pkUnit->GetOwner()).EditEspionage().AddCityWithSources(
            pkCity->GetComponentID());

        Localization::String summary;
        summary = static_cast<const Localization::String &>(
            Localization::Lookup("LOC_NOTIFICATION_SPY_CITY_SOURCES_GAINED_SUMMARY"));
        summary << pkUnit->GetName();
        summary << pkCity->GetName();
        summary << bonus;
        summary << duration;

        Localization::String message;
        message = static_cast<const Localization::String &>(
            Localization::Lookup("LOC_NOTIFICATION_SPY_CITY_SOURCES_GAINED_MESSAGE"));
        Reporting::Notification::Send(pkUnit->GetOwner(),
            Reporting::Notification::Type(0xb0314391u), pkUnit->GetLocation(), message, summary);

        pkUnit->EditEspionage().SetOperation(UnitOperationTypes::NO_OPERATION);
        pkUnit->EditEspionage().SetOperationEndTurn(0);
    } else {
        pkUnit->EditEspionage().SetOperation(UnitOperationTypes::NO_OPERATION);
        pkUnit->EditEspionage().SetOperationEndTurn(0);
    }
}

// Linux XP2 RVA 0x2db0020
bool SpyGainSources::Deactivate(Unit::Instance * pkUnit, const Node & kNode) {
    const auto type = static_cast<UnitOperationTypes>(GetHash());
    Rules::Espionage::Get().JumpToCityCenter(pkUnit, type);
    Manager::Edit().SetActivityType(pkUnit, UnitActivityTypes::ACTIVITY_AWAKE);
    Rules::Espionage::Get().ResetSpyData(pkUnit);
    return BaseHandler::Deactivate(pkUnit, kNode);
}

// Linux XP2 RVA 0x2dafb90
Localization::String SpyGainSources::GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const {
    const GameCore::UnitOperationTypes eOperation = static_cast<GameCore::UnitOperationTypes>(GetHash());
    const int iTurns = Rules::Espionage::Get().GetTimeToComplete(eOperation, pkUnit);
    if (const auto * pkDefinition = Definitions::GetUnitOperationDefinitions().Find(static_cast<uint>(eOperation))) {
        const int iBaseDuration = pkDefinition->GetTurns() * Context::Globals::GetParameters()->ESPIONAGE_GAIN_SOURCES_DURATION_MULTIPLIER();
        const int iDuration = Rules::Economic::Get().AdjustForGameSpeed(iBaseDuration);
        Localization::String text = Localization::Lookup("LOC_ESPIONAGE_GAIN_SOURCES");
        text << iTurns;
        text << iDuration;
        return text;
    }
    return Localization::String();
}

// Linux XP2 RVA 0x2dafc50
Localization::String SpyGainSources::GetOperationDetailText(
    GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const {
    if (const auto * pkDefinition = Definitions::GetUnitOperationDefinitions().Find(GetHash())) {
        const int iBonus = Context::Globals::GetParameters()->ESPIONAGE_BONUS_GAIN_SOURCES();
        const int iBaseDuration = pkDefinition->GetTurns() * Context::Globals::GetParameters()->ESPIONAGE_GAIN_SOURCES_DURATION_MULTIPLIER();
        const int iDuration = Rules::Economic::Get().AdjustForGameSpeed(iBaseDuration);
        Localization::String text;
        text = Localization::Lookup("LOC_SPYMISSIONDETAILS_UNITOPERATION_SPY_GAIN_SOURCES");
        text << iBonus;
        text << iDuration;
        return text;
    }
    return Localization::String();
}

} // namespace GameCore::Unit::Operations
