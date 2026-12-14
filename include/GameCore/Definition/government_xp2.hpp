#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Government_XP2 : public IProperties {
public:
    std::uint32_t m_GovernmentTypeHash{};
    std::int32_t m_Favor{};

    // Linux XP2 RVA 0x21d5bf0
    [[nodiscard]] std::int32_t GetFavor() const { return m_Favor; }
    // Linux XP2 RVA 0x21d6fc0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_GovernmentTypeHash; }

public:
    // XP2 declaration 0x21fb2e0
    void SetGovernmentType(const char * governmentType);
    // XP2 declaration 0x22367f0
    static void Construct();
    // XP2 declaration 0x2236830
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2236840
    void SetFavor(int32_t favor);
    // XP2 declaration 0x227c6f0
    // XP2 declaration 0x227c720
    void Destruct();
    // XP2 declaration 0x22d1fe0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231c370
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231c3a0
    const char * GetTypeName() const;
};
}
