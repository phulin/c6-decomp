#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Happiness_XP1 : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};

    // Linux XP2 RVA 0x2239900
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22dc240
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2239910
    void SetIdentityPerTurnChange(std::int32_t identityPerTurnChange) { m_IdentityPerTurnChange = identityPerTurnChange; }

    std::uint32_t m_HappinessTypeHash{};
    std::int32_t m_IdentityPerTurnChange{};

    // Linux XP2 RVA 0x2be5940
    [[nodiscard]] std::int32_t GetIdentityPerTurnChange() const { return m_IdentityPerTurnChange; }
    // Linux XP2 RVA 0x22dc770
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_HappinessTypeHash; }

    // XP2 declaration 0x21fe680
    void SetHappinessType(const char * happinessType);
    // XP2 declaration 0x22398c0
    static void Construct();
    // XP2 declaration 0x227d150
    // XP2 declaration 0x227d180
    void Destruct();
    // XP2 declaration 0x231c9a0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231c9d0
    const char * GetTypeName() const;
};
}
