#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class RealismSetting : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2209ef0
    void SetName(const char * name);
    // XP2 declaration 0x2209f10
    void SetRealismSettingType(const char * realismSettingType);
    // XP2 declaration 0x2246270
    RealismSetting();
    // XP2 declaration 0x22462d0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x22462e0
    void SetClimateChangePoints(int32_t climateChangePoints);
    // XP2 declaration 0x22462f0
    void SetIsExtraRange(bool extraRange);
    // XP2 declaration 0x2246300
    void SetPercentVolcanoesActive(int32_t percentVolcanoesActive);
    // XP2 declaration 0x227f920
    // XP2 declaration 0x227f950
    virtual ~RealismSetting();
    // XP2 declaration 0x22fb160
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231dc30
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231dc60
    const char * GetTypeName() const;
    // XP2 declaration 0x295e100
    const char * GetName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_RealismSettingTypeHash;  // 0x18
    int32_t m_ClimateChangePoints;  // 0x1c
    int32_t m_PercentVolcanoesActive;  // 0x20
    String::Basic m_Name;  // 0x28
    String::Basic m_RealismSettingType;  // 0x30
    bool m_ExtraRange;  // 0x38
};

} // namespace xp2::GameCore::Definition
