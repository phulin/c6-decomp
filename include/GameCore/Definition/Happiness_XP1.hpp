#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Happiness_XP1 : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_HappinessTypeHash{};
    std::int32_t m_IdentityPerTurnChange{};
    std::string m_HappinessType{};

    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetIdentityPerTurnChange(std::int32_t identityPerTurnChange);

    [[nodiscard]] std::int32_t GetIdentityPerTurnChange() const;
    [[nodiscard]] std::uint32_t GetTypeHash() const;

    void SetHappinessType(const char * happinessType);
    Happiness_XP1();
    ~Happiness_XP1() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}
