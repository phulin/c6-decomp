#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class UnitCapture : public IProperties {
public:
    const Unit* m_BecomeUnitReference{};

    // Linux XP2 RVA 0x21d65e0
    [[nodiscard]] const Unit* GetBecomeUnitReference() const { return m_BecomeUnitReference; }

public:
    // XP2 declaration 0x221c7f0
    void SetBecomesUnitType(const char * becomesUnitType);
    // XP2 declaration 0x221c810
    void SetCapturedUnitType(const char * capturedUnitType);
    // XP2 declaration 0x2275680
    static void Construct();
    // XP2 declaration 0x22756e0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x22815d0
    // XP2 declaration 0x2281600
    void Destruct();
    // XP2 declaration 0x2313380
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231ef80
    void ResolveProperties(Database::IDatabaseQuery1 * db);
    // XP2 declaration 0x2324030
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2324dd0
    void SetBecomeUnitReference(const GameCore::Definition::Unit * becomeUnitReference);
};
}
