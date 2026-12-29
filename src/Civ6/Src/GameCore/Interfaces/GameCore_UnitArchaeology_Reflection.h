#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::UnitArchaeology::Reflection {

struct Variants1 {
    GameCore::IDType m_kHomeCityID;
    GameCore::BuildingTypes m_eHomeBuilding;
    int m_iArtifactIndex;
    GameCore::GreatWorkListIndex m_iGreatWorkIndex;
    bool m_bCanExtractSeaArtifacts;
    bool m_bChoosingArtifact;
    bool operator==(const GameCore::UnitArchaeology::Reflection::Variants1 &) const;
};

} // namespace GameCore::UnitArchaeology::Reflection
