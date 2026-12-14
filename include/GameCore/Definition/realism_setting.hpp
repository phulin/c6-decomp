#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class RealismSetting : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};

    // Linux XP2 RVA 0x22462d0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22fb160
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x22462e0
    void SetClimateChangePoints(std::int32_t climateChangePoints) { m_ClimateChangePoints = climateChangePoints; }
    // Linux XP2 RVA 0x22462f0
    void SetIsExtraRange(bool extraRange) { m_ExtraRange = extraRange; }
    // Linux XP2 RVA 0x2246300
    void SetPercentVolcanoesActive(std::int32_t percentVolcanoesActive) { m_PercentVolcanoesActive = percentVolcanoesActive; }

    // Linux XP2 RVA 0x29aabc0
    [[nodiscard]] std::uint32_t GetRealismSettingTypeHash() const { return m_RealismSettingTypeHash; }

    std::string m_RealismSettingType{};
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

    // XP2 declaration 0x2209ef0
    void SetName(const char * name);
    // XP2 declaration 0x2209f10
    void SetRealismSettingType(const char * realismSettingType);
    // XP2 declaration 0x2246270
    static void Construct();
    // XP2 declaration 0x227f920
    // XP2 declaration 0x227f950
    void Destruct();
    // XP2 declaration 0x231dc30
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // Linux XP2 RVA 0x231dc60
    [[nodiscard]] const char* GetTypeName() const { return m_RealismSettingType.c_str(); }
    // XP2 declaration 0x295e100
    const char * GetName() const;
};
}
