#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class GreatWorkSlotType : public IProperties {
public:
    std::string m_GreatWorkSlotType{};

    std::int32_t m_DatabaseRowId{};

    // Linux XP2 RVA 0x22969d0
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x22392c0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22db1e0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_GreatWorkSlotTypeHash{};

    // Linux XP2 RVA 0x205ae00
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x22db710
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_GreatWorkSlotTypeHash; }

    void SetGreatWorkSlotType(const char * greatWorkSlotType);
    // XP2 declaration 0x2239280
    static void Construct();
    // XP2 declaration 0x227cf40
    // XP2 declaration 0x227cf70
    void Destruct();
    // XP2 declaration 0x231c8e0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}
