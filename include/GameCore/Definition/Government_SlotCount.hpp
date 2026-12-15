#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Government_SlotCount : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_GovernmentTypeHash{};
    std::int32_t m_NumSlots{};
    std::string m_GovernmentSlotType{};
    std::string m_GovernmentType{};
    const Government* m_GovernmentReference{};
    const GovernmentSlot* m_SlotReference{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetNumSlots(std::int32_t numSlots);
    void SetGovernmentReference(const Government* governmentReference);
    void SetSlotReference(const GovernmentSlot* slotReference);

    [[nodiscard]] const GovernmentSlot* GetSlotReference() const;

    [[nodiscard]] std::int32_t GetNumSlots() const;

    void SetGovernmentSlotType(const char * governmentSlotType);
    void SetGovernmentType(const char * governmentType);
    Government_SlotCount();
    ~Government_SlotCount() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
