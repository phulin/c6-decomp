#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"

namespace GameCore::Player {

class CapturedSpy {
public:
    // XP2 declaration 0x2af4c80
    CapturedSpy();
    // XP2 declaration 0x2af4cd0
    ~CapturedSpy();
    // XP2 declaration 0x2af5290
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x2af72e0
    CapturedSpy(GameCore::Player::CapturedSpy &&);
    // XP2 declaration 0x2af7490
    GameCore::Player::CapturedSpy & operator=(GameCore::Player::CapturedSpy &&);
    // XP2 declaration 0x2afe230
    GameCore::Player::CapturedSpy & operator=(const GameCore::Player::CapturedSpy &);
    // XP2 declaration 0x2afe2f0
    CapturedSpy(const GameCore::Player::CapturedSpy &);
private:
    GameCore::PlayerTypes m_eOwningPlayer;  // 0x0
    unsigned int m_eUnitTypeHash;  // 0x4
    int m_iNameIndex;  // 0x8
    int m_iLevel;  // 0xc
    GameCore::UnitPromotionTypes m_ePromotion;  // 0x10
    xp2::Type<"Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1, 0> >"> m_ePromotions;  // 0x18
};

} // namespace GameCore::Player
