#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <string>

namespace GameCore::Definition {

class UnitAbilityModifier : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x20dfbf0
    const char * GetModifierId() const;
    // XP2 declaration 0x221c420
    void SetModifierId(const char * modifierId);
    // XP2 declaration 0x221c440
    void SetUnitAbilityType(const char * unitAbilityType);
    // XP2 declaration 0x2275410
    UnitAbilityModifier();
    // XP2 declaration 0x2275470
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x22814e0
    // XP2 declaration 0x2281510
    virtual ~UnitAbilityModifier();
    // XP2 declaration 0x2312570
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231eec0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
    // XP2 declaration 0x2324a40
    int32_t GetDatabaseRowId() const;

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::string m_ModifierId;  // 0x18
    std::string m_UnitAbilityType;  // 0x20
};

} // namespace GameCore::Definition
