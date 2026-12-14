#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <string>

namespace GameCore::Definition {

class UnitAbilityModifier : public GameCore::Definition::IProperties {
public:
    // Linux XP2 RVA 0x2324a40
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2275470
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x2312570
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // XP2 declaration 0x20dfbf0
    const char * GetModifierId() const;
    // XP2 declaration 0x221c420
    void SetModifierId(const char * modifierId);
    // XP2 declaration 0x221c440
    void SetUnitAbilityType(const char * unitAbilityType);
    UnitAbilityModifier();
    virtual ~UnitAbilityModifier();
    // XP2 declaration 0x231eec0
    void ResolveProperties(Database::IDatabaseQuery1 * db);

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::string m_ModifierId;  // 0x18
    std::string m_UnitAbilityType;  // 0x20
};

} // namespace GameCore::Definition
