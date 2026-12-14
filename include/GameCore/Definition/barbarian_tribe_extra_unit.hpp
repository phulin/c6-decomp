#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class BarbarianTribe_ExtraUnit : public IProperties {
public:
    std::string m_UnitType{};

    // Linux XP2 RVA 0x28298d0
    [[nodiscard]] const char* GetUnitType() const { return m_UnitType.c_str(); }

    std::uint32_t m_TribeTypeHash{};
    std::int32_t m_Number{};

    // Linux XP2 RVA 0x28298e0
    [[nodiscard]] std::int32_t GetNumber() const { return m_Number; }
    // Linux XP2 RVA 0x28298b0
    [[nodiscard]] std::uint32_t GetTribeTypeHash() const { return m_TribeTypeHash; }

public:
    // XP2 declaration 0x21ea630
    void SetTribeType(const char * tribeType);
    // XP2 declaration 0x21ea670
    void SetUnitType(const char * unitType);
    // XP2 declaration 0x2222910
    static void Construct();
    // XP2 declaration 0x2222970
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2222980
    void SetNumber(int32_t number);
    // XP2 declaration 0x22789c0
    // XP2 declaration 0x22789f0
    void Destruct();
    // XP2 declaration 0x22ac900
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231ad60
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
