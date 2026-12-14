#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class AiScoutUse : public IProperties {
public:
    std::string m_ScoutUseType{};

    std::int32_t m_DatabaseRowId{};

    // Linux XP2 RVA 0x210f9c0
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2221850
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22a9a90
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_ScoutUseTypeHash{};

    // Linux XP2 RVA 0x210f9b0
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x2151410
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_ScoutUseTypeHash; }

    void SetScoutUseType(const char * scoutUseType);
    // XP2 declaration 0x2221810
    static void Construct();
    // XP2 declaration 0x2278510
    // XP2 declaration 0x2278540
    void Destruct();
    // XP2 declaration 0x231ab50
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}
