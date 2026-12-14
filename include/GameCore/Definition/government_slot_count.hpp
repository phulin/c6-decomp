#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Government_SlotCount : public IProperties {
public:
    std::string m_GovernmentSlotType{};
    std::string m_GovernmentType{};
    std::uint32_t m_GovernmentTypeHash{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    const Government* m_GovernmentReference{};

    // Linux XP2 RVA 0x2294a60
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x22365d0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22d1cc0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x22365e0
    void SetNumSlots(std::int32_t numSlots) { m_NumSlots = numSlots; }
    // Linux XP2 RVA 0x2294e60
    void SetGovernmentReference(const Government* governmentReference) { m_GovernmentReference = governmentReference; }
    // Linux XP2 RVA 0x2294ef0
    void SetSlotReference(const GovernmentSlot* slotReference) { m_SlotReference = slotReference; }

    const GovernmentSlot* m_SlotReference{};

    // Linux XP2 RVA 0x21d5bb0
    [[nodiscard]] const GovernmentSlot* GetSlotReference() const { return m_SlotReference; }

    std::int32_t m_NumSlots{};

    // Linux XP2 RVA 0x21d5ba0
    [[nodiscard]] std::int32_t GetNumSlots() const { return m_NumSlots; }

    void SetGovernmentSlotType(const char * governmentSlotType);
    void SetGovernmentType(const char * governmentType);
    // XP2 declaration 0x2236570
    static void Construct();
    // XP2 declaration 0x227c6a0
    // XP2 declaration 0x227c6d0
    void Destruct();
    // XP2 declaration 0x231c340
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
