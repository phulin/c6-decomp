#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class GameSpeed_Duration : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21f9d20
    void SetGameSpeedScalingType(const char * gameSpeedScalingType);
    // XP2 declaration 0x22353e0
    GameSpeed_Duration();
    // XP2 declaration 0x2235420
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2235430
    void SetNumberOfTurnsOnStandard(int32_t numberOfTurnsOnStandard);
    // XP2 declaration 0x2235440
    void SetNumberOfTurnsScaled(int32_t numberOfTurnsScaled);
    // XP2 declaration 0x227c1d0
    // XP2 declaration 0x227c200
    virtual ~GameSpeed_Duration();
    // XP2 declaration 0x2294240
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x22ce5c0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231c140
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    int32_t m_NumberOfTurnsOnStandard;  // 0x18
    int32_t m_NumberOfTurnsScaled;  // 0x1c
    String::Basic m_GameSpeedScalingType;  // 0x20
};

} // namespace xp2::GameCore::Definition
