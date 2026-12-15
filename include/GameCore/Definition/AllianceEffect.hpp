#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {

class AllianceEffect : public GameCore::Definition::IProperties {
public:
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetLevelRequirement(std::int32_t levelRequirement);

    void SetAllianceType(const char * allianceType);
    void SetModifierID(const char * modifierID);
    AllianceEffect();
    virtual ~AllianceEffect();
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
