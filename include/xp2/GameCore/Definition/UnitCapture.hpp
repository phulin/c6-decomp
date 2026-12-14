#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class UnitCapture : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x221c7f0
    void SetBecomesUnitType(const char * becomesUnitType);
    // XP2 declaration 0x221c810
    void SetCapturedUnitType(const char * capturedUnitType);
    // XP2 declaration 0x2275680
    UnitCapture();
    // XP2 declaration 0x22756e0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x22815d0
    // XP2 declaration 0x2281600
    virtual ~UnitCapture();
    // XP2 declaration 0x2313380
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231ef80
    void ResolveProperties(Database::IDatabaseQuery1 * db);
    // XP2 declaration 0x2324030
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2324dd0
    void SetBecomeUnitReference(const GameCore::Definition::Unit * becomeUnitReference);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    String::Basic m_BecomesUnitType;  // 0x18
    String::Basic m_CapturedUnitType;  // 0x20
    const GameCore::Definition::Unit * m_BecomeUnitReference;  // 0x28
};

} // namespace xp2::GameCore::Definition
