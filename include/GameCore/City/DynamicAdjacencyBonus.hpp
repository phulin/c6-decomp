#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"

namespace GameCore::City {

class DynamicAdjacencyBonus {
public:
    // XP2 declaration 0x289c9e0
    DynamicAdjacencyBonus();
    // XP2 declaration 0x289ca20
    ~DynamicAdjacencyBonus();
    // XP2 declaration 0x289ccd0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x28a9560
    DynamicAdjacencyBonus(GameCore::City::DynamicAdjacencyBonus &&);
    // XP2 declaration 0x28a96d0
    GameCore::City::DynamicAdjacencyBonus & operator=(GameCore::City::DynamicAdjacencyBonus &&);
    // XP2 declaration 0x28b8f90
    DynamicAdjacencyBonus(const GameCore::City::DynamicAdjacencyBonus &);
    // XP2 declaration 0x28b90e0
    GameCore::City::DynamicAdjacencyBonus & operator=(const GameCore::City::DynamicAdjacencyBonus &);
private:
    GameCore::DistrictTypes m_eDistrict;  // 0x0
    GameCore::TerrainTypes m_eTerrainType;  // 0x4
    GameCore::FeatureTypes m_eFeatureType;  // 0x8
    GameCore::ImprovementTypes m_eImprovementType;  // 0xc
    bool m_bRiver;  // 0x10
    bool m_bAdjacentDistrict;  // 0x11
    int m_iAppeal;  // 0x14
    GameCore::YieldTypes m_eYield;  // 0x18
    int m_iTilesRequired;  // 0x1c
    int m_iAmount;  // 0x20
    GameCore::LocalizationString m_szDescription;  // 0x28
};

} // namespace GameCore::City
