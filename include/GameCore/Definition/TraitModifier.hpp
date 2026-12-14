#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <string>

namespace GameCore::Definition {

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
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::uint32_t m_ModifierIdHash;  // 0x18
    std::string m_ModifierId;  // 0x20
    std::string m_TraitType;  // 0x28
};

} // namespace GameCore::Definition
