#pragma once

#include "XP2/Types.hpp"

class AutoVariableString;

namespace GameCore::City {

class DynamicAdjacencyBonus {
public:
    DynamicAdjacencyBonus();
    ~DynamicAdjacencyBonus();
    // XP2 declaration 0x289ccd0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    DynamicAdjacencyBonus(DynamicAdjacencyBonus&&) noexcept;
    DynamicAdjacencyBonus& operator=(DynamicAdjacencyBonus&&) noexcept;
    DynamicAdjacencyBonus(const DynamicAdjacencyBonus&);
    DynamicAdjacencyBonus& operator=(const DynamicAdjacencyBonus&);

    [[nodiscard]] bool MatchesDynamic(DistrictTypes district, TerrainTypes terrain, FeatureTypes feature,
        bool river, int appeal, bool adjacentDistrict, YieldTypes yield) const;
    [[nodiscard]] bool MatchesImprovement(DistrictTypes district, ImprovementTypes improvement, YieldTypes yield) const;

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
