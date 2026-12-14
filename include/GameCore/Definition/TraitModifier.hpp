#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <string>

namespace GameCore::Definition {

class TraitModifier : public GameCore::Definition::IProperties {
public:
    // Linux XP2 RVA 0x23233a0
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2272ba0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x230d000
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x29156b0
    [[nodiscard]] std::uint32_t GetModifierIdHash() const { return m_ModifierIdHash; }

    // XP2 declaration 0x221a380
    void SetModifierId(const char * modifierId);
    // XP2 declaration 0x221a3c0
    void SetTraitType(const char * traitType);
    TraitModifier();
    virtual ~TraitModifier();
    // XP2 declaration 0x231eac0
    void ResolveProperties(Database::IDatabaseQuery1 * db);

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::uint32_t m_ModifierIdHash;  // 0x18
    std::string m_ModifierId;  // 0x20
    std::string m_TraitType;  // 0x28
};

} // namespace GameCore::Definition
