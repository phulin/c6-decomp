#pragma once

#include "Libraries.hpp"

#include "GameCore/BuildingTypes.hpp"
#include "GameCore/GreatWorkListIndex.hpp"
#include "GameCore/IDType.hpp"
#include "uint.hpp"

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
