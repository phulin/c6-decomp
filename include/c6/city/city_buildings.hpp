#pragma once

#if 0 // XP2 scaffold
// GameCore::City::BuildingName
namespace GameCore::City {
struct BuildingName {
public:
    // XP2 declaration 0x2869ed0
    BuildingName(const GameCore::City::BuildingName &);
    // XP2 declaration 0x2869ef0
    ~BuildingName();
    // XP2 declaration 0x286a000
    BuildingName();
    // XP2 declaration 0x286b5d0
    BuildingName(GameCore::City::BuildingName &&);
    // XP2 declaration 0x286b740
    GameCore::City::BuildingName & operator=(GameCore::City::BuildingName &&);
    // XP2 declaration 0x286bc60
    GameCore::City::BuildingName & operator=(const GameCore::City::BuildingName &);
    // XP2 declaration 0x28634a0
    AutoVariableString toString() const;
    GameCore::BuildingTypes m_eBuilding;  // offset 0x0
    Localization::String m_sNameLocString;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::BuildingYieldModifier
namespace GameCore::City {
struct BuildingYieldModifier {
public:
    // XP2 declaration 0x2863320
    AutoVariableString toString() const;
    GameCore::BuildingTypes m_eBuilding;  // offset 0x0
    GameCore::YieldTypes m_eYield;  // offset 0x4
    int m_iModifier;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::ExtraGreatWorkSlots
namespace GameCore::City {
struct ExtraGreatWorkSlots {
public:
    // XP2 declaration 0x28633e0
    AutoVariableString toString() const;
    GameCore::BuildingTypes m_eBuilding;  // offset 0x0
    GameCore::GreatWorkSlotTypes m_eSlot;  // offset 0x4
    int m_iAmount;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::GreatWorkBuilding
namespace GameCore::City {
class GreatWorkBuilding {
public:
    // XP2 declaration 0x2868c30
    ~GreatWorkBuilding();
    // XP2 declaration 0x28634f0
    GreatWorkBuilding();
    // XP2 declaration 0x2863510  stock constructor
    GreatWorkBuilding(const GameCore::City::GreatWorkBuilding & rhs);
    // XP2 declaration 0x2863560
    GameCore::City::GreatWorkBuilding & operator=(const GameCore::City::GreatWorkBuilding & rhs);
    // No separate body
    AutoVariableString toString() const;
    GameCore::BuildingTypes m_eBuilding;  // offset 0x0
    GameCore::City::GreatWorkSlotArray m_kSlots;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::GreatWorkSlot
namespace GameCore::City {
class GreatWorkSlot {
public:
    // No separate body
    AutoVariableString toString() const;
    GameCore::GreatWorkSlotTypes m_eSlotType;  // offset 0x0
    GameCore::GreatWorkListIndex m_eGreatWorkIndex;  // offset 0x4
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::WonderYieldModifier
namespace GameCore::City {
struct WonderYieldModifier {
public:
    // XP2 declaration 0x2863380
    AutoVariableString toString() const;
    GameCore::YieldTypes m_eYield;  // offset 0x0
    int m_iModifier;  // offset 0x4
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::YieldChangeFromFeatures
namespace GameCore::City {
struct YieldChangeFromFeatures {
public:
    // XP2 declaration 0x2863440
    AutoVariableString toString() const;
    GameCore::FeatureTypes m_eFeature;  // offset 0x0
    GameCore::YieldTypes m_eYield;  // offset 0x4
    int m_iAmount;  // offset 0x8
};
}
#endif // XP2 scaffold
