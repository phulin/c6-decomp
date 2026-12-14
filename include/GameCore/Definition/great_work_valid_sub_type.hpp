#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class GreatWork_ValidSubType : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_GreatWorkObjectTypeHash{};
    std::uint32_t m_GreatWorkSlotTypeHash{};
    std::string m_GreatWorkObjectType{};
    std::string m_GreatWorkSlotType{};
    const GreatWorkObjectType* m_ObjectReference{};
    const GreatWorkSlotType* m_SlotReference{};

    // Linux XP2 RVA 0x2296930
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2239430
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22da0b0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x205ae10
    [[nodiscard]] const GreatWorkObjectType* GetObjectReference() const { return m_ObjectReference; }
    // Linux XP2 RVA 0x2296950
    void SetObjectReference(const GreatWorkObjectType* objectReference) { m_ObjectReference = objectReference; }
    // Linux XP2 RVA 0x205adf0
    [[nodiscard]] const GreatWorkSlotType* GetSlotReference() const { return m_SlotReference; }
    // Linux XP2 RVA 0x22969e0
    void SetSlotReference(const GreatWorkSlotType* slotReference) { m_SlotReference = slotReference; }

    // Linux XP2 RVA 0x297abe0
    [[nodiscard]] std::uint32_t GetGreatWorkObjectTypeHash() const { return m_GreatWorkObjectTypeHash; }
    // Linux XP2 RVA 0x297abd0
    [[nodiscard]] std::uint32_t GetGreatWorkSlotTypeHash() const { return m_GreatWorkSlotTypeHash; }

    void SetGreatWorkObjectType(const char * greatWorkObjectType);
    void SetGreatWorkSlotType(const char * greatWorkSlotType);
    GreatWork_ValidSubType();
    ~GreatWork_ValidSubType() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
