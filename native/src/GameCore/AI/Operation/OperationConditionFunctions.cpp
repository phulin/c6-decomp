#include "GameCore/AI/Operation/OperationConditionFunctions.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Instance.hpp"

namespace GameCore::AI::Operation {

// Linux XP2 RVA 0x215dfc0
bool OperationConditionFunctions::MeetsCondition(uint conditionHash, const GameCore::AI::Operation::Operation * operation) {
    if (m_operationConditionFunctions.find(conditionHash) == m_operationConditionFunctions.end())
        return false;
    return m_operationConditionFunctions[conditionHash](operation);
}

// Linux XP2 RVA 0x215e170
void OperationConditionFunctions::Uninitialize() {
    m_operationConditionFunctions.clear();
}

} // namespace GameCore::AI::Operation

namespace GameCore::AI::Operation {

// Linux XP2 RVA 0x215e070
OperationConditionFunctions::OperationConditionFunctions() = default;

} // namespace GameCore::AI::Operation
