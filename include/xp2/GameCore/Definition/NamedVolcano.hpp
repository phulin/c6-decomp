#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class NamedVolcano : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2204520
    void SetName(const char * name);
    // XP2 declaration 0x2204540
    void SetNamedVolcanoType(const char * namedVolcanoType);
    // XP2 declaration 0x2240c90
    NamedVolcano();
    // XP2 declaration 0x2240d00
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227e640
    // XP2 declaration 0x227e680
    virtual ~NamedVolcano();
    // XP2 declaration 0x229a580
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x229a5a0
    void SetVolcanoCivilizations(GameCore::Definition::CivilizationReferenceCollection && volcanoCivilizations);
    // XP2 declaration 0x22ed170
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231d2d0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231d300
    const char * GetTypeName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_NamedVolcanoTypeHash;  // 0x18
    String::Basic m_Name;  // 0x20
    String::Basic m_NamedVolcanoType;  // 0x28
    GameCore::Definition::CivilizationReferenceCollection m_VolcanoCivilizations;  // 0x30
};

} // namespace xp2::GameCore::Definition
