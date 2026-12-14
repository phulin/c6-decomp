#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class RandomEvent_DamagedUnit : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2208fb0
    void SetRandomEventType(const char * randomEventType);
    // XP2 declaration 0x2208ff0
    void SetUnitType(const char * unitType);
    // XP2 declaration 0x2245d10
    RandomEvent_DamagedUnit();
    // XP2 declaration 0x2245d70
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227f5e0
    // XP2 declaration 0x227f610
    virtual ~RandomEvent_DamagedUnit();
    // XP2 declaration 0x22f9340
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231da50
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_RandomEventTypeHash;  // 0x18
    uint32_t m_UnitTypeHash;  // 0x1c
    String::Basic m_RandomEventType;  // 0x20
    String::Basic m_UnitType;  // 0x28
};

} // namespace xp2::GameCore::Definition
