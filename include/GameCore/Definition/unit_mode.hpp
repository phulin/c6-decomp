#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Unit_MODE : public IProperties {
public:
    std::uint32_t m_UnitTypeHash{};
    std::int32_t m_ActionCharges{};

    // Linux XP2 RVA 0x21d64a0
    [[nodiscard]] std::int32_t GetActionCharges() const { return m_ActionCharges; }
    // Linux XP2 RVA 0x21d7440
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_UnitTypeHash; }

public:
    // XP2 declaration 0x221e490
    void SetUnitType(const char * unitType);
    // XP2 declaration 0x2277230
    static void Construct();
    // XP2 declaration 0x2277270
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2277280
    void SetActionCharges(int32_t actionCharges);
    // XP2 declaration 0x2281ae0
    // XP2 declaration 0x2281b10
    void Destruct();
    // XP2 declaration 0x23101f0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231ed20
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231ed50
    const char * GetTypeName() const;
};
}
