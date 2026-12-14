#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Unit_MODE : public IProperties {
public:
    std::string m_UnitType{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};

    // Linux XP2 RVA 0x2277270
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x23101f0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2277280
    void SetActionCharges(std::int32_t actionCharges) { m_ActionCharges = actionCharges; }

    std::uint32_t m_UnitTypeHash{};
    std::int32_t m_ActionCharges{};

    // Linux XP2 RVA 0x21d64a0
    [[nodiscard]] std::int32_t GetActionCharges() const { return m_ActionCharges; }
    // Linux XP2 RVA 0x21d7440
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_UnitTypeHash; }

    void SetUnitType(const char * unitType);
    // XP2 declaration 0x2277230
    static void Construct();
    // XP2 declaration 0x2281ae0
    // XP2 declaration 0x2281b10
    void Destruct();
    // XP2 declaration 0x231ed20
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}
