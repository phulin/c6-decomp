#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_RemoveImprovement.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Reconstruction/inc/GameCore/Rules/Players/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "au/GameCore/Unit/Operations/RemoveImprovement.cpp.h"

namespace GameCore::Unit::Operations {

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
