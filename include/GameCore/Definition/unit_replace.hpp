#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class UnitReplace : public IProperties {
public:
    const Unit* m_BaseUnitReference{};
    const Unit* m_ReplacementUnitReference{};

    // Linux XP2 RVA 0x294d1f0
    [[nodiscard]] const Unit* GetBaseUnitReference() const { return m_BaseUnitReference; }
    // Linux XP2 RVA 0x26aeb80
    [[nodiscard]] const Unit* GetReplacementUnitReference() const { return m_ReplacementUnitReference; }

public:
    // XP2 declaration 0x221de70
    void SetCivUniqueUnitType(const char * civUniqueUnitType);
    // XP2 declaration 0x221deb0
    void SetReplacesUnitType(const char * replacesUnitType);
    // XP2 declaration 0x2276a30
    static void Construct();
    // XP2 declaration 0x2276a90
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2281990
    // XP2 declaration 0x22819c0
    void Destruct();
    // XP2 declaration 0x2316250
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x2316780
    uint32_t GetTypeHash() const;
    // XP2 declaration 0x231f1a0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231f1d0
    const char * GetTypeName() const;
    // XP2 declaration 0x23245c0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x23256c0
    void SetBaseUnitReference(const GameCore::Definition::Unit * baseUnitReference);
    // XP2 declaration 0x23256f0
    void SetReplacementUnitReference(const GameCore::Definition::Unit * replacementUnitReference);
};
}
