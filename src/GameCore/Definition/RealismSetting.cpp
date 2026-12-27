#include "String/BasicT.inl"
#include "GameCore/Definition/RealismSetting.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/RealismSetting.cpp.h"





















namespace GameCore::Definition {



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









} // namespace GameCore::Definition
