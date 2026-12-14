#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class BarbarianTribe_ExtraUnit : public IProperties {
public:
    std::string m_TribeType{};
    std::uint32_t m_UnitTypeHash{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};

    // Linux XP2 RVA 0x2222970
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22ac900
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2222980
    void SetNumber(std::int32_t number) { m_Number = number; }

    std::string m_UnitType{};

    // Linux XP2 RVA 0x28298d0
    [[nodiscard]] const char* GetUnitType() const { return m_UnitType.c_str(); }

    std::uint32_t m_TribeTypeHash{};
    std::int32_t m_Number{};

    // Linux XP2 RVA 0x28298e0
    [[nodiscard]] std::int32_t GetNumber() const { return m_Number; }
    // Linux XP2 RVA 0x28298b0
    [[nodiscard]] std::uint32_t GetTribeTypeHash() const { return m_TribeTypeHash; }

    void SetTribeType(const char * tribeType);
    void SetUnitType(const char * unitType);
    // XP2 declaration 0x2222910
    static void Construct();
    // XP2 declaration 0x22789c0
    // XP2 declaration 0x22789f0
    void Destruct();
    // XP2 declaration 0x231ad60
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
