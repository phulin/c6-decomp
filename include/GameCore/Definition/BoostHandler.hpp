#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {

class BoostHandler : public GameCore::Definition::IProperties {
public:
    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    [[nodiscard]] std::uint32_t GetOperationNameHash() const;
    [[nodiscard]] std::uint32_t GetUniquenessTagHash() const;
    [[nodiscard]] std::uint32_t GetWinnowFunctionHash() const;
    [[nodiscard]] const BoostName* GetBoostTypeReference() const;
    void SetBoostTypeReference(const BoostName* boostTypeReference);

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
