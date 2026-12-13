#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class RealismSetting : public IProperties {
public:
    // Linux XP2 RVA 0x29aabc0
    [[nodiscard]] std::uint32_t GetRealismSettingTypeHash() const { return m_RealismSettingTypeHash; }

    bool m_ExtraRange{};

    // Linux XP2 RVA 0x2dd94c0
    [[nodiscard]] bool IsExtraRange() const { return m_ExtraRange; }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_RealismSettingTypeHash{};
    std::int32_t m_ClimateChangePoints{};
    std::int32_t m_PercentVolcanoesActive{};

    // Linux XP2 RVA 0x2973da0
    [[nodiscard]] std::int32_t GetClimateChangePoints() const { return m_ClimateChangePoints; }
    // Linux XP2 RVA 0x295df90
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x2a13740
    [[nodiscard]] std::int32_t GetPercentVolcanoesActive() const { return m_PercentVolcanoesActive; }
    // Linux XP2 RVA 0x22fb690
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_RealismSettingTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::RealismSetting
    // XP2 declaration 0x2246270
    RealismSetting();
    // XP2 declaration 0x227f920
    // XP2 declaration 0x227f950
    virtual ~RealismSetting();  // virtual slot 0
    // No separate body
    RealismSetting(const GameCore::Definition::RealismSetting &);
    // No separate body
    RealismSetting(GameCore::Definition::RealismSetting &&);
    // No separate body
    GameCore::Definition::RealismSetting & operator=(const GameCore::Definition::RealismSetting &);
    // No separate body
    GameCore::Definition::RealismSetting & operator=(GameCore::Definition::RealismSetting &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x22462d0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x22fb160
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x231dc60
    const char * GetTypeName() const;
    // XP2 declaration 0x22462e0
    void SetClimateChangePoints(int32 climateChangePoints);
    // XP2 declaration 0x22462f0
    void SetIsExtraRange(bool extraRange);
    // XP2 declaration 0x295e100
    const char * GetName() const;
    // XP2 declaration 0x2209ef0
    void SetName(const char * name);
    // XP2 declaration 0x2246300
    void SetPercentVolcanoesActive(int32 percentVolcanoesActive);
    // No separate body
    const char * GetRealismSettingType() const;
    // XP2 declaration 0x2209f10
    void SetRealismSettingType(const char * realismSettingType);
    // XP2 declaration 0x231dc30
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    String::Basic m_Name;  // offset 0x28
    String::Basic m_RealismSettingType;  // offset 0x30
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::RealismSettingCollectionBuilder
namespace GameCore::Definition {
class RealismSettingCollectionBuilder {
public:
    // XP2 declaration 0x2209f50
    static GameCore::Definition::RealismSetting * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x220a050
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x220a060
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
