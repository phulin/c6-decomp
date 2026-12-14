#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class PseudoYield : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x206f390
    float GetDefaultValue() const;
    // XP2 declaration 0x210f090
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x22078c0
    void SetPseudoYieldType(const char * pseudoYieldType);
    // XP2 declaration 0x22441b0
    PseudoYield();
    // XP2 declaration 0x22441f0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2244200
    void SetDefaultValue(float defaultValue);
    // XP2 declaration 0x227f000
    // XP2 declaration 0x227f030
    virtual ~PseudoYield();
    // XP2 declaration 0x22f5130
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231d7e0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231d810
    const char * GetTypeName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_PseudoYieldTypeHash;  // 0x18
    float m_DefaultValue;  // 0x1c
    String::Basic m_PseudoYieldType;  // 0x20
};

} // namespace xp2::GameCore::Definition
