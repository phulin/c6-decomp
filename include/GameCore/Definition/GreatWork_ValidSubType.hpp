#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/IProperties.hpp"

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

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    [[nodiscard]] const GreatWorkObjectType* GetObjectReference() const;
    void SetObjectReference(const GreatWorkObjectType* objectReference);
    [[nodiscard]] const GreatWorkSlotType* GetSlotReference() const;
    void SetSlotReference(const GreatWorkSlotType* slotReference);

    [[nodiscard]] std::uint32_t GetGreatWorkObjectTypeHash() const;
    [[nodiscard]] std::uint32_t GetGreatWorkSlotTypeHash() const;

    void SetGreatWorkObjectType(const char * greatWorkObjectType);
    void SetGreatWorkSlotType(const char * greatWorkSlotType);
    GreatWork_ValidSubType();
    ~GreatWork_ValidSubType() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
