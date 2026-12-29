#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementBuild.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidBuildUnit.parts/Improvement_ValidBuildUnit.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitTypeHash.inl"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Repair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_MODE.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidBuildUnit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "au/GameCore/Unit/Operations/Repair.cpp.h"

namespace GameCore::Unit::Operations {

static const int CurrentVersion_GameCore_Unit_Operations_Repair = 1;

// Linux XP2 RVA 0x2daa280
Repair::Repair() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2daa160
bool Repair::ClassParameters::Write(Serialization::OStream & saveTo) const {
    saveTo << CurrentVersion_GameCore_Unit_Operations_Repair;
    saveTo << uiModifiers;
    saveTo << eImprovementType;
    return true;
}

// Linux XP2 RVA 0x2daa1a0
bool Repair::ClassParameters::Read(Serialization::IStream & loadFrom) {
    int version;
    loadFrom >> version;
    loadFrom >> uiModifiers;
    loadFrom >> eImprovementType;
    return true;
}

// Linux XP2 RVA 0x2daa1e0
bool Repair::ClassParameters::Read(const Data::TypedVariantMap & kParameters) {
    const auto * improvement = kParameters.FindVariant(0xcbcb6fb5u);
    eImprovementType = improvement
        ? GameCore::Types::GetIndex(static_cast<ImprovementTypes>(improvement->GetValue().m_iValue))
        : static_cast<ImprovementTypes>(-1);
    return true;
}

// Linux XP2 RVA 0x2daa220
AutoVariableString Repair::ClassParameters::toString() const {
    AutoVariableString result;
    result.reserve(0x80u);
    result.sprintf("improvement type: %d (%s), uiModifiers: %u", static_cast<int>(eImprovementType),
        GameCore::Types::GetName(eImprovementType), uiModifiers);
    return result;
}

// Linux XP2 RVA 0x2daa2b0
bool Repair::CanStart(const Unit::Instance * pkUnit, const Operation &, const Map::Plot::Instance * pkPlot,
    bool, ResultsType *) const {
    if (pkUnit->GetBuildCharges() <= 0) return false;
    if (!pkUnit->CanMove()) return false;

    const auto improvementType = pkPlot->GetImprovementType();
    if (improvementType == ImprovementTypes::NO_IMPROVEMENT) return false;
    if (!pkPlot->IsImprovementPillaged()) return false;

    const auto * improvement = Definitions::GetImprovementDefinitions().Find(
        static_cast<unsigned>(improvementType));
    if (improvement) {
        bool correctUnit = false;
        const auto & validBuildUnits = improvement->GetValidBuildUnits();
        const auto * const mode = Definitions::GetImprovement_MODEDefinitions().Find(
            static_cast<unsigned>(improvementType));
        if (mode && (mode->IsIndustry() || mode->IsCorporation())) {
            correctUnit = true;
        } else {
            for (const auto & validUnit : validBuildUnits) {
                if (validUnit->IsValidRepairOnly()) {
                    if (validUnit->GetUnitReference()->GetUnitTypeHash() ==
                        pkUnit->GetDefinition()->GetTypeHash()) {
                        correctUnit = true;
                        break;
                    }
                } else {
                    correctUnit = true;
                    break;
                }
            }
        }
        if (!correctUnit && validBuildUnits.GetCount() != 0) return false;
    }

    const auto owner = pkPlot->GetOwner();
    if (owner != PlayerTypes::NO_PLAYER) {
        bool friendlyTerritory = false;
        if (owner == pkUnit->GetOwner()) {
            friendlyTerritory = true;
        } else {
            const auto & plotOwner = Context::Globals::GetPlayer(owner);
            if (plotOwner.GetInfluence().GetSuzerain() == pkUnit->GetOwner())
                friendlyTerritory = true;
        }
        if (!friendlyTerritory) return false;
    }
    return true;
}

// Linux XP2 RVA 0x2daa430
void Repair::Start(Unit::Instance * pkUnit, const Node &, StartData & kCallerData) {
    if (Context::Globals::ObserverCanSeePlayer(pkUnit->GetOwner())) {
        Reporting::Event::Send(0xb6b48d9cu, pkUnit->GetX(), pkUnit->GetY());
    }

    const auto improvement = pkUnit->GetPlot()->GetImprovementType();
    if (improvement != static_cast<ImprovementTypes>(-1)) {
        Reporting::Event::Send(Reporting::Event::Type(0x3d4006f2u, GetHash()), pkUnit->GetComponentID(),
            static_cast<int>(improvement));
        auto * plot = Context::Globals::EditMap()->EditPlot(pkUnit->GetLocation());
        Context::Globals::EditMap()->GetImprovementBuilder().SetImprovementPillaged(
            plot, false, static_cast<PlayerTypes>(-1));
        if (Context::Globals::GetLocalPlayerVisibility().IsVisible(pkUnit->GetLocation())) {
            Reporting::Event::Send(Reporting::Event::Type(0x981a9186u, 0x81e30c58u),
                pkUnit->GetComponentID());
        }
        pkUnit->FinishMoves();
        kCallerData.bAction = true;
    }
    kCallerData.bDelete = true;
}

// Linux XP2 RVA 0x2daa590
bool Repair::MakeRequest(ImprovementTypes improvement, Request * pkRequest) {
    const auto *handler = static_cast<const Repair *>(Manager::Get().GetHandlerFromHash(GetOperationHash()));
    if (handler) {
        pkRequest->eOperation = handler->GetType();
        pkRequest->pkParameters = handler->MakeParameters();
        handler->EditParameters(pkRequest->pkParameters.get())->eImprovementType = improvement;
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2daa660
SharedParameters::InstanceRef Repair::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE_UNIT_OPERATIONS("Unit_Operations_Repair.cpp"),
        242, 51, 0) ClassParameters());
}

} // namespace GameCore::Unit::Operations
