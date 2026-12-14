#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class TargetType : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};

    // Linux XP2 RVA 0x22709b0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x2309660
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_TargetTypeHash{};

    // Linux XP2 RVA 0x2169a20
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x2169c40
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_TargetTypeHash; }

    // XP2 declaration 0x213d7a0
    const char * GetTargetType() const;
    // XP2 declaration 0x22193e0
    void SetTargetType(const char * targetType);
    // XP2 declaration 0x2270970
    static void Construct();
    // XP2 declaration 0x2280a10
    // XP2 declaration 0x2280a40
    void Destruct();
    // XP2 declaration 0x231e800
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231e830
    const char * GetTypeName() const;
};
}
