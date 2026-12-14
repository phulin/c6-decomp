#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class DistrictReplace : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21f5320
    void SetCivUniqueDistrictType(const char * civUniqueDistrictType);
    // XP2 declaration 0x21f5360
    void SetReplacesDistrictType(const char * replacesDistrictType);
    // XP2 declaration 0x222ffb0
    DistrictReplace();
    // XP2 declaration 0x2230010
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227b0a0
    // XP2 declaration 0x227b0d0
    virtual ~DistrictReplace();
    // XP2 declaration 0x228f240
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x228f9d0
    void SetBaseDistrictReference(const GameCore::Definition::District * baseDistrictReference);
    // XP2 declaration 0x228fa00
    void SetReplacementDistrictReference(const GameCore::Definition::District * replacementDistrictReference);
    // XP2 declaration 0x22c4d90
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231bb40
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231bb70
    const char * GetTypeName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_CivUniqueDistrictTypeHash;  // 0x18
    String::Basic m_CivUniqueDistrictType;  // 0x20
    String::Basic m_ReplacesDistrictType;  // 0x28
    const GameCore::Definition::District * m_BaseDistrictReference;  // 0x30
    const GameCore::Definition::District * m_ReplacementDistrictReference;  // 0x38
};

} // namespace xp2::GameCore::Definition
