#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {

class AllianceEffect : public GameCore::Definition::IProperties {
public:
    // Linux XP2 RVA 0x2221a90
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22aaa90
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2221aa0
    void SetLevelRequirement(std::int32_t levelRequirement) { m_LevelRequirement = levelRequirement; }

    // XP2 declaration 0x21e8fb0
    void SetAllianceType(const char * allianceType);
    // XP2 declaration 0x21e9010
    void SetModifierID(const char * modifierID);
    AllianceEffect();
    virtual ~AllianceEffect();
    // XP2 declaration 0x231ac20
    void ResolveProperties(Database::IDatabaseQuery1 * db);

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::int32_t m_LevelRequirement;  // 0x18
    std::optional<std::string> m_AllianceType;  // 0x20
    std::optional<std::string> m_ModifierID;  // 0x30
};

} // namespace GameCore::Definition
