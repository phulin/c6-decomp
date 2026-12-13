#pragma once

#if 0 // XP2 scaffold
// GameCore::Player::CapturedSpy
namespace GameCore::Player {
struct CapturedSpy {
public:
    // XP2 declaration 0x2af4cd0
    ~CapturedSpy();
    // XP2 declaration 0x2af72e0
    CapturedSpy(GameCore::Player::CapturedSpy &&);
    // XP2 declaration 0x2af7490
    GameCore::Player::CapturedSpy & operator=(GameCore::Player::CapturedSpy &&);
    // XP2 declaration 0x2afe230
    GameCore::Player::CapturedSpy & operator=(const GameCore::Player::CapturedSpy &);
    // XP2 declaration 0x2afe2f0
    CapturedSpy(const GameCore::Player::CapturedSpy &);
    // XP2 declaration 0x2af4c80
    CapturedSpy();
    GameCore::PlayerTypes m_eOwningPlayer;  // offset 0x0
    uint m_eUnitTypeHash;  // offset 0x4
    int m_iNameIndex;  // offset 0x8
    int m_iLevel;  // offset 0xc
    GameCore::UnitPromotionTypes m_ePromotion;  // offset 0x10
    Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1, 0> > m_ePromotions;  // offset 0x18
    // XP2 declaration 0x2af5290
    AutoVariableString toString() const;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::CityWithSources
namespace GameCore::Player {
struct CityWithSources {
public:
    // XP2 declaration 0x2af4de0
    CityWithSources();
    GameCore::PlayerTypes m_ePlayer;  // offset 0x0
    uint m_uiID;  // offset 0x4
    int m_iExpireTurn;  // offset 0x8
    // XP2 declaration 0x2af5400
    AutoVariableString toString() const;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::CounterSpyYieldAward
namespace GameCore::Player {
struct CounterSpyYieldAward {
public:
    // XP2 declaration 0x2af54f0
    AutoVariableString toString() const;
    GameCore::YieldTypes m_eYieldType;  // offset 0x0
    int m_iAmount;  // offset 0x4
    int m_iPerXLevel;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::OffMapSpy
namespace GameCore::Player {
struct OffMapSpy {
public:
    // XP2 declaration 0x2af4b60
    ~OffMapSpy();
    // XP2 declaration 0x2af8800  stock constructor
    OffMapSpy(GameCore::Player::OffMapSpy &&);
    // XP2 declaration 0x2af8990
    GameCore::Player::OffMapSpy & operator=(GameCore::Player::OffMapSpy &&);
    // XP2 declaration 0x2afe670
    GameCore::Player::OffMapSpy & operator=(const GameCore::Player::OffMapSpy &);
    // XP2 declaration 0x2afe740  stock constructor
    OffMapSpy(const GameCore::Player::OffMapSpy &);
    // XP2 declaration 0x2af4a50  stock constructor
    OffMapSpy();
    uint m_eUnitTypeHash;  // offset 0x0
    int m_iNameIndex;  // offset 0x4
    int m_iLevel;  // offset 0x8
    int m_iExperiencePoints;  // offset 0xc
    int m_iReturnTurn;  // offset 0x10
    uint m_aiController;  // offset 0x14
    GameCore::PlotCoord m_kReturnLocation;  // offset 0x18
    GameCore::PlayerTypes m_eReturnCityOwner;  // offset 0x20
    Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1, 0> > m_ePromotions;  // offset 0x28
    GameCore::IDType m_iOldUnitID;  // offset 0x40
    // XP2 declaration 0x2af5340
    AutoVariableString toString() const;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::TargetCitySpyYieldPercent
namespace GameCore::Player {
struct TargetCitySpyYieldPercent {
public:
    // XP2 declaration 0x2af5550
    AutoVariableString toString() const;
    GameCore::YieldTypes m_eYieldType;  // offset 0x0
    int m_iPercent;  // offset 0x4
};
}
#endif // XP2 scaffold
