#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class NamedLakeCivilization : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2203ad0
    void SetCivilizationType(const char * civilizationType);
    // XP2 declaration 0x2203af0
    void SetNamedLakeType(const char * namedLakeType);
    // XP2 declaration 0x223fea0
    NamedLakeCivilization();
    // XP2 declaration 0x223ff00
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227e330
    // XP2 declaration 0x227e360
    virtual ~NamedLakeCivilization();
    // XP2 declaration 0x229a090
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x229a100
    void SetNamedLakeReference(const GameCore::Definition::NamedLake * namedLakeReference);
    // XP2 declaration 0x22ea190
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231d180
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    String::Basic m_CivilizationType;  // 0x18
    String::Basic m_NamedLakeType;  // 0x20
    const GameCore::Definition::NamedLake * m_NamedLakeReference;  // 0x28
};

} // namespace xp2::GameCore::Definition
