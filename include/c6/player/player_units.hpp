#pragma once

#if 0 // XP2 scaffold
// GameCore::Player::BasePromotion
namespace GameCore::Player {
class BasePromotion {
public:
    // XP2 declaration 0x2ba8790
    AutoVariableString toString() const;
    GameCore::UnitTypes m_eUnit;  // offset 0x0
    GameCore::UnitPromotionTypes m_ePromotion;  // offset 0x4
    int m_iCount;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::ProposedPromotion
namespace GameCore::Player {
class ProposedPromotion {
public:
    // XP2 declaration 0x2ba8730
    AutoVariableString toString() const;
    GameCore::UnitPromotionTypes m_ePromotion;  // offset 0x0
    GameCore::IDType m_iUnitID;  // offset 0x4
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::RandomPromotionSelection
namespace GameCore::Player {
class RandomPromotionSelection {
public:
    // XP2 declaration 0x2ba86d0
    AutoVariableString toString() const;
    GameCore::UnitPromotionTypes m_ePromotion;  // offset 0x0
    int m_iTimesSelected;  // offset 0x4
};
}
#endif // XP2 scaffold
