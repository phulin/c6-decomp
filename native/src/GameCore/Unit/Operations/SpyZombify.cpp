#include "GameCore/Rules/Espionage/Functions.hpp"
#include "GameCore/Rules/Espionage/Instance.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/SpyZombify.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/Operation.hpp"
#include "GameCore/Unit/Operations/ProcessingData.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "GameCore/Unit/Operations/Types/TypeHash.hpp"
#include "Localization/String.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/UnitOperation.hpp"
#include "GameCore/Definitions/GetUnitOperationDefinitions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2db63b0
void SpyZombify::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2db63e0
SpyZombify * SpyZombify::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SpyZombify.cpp",
        39, 51, 0) SpyZombify();
}

// Linux XP2 RVA 0x2db6450
UnitOperationTypes SpyZombify::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2db6480
SpyZombify::SpyZombify() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2db66c0
void SpyZombify::Start(Unit::Instance *pkUnit, const Node &kNode, StartData &kCallerData) {
    const auto &definitions = Definitions::GetUnitOperationDefinitions();
    const auto operation = static_cast<UnitOperationTypes>(GetHash());
    const auto *definition = definitions.Find(GetHash());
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

// Linux XP2 RVA 0x2db6800
bool SpyZombify::Update(Unit::Instance * pkUnit, const Node & kNode, ProcessingData & kCallerData) {
    pkUnit->FinishMoves();
    kCallerData.bDone = false;
    return false;
}

// Linux XP2 RVA 0x2db6820
bool SpyZombify::CheckComplete(Unit::Instance * pkUnit, const Node & kNode, ProcessingData & kCallerData) {
    kCallerData.bDone = false;
    return true;
}

// Linux XP2 RVA 0x2db6910
int SpyZombify::GetTimeToComplete(Unit::Instance * pkUnit) const {
    const auto type = static_cast<UnitOperationTypes>(GetHash());
    return Rules::Espionage::Get().GetTimeToComplete(type, pkUnit);
}

// Linux XP2 RVA 0x2db7620
bool SpyZombify::Deactivate(Unit::Instance * pkUnit, const Node & kNode) {
    if (!pkUnit->GetEspionage().IsEscapingSpy()) {
        Rules::Espionage::Get().JumpToCityCenter(pkUnit, UnitOperationTypes::NO_OPERATION);
        Manager::Edit().SetActivityType(pkUnit, UnitActivityTypes::ACTIVITY_AWAKE);
        Rules::Espionage::Get().ResetSpyData(pkUnit);
    }
    return BaseHandler::Deactivate(pkUnit, kNode);
}

} // namespace GameCore::Unit::Operations
