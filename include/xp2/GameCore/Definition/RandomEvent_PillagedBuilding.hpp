#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class RandomEvent_PillagedBuilding : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x22097c0
    void SetBuildingType(const char * buildingType);
    // XP2 declaration 0x2209800
    void SetRandomEventType(const char * randomEventType);
    // XP2 declaration 0x2245fd0
    RandomEvent_PillagedBuilding();
    // XP2 declaration 0x2246030
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227f780
    // XP2 declaration 0x227f7b0
    virtual ~RandomEvent_PillagedBuilding();
    // XP2 declaration 0x22fa240
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231db40
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_BuildingTypeHash;  // 0x18
    uint32_t m_RandomEventTypeHash;  // 0x1c
    String::Basic m_BuildingType;  // 0x20
    String::Basic m_RandomEventType;  // 0x28
};

} // namespace xp2::GameCore::Definition
