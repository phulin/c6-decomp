#include "GameCore/Unit/Operations/SpySabotageProduction.hpp"
#include "GameCore/Rules/Espionage/Functions.hpp"
#include "GameCore/Rules/Espionage/Instance.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/ProcessingData.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/UnitOperation.hpp"
#include "GameCore/Definitions/GetUnitOperationDefinitions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Operations {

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

// Linux XP2 RVA 0x2db2550
UnitOperationTypes SpySabotageProduction::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2db2580
SpySabotageProduction::SpySabotageProduction() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2db2800
void SpySabotageProduction::Start(Unit::Instance *pkUnit, const Node &kNode, StartData &kCallerData) {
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
    const Reporting::Event::Type event(0x3d4006f2u, GetHash());
    Reporting::Event::Send(event, pkUnit->GetComponentID(), 0);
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

// Linux XP2 RVA 0x2db2a90
int SpySabotageProduction::GetTimeToComplete(Unit::Instance * pkUnit) const {
    const auto type = static_cast<UnitOperationTypes>(GetHash());
    return Rules::Espionage::Get().GetTimeToComplete(type, pkUnit);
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
