#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class GreatWorkSlotType : public IProperties {
public:
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_GreatWorkSlotTypeHash{};

    // Linux XP2 RVA 0x205ae00
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x22db710
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_GreatWorkSlotTypeHash; }

public:
    // XP2 declaration 0x21fdc40
    void SetGreatWorkSlotType(const char * greatWorkSlotType);
    // XP2 declaration 0x2239280
    static void Construct();
    // XP2 declaration 0x22392c0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227cf40
    // XP2 declaration 0x227cf70
    void Destruct();
    // XP2 declaration 0x22969d0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x22db1e0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231c8e0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231c910
    const char * GetTypeName() const;
};
}
