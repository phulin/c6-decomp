#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class GreatWork_ValidSubType : public IProperties {
public:
    std::uint32_t m_GreatWorkObjectTypeHash{};
    std::uint32_t m_GreatWorkSlotTypeHash{};

    // Linux XP2 RVA 0x297abe0
    [[nodiscard]] std::uint32_t GetGreatWorkObjectTypeHash() const { return m_GreatWorkObjectTypeHash; }
    // Linux XP2 RVA 0x297abd0
    [[nodiscard]] std::uint32_t GetGreatWorkSlotTypeHash() const { return m_GreatWorkSlotTypeHash; }

public:
    // XP2 declaration 0x205adf0
    const GameCore::Definition::GreatWorkSlotType * GetSlotReference() const;
    // XP2 declaration 0x205ae10
    const GameCore::Definition::GreatWorkObjectType * GetObjectReference() const;
    // XP2 declaration 0x21fe120
    void SetGreatWorkObjectType(const char * greatWorkObjectType);
    // XP2 declaration 0x21fe160
    void SetGreatWorkSlotType(const char * greatWorkSlotType);
    // XP2 declaration 0x22393d0
    static void Construct();
    // XP2 declaration 0x2239430
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227d040
    // XP2 declaration 0x227d070
    void Destruct();
    // XP2 declaration 0x2296930
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2296950
    void SetObjectReference(const GameCore::Definition::GreatWorkObjectType * objectReference);
    // XP2 declaration 0x22969e0
    void SetSlotReference(const GameCore::Definition::GreatWorkSlotType * slotReference);
    // XP2 declaration 0x22da0b0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231c840
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
