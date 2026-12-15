#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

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

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetGovernorPromotionReference(const GovernorPromotion* governorPromotionReference);

    [[nodiscard]] const GovernorPromotion* GetGovernorPromotionReference() const;
    [[nodiscard]] const char* GetModifierId() const;

    void SetGovernorPromotionType(const char * governorPromotionType);
    void SetModifierId(const char * modifierId);
    GovernorPromotionModifier();
    ~GovernorPromotionModifier() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
