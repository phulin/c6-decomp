#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class RandomEvent_Feature : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x22090f0
    void SetFeatureType(const char * featureType);
    // XP2 declaration 0x2209130
    void SetRandomEventType(const char * randomEventType);
    // XP2 declaration 0x2245d80
    RandomEvent_Feature();
    // XP2 declaration 0x2245de0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227f630
    // XP2 declaration 0x227f660
    virtual ~RandomEvent_Feature();
    // XP2 declaration 0x22f9640
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231da80
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_FeatureTypeHash;  // 0x18
    uint32_t m_RandomEventTypeHash;  // 0x1c
    String::Basic m_FeatureType;  // 0x20
    String::Basic m_RandomEventType;  // 0x28
};

} // namespace xp2::GameCore::Definition
