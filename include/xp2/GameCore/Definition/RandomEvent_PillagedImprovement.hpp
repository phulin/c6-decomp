#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class RandomEvent_PillagedImprovement : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2209a40
    void SetImprovementType(const char * improvementType);
    // XP2 declaration 0x2209a60
    void SetRandomEventType(const char * randomEventType);
    // XP2 declaration 0x22460b0
    RandomEvent_PillagedImprovement();
    // XP2 declaration 0x2246110
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227f820
    // XP2 declaration 0x227f850
    virtual ~RandomEvent_PillagedImprovement();
    // XP2 declaration 0x229cfc0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x22fa840
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231dba0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    String::Basic m_ImprovementType;  // 0x18
    String::Basic m_RandomEventType;  // 0x20
};

} // namespace xp2::GameCore::Definition
