#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class UnitReplace : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x221de70
    void SetCivUniqueUnitType(const char * civUniqueUnitType);
    // XP2 declaration 0x221deb0
    void SetReplacesUnitType(const char * replacesUnitType);
    // XP2 declaration 0x2276a30
    UnitReplace();
    // XP2 declaration 0x2276a90
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2281990
    // XP2 declaration 0x22819c0
    virtual ~UnitReplace();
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
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_CivUniqueUnitTypeHash;  // 0x18
    String::Basic m_CivUniqueUnitType;  // 0x20
    String::Basic m_ReplacesUnitType;  // 0x28
    const GameCore::Definition::Unit * m_BaseUnitReference;  // 0x30
    const GameCore::Definition::Unit * m_ReplacementUnitReference;  // 0x38
};

} // namespace xp2::GameCore::Definition
