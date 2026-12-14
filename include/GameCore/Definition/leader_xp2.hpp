#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Leader_XP2 : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    bool m_OceanStart{};

    // Linux XP2 RVA 0x223e110
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22e2a90
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x223e120
    void SetIsOceanStart(bool oceanStart) { m_OceanStart = oceanStart; }

    std::optional<std::string> m_MinorCivBonusType{};

    // Linux XP2 RVA 0x2b35350
    [[nodiscard]] const char* GetMinorCivBonusType() const { return m_MinorCivBonusType ? m_MinorCivBonusType->c_str() : nullptr; }

    std::uint32_t m_LeaderTypeHash{};

    // Linux XP2 RVA 0x22e2fc0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_LeaderTypeHash; }

    // XP2 declaration 0x22017b0
    void SetLeaderType(const char * leaderType);
    // XP2 declaration 0x22017f0
    void SetMinorCivBonusType(const char * minorCivBonusType);
    // XP2 declaration 0x223e0b0
    static void Construct();
    // XP2 declaration 0x227dc80
    // XP2 declaration 0x227dcb0
    void Destruct();
    // XP2 declaration 0x231ccf0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231cd20
    const char * GetTypeName() const;
};
}
