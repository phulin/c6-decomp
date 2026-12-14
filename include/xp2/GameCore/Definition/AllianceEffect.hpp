#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class AllianceEffect : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21e8fb0
    void SetAllianceType(const char * allianceType);
    // XP2 declaration 0x21e9010
    void SetModifierID(const char * modifierID);
    // XP2 declaration 0x2221a30
    AllianceEffect();
    // XP2 declaration 0x2221a90
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2221aa0
    void SetLevelRequirement(int32_t levelRequirement);
    // XP2 declaration 0x2278600
    // XP2 declaration 0x2278630
    virtual ~AllianceEffect();
    // XP2 declaration 0x22aaa90
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231ac20
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    int32_t m_LevelRequirement;  // 0x18
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_AllianceType;  // 0x20
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_ModifierID;  // 0x30
};

} // namespace xp2::GameCore::Definition
