#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class GoodyHutSubType_XP2 : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21fa560
    void SetSubTypeGoodyHut(const char * subTypeGoodyHut);
    // XP2 declaration 0x2235ba0
    GoodyHutSubType_XP2();
    // XP2 declaration 0x2235be0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2235bf0
    void SetIsCityState(bool cityState);
    // XP2 declaration 0x2235c00
    void SetIsStrategicResources(bool strategicResources);
    // XP2 declaration 0x227c410
    // XP2 declaration 0x227c440
    virtual ~GoodyHutSubType_XP2();
    // XP2 declaration 0x22d0470
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231c260
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231c290
    const char * GetTypeName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_SubTypeGoodyHutHash;  // 0x18
    String::Basic m_SubTypeGoodyHut;  // 0x20
    bool m_CityState;  // 0x28
    bool m_StrategicResources;  // 0x28
};

} // namespace xp2::GameCore::Definition
