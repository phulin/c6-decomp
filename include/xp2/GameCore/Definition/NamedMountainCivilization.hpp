#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class NamedMountainCivilization : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2203d20
    void SetCivilizationType(const char * civilizationType);
    // XP2 declaration 0x2203d40
    void SetNamedMountainType(const char * namedMountainType);
    // XP2 declaration 0x22401c0
    NamedMountainCivilization();
    // XP2 declaration 0x2240220
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227e3e0
    // XP2 declaration 0x227e410
    virtual ~NamedMountainCivilization();
    // XP2 declaration 0x229a1a0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x229a210
    void SetNamedMountainReference(const GameCore::Definition::NamedMountain * namedMountainReference);
    // XP2 declaration 0x22eacc0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231d1d0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    String::Basic m_CivilizationType;  // 0x18
    String::Basic m_NamedMountainType;  // 0x20
    const GameCore::Definition::NamedMountain * m_NamedMountainReference;  // 0x28
};

} // namespace xp2::GameCore::Definition
