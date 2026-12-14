#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class NamedOceanCivilization : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2203f70
    void SetCivilizationType(const char * civilizationType);
    // XP2 declaration 0x2203f90
    void SetNamedOceanType(const char * namedOceanType);
    // XP2 declaration 0x22404e0
    NamedOceanCivilization();
    // XP2 declaration 0x2240540
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227e490
    // XP2 declaration 0x227e4c0
    virtual ~NamedOceanCivilization();
    // XP2 declaration 0x229a2b0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x229a320
    void SetNamedOceanReference(const GameCore::Definition::NamedOcean * namedOceanReference);
    // XP2 declaration 0x22eb7f0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231d220
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    String::Basic m_CivilizationType;  // 0x18
    String::Basic m_NamedOceanType;  // 0x20
    const GameCore::Definition::NamedOcean * m_NamedOceanReference;  // 0x28
};

} // namespace xp2::GameCore::Definition
