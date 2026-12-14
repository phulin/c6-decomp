#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Government_SlotCount : public IProperties {
public:
    const GovernmentSlot* m_SlotReference{};

    // Linux XP2 RVA 0x21d5bb0
    [[nodiscard]] const GovernmentSlot* GetSlotReference() const { return m_SlotReference; }

    std::int32_t m_NumSlots{};

    // Linux XP2 RVA 0x21d5ba0
    [[nodiscard]] std::int32_t GetNumSlots() const { return m_NumSlots; }

public:
    // XP2 declaration 0x21fb180
    void SetGovernmentSlotType(const char * governmentSlotType);
    // XP2 declaration 0x21fb1a0
    void SetGovernmentType(const char * governmentType);
    // XP2 declaration 0x2236570
    static void Construct();
    // XP2 declaration 0x22365d0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x22365e0
    void SetNumSlots(int32_t numSlots);
    // XP2 declaration 0x227c6a0
    // XP2 declaration 0x227c6d0
    void Destruct();
    // XP2 declaration 0x2294a60
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2294e60
    void SetGovernmentReference(const GameCore::Definition::Government * governmentReference);
    // XP2 declaration 0x2294ef0
    void SetSlotReference(const GameCore::Definition::GovernmentSlot * slotReference);
    // XP2 declaration 0x22d1cc0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231c340
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
