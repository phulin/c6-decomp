#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class RealismSetting final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_RealismSettingTypeHash;
    int32 m_ClimateChangePoints;
    int32 m_PercentVolcanoesActive;
    ::String::Basic m_Name;
    ::String::Basic m_RealismSettingType;
    bool m_ExtraRange : 1;
public:
    // XP2 declaration 0x2246270
    RealismSetting() = default;
    // XP2 declaration 0x227f920
    // XP2 declaration 0x227f950
    virtual ~RealismSetting();
    RealismSetting(const GameCore::Definition::RealismSetting &);
    RealismSetting(GameCore::Definition::RealismSetting &&);
    GameCore::Definition::RealismSetting & operator=(const GameCore::Definition::RealismSetting &);
    GameCore::Definition::RealismSetting & operator=(GameCore::Definition::RealismSetting &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x22462d0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x295df90
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22fb160
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22fb690
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231dc60
    const char * GetTypeName() const;
    // XP2 declaration 0x2973da0
    int32 GetClimateChangePoints() const;
    // XP2 declaration 0x22462e0
    void SetClimateChangePoints(int32 climateChangePoints);
    // XP2 declaration 0x2dd94c0
    bool IsExtraRange() const;
    // XP2 declaration 0x22462f0
    void SetIsExtraRange(bool extraRange);
    // XP2 declaration 0x295e100
    const char * GetName() const;
    // XP2 declaration 0x2209ef0
    void SetName(const char * name);
    // XP2 declaration 0x2a13740
    int32 GetPercentVolcanoesActive() const;
    // XP2 declaration 0x2246300
    void SetPercentVolcanoesActive(int32 percentVolcanoesActive);
    const char * GetRealismSettingType() const;
    // XP2 declaration 0x29aabc0
    uint32 GetRealismSettingTypeHash() const;
    // XP2 declaration 0x2209f10
    void SetRealismSettingType(const char * realismSettingType);
    // XP2 declaration 0x231dc30
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition
