#include "GameCore/Unit/Operations/RemoveImprovement.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Rules/Players/Functions.hpp"
#include "GameCore/Rules/Players/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "Platform/Memory.hpp"
#include "au/GameCore/Unit/Operations/RemoveImprovement.cpp.h"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2da9d20
void RemoveImprovement::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2da9d50
RemoveImprovement * RemoveImprovement::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_RemoveImprovement.cpp",
        30, 51, 0) RemoveImprovement();
}

// Linux XP2 RVA 0x2da9d90
UnitOperationTypes RemoveImprovement::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2da9dc0
RemoveImprovement::RemoveImprovement() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2da9df0
bool RemoveImprovement::CanStart(const GameCore::Unit::Instance * pkUnit,
    const GameCore::Unit::Operations::Operation &, const GameCore::Map::Plot::Instance * pkPlot,
    bool, GameCore::Unit::Operations::ResultsType *) const {
    bool canStart = false;
    if (pkUnit && pkPlot && pkUnit->GetBuildCharges() > 0 && pkUnit->CanMove() &&
        !pkUnit->IsGreatPerson() &&
        pkPlot->GetImprovementType() != static_cast<GameCore::ImprovementTypes>(-1) &&
        GameCore::Definitions::GetImprovementDefinitions().Find(
            static_cast<unsigned>(pkPlot->GetImprovementType()))->IsRemovable()) {
        if (!GameCore::Game::Fallout::Manager::GetInstance().HasFallout(pkPlot->GetIndex()) ||
            GameCore::Rules::Players::Get().IsAllowedToWorkFallout(
                pkPlot->GetOwner(), pkPlot->GetIndex())) {
            canStart = true;
            if (pkPlot->GetOwner() != pkUnit->GetOwner()) {
                if (pkPlot->GetImprovementOwner() != pkUnit->GetOwner()) {
                    if (pkPlot->GetOwner() == static_cast<GameCore::PlayerTypes>(-1)) canStart = false;
                    else canStart = GameCore::Context::Globals::GetPlayer(pkPlot->GetOwner())
                            .GetInfluence().GetSuzerain() == pkUnit->GetOwner();
                }
            }
        }
    }
    return canStart;
}

// Linux XP2 RVA 0x2da9f50
void RemoveImprovement::Start(GameCore::Unit::Instance * pkUnit,
    const GameCore::Unit::Operations::Node &, GameCore::Unit::Operations::StartData & kCallerData) {
    if (GameCore::Context::Globals::ObserverCanSeePlayer(pkUnit->GetOwner())) {
        GameCore::Reporting::Event::Send(
            0xb6b48d9cu, pkUnit->GetX(), pkUnit->GetY());
    }

    const GameCore::ImprovementTypes improvementType = pkUnit->GetPlot()->GetImprovementType();
    if (improvementType != static_cast<GameCore::ImprovementTypes>(-1)) {
        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0x3d4006f2u, GetHash()),
            pkUnit->GetComponentID(), static_cast<int>(improvementType));
        GameCore::Context::Globals::EditMap()->GetImprovementBuilder().SetImprovementType(
            GameCore::Context::Globals::EditMap()->EditPlot(pkUnit->GetLocation()),
            static_cast<GameCore::ImprovementTypes>(-1), pkUnit->GetOwner(), static_cast<GameCore::DirectionTypes>(-1), false);
        pkUnit->FinishMoves();
        kCallerData.bAction = true;
    }
    kCallerData.bDelete = true;
}

// Linux XP2 RVA 0x2daa070
Request RemoveImprovement::MakeRequest() {
    return Request(GetOperationType());
}

} // namespace GameCore::Unit::Operations
