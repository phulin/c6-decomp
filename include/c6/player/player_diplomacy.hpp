#pragma once

#if 0 // XP2 scaffold
// GameCore::Player::BannedDiploActionsSpecificCivilizations
namespace GameCore::Player {
struct BannedDiploActionsSpecificCivilizations {
public:
    // XP2 declaration 0x2ab8f20
    AutoVariableString toString() const;
    GameCore::AI::DiplomaticActions m_eDiploAction;  // offset 0x0
    GameCore::CivilizationTypes m_eCivilization;  // offset 0x4
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::CasusBelliData
namespace GameCore::Player {
struct CasusBelliData {
public:
    // XP2 declaration 0x2ab8d10
    AutoVariableString toString() const;
    // XP2 declaration 0x2acc2f0
    CasusBelliData();
    bool m_bHolyWar;  // offset 0x0
    bool m_bReconquestWar;  // offset 0x1
    bool m_bLiberationWar;  // offset 0x2
    bool m_bProtectorateWar;  // offset 0x3
    bool m_bColonialWar;  // offset 0x4
    bool m_bTerritorialWar;  // offset 0x5
    bool m_bGoldenAgeWar;  // offset 0x6
    bool m_bRetributionWar;  // offset 0x7
    bool m_bIdeologicalWar;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::CityWarWeariness
namespace GameCore::Player {
struct CityWarWeariness {
public:
    // XP2 declaration 0x2ab8cc0
    AutoVariableString toString() const;
    uint m_cityID;  // offset 0x0
    int m_iAmenitiesLost;  // offset 0x4
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::DiploActionPrereqOverride
namespace GameCore::Player {
struct DiploActionPrereqOverride {
public:
    // XP2 declaration 0x2ab8ec0
    AutoVariableString toString() const;
    GameCore::AI::DiplomaticActions m_eDiploAction;  // offset 0x0
    GameCore::CivicTypes m_eCivicType;  // offset 0x4
    GameCore::TechTypes m_eTechType;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::DiploVisibilityAddition
namespace GameCore::Player {
struct DiploVisibilityAddition {
public:
    // XP2 declaration 0x2ab8c60
    AutoVariableString toString() const;
    int m_iAmount;  // offset 0x0
    GameCore::DiplomaticVisibilitySources m_eSource;  // offset 0x4
    GameCore::DiplomaticSourceTypes m_eSourceType;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::DiplomaticCombatModifier
namespace GameCore::Player {
struct DiplomaticCombatModifier {
public:
    // XP2 declaration 0x2ab8e60
    AutoVariableString toString() const;
    GameCore::DiplomaticYieldSources m_eSource;  // offset 0x0
    int m_iTurnsActive;  // offset 0x4
    int m_iCombatBonus;  // offset 0x8
    bool m_bReligiousOnly;  // offset 0xc
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::DiplomaticMovementModifier
namespace GameCore::Player {
struct DiplomaticMovementModifier {
public:
    // XP2 declaration 0x2ab8e00
    AutoVariableString toString() const;
    GameCore::DiplomaticYieldSources m_eSource;  // offset 0x0
    int m_iTurnsActive;  // offset 0x4
    int m_iExtraMoves;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::DiplomaticYieldModifier
namespace GameCore::Player {
struct DiplomaticYieldModifier {
public:
    // XP2 declaration 0x2ab8da0
    AutoVariableString toString() const;
    GameCore::DiplomaticYieldSources m_eSource;  // offset 0x0
    int m_iTurnsActive;  // offset 0x4
    GameCore::YieldTypes m_eYieldType;  // offset 0x8
    int m_iYieldModifier;  // offset 0xc
    bool m_bStackWithOtherDiploYieldModifiers;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::MessageData
namespace GameCore::Player {
struct MessageData {
public:
    // XP2 declaration 0x2ab8bf0
    AutoVariableString toString() const;
    // XP2 declaration 0x2abc6d0
    MessageData();
    bool m_isKudo;  // offset 0x0
    GameCore::PlayerTypes m_recipient;  // offset 0x4
    uint m_messageHash;  // offset 0x8
    bool m_isHiddenAgenda;  // offset 0xc
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::OldPromiseData_Do_Not_Use
namespace GameCore::Player {
struct OldPromiseData_Do_Not_Use {
public:
    // XP2 declaration 0x2ab8af0
    AutoVariableString toString() const;
    // XP2 declaration 0x2abf040
    OldPromiseData_Do_Not_Use();
    int m_TurnMade;  // offset 0x0
    bool m_bPromiseSkipped;  // offset 0x4
    bool m_bPromiseBroken;  // offset 0x5
};
}
#endif // XP2 scaffold
