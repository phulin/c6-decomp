#include "GameCore/Definition/BoostHandler.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2113a00
const char* BoostHandler::GetBehaviorTree() const {
    return m_BehaviorTree ? m_BehaviorTree->c_str() : nullptr;
}

// Linux XP2 RVA 0x21ec070
void BoostHandler::SetBehaviorTree(const char* behaviorTree) {
    if (behaviorTree) m_BehaviorTree = behaviorTree;
    else m_BehaviorTree.reset();
}

// Linux XP2 RVA 0x21ec0d0
void BoostHandler::SetHandlerId(const char* handlerId) {
    if (handlerId) m_HandlerId = handlerId;
    else m_HandlerId.reset();
}

// Linux XP2 RVA 0x21ec130
void BoostHandler::SetLuaScript(const char* luaScript) {
    if (luaScript) m_LuaScript = luaScript;
    else m_LuaScript.reset();
}

// Linux XP2 RVA 0x21ec190
void BoostHandler::SetOperationName(const char* operationName) {
    if (operationName) m_OperationName = operationName;
    else m_OperationName.reset();
    m_OperationNameHash = operationName ? c6::initialization::MakeHash(operationName) : 0;
}

// Linux XP2 RVA 0x21ec210
void BoostHandler::SetTechBoostType(const char* techBoostType) {
    m_TechBoostType = techBoostType ? techBoostType : "";
}

// Linux XP2 RVA 0x21ec230
void BoostHandler::SetUniquenessTag(const char* uniquenessTag) {
    if (uniquenessTag) m_UniquenessTag = uniquenessTag;
    else m_UniquenessTag.reset();
    m_UniquenessTagHash = uniquenessTag ? c6::initialization::MakeHash(uniquenessTag) : 0;
}

// Linux XP2 RVA 0x21ec2b0
void BoostHandler::SetWinnowFunction(const char* winnowFunction) {
    if (winnowFunction) m_WinnowFunction = winnowFunction;
    else m_WinnowFunction.reset();
    m_WinnowFunctionHash = winnowFunction ? c6::initialization::MakeHash(winnowFunction) : 0;
}

// Linux XP2 RVA 0x22243d0
BoostHandler::BoostHandler() = default;

// Linux XP2 RVA 0x2278dc0
// Linux XP2 RVA 0x2278e20
BoostHandler::~BoostHandler() = default;

// XP2 pending 0x231af30
void BoostHandler::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231af30: ret
    */
    xp2::unimplemented(0x231af30);
}

} // namespace GameCore::Definition
