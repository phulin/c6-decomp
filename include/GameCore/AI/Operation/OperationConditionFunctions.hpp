#pragma once

#include "XP2/Types.hpp"

#include <EASTL/hash_map.h>
#include <functional>

namespace GameCore::AI::Operation {

class OperationConditionFunctions {
public:
    // XP2 declaration 0x21018b0
    ~OperationConditionFunctions();
    // XP2 declaration 0x215dfc0
    bool MeetsCondition(unsigned int conditionHash, const GameCore::AI::Operation::Operation * operation);
    // XP2 declaration 0x215e070
    OperationConditionFunctions();
    // XP2 declaration 0x215e0a0
    void Initialize();
private:
    // XP2 declaration 0x215e110
    bool IsCoastalTarget(const GameCore::AI::Operation::Operation * op);
public:
    // XP2 declaration 0x215e170
    void Uninitialize();
private:
    eastl::hash_map<unsigned int, std::function<bool(const GameCore::AI::Operation::Operation *)>> m_operationConditionFunctions;  // 0x0
};

} // namespace GameCore::AI::Operation
