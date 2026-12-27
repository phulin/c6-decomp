#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/DistrictTypes.hpp"
#include "GameCore/FeatureTypes.hpp"
#include "GameCore/ImprovementTypes.hpp"
#include "GameCore/LocalizationString.hpp"
#include "GameCore/TerrainTypes.hpp"
#include "GameCore/YieldTypes.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"

namespace GameCore::City {

struct DynamicAdjacencyBonus {
    GameCore::DistrictTypes m_eDistrict;
    GameCore::TerrainTypes m_eTerrainType;
    GameCore::FeatureTypes m_eFeatureType;
    GameCore::ImprovementTypes m_eImprovementType;
    bool m_bRiver;
    bool m_bAdjacentDistrict;
    int m_iAppeal;
    GameCore::YieldTypes m_eYield;
    int m_iTilesRequired;
    int m_iAmount;
    GameCore::LocalizationString m_szDescription;
    // XP2 declaration 0x289ccd0
    AutoVariableString toString() const;
};

} // namespace GameCore::City
