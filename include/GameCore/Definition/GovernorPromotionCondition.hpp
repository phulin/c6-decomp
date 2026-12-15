#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class GovernorPromotionCondition : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_GovernorPromotionTypeHash{};
    std::string m_GovernorPromotionType{};
    std::optional<std::string> m_EarliestGameEra{};
    bool m_HiddenWithoutPrereqs{};
    const Era* m_EarliestGameEraReference{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    [[nodiscard]] std::uint32_t GetTypeHash() const;
    void SetIsHiddenWithoutPrereqs(bool hiddenWithoutPrereqs);
    void SetEarliestGameEraReference(const Era* earliestGameEraReference);

    [[nodiscard]] const Era* GetEarliestGameEraReference() const;

    [[nodiscard]] std::uint32_t GetGovernorPromotionTypeHash() const;

    void SetEarliestGameEra(const char * earliestGameEra);
    void SetGovernorPromotionType(const char * governorPromotionType);
    GovernorPromotionCondition();
    ~GovernorPromotionCondition() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}
