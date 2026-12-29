#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/AI/Operation/OperationConditionFunctions.cpp.h"

namespace GameCore::AI::Operation {

// Linux XP2 RVA 0x215dfc0
bool OperationConditionFunctions::MeetsCondition(uint conditionHash, const GameCore::AI::Operation::Operation * operation) {
    if (m_operationConditionFunctions.end() != m_operationConditionFunctions.find(conditionHash))
        return m_operationConditionFunctions[conditionHash](operation);
    return false;
}

// Linux XP2 RVA 0x215e170
void OperationConditionFunctions::Uninitialize() {
    m_operationConditionFunctions.clear();
}

} // namespace GameCore::AI::Operation

namespace GameCore::AI::Operation {

// Linux XP2 RVA 0x215e0a0
void OperationConditionFunctions::Initialize() {
    auto slot = Message::Slot(this, &OperationConditionFunctions::IsCoastalTarget);
    const uint hash = Utilities::MakeHash("IsCoastalTarget");
    m_operationConditionFunctions[hash] = std::move(slot);
}

// Linux XP2 RVA 0x215e110
bool OperationConditionFunctions::IsCoastalTarget(const GameCore::AI::Operation::Operation* op) {
    if (op) {
        const GameCore::PlotCoord target = op->GetTargetPoint();
        const GameCore::Map::Plot::Instance* targetPlot = GameCore::Context::Globals::GetMap()->GetPlot(target);
        if (targetPlot && targetPlot->IsCoastalLand(-1)) return true;
    }
    return false;
}

} // namespace GameCore::AI::Operation

namespace GameCore::AI::Operation {
OperationConditionFunctions::OperationConditionFunctions() = default;
}
