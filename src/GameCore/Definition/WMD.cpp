#include "GameCore/Definition/WMDEffects.inl"
#include "String/BasicT.inl"
#include "GameCore/Definition/WMD.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/WMD.cpp.h"































namespace GameCore::Definition {





// Linux XP2 RVA 0x221f390
void WMD::SetWeaponType(const char * weaponType) {
    if (weaponType) {
        m_WeaponType = weaponType;
        m_WeaponTypeHash = GameCore::Utilities::MakeHash(weaponType);
    } else {
        m_WeaponType.Empty();
        m_WeaponTypeHash = 0;
    }
}







} // namespace GameCore::Definition
