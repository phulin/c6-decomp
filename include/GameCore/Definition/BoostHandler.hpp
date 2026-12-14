#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {

class BoostHandler : public GameCore::Definition::IProperties {
public:
    // Linux XP2 RVA 0x21136b0
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x22244d0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22afea0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2113a30
    [[nodiscard]] std::uint32_t GetOperationNameHash() const { return m_OperationNameHash; }
    // Linux XP2 RVA 0x2113a40
    [[nodiscard]] std::uint32_t GetUniquenessTagHash() const { return m_UniquenessTagHash; }
    // Linux XP2 RVA 0x2113a50
    [[nodiscard]] std::uint32_t GetWinnowFunctionHash() const { return m_WinnowFunctionHash; }
    // Linux XP2 RVA 0x21136a0
    [[nodiscard]] const BoostName* GetBoostTypeReference() const { return m_BoostTypeReference; }
    // Linux XP2 RVA 0x22845a0
    void SetBoostTypeReference(const BoostName* boostTypeReference) { m_BoostTypeReference = boostTypeReference; }

    const char * GetBehaviorTree() const;
    void SetBehaviorTree(const char * behaviorTree);
    void SetHandlerId(const char * handlerId);
    void SetLuaScript(const char * luaScript);
    void SetOperationName(const char * operationName);
    void SetTechBoostType(const char * techBoostType);
    void SetUniquenessTag(const char * uniquenessTag);
    void SetWinnowFunction(const char * winnowFunction);
    BoostHandler();
    virtual ~BoostHandler();
    // XP2 declaration 0x231af30
    void ResolveProperties(Database::IDatabaseQuery1 * db);

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::uint32_t m_OperationNameHash;  // 0x18
    std::uint32_t m_UniquenessTagHash;  // 0x1c
    std::uint32_t m_WinnowFunctionHash;  // 0x20
    std::string m_TechBoostType;  // 0x28
    std::optional<std::string> m_BehaviorTree;  // 0x30
    std::optional<std::string> m_HandlerId;  // 0x40
    std::optional<std::string> m_LuaScript;  // 0x50
    std::optional<std::string> m_OperationName;  // 0x60
    std::optional<std::string> m_UniquenessTag;  // 0x70
    std::optional<std::string> m_WinnowFunction;  // 0x80
    const BoostName* m_BoostTypeReference;  // 0x90
};

} // namespace GameCore::Definition
