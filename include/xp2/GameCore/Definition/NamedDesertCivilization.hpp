#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class NamedDesertCivilization : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2203880
    void SetCivilizationType(const char * civilizationType);
    // XP2 declaration 0x22038a0
    void SetNamedDesertType(const char * namedDesertType);
    // XP2 declaration 0x223fb80
    NamedDesertCivilization();
    // XP2 declaration 0x223fbe0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227e280
    // XP2 declaration 0x227e2b0
    virtual ~NamedDesertCivilization();
    // XP2 declaration 0x2299f80
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2299ff0
    void SetNamedDesertReference(const GameCore::Definition::NamedDesert * namedDesertReference);
    // XP2 declaration 0x22e9660
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231d130
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    String::Basic m_CivilizationType;  // 0x18
    String::Basic m_NamedDesertType;  // 0x20
    const GameCore::Definition::NamedDesert * m_NamedDesertReference;  // 0x28
};

} // namespace xp2::GameCore::Definition
