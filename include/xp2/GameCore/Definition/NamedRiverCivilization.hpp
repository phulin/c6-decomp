#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class NamedRiverCivilization : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x22041c0
    void SetCivilizationType(const char * civilizationType);
    // XP2 declaration 0x22041e0
    void SetNamedRiverType(const char * namedRiverType);
    // XP2 declaration 0x2240800
    NamedRiverCivilization();
    // XP2 declaration 0x2240860
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227e540
    // XP2 declaration 0x227e570
    virtual ~NamedRiverCivilization();
    // XP2 declaration 0x229a3c0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x229a430
    void SetNamedRiverReference(const GameCore::Definition::NamedRiver * namedRiverReference);
    // XP2 declaration 0x22ec320
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231d270
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    String::Basic m_CivilizationType;  // 0x18
    String::Basic m_NamedRiverType;  // 0x20
    const GameCore::Definition::NamedRiver * m_NamedRiverReference;  // 0x28
};

} // namespace xp2::GameCore::Definition
