#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class GovernorPromotionModifier : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::string m_GovernorPromotionType{};
    std::string m_ModifierId{};
    const GovernorPromotion* m_GovernorPromotionReference{};

    // Linux XP2 RVA 0x2295a80
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x22371e0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22d6bf0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2295aa0
    void SetGovernorPromotionReference(const GovernorPromotion* governorPromotionReference) { m_GovernorPromotionReference = governorPromotionReference; }

    // Linux XP2 RVA 0x242fa80
    [[nodiscard]] const GovernorPromotion* GetGovernorPromotionReference() const { return m_GovernorPromotionReference; }
    // Linux XP2 RVA 0x242fa90
    [[nodiscard]] const char* GetModifierId() const { return m_ModifierId.c_str(); }

    void SetGovernorPromotionType(const char * governorPromotionType);
    void SetModifierId(const char * modifierId);
    GovernorPromotionModifier();
    ~GovernorPromotionModifier() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
