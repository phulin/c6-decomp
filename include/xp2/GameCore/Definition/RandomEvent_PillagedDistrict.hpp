#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class RandomEvent_PillagedDistrict : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2209900
    void SetDistrictType(const char * districtType);
    // XP2 declaration 0x2209940
    void SetRandomEventType(const char * randomEventType);
    // XP2 declaration 0x2246040
    RandomEvent_PillagedDistrict();
    // XP2 declaration 0x22460a0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227f7d0
    // XP2 declaration 0x227f800
    virtual ~RandomEvent_PillagedDistrict();
    // XP2 declaration 0x22fa540
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231db70
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_DistrictTypeHash;  // 0x18
    uint32_t m_RandomEventTypeHash;  // 0x1c
    String::Basic m_DistrictType;  // 0x20
    String::Basic m_RandomEventType;  // 0x28
};

} // namespace xp2::GameCore::Definition
