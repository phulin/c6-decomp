#pragma once

#include "XP2/Types.hpp"

namespace GameCore::UnitArchaeology::Reflection {

struct Variants1 {
    GameCore::IDType m_kHomeCityID;  // 0x0
    GameCore::BuildingTypes m_eHomeBuilding;  // 0x4
    int m_iArtifactIndex;  // 0x8
    GameCore::GreatWorkListIndex m_iGreatWorkIndex;  // 0xc
    bool m_bCanExtractSeaArtifacts;  // 0x10
    bool m_bChoosingArtifact;  // 0x11
};

static_assert(sizeof(Variants1) == 20);

} // namespace GameCore::UnitArchaeology::Reflection
