#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {

class BarbarianTribeForce : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21e9f70
    void SetAttackForceType(const char * attackForceType);
    // XP2 declaration 0x21e9f90
    void SetSpecificTribeType(const char * specificTribeType);
    // XP2 declaration 0x21e9ff0
    void SetTribeType(const char * tribeType);
    // XP2 declaration 0x22224e0
    BarbarianTribeForce();
    // XP2 declaration 0x2222560
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x22788c0
    // XP2 declaration 0x2278900
    virtual ~BarbarianTribeForce();
    // XP2 declaration 0x22ada30
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231ae10
    void ResolveProperties(Database::IDatabaseQuery1 * db);

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::string m_AttackForceType;  // 0x18
    std::optional<std::string> m_SpecificTribeType;  // 0x20
    std::optional<std::string> m_TribeType;  // 0x30
};

} // namespace GameCore::Definition
