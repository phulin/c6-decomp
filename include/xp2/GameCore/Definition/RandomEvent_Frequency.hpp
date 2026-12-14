#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class RandomEvent_Frequency : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2209230
    void SetRandomEventType(const char * randomEventType);
    // XP2 declaration 0x2209270
    void SetRealismSettingType(const char * realismSettingType);
    // XP2 declaration 0x2245df0
    RandomEvent_Frequency();
    // XP2 declaration 0x2245e50
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2245e60
    void SetOccurrencesPerGame(float occurrencesPerGame);
    // XP2 declaration 0x227f680
    // XP2 declaration 0x227f6b0
    virtual ~RandomEvent_Frequency();
    // XP2 declaration 0x229cc10
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x22f9940
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231dab0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_RandomEventTypeHash;  // 0x18
    uint32_t m_RealismSettingTypeHash;  // 0x1c
    float m_OccurrencesPerGame;  // 0x20
    String::Basic m_RandomEventType;  // 0x28
    String::Basic m_RealismSettingType;  // 0x30
};

} // namespace xp2::GameCore::Definition
