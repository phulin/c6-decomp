#include "GameCore/Unit/Operations/SpyListeningPost.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Rules/Espionage/Functions.hpp"
#include "GameCore/Rules/Espionage/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/ProcessingData.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "Platform/Memory.hpp"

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

// Linux XP2 RVA 0x2db1590
void SpyListeningPost::Start(Unit::Instance *pkUnit, const Node &kNode, StartData &kCallerData) {
    const auto operation = static_cast<UnitOperationTypes>(GetHash());
    const int turns = Rules::Espionage::Get().GetTimeToComplete(operation, pkUnit);
    pkUnit->EditEspionage().SetOperation(operation);
    pkUnit->EditEspionage().SetOperationEndTurn(Context::Globals::GetGame()->GetCurrentGameTurn() + turns);
    auto &diplomacy = Context::Globals::EditPlayer(pkUnit->GetOwner()).EditDiplomacy();
    diplomacy.RecheckVisibilityOn(pkUnit->GetPlot()->GetOwner());
    kCallerData.bAction = true;
    const Reporting::Event::Type event(0x3d4006f2u, GetHash());
    Reporting::Event::Send(event, pkUnit->GetComponentID(), 0);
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

} // namespace GameCore::Unit::Operations
