#include "GameCore/Definition/BoostHandler.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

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
    m_OperationNameHash = operationName ? GameCore::Utilities::MakeHash(operationName) : 0;
}

// Linux XP2 RVA 0x21ec210
void BoostHandler::SetTechBoostType(const char* techBoostType) {
    m_TechBoostType = techBoostType ? techBoostType : "";
}

// Linux XP2 RVA 0x21ec230
void BoostHandler::SetUniquenessTag(const char* uniquenessTag) {
    if (uniquenessTag) m_UniquenessTag = uniquenessTag;
    else m_UniquenessTag.reset();
    m_UniquenessTagHash = uniquenessTag ? GameCore::Utilities::MakeHash(uniquenessTag) : 0;
}

// Linux XP2 RVA 0x21ec2b0
void BoostHandler::SetWinnowFunction(const char* winnowFunction) {
    if (winnowFunction) m_WinnowFunction = winnowFunction;
    else m_WinnowFunction.reset();
    m_WinnowFunctionHash = winnowFunction ? GameCore::Utilities::MakeHash(winnowFunction) : 0;
}

// Linux XP2 RVA 0x22243d0
BoostHandler::BoostHandler() = default;

// Linux XP2 RVA 0x2278dc0
// Linux XP2 RVA 0x2278e20
BoostHandler::~BoostHandler() = default;

// Linux XP2 RVA 0x231af30
void BoostHandler::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x21136b0
    [[nodiscard]] std::int32_t BoostHandler::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x22244d0
    void BoostHandler::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22afea0
    void BoostHandler::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2113a30
    [[nodiscard]] std::uint32_t BoostHandler::GetOperationNameHash() const { return m_OperationNameHash; }

    // Linux XP2 RVA 0x2113a40
    [[nodiscard]] std::uint32_t BoostHandler::GetUniquenessTagHash() const { return m_UniquenessTagHash; }

    // Linux XP2 RVA 0x2113a50
    [[nodiscard]] std::uint32_t BoostHandler::GetWinnowFunctionHash() const { return m_WinnowFunctionHash; }

    // Linux XP2 RVA 0x21136a0
    [[nodiscard]] const BoostName* BoostHandler::GetBoostTypeReference() const { return m_BoostTypeReference; }

    // Linux XP2 RVA 0x22845a0
    void BoostHandler::SetBoostTypeReference(const BoostName* boostTypeReference) { m_BoostTypeReference = boostTypeReference; }

}
