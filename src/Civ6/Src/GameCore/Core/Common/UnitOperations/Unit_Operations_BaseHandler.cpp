#include "Reconstruction/src/Localization/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Shared/Lua_Args_Handle.h"
#include "Reconstruction/inc/GameCore/Lua/Utility/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Movement.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Player_Shared.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Fortify.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SkipTurn.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"

namespace Serialization {
OStream & operator<<(OStream &, const GameCore::UnitOperationDirective &);
OStream & operator<<(OStream &, const GameCore::UnitActivityTypes &);
OStream & operator<<(OStream &, const GameCore::UnitAutomateTypes &);
IStream & operator>>(IStream &, GameCore::UnitOperationDirective &);
IStream & operator>>(IStream &, GameCore::UnitActivityTypes &);
IStream & operator>>(IStream &, GameCore::UnitAutomateTypes &);
} // namespace Serialization

// Linux XP2 RVA 0x2d95660
bool GameCore::Unit::Operations::BaseHandler::CanBeInterrupted() const {
    return true;
}

namespace GameCore::Unit::Operations {

static const int CurrentVersion = 2;
static const int EmptyParameterVersion = 0;

// Linux XP2 RVA 0x2d96520
static bool IsReadyToSelect(Unit::Instance * pkUnit) {
    if (pkUnit->GetOwner() == Context::Globals::GetGame()->GetLocalPlayer() &&
        !pkUnit->IsAutomated() && pkUnit->CanMove() && pkUnit->GetOperationQueue().GetSize() <= 1 &&
        (pkUnit->GetActivityType() == UnitActivityTypes::ACTIVITY_OPERATION ||
         pkUnit->GetActivityType() == UnitActivityTypes::ACTIVITY_AWAKE))
        return true;
    return false;
}

// Linux XP2 RVA 0x2d956a0
bool BaseHandler::TimerComplete(Unit::Instance * pkUnit, const Node & kNode, ProcessingData & kCallerData) {
    return false;
}

// Linux XP2 RVA 0x2d956c0
bool BaseHandler::CheckInsert(Unit::Instance * pkUnit, Request & kRequest) {
    return true;
}

// Linux XP2 RVA 0x2d956d0
const Map::Plot::Instance * BaseHandler::GetTargetPlot(Unit::Instance * pkUnit, const Node & kNode) const {
    return nullptr;
}

// Linux XP2 RVA 0x2d964c0
bool BaseHandler::Deactivate(Unit::Instance * pkUnit, const Node & kNode) {
    const int readyToSelect = IsReadyToSelect(pkUnit);
    Reporting::Event::Send(0xa60328c5u, pkUnit->GetComponentID(), static_cast<int>(GetHash()), readyToSelect);
    return false;
}

// Linux XP2 RVA 0x2d965a0
bool BaseHandler::Write(Serialization::OStream & saveTo, const Node & kOperation) const {
    saveTo << CurrentVersion;
    Serialization::operator<<(saveTo, kOperation.eDirective);
    saveTo << kOperation.iFlags;
    saveTo << kOperation.iPushTurn;
    Serialization::operator<<(saveTo, kOperation.kPreOperationState.eActivity);
    Serialization::operator<<(saveTo, kOperation.kPreOperationState.eAutomation);
    if (kOperation.pkParameters)
        kOperation.pkParameters->Write(saveTo);
    else
        saveTo << EmptyParameterVersion;
    return true;
}

// Linux XP2 RVA 0x2d96630
bool BaseHandler::Read(Serialization::IStream & loadFrom, Node & kOperation) {
    int version;
    loadFrom >> version;
    Serialization::operator>>(loadFrom, kOperation.eDirective);
    loadFrom >> kOperation.iFlags;
    loadFrom >> kOperation.iPushTurn;
    if (version > 1) {
        Serialization::operator>>(loadFrom, kOperation.kPreOperationState.eActivity);
        Serialization::operator>>(loadFrom, kOperation.kPreOperationState.eAutomation);
    } else {
        kOperation.kPreOperationState.eActivity = UnitActivityTypes::NO_ACTIVITY;
        kOperation.kPreOperationState.eAutomation = UnitAutomateTypes::NO_AUTOMATE;
    }
    kOperation.pkParameters = MakeParameters();
    if (kOperation.pkParameters)
        kOperation.pkParameters->Read(loadFrom);
    else {
        int emptyParameterVersion;
        loadFrom >> emptyParameterVersion;
    }
    return true;
}

// Linux XP2 RVA 0x2d96720
bool BaseHandler::MakeRequest(const ::Data::TypedVariantMap & kParameters, Request * pkRequest) const {
    pkRequest->pkParameters = MakeParameters();
    if (const auto * flags = kParameters.FindVariant(0xc65a8ea6u))
        pkRequest->iFlags = static_cast<int>(flags->GetValue());
    if (const auto * directive = kParameters.FindVariant(0x7d835547u))
        pkRequest->eDirective = static_cast<UnitOperationDirective>(static_cast<int>(directive->GetValue()));
    if (pkRequest->pkParameters) {
        if (const auto * modifiers = kParameters.FindVariant(0x97b20a17u))
            pkRequest->pkParameters->uiModifiers = static_cast<uint>(modifiers->GetValue());
        pkRequest->pkParameters->Read(kParameters);
    }
    return true;
}

// Linux XP2 RVA 0x2d96490
void BaseHandler::Register(UnitOperationTypes eRegistration) {
    m_eOperationType = eRegistration;
}

// Linux XP2 RVA 0x2d964b0
bool BaseHandler::CheckAutoStart(Unit::Instance * pkUnit, const Node & kNode, StartData & kCallerData) {
    return true;
}

// Linux XP2 RVA 0x2d96820
SharedParameters::InstanceRef BaseHandler::MakeParameters() const {
    return {};
}

// Linux XP2 RVA 0x2d96830
int BaseHandler::GetTimeToComplete(Unit::Instance * pkUnit) const {
    return 0;
}

// Linux XP2 RVA 0x2d96890
bool BaseHandler::Update(Unit::Instance * pkUnit, const Node & kNode, ProcessingData & kCallerData) {
    return false;
}

// Linux XP2 RVA 0x2d96840
Localization::String BaseHandler::GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const {
    return Localization::String("");
}

// Linux XP2 RVA 0x2d96860
Localization::String BaseHandler::GetOperationDetailText(
    GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const {
    return Localization::String("");
}

} // namespace GameCore::Unit::Operations

// Linux XP2 RVA 0x2d95680
bool GameCore::Unit::Operations::BaseHandler::TurnStartCheck(GameCore::Unit::Instance *) { return false; }

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d964a0
bool BaseHandler::CanStart(const Unit::Instance * pkUnit, const Operation & kRequest, const Map::Plot::Instance * pkPlot, bool bIsExclusionTest, ResultsType * pkResults) const {
    return false;
}

} // namespace GameCore::Unit::Operations
