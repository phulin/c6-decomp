#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"

namespace GameCore::Unit {

// Linux XP2 RVA 0x203b770
inline IDType Archaeology::GetHomeCityID() const {
    return m_kVariants.m_kHomeCityID;
}

// Linux XP2 RVA 0x203b7a0
inline bool Archaeology::IsCanExtractSeaArtifacts() const {
    return m_kVariants.m_bCanExtractSeaArtifacts;
}

} // namespace GameCore::Unit
