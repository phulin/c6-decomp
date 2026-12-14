#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class RandomEvent_ImprovementPlacement : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2209390
    void SetImprovementType(const char * improvementType);
    // XP2 declaration 0x22093d0
    void SetRandomEventType(const char * randomEventType);
    // XP2 declaration 0x2245e70
    RandomEvent_ImprovementPlacement();
    // XP2 declaration 0x2245ed0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227f6d0
    // XP2 declaration 0x227f700
    virtual ~RandomEvent_ImprovementPlacement();
    // XP2 declaration 0x22f9c40
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231dae0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_ImprovementTypeHash;  // 0x18
    uint32_t m_RandomEventTypeHash;  // 0x1c
    String::Basic m_ImprovementType;  // 0x20
    String::Basic m_RandomEventType;  // 0x28
};

} // namespace xp2::GameCore::Definition
