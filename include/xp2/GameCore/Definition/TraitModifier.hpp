#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class TraitModifier : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x221a380
    void SetModifierId(const char * modifierId);
    // XP2 declaration 0x221a3c0
    void SetTraitType(const char * traitType);
    // XP2 declaration 0x2272b40
    TraitModifier();
    // XP2 declaration 0x2272ba0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2280f70
    // XP2 declaration 0x2280fa0
    virtual ~TraitModifier();
    // XP2 declaration 0x230d000
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231eac0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
    // XP2 declaration 0x23233a0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x29156b0
    uint32_t GetModifierIdHash() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_ModifierIdHash;  // 0x18
    String::Basic m_ModifierId;  // 0x20
    String::Basic m_TraitType;  // 0x28
};

} // namespace xp2::GameCore::Definition
