#include "GameCore/Definition/ImprovementBuild.inl"
#include "GameCore/Definition/Improvement_ValidBuildUnit.inl"
#include "GameCore/Definition/UnitTypeHash.inl"
#include "GameCore/Unit/Operations/Repair.hpp"
#include "AutoVariableString.hpp"
#include "Data/TypedVariant.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Improvement_MODE.hpp"
#include "GameCore/Definition/Improvement_ValidBuildUnit.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/Operation.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "Serialization/FieldStreams.inl"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "String/BasicT.inl"
#include "Platform/Memory.hpp"
#include "au/GameCore/Unit/Operations/Repair.cpp.h"

namespace GameCore::Unit::Operations {

static const int CurrentVersion = 1;

// Linux XP2 RVA 0x2daa0c0
void Repair::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2daa0f0
Repair * Repair::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Repair.cpp",
        33, 51, 0) Repair();
}

// Linux XP2 RVA 0x2daa130
UnitOperationTypes Repair::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2daa280
Repair::Repair() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2daa160
bool Repair::ClassParameters::Write(Serialization::OStream & saveTo) const {
    saveTo << CurrentVersion;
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
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Repair.cpp",
        242, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2daa7e0
Repair::ClassParameters * Repair::EditParameters(SharedParameters::Instance * pkParameters) const {
    return static_cast<ClassParameters *>(pkParameters);
}

// Linux XP2 RVA 0x2daa7f0
const Repair::ClassParameters * Repair::GetParameters(const SharedParameters::Instance * pkParameters) const {
    return static_cast<const ClassParameters *>(pkParameters);
}

} // namespace GameCore::Unit::Operations
