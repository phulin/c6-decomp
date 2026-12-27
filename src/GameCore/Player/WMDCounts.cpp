#include "FAutoVariableAccess.inl"
#include "GameCore/Player/WMDs.hpp"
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
