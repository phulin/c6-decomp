#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_WMDs.h"
#include "au/GameCore/Player/WMDCounts.cpp.h"

namespace GameCore::Player {

// Linux XP2 RVA 0x2bc6420
void WMDs::GetWMDCounts(int* paiCounts, uint uiCount) const {
    int* paiEntry = paiCounts;
    if (paiCounts)
        for (uint i = 0; i < uiCount && i < m_aiWMDs.get().size(); ++i, ++paiEntry)
            *paiEntry = GetWeaponCount(static_cast<WMDTypes>(i));
}

} // namespace GameCore::Player
