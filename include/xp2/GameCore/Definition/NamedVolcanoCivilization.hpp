#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class NamedVolcanoCivilization : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2204660
    void SetCivilizationType(const char * civilizationType);
    // XP2 declaration 0x2204680
    void SetNamedVolcanoType(const char * namedVolcanoType);
    // XP2 declaration 0x2240e40
    NamedVolcanoCivilization();
    // XP2 declaration 0x2240ea0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227e6a0
    // XP2 declaration 0x227e6d0
    virtual ~NamedVolcanoCivilization();
    // XP2 declaration 0x229a5e0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x229a650
    void SetNamedVolcanoReference(const GameCore::Definition::NamedVolcano * namedVolcanoReference);
    // XP2 declaration 0x22ed980
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231d310
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    String::Basic m_CivilizationType;  // 0x18
    String::Basic m_NamedVolcanoType;  // 0x20
    const GameCore::Definition::NamedVolcano * m_NamedVolcanoReference;  // 0x28
};

} // namespace xp2::GameCore::Definition
