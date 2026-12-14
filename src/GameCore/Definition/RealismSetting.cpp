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
