#include "GameCore/Unit/Operations/SpyDisruptRocketry.hpp"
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

// Linux XP2 RVA 0x2dae5e0
void SpyDisruptRocketry::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dae610
SpyDisruptRocketry * SpyDisruptRocketry::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SpyDisruptRocketry.cpp",
        35, 51, 0) SpyDisruptRocketry();
}

// Linux XP2 RVA 0x2dae680
UnitOperationTypes SpyDisruptRocketry::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dae6b0
SpyDisruptRocketry::SpyDisruptRocketry() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2dae930
void SpyDisruptRocketry::Start(Unit::Instance *pkUnit, const Node &kNode, StartData &kCallerData) {
    const auto &definitions = Definitions::GetUnitOperationDefinitions();
    const auto *definition = definitions.Find(GetHash());
    const auto *district = definition->GetTargetDistrictReference();
    const int turns = Rules::Espionage::Get().GetTimeToComplete(static_cast<UnitOperationTypes>(GetHash()), pkUnit);
    pkUnit->EditEspionage().SetOperation(static_cast<UnitOperationTypes>(GetHash()));
    pkUnit->EditEspionage().SetOperationEndTurn(Context::Globals::GetGame()->GetCurrentGameTurn() + turns);
    Rules::Espionage::Get().JumpToDistrict(pkUnit, static_cast<DistrictTypes>(district->GetCollectionIndex()));
    pkUnit->FinishMoves();
    auto &diplomacy = Context::Globals::EditPlayer(pkUnit->GetOwner()).EditDiplomacy();
    diplomacy.RecheckVisibilityOn(pkUnit->GetPlot()->GetOwner());
    kCallerData.bAction = true;
    const Reporting::Event::Type event(0x3d4006f2u, GetHash());
    Reporting::Event::Send(event, pkUnit->GetComponentID(), 0);
}

// Linux XP2 RVA 0x2daea80
bool SpyDisruptRocketry::Update(Unit::Instance * pkUnit, const Node & kNode, ProcessingData & kCallerData) {
    pkUnit->FinishMoves();
    kCallerData.bDone = false;
    return false;
}

// Linux XP2 RVA 0x2daeaa0
bool SpyDisruptRocketry::CheckComplete(Unit::Instance * pkUnit, const Node & kNode, ProcessingData & kCallerData) {
    kCallerData.bDone = false;
    return true;
}

// Linux XP2 RVA 0x2daebe0
int SpyDisruptRocketry::GetTimeToComplete(Unit::Instance * pkUnit) const {
    return Rules::Espionage::Get().GetTimeToComplete(static_cast<UnitOperationTypes>(GetHash()), pkUnit);
}

// Linux XP2 RVA 0x2daf670
bool SpyDisruptRocketry::Deactivate(Unit::Instance * pkUnit, const Node & kNode) {
    if (!pkUnit->GetEspionage().IsEscapingSpy()) {
        Rules::Espionage::Get().JumpToCityCenter(pkUnit, UnitOperationTypes::NO_OPERATION);
        Manager::Edit().SetActivityType(pkUnit, UnitActivityTypes::ACTIVITY_AWAKE);
        Rules::Espionage::Get().ResetSpyData(pkUnit);
    }
    return BaseHandler::Deactivate(pkUnit, kNode);
}

} // namespace GameCore::Unit::Operations
