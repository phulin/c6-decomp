#include "String/BasicT.inl"
#include "GameCore/Definition/RealismSetting.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x22462d0
void GameCore::Definition::RealismSetting::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22462e0
void GameCore::Definition::RealismSetting::SetClimateChangePoints(int32 climateChangePoints) {
    this->m_ClimateChangePoints = climateChangePoints;
}

// Linux XP2 RVA 0x22462f0
void GameCore::Definition::RealismSetting::SetIsExtraRange(bool extraRange) {
    this->m_ExtraRange = extraRange;
}

// Linux XP2 RVA 0x2246300
void GameCore::Definition::RealismSetting::SetPercentVolcanoesActive(int32 percentVolcanoesActive) {
    this->m_PercentVolcanoesActive = percentVolcanoesActive;
}

// Linux XP2 RVA 0x22fb160
void GameCore::Definition::RealismSetting::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22fb690
uint32 GameCore::Definition::RealismSetting::GetTypeHash() const {
    return m_RealismSettingTypeHash;
}

// Linux XP2 RVA 0x295df90
uint32 GameCore::Definition::RealismSetting::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x2973da0
int32 GameCore::Definition::RealismSetting::GetClimateChangePoints() const {
    return m_ClimateChangePoints;
}

// Linux XP2 RVA 0x29aabc0
uint32 GameCore::Definition::RealismSetting::GetRealismSettingTypeHash() const {
    return m_RealismSettingTypeHash;
}

// Linux XP2 RVA 0x2a13740
int32 GameCore::Definition::RealismSetting::GetPercentVolcanoesActive() const {
    return m_PercentVolcanoesActive;
}

// Linux XP2 RVA 0x2dd94c0
bool GameCore::Definition::RealismSetting::IsExtraRange() const {
    return m_ExtraRange;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2209ef0
void RealismSetting::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}

// Linux XP2 RVA 0x2209f10
void RealismSetting::SetRealismSettingType(const char * realismSettingType) {
    if (realismSettingType) {
        m_RealismSettingType = realismSettingType;
        m_RealismSettingTypeHash = GameCore::Utilities::MakeHash(realismSettingType);
    } else {
        m_RealismSettingType.Empty();
        m_RealismSettingTypeHash = 0;
    }
}

// Linux XP2 RVA 0x231dc30
void RealismSetting::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231dc60
const char * RealismSetting::GetTypeName() const { return m_RealismSettingType.c_str(); }

// Linux XP2 RVA 0x295e100
const char * RealismSetting::GetName() const {
    return m_Name.c_str();
}

// Linux XP2 RVA 0x2246270
RealismSetting::RealismSetting() = default;

// Linux XP2 RVA 0x227f920
// Linux XP2 RVA 0x227f950
RealismSetting::~RealismSetting() = default;

} // namespace GameCore::Definition
