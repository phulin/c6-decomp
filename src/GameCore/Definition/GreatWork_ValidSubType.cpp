#include "GameCore/Definition/GreatWork_ValidSubType.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fe120
void GreatWork_ValidSubType::SetGreatWorkObjectType(const char* greatWorkObjectType) {
    m_GreatWorkObjectType = greatWorkObjectType ? greatWorkObjectType : "";
    m_GreatWorkObjectTypeHash = greatWorkObjectType ? GameCore::Utilities::MakeHash(greatWorkObjectType) : 0;
}

// Linux XP2 RVA 0x21fe160
void GreatWork_ValidSubType::SetGreatWorkSlotType(const char* greatWorkSlotType) {
    m_GreatWorkSlotType = greatWorkSlotType ? greatWorkSlotType : "";
    m_GreatWorkSlotTypeHash = greatWorkSlotType ? GameCore::Utilities::MakeHash(greatWorkSlotType) : 0;
}

// Linux XP2 RVA 0x22393d0
GreatWork_ValidSubType::GreatWork_ValidSubType() = default;

// Linux XP2 RVA 0x227d040
// Linux XP2 RVA 0x227d070
GreatWork_ValidSubType::~GreatWork_ValidSubType() = default;

// Linux XP2 RVA 0x231c840
void GreatWork_ValidSubType::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2296930
    [[nodiscard]] std::int32_t GreatWork_ValidSubType::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2239430
    void GreatWork_ValidSubType::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22da0b0
    void GreatWork_ValidSubType::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x205ae10
    [[nodiscard]] const GreatWorkObjectType* GreatWork_ValidSubType::GetObjectReference() const { return m_ObjectReference; }

    // Linux XP2 RVA 0x2296950
    void GreatWork_ValidSubType::SetObjectReference(const GreatWorkObjectType* objectReference) { m_ObjectReference = objectReference; }

    // Linux XP2 RVA 0x205adf0
    [[nodiscard]] const GreatWorkSlotType* GreatWork_ValidSubType::GetSlotReference() const { return m_SlotReference; }

    // Linux XP2 RVA 0x22969e0
    void GreatWork_ValidSubType::SetSlotReference(const GreatWorkSlotType* slotReference) { m_SlotReference = slotReference; }

    // Linux XP2 RVA 0x297abe0
    [[nodiscard]] std::uint32_t GreatWork_ValidSubType::GetGreatWorkObjectTypeHash() const { return m_GreatWorkObjectTypeHash; }

    // Linux XP2 RVA 0x297abd0
    [[nodiscard]] std::uint32_t GreatWork_ValidSubType::GetGreatWorkSlotTypeHash() const { return m_GreatWorkSlotTypeHash; }

}
