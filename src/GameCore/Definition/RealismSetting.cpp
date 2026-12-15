#include "GameCore/Definition/RealismSetting.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2209ef0
void RealismSetting::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x2209f10
void RealismSetting::SetRealismSettingType(const char* realismSettingType) {
    m_RealismSettingType = realismSettingType ? realismSettingType : "";
    m_RealismSettingTypeHash = realismSettingType ? GameCore::Utilities::MakeHash(realismSettingType) : 0;
}

// Linux XP2 RVA 0x2246270
RealismSetting::RealismSetting() = default;

// Linux XP2 RVA 0x227f920
// Linux XP2 RVA 0x227f950
RealismSetting::~RealismSetting() = default;

// Linux XP2 RVA 0x231dc30
void RealismSetting::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x295e100
const char* RealismSetting::GetName() const {
    return m_Name.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x22462d0
    void RealismSetting::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22fb160
    void RealismSetting::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x22462e0
    void RealismSetting::SetClimateChangePoints(std::int32_t climateChangePoints) { m_ClimateChangePoints = climateChangePoints; }

    // Linux XP2 RVA 0x22462f0
    void RealismSetting::SetIsExtraRange(bool extraRange) { m_ExtraRange = extraRange; }

    // Linux XP2 RVA 0x2246300
    void RealismSetting::SetPercentVolcanoesActive(std::int32_t percentVolcanoesActive) { m_PercentVolcanoesActive = percentVolcanoesActive; }

    // Linux XP2 RVA 0x29aabc0
    [[nodiscard]] std::uint32_t RealismSetting::GetRealismSettingTypeHash() const { return m_RealismSettingTypeHash; }

    // Linux XP2 RVA 0x2dd94c0
    [[nodiscard]] bool RealismSetting::IsExtraRange() const { return m_ExtraRange; }

    // Linux XP2 RVA 0x2973da0
    [[nodiscard]] std::int32_t RealismSetting::GetClimateChangePoints() const { return m_ClimateChangePoints; }

    // Linux XP2 RVA 0x295df90
    [[nodiscard]] std::uint32_t RealismSetting::GetCollectionIndex() const { return m_CollectionIndex; }

    // Linux XP2 RVA 0x2a13740
    [[nodiscard]] std::int32_t RealismSetting::GetPercentVolcanoesActive() const { return m_PercentVolcanoesActive; }

    // Linux XP2 RVA 0x22fb690
    [[nodiscard]] std::uint32_t RealismSetting::GetTypeHash() const { return m_RealismSettingTypeHash; }

    // Linux XP2 RVA 0x231dc60
    [[nodiscard]] const char* RealismSetting::GetTypeName() const { return m_RealismSettingType.c_str(); }

}
