#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class GameSpeed_Scaling : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21f9e20
    void SetGameSpeedScalingType(const char * gameSpeedScalingType);
    // XP2 declaration 0x21f9e60
    void SetGameSpeedType(const char * gameSpeedType);
    // XP2 declaration 0x21f9e80
    void SetScalingType(const char * scalingType);
    // XP2 declaration 0x2235450
    GameSpeed_Scaling();
    // XP2 declaration 0x22354e0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x22354f0
    void SetDefaultCostMultiplier(int32_t defaultCostMultiplier);
    // XP2 declaration 0x227c230
    // XP2 declaration 0x227c270
    virtual ~GameSpeed_Scaling();
    // XP2 declaration 0x2293b20
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2294480
    void SetGameSpeedDurationCollection(GameCore::Definition::GameSpeed_DurationReferenceCollection && gameSpeedDurationCollection);
    // XP2 declaration 0x22ce8e0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x22cee10
    uint32_t GetTypeHash() const;
    // XP2 declaration 0x231c150
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231c180
    const char * GetTypeName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_GameSpeedScalingTypeHash;  // 0x18
    uint32_t m_ScalingTypeHash;  // 0x1c
    int32_t m_DefaultCostMultiplier;  // 0x20
    String::Basic m_GameSpeedScalingType;  // 0x28
    String::Basic m_GameSpeedType;  // 0x30
    String::Basic m_ScalingType;  // 0x38
    GameCore::Definition::GameSpeed_DurationReferenceCollection m_GameSpeedDurationCollection;  // 0x40
};

} // namespace xp2::GameCore::Definition
