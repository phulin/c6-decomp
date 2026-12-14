#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <string>

namespace GameCore::Definition {

class BarbarianTribe_MapConditionSet : public GameCore::Definition::IProperties {
public:
    // Linux XP2 RVA 0x2283c90
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2222bd0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22acf20
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x22ad450
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_MapConditionSetTypeHash; }
    // Linux XP2 RVA 0x263d020
    [[nodiscard]] std::uint32_t GetMapConditionSetTypeHash() const { return m_MapConditionSetTypeHash; }
    // Linux XP2 RVA 0x263cfe0
    [[nodiscard]] std::int32_t GetPriority() const { return m_Priority; }
    // Linux XP2 RVA 0x2222be0
    void SetPriority(std::int32_t priority) { m_Priority = priority; }
    // Linux XP2 RVA 0x263cfd0
    [[nodiscard]] std::uint32_t GetTribeTypeHash() const { return m_TribeTypeHash; }
    // Linux XP2 RVA 0x2283cf0
    void SetTribeTypeReference(const BarbarianTribe* tribeTypeReference) { m_TribeTypeReference = tribeTypeReference; }

    // XP2 declaration 0x21eab00
    void SetMapConditionSetType(const char * mapConditionSetType);
    // XP2 declaration 0x21eab40
    void SetTest(const char * test);
    // XP2 declaration 0x21eab80
    void SetTribeType(const char * tribeType);
    BarbarianTribe_MapConditionSet();
    virtual ~BarbarianTribe_MapConditionSet();
    // XP2 declaration 0x231ad80
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231adb0
    const char * GetTypeName() const;

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::uint32_t m_MapConditionSetTypeHash;  // 0x18
    std::uint32_t m_TestHash;  // 0x1c
    std::uint32_t m_TribeTypeHash;  // 0x20
    std::int32_t m_Priority;  // 0x24
    std::string m_MapConditionSetType;  // 0x28
    std::string m_Test;  // 0x30
    std::string m_TribeType;  // 0x38
    const BarbarianTribe* m_TribeTypeReference;  // 0x40
};

} // namespace GameCore::Definition
