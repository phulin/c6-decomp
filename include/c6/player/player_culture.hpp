#pragma once

#if 0 // XP2 scaffold
// GameCore::Player::BuildingFavor
namespace GameCore::Player {
class BuildingFavor {
public:
    // XP2 declaration 0x2a81900
    BuildingFavor();
    // XP2 declaration 0x2a81d60
    AutoVariableString toString() const;
    GameCore::BuildingTypes m_eBuilding;  // offset 0x0
    int m_iFavorPerTurn;  // offset 0x4
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::CultureBombTrigger
namespace GameCore::Player {
class CultureBombTrigger {
public:
    // XP2 declaration 0x2a81340
    CultureBombTrigger();
    // XP2 declaration 0x2a81b80
    AutoVariableString toString() const;
    GameCore::BuildingTypes m_eBuilding;  // offset 0x0
    GameCore::DistrictTypes m_eDistrict;  // offset 0x4
    GameCore::ImprovementTypes m_eImprovement;  // offset 0x8
    bool m_bCapturesOwnedTerritory;  // offset 0xc
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::FeatureUnlock
namespace GameCore::Player {
struct FeatureUnlock {
public:
    // XP2 declaration 0x2a81be0
    AutoVariableString toString() const;
    GameCore::FeatureTypes m_eFeature;  // offset 0x0
    GameCore::CivicTypes m_eCivic;  // offset 0x4
    // XP2 declaration 0x2a812a0
    FeatureUnlock();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::GovernmentSlot
namespace GameCore::Player {
class GovernmentSlot {
public:
    GameCore::GovernmentSlotTypes m_eSlotType;  // offset 0x0
    GameCore::PolicyTypes m_ePolicyType;  // offset 0x4
    // XP2 declaration 0x2a819a0
    AutoVariableString toString() const;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::GovernmentSlotReplacement
namespace GameCore::Player {
class GovernmentSlotReplacement {
public:
    GameCore::GovernmentSlotTypes m_eReplacedSlotType;  // offset 0x0
    GameCore::GovernmentSlotTypes m_eAddedSlotType;  // offset 0x4
    bool m_bReplacesAll;  // offset 0x8
    // XP2 declaration 0x2a81a00
    AutoVariableString toString() const;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::GovernmentTypeSlotModifier
namespace GameCore::Player {
class GovernmentTypeSlotModifier {
public:
    GameCore::GovernmentTypes m_eGovernmentType;  // offset 0x0
    GameCore::GovernmentSlotTypes m_eSlotType;  // offset 0x4
    int m_iDelta;  // offset 0x8
    // XP2 declaration 0x2a81a60
    AutoVariableString toString() const;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::PolicyFavor
namespace GameCore::Player {
class PolicyFavor {
public:
    // XP2 declaration 0x2a81880
    PolicyFavor();
    // XP2 declaration 0x2a81d00
    AutoVariableString toString() const;
    GameCore::PolicyTypes m_ePolicy;  // offset 0x0
    int m_iFavorPerTurn;  // offset 0x4
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::TourismIntoFavor
namespace GameCore::Player {
class TourismIntoFavor {
public:
    // XP2 declaration 0x2a81760
    TourismIntoFavor();
    // XP2 declaration 0x2a81c40
    AutoVariableString toString() const;
    int m_iTourism;  // offset 0x0
    int m_iFavor;  // offset 0x4
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::TourismLocation
namespace GameCore::Player {
class TourismLocation {
public:
    // XP2 declaration 0x2a81580
    TourismLocation();
    // XP2 declaration 0x2a815e0
    ~TourismLocation();
    // XP2 declaration 0x2a8edc0
    TourismLocation(GameCore::Player::TourismLocation &&);
    // XP2 declaration 0x2a8f140
    GameCore::Player::TourismLocation & operator=(GameCore::Player::TourismLocation &&);
    // XP2 declaration 0x2a98c90
    GameCore::Player::TourismLocation & operator=(const GameCore::Player::TourismLocation &);
    // XP2 declaration 0x2a98fd0
    TourismLocation(const GameCore::Player::TourismLocation &);
    // XP2 declaration 0x2a81b20
    AutoVariableString toString() const;
    int m_iPlotIndex;  // offset 0x0
    int m_iLifetimeTourism;  // offset 0x4
    eastl::vector<GameCore::Player::TouristCount, eastl::allocator> m_aTouristCounts;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::TouristCount
namespace GameCore::Player {
class TouristCount {
public:
    // XP2 declaration 0x2a81ac0
    AutoVariableString toString() const;
    GameCore::PlayerTypes m_ePlayerTouristsFrom;  // offset 0x0
    int m_iTouristCount;  // offset 0x4
};
}
#endif // XP2 scaffold
