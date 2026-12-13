#pragma once

#if 0 // XP2 scaffold
// GameCore::City::DynamicAdjacencyBonus
namespace GameCore::City {
struct DynamicAdjacencyBonus {
public:
    // XP2 declaration 0x289c9e0
    DynamicAdjacencyBonus();
    // XP2 declaration 0x289ca20
    ~DynamicAdjacencyBonus();
    // XP2 declaration 0x28a9560
    DynamicAdjacencyBonus(GameCore::City::DynamicAdjacencyBonus &&);
    // XP2 declaration 0x28a96d0
    GameCore::City::DynamicAdjacencyBonus & operator=(GameCore::City::DynamicAdjacencyBonus &&);
    // XP2 declaration 0x28b8f90
    DynamicAdjacencyBonus(const GameCore::City::DynamicAdjacencyBonus &);
    // XP2 declaration 0x28b90e0
    GameCore::City::DynamicAdjacencyBonus & operator=(const GameCore::City::DynamicAdjacencyBonus &);
    // XP2 declaration 0x289ccd0
    AutoVariableString toString() const;
    GameCore::DistrictTypes m_eDistrict;  // offset 0x0
    GameCore::TerrainTypes m_eTerrainType;  // offset 0x4
    GameCore::FeatureTypes m_eFeatureType;  // offset 0x8
    GameCore::ImprovementTypes m_eImprovementType;  // offset 0xc
    bool m_bRiver;  // offset 0x10
    bool m_bAdjacentDistrict;  // offset 0x11
    int m_iAppeal;  // offset 0x14
    GameCore::YieldTypes m_eYield;  // offset 0x18
    int m_iTilesRequired;  // offset 0x1c
    int m_iAmount;  // offset 0x20
    GameCore::LocalizationString m_szDescription;  // offset 0x28
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::HappinessModifiers
namespace GameCore::City {
struct HappinessModifiers {
public:
    // XP2 declaration 0x289cdc0
    AutoVariableString toString() const;
    GameCore::HappinessTypes m_eHappinessType;  // offset 0x0
    GameCore::GreatPersonClassTypes m_eGreatPersonClassType;  // offset 0x4
    GameCore::YieldTypes m_eYieldType;  // offset 0x8
    int iYieldAmount;  // offset 0xc
    int iGreatPersonAmount;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::ImprovementValidTerrain
namespace GameCore::City {
struct ImprovementValidTerrain {
public:
    // XP2 declaration 0x289ce80
    AutoVariableString toString() const;
    GameCore::TerrainTypes m_eTerrainType;  // offset 0x0
    GameCore::ImprovementTypes m_eImprovementType;  // offset 0x4
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::TerrainClassYieldImprovementModifiers
namespace GameCore::City {
struct TerrainClassYieldImprovementModifiers {
public:
    // XP2 declaration 0x289cee0
    AutoVariableString toString() const;
    GameCore::ImprovementTypes m_eImprovementType;  // offset 0x0
    GameCore::YieldTypes m_eYieldType;  // offset 0x4
    int m_iAmount;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::TerrainModifiers
namespace GameCore::City {
struct TerrainModifiers {
public:
    // XP2 declaration 0x289ce20
    AutoVariableString toString() const;
    GameCore::TerrainTypes m_eTerrainType;  // offset 0x0
    GameCore::ImprovementTypes m_eAdjacentImprovementType;  // offset 0x4
    GameCore::YieldTypes m_eYieldType;  // offset 0x8
    int iYieldAmount;  // offset 0xc
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::YieldPerTerrainType
namespace GameCore::City {
struct YieldPerTerrainType {
public:
    // XP2 declaration 0x289cb10
    YieldPerTerrainType();
    // XP2 declaration 0x289e660
    GameCore::City::YieldPerTerrainType & operator=(const GameCore::City::YieldPerTerrainType &);
    // XP2 declaration 0x289e770
    YieldPerTerrainType(const GameCore::City::YieldPerTerrainType &);
    // XP2 declaration 0x28aa970
    YieldPerTerrainType(GameCore::City::YieldPerTerrainType &&);
    // XP2 declaration 0x28aaac0
    GameCore::City::YieldPerTerrainType & operator=(GameCore::City::YieldPerTerrainType &&);
    // XP2 declaration 0x289cd50
    AutoVariableString toString() const;
    GameCore::TerrainTypes m_eTerrainType;  // offset 0x0
    GameCore::YieldTypes m_eYieldType;  // offset 0x4
    GameCore::FixedPoint m_xAmount;  // offset 0x8
};
}
#endif // XP2 scaffold
