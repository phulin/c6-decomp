#include "GameCore/Unit/Operations/XP2/RemoveImprovement.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Terrain/Manager.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "Platform/Memory.hpp"
#include "au/GameCore/Unit/Operations/XP2/RemoveImprovement.cpp.h"

namespace GameCore::Unit::Operations::XP2 {

// Linux XP2 RVA 0x2dc78e0
void RemoveImprovement::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dc7910
RemoveImprovement * RemoveImprovement::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP2/UnitOperations/XP2_Unit_Operations_RemoveImprovement.cpp",
        32, 51, 0) RemoveImprovement();
}

// Linux XP2 RVA 0x2dc7980
UnitOperationTypes RemoveImprovement::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dc79b0
RemoveImprovement::RemoveImprovement() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2dc79e0
bool RemoveImprovement::CanStart(const GameCore::Unit::Instance * pkUnit,
    const GameCore::Unit::Operations::Operation &, const GameCore::Map::Plot::Instance * pkPlot,
    bool, GameCore::Unit::Operations::ResultsType *) const {
    bool canStart = false;
    if (pkUnit && pkPlot && pkUnit->GetBuildCharges() > 0 && !pkUnit->IsGreatPerson() &&
        pkUnit->CanMove() && !pkUnit->IsGreatPerson() &&
        pkPlot->GetImprovementType() != static_cast<GameCore::ImprovementTypes>(-1) &&
        GameCore::Definitions::GetImprovementDefinitions().Find(
            static_cast<unsigned>(pkPlot->GetImprovementType()))->IsRemovable() &&
        !GameCore::Game::Fallout::Manager::GetInstance().HasFallout(pkPlot->GetIndex()) &&
        !GameCore::Map::Terrain::Manager::Get().IsFlooded(pkPlot->GetIndex())) {
        canStart = true;
        if (pkPlot->GetOwner() != pkUnit->GetOwner()) {
            if (pkPlot->GetImprovementOwner() != pkUnit->GetOwner()) {
                if (pkPlot->GetOwner() == static_cast<GameCore::PlayerTypes>(-1)) canStart = false;
                else canStart = GameCore::Context::Globals::GetPlayer(pkPlot->GetOwner()).GetInfluence().GetSuzerain() == pkUnit->GetOwner();
            }
        }
    }
    return canStart;
}

} // namespace GameCore::Unit::Operations::XP2
