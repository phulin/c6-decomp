#pragma once

#if 0 // XP2 scaffold
// GameCore::Player::DistrictAndBuildingsCreateUnitWithAbilityByClass
namespace GameCore::Player {
struct DistrictAndBuildingsCreateUnitWithAbilityByClass {
public:
    // XP2 declaration 0x2ae4910
    AutoVariableString toString() const;
    GameCore::UnitAbilityTypes m_eAbility;  // offset 0x0
    GameCore::DistrictTypes m_eDistrict;  // offset 0x4
    GameCore::UnitPromotionClassTypes m_ePromotionClass;  // offset 0x8
    // XP2 declaration 0x2ae44b0
    DistrictAndBuildingsCreateUnitWithAbilityByClass();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::DistrictCreateUnit
namespace GameCore::Player {
struct DistrictCreateUnit {
public:
    // XP2 declaration 0x2ae48b0
    AutoVariableString toString() const;
    GameCore::DistrictTypes m_eDistrict;  // offset 0x0
    uint m_eUnitTypeHash;  // offset 0x4
    // XP2 declaration 0x2ae4410
    DistrictCreateUnit();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::DistrictCreateYield
namespace GameCore::Player {
struct DistrictCreateYield {
public:
    // XP2 declaration 0x2ae4850
    AutoVariableString toString() const;
    GameCore::DistrictTypes m_eDistrict;  // offset 0x0
    GameCore::YieldTypes m_eYield;  // offset 0x4
    int m_iAmount;  // offset 0x8
    bool m_bYieldBasedOnAppeal;  // offset 0xc
    bool m_bMustReplaceImprovement;  // offset 0xd
    GameCore::ImprovementTypes m_eImprovement;  // offset 0x10
    // XP2 declaration 0x2ae4340
    DistrictCreateYield();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::DistrictUnlockCivic
namespace GameCore::Player {
struct DistrictUnlockCivic {
public:
    // XP2 declaration 0x2ae49d0
    AutoVariableString toString() const;
    GameCore::DistrictTypes m_eDistrict;  // offset 0x0
    GameCore::CivicTypes m_eCivic;  // offset 0x4
    // XP2 declaration 0x2ae45d0
    DistrictUnlockCivic();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::DistrictUnlockTech
namespace GameCore::Player {
struct DistrictUnlockTech {
public:
    // XP2 declaration 0x2ae4970
    AutoVariableString toString() const;
    GameCore::DistrictTypes m_eDistrict;  // offset 0x0
    GameCore::TechTypes m_eTechnology;  // offset 0x4
    // XP2 declaration 0x2ae4630
    DistrictUnlockTech();
};
}
#endif // XP2 scaffold
