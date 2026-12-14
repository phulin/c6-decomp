#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/i_properties.hpp"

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

    // Linux XP2 RVA 0x2239900
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22dc240
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2239910
    void SetIdentityPerTurnChange(std::int32_t identityPerTurnChange) { m_IdentityPerTurnChange = identityPerTurnChange; }

    // Linux XP2 RVA 0x2be5940
    [[nodiscard]] std::int32_t GetIdentityPerTurnChange() const { return m_IdentityPerTurnChange; }
    // Linux XP2 RVA 0x22dc770
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_HappinessTypeHash; }

    void SetHappinessType(const char * happinessType);
    Happiness_XP1();
    ~Happiness_XP1() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}
