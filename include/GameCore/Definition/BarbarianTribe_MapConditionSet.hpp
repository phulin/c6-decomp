#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <string>

namespace GameCore::Definition {

class BarbarianTribe_MapConditionSet : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21eab00
    void SetMapConditionSetType(const char * mapConditionSetType);
    // XP2 declaration 0x21eab40
    void SetTest(const char * test);
    // XP2 declaration 0x21eab80
    void SetTribeType(const char * tribeType);
    // XP2 declaration 0x2222b50
    BarbarianTribe_MapConditionSet();
    // XP2 declaration 0x2222bd0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2222be0
    void SetPriority(int32_t priority);
    // XP2 declaration 0x2278a70
    // XP2 declaration 0x2278ab0
    virtual ~BarbarianTribe_MapConditionSet();
    // XP2 declaration 0x2283c90
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2283cf0
    void SetTribeTypeReference(const GameCore::Definition::BarbarianTribe * tribeTypeReference);
    // XP2 declaration 0x22acf20
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x22ad450
    uint32_t GetTypeHash() const;
    // XP2 declaration 0x231ad80
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231adb0
    const char * GetTypeName() const;
    // XP2 declaration 0x263cfd0
    uint32_t GetTribeTypeHash() const;
    // XP2 declaration 0x263cfe0
    int32_t GetPriority() const;
    // XP2 declaration 0x263d020
    uint32_t GetMapConditionSetTypeHash() const;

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
