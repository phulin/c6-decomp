#include "Localization/String.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Unit/Operations/SpyListeningPost.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/GetUnitDefinitions.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/NameManager.hpp"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "GameCore/Rules/Espionage/Functions.hpp"
#include "GameCore/Rules/Espionage/Instance.hpp"
#include "GameCore/Rules/EspionageResultTypes.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Instance.inl"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/ProcessingData.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "Localization/Functions.hpp"
#include "Platform/Memory.hpp"
#include "String/BasicT.inl"
#include "au/GameCore/Unit/Operations/SpyListeningPost.cpp.h"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2db1380
void SpyListeningPost::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2db13b0
SpyListeningPost * SpyListeningPost::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SpyListeningPost.cpp",
        33, 51, 0) SpyListeningPost();
}

// Linux XP2 RVA 0x2db1420
UnitOperationTypes SpyListeningPost::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2db1450
SpyListeningPost::SpyListeningPost() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2db1480
bool SpyListeningPost::CanStart(const Unit::Instance * pkUnit, const Operation &,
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
        const auto * pkCity = City::CManager::GetCityAt(pkPlot->GetLocation());
        if (Rules::Espionage::Get().IsCityCenterContaminated(pkCity)) goto cannot_start;
    }

    return bCanStart;

cannot_start:
    bCanStart = false;
    return bCanStart;
}

// Linux XP2 RVA 0x2db1590
void SpyListeningPost::Start(Unit::Instance *pkUnit, const Node &kNode, StartData &kCallerData) {
    const auto operation = static_cast<UnitOperationTypes>(GetHash());
    const int turns = Rules::Espionage::Get().GetTimeToComplete(operation, pkUnit);
    pkUnit->EditEspionage().SetOperation(operation);
    pkUnit->EditEspionage().SetOperationEndTurn(Context::Globals::GetGame()->GetCurrentGameTurn() + turns);
    auto &diplomacy = Context::Globals::EditPlayer(pkUnit->GetOwner()).EditDiplomacy();
    diplomacy.RecheckVisibilityOn(pkUnit->GetPlot()->GetOwner());
    kCallerData.bAction = true;
    Reporting::Event::Send(Reporting::Event::Type(0x3d4006f2u, GetHash()), pkUnit->GetComponentID(), 0);
}

// Linux XP2 RVA 0x2db1680
bool SpyListeningPost::Update(Unit::Instance * pkUnit, const Node & kNode, ProcessingData & kCallerData) {
    pkUnit->FinishMoves();
    kCallerData.bDone = false;
    return false;
}

// Linux XP2 RVA 0x2db16a0
bool SpyListeningPost::CheckComplete(Unit::Instance * pkUnit, const Node & kNode, ProcessingData & kCallerData) {
    kCallerData.bDone = false;
    return true;
}

// Linux XP2 RVA 0x2db16b0
bool SpyListeningPost::TurnStartCheck(Unit::Instance * pkUnit) {
    if (pkUnit->GetEspionage().GetOperationEndTurn() >
        Context::Globals::GetGame()->GetCurrentGameTurn()) return false;
    ResolveOperation(pkUnit);
    return true;
}

// Linux XP2 RVA 0x2db1700
void SpyListeningPost::ResolveOperation(Unit::Instance * pkUnit) {
    if (auto * pkCity = City::CManager::EditCity(
            pkUnit->GetPlot()->GetCityAttributes().GetOwningCity())) {
        const int plotIndex = pkCity->GetPlot()->GetIndex();
        Localization::String summary;
        summary = static_cast<const Localization::String &>(
            Localization::Lookup("LOC_NOTIFICATION_SPY_LISTENING_POST_SUMMARY"));
        summary << pkUnit->GetName();
        summary << pkCity->GetName();
        Localization::String message;
        message = static_cast<const Localization::String &>(
            Localization::Lookup("LOC_NOTIFICATION_SPY_LISTENING_POST_MESSAGE"));
        Reporting::Notification::Send(pkUnit->GetOwner(),
            Reporting::Notification::Type(0xb391ca56u), pkUnit->GetComponentID(), message, summary);

        pkUnit->EditEspionage().SetOperation(UnitOperationTypes::NO_OPERATION);
        pkUnit->EditEspionage().SetOperationEndTurn(0);
        Manager::Edit().GetQueue(pkUnit).PopFront();
        Rules::Espionage::Get().ResetSpyData(pkUnit);
        Manager::Edit().SetActivityType(pkUnit, UnitActivityTypes::ACTIVITY_AWAKE);
        Context::Globals::EditPlayer(pkUnit->GetOwner()).EditDiplomacy().RecheckVisibilityOn(
            pkUnit->GetPlot()->GetOwner());

        const auto operation = static_cast<UnitOperationTypes>(GetHash());
        const int nameIndex = Context::Globals::GetPlayer(pkUnit->GetOwner()).GetNameManager().
            GetIndexFromCitizenName(pkUnit->GetName());
        const int level = pkUnit->GetExperience().GetLevel();
        Context::Globals::EditPlayer(pkUnit->GetOwner()).EditEspionage().AddSpyMission(
            nameIndex, operation, pkCity->GetOwner(), plotIndex, pkCity->GetID(),
            Rules::EspionageResultTypes::ESPIONAGE_SUCCESS_UNDETECTED, level, -1);
    } else {
        Manager::Edit().SetActivityType(pkUnit, UnitActivityTypes::ACTIVITY_AWAKE);
        pkUnit->EditEspionage().SetOperation(UnitOperationTypes::NO_OPERATION);
        pkUnit->EditEspionage().SetOperationEndTurn(0);
    }
}

// Linux XP2 RVA 0x2db1a60
int SpyListeningPost::GetTimeToComplete(Unit::Instance * pkUnit) const {
    const auto type = static_cast<UnitOperationTypes>(GetHash());
    return Rules::Espionage::Get().GetTimeToComplete(type, pkUnit);
}

// Linux XP2 RVA 0x2db1b10
bool SpyListeningPost::Deactivate(Unit::Instance * pkUnit, const Node & kNode) {
    Rules::Espionage::Get().JumpToCityCenter(pkUnit, UnitOperationTypes::NO_OPERATION);
    Manager::Edit().SetActivityType(pkUnit, UnitActivityTypes::ACTIVITY_AWAKE);
    Rules::Espionage::Get().ResetSpyData(pkUnit);
    Manager::Edit().GetQueue(pkUnit).PopFront();
    if (pkUnit->GetPlot()) {
        const auto owner = pkUnit->GetPlot()->GetOwner();
        if (Player::Manager::GetInstance().IsValid(pkUnit->GetOwner()) &&
            Player::Manager::GetInstance().IsValid(owner)) {
            auto &player = Player::Manager::EditInstance().GetPlayer(pkUnit->GetOwner());
            player.EditDiplomacy().RecheckVisibilityOn(owner);
        }
    }
    return BaseHandler::Deactivate(pkUnit, kNode);
}

// Linux XP2 RVA 0x2db1a90
Localization::String SpyListeningPost::GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const {
    const auto eOperation = static_cast<GameCore::UnitOperationTypes>(GetHash());
    const int iTurns = Rules::Espionage::Get().GetTimeToComplete(eOperation, pkUnit);
    Localization::String text = Localization::Lookup("LOC_ESPIONAGE_LISTENING_POST");
    text << iTurns;
    return text;
}

// Linux XP2 RVA 0x2db1af0
Localization::String SpyListeningPost::GetOperationDetailText(
    GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const {
    return Localization::String("");
}

} // namespace GameCore::Unit::Operations
