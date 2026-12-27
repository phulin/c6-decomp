#pragma once

#include "Libraries.hpp"

namespace GameCore::AI::Operation { class Operation; }

#include "uint.hpp"

namespace GameCore::AI::Operation {

class OperationConditionFunctions {
    eastl::hash_map<unsigned int, std::function<bool (const GameCore::AI::Operation::Operation *)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false> m_operationConditionFunctions;
public:
    // XP2 declaration 0x215e070
    OperationConditionFunctions() = default;
    // XP2 declaration 0x215e0a0
    void Initialize();
    // XP2 declaration 0x215e170
    void Uninitialize();
    // XP2 declaration 0x215dfc0
    bool MeetsCondition(uint conditionHash, const GameCore::AI::Operation::Operation * operation);
private:
    // XP2 declaration 0x215e110
    bool IsCoastalTarget(const GameCore::AI::Operation::Operation * op);
};

} // namespace GameCore::AI::Operation
