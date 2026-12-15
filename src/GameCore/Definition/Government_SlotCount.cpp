#include "GameCore/Definition/Government_SlotCount.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fb180
void Government_SlotCount::SetGovernmentSlotType(const char* governmentSlotType) {
    m_GovernmentSlotType = governmentSlotType ? governmentSlotType : "";
}

// Linux XP2 RVA 0x21fb1a0
void Government_SlotCount::SetGovernmentType(const char* governmentType) {
    m_GovernmentType = governmentType ? governmentType : "";
    m_GovernmentTypeHash = governmentType ? GameCore::Utilities::MakeHash(governmentType) : 0;
}

// Linux XP2 RVA 0x2236570
Government_SlotCount::Government_SlotCount() = default;

// Linux XP2 RVA 0x227c6a0
// Linux XP2 RVA 0x227c6d0
Government_SlotCount::~Government_SlotCount() = default;

// Linux XP2 RVA 0x231c340
void Government_SlotCount::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2294a60
    [[nodiscard]] std::int32_t Government_SlotCount::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x22365d0
    void Government_SlotCount::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22d1cc0
    void Government_SlotCount::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x22365e0
    void Government_SlotCount::SetNumSlots(std::int32_t numSlots) { m_NumSlots = numSlots; }

    // Linux XP2 RVA 0x2294e60
    void Government_SlotCount::SetGovernmentReference(const Government* governmentReference) { m_GovernmentReference = governmentReference; }

    // Linux XP2 RVA 0x2294ef0
    void Government_SlotCount::SetSlotReference(const GovernmentSlot* slotReference) { m_SlotReference = slotReference; }

    // Linux XP2 RVA 0x21d5bb0
    [[nodiscard]] const GovernmentSlot* Government_SlotCount::GetSlotReference() const { return m_SlotReference; }

    // Linux XP2 RVA 0x21d5ba0
    [[nodiscard]] std::int32_t Government_SlotCount::GetNumSlots() const { return m_NumSlots; }

}
