#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/BoostHandler.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/BoostName.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/BoostHandler.cpp.h"













namespace GameCore::Definition {





// Linux XP2 RVA 0x21ec070
void BoostHandler::SetBehaviorTree(const char * behaviorTree) {
    if (behaviorTree) m_BehaviorTree = behaviorTree;
    else m_BehaviorTree.Clear();
}

// Linux XP2 RVA 0x21ec0d0
void BoostHandler::SetHandlerId(const char * handlerId) {
    if (handlerId) m_HandlerId = handlerId;
    else m_HandlerId.Clear();
}

// Linux XP2 RVA 0x21ec130
void BoostHandler::SetLuaScript(const char * luaScript) {
    if (luaScript) m_LuaScript = luaScript;
    else m_LuaScript.Clear();
}

// Linux XP2 RVA 0x21ec190
void BoostHandler::SetOperationName(const char * operationName) {
    if (operationName) {
        m_OperationName = operationName;
        m_OperationNameHash = GameCore::Utilities::MakeHash(operationName);
    } else {
        m_OperationName.Clear();
        m_OperationNameHash = 0;
    }
}



// Linux XP2 RVA 0x21ec230
void BoostHandler::SetUniquenessTag(const char * uniquenessTag) {
    if (uniquenessTag) {
        m_UniquenessTag = uniquenessTag;
        m_UniquenessTagHash = GameCore::Utilities::MakeHash(uniquenessTag);
    } else {
        m_UniquenessTag.Clear();
        m_UniquenessTagHash = 0;
    }
}

// Linux XP2 RVA 0x21ec2b0
void BoostHandler::SetWinnowFunction(const char * winnowFunction) {
    if (winnowFunction) {
        m_WinnowFunction = winnowFunction;
        m_WinnowFunctionHash = GameCore::Utilities::MakeHash(winnowFunction);
    } else {
        m_WinnowFunction.Clear();
        m_WinnowFunctionHash = 0;
    }
}







} // namespace GameCore::Definition
