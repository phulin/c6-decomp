#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class GovernmentBonusName : public IProperties {
public:
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_GovernmentBonusTypeHash{};

    // Linux XP2 RVA 0x295c9c0
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x22d2d30
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_GovernmentBonusTypeHash; }

public:
    // XP2 declaration 0x21fae50
    void SetGovernmentBonusType(const char * governmentBonusType);
    // XP2 declaration 0x2236300
    static void Construct();
    // XP2 declaration 0x2236340
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227c5b0
    // XP2 declaration 0x227c5e0
    void Destruct();
    // XP2 declaration 0x22d2800
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231c3d0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231c400
    const char * GetTypeName() const;
};
}
