#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/BoostHandler.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/BoostName.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x21136b0
int32 GameCore::Definition::BoostHandler::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x2113a30
uint32 GameCore::Definition::BoostHandler::GetOperationNameHash() const {
    return m_OperationNameHash;
}

// Linux XP2 RVA 0x2113a40
uint32 GameCore::Definition::BoostHandler::GetUniquenessTagHash() const {
    return m_UniquenessTagHash;
}

// Linux XP2 RVA 0x2113a50
uint32 GameCore::Definition::BoostHandler::GetWinnowFunctionHash() const {
    return m_WinnowFunctionHash;
}

// Linux XP2 RVA 0x22244d0
void GameCore::Definition::BoostHandler::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22afea0
void GameCore::Definition::BoostHandler::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21136a0
const GameCore::Definition::BoostName * BoostHandler::GetBoostTypeReference() const { return m_BoostTypeReference; }

// Linux XP2 RVA 0x2113a00
const char * BoostHandler::GetBehaviorTree() const {
    return m_BehaviorTree.IsValid() ? m_BehaviorTree.Get().c_str() : nullptr;
}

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
    if (operationName) m_OperationName = operationName;
    else m_OperationName.Clear();
    m_OperationNameHash = operationName ? GameCore::Utilities::MakeHash(operationName) : 0;
}

// Linux XP2 RVA 0x21ec210
void BoostHandler::SetTechBoostType(const char * techBoostType) {
    if (techBoostType) {
        m_TechBoostType = techBoostType;
    } else {
        m_TechBoostType.Empty();
    }
}

// Linux XP2 RVA 0x21ec230
void BoostHandler::SetUniquenessTag(const char * uniquenessTag) {
    if (uniquenessTag) m_UniquenessTag = uniquenessTag;
    else m_UniquenessTag.Clear();
    m_UniquenessTagHash = uniquenessTag ? GameCore::Utilities::MakeHash(uniquenessTag) : 0;
}

// Linux XP2 RVA 0x21ec2b0
void BoostHandler::SetWinnowFunction(const char * winnowFunction) {
    if (winnowFunction) m_WinnowFunction = winnowFunction;
    else m_WinnowFunction.Clear();
    m_WinnowFunctionHash = winnowFunction ? GameCore::Utilities::MakeHash(winnowFunction) : 0;
}

// Linux XP2 RVA 0x22845a0
void BoostHandler::SetBoostTypeReference(const GameCore::Definition::BoostName * boostTypeReference) { m_BoostTypeReference = boostTypeReference; }

// Linux XP2 RVA 0x231af30
void BoostHandler::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x22243d0
BoostHandler::BoostHandler() = default;

// Linux XP2 RVA 0x2278dc0
// Linux XP2 RVA 0x2278e20
BoostHandler::~BoostHandler() = default;

} // namespace GameCore::Definition
