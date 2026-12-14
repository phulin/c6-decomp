#pragma once

#include "XP2/Types.hpp"

#include <EASTL/hash_map.h>
#include <functional>

namespace GameCore::AI::Operation {

class OperationConditionFunctions {
public:
    OperationConditionFunctions();
    ~OperationConditionFunctions();
    // Registered slots borrow this instance.
    OperationConditionFunctions(const OperationConditionFunctions&) = delete;
    OperationConditionFunctions& operator=(const OperationConditionFunctions&) = delete;

    void Initialize();
    void Uninitialize();
    bool MeetsCondition(unsigned conditionHash, const Operation* operation);

private:
    bool IsCoastalTarget(const Operation* op);
    eastl::hash_map<unsigned int, std::function<bool(const GameCore::AI::Operation::Operation *)>> m_operationConditionFunctions;  // 0x0
};

} // namespace GameCore::AI::Operation
