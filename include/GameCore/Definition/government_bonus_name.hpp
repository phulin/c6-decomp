#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class GovernmentBonusName : public IProperties {
public:
    std::string m_GovernmentBonusType{};

    std::int32_t m_DatabaseRowId{};

    // Linux XP2 RVA 0x2236340
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22d2800
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_GovernmentBonusTypeHash{};

    // Linux XP2 RVA 0x295c9c0
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x22d2d30
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_GovernmentBonusTypeHash; }

    void SetGovernmentBonusType(const char * governmentBonusType);
    // XP2 declaration 0x2236300
    static void Construct();
    // XP2 declaration 0x227c5b0
    // XP2 declaration 0x227c5e0
    void Destruct();
    // XP2 declaration 0x231c3d0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}
