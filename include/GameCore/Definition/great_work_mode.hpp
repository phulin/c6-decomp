#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class GreatWork_MODE : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};

    // Linux XP2 RVA 0x22393c0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22d98a0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    std::uint32_t m_GreatWorkTypeHash{};
    std::uint32_t m_RequiredGovernorHash{};

    // Linux XP2 RVA 0x297aa40
    [[nodiscard]] std::uint32_t GetRequiredGovernorHash() const { return m_RequiredGovernorHash; }
    // Linux XP2 RVA 0x22d9dd0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_GreatWorkTypeHash; }

    // XP2 declaration 0x21fdf80
    void SetGreatWorkType(const char * greatWorkType);
    // XP2 declaration 0x21fdfc0
    void SetRequiredGovernor(const char * requiredGovernor);
    // XP2 declaration 0x2239360
    static void Construct();
    // XP2 declaration 0x227cff0
    // XP2 declaration 0x227d020
    void Destruct();
    // XP2 declaration 0x231c800
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231c830
    const char * GetTypeName() const;
};
}
