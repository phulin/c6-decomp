#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Player {

class OffMapSpy {
public:
    // XP2 declaration 0x2af4b60
    ~OffMapSpy();
    // XP2 declaration 0x2af5340
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
    // XP2 declaration 0x2af8990
    GameCore::Player::OffMapSpy & operator=(GameCore::Player::OffMapSpy &&);
    // XP2 declaration 0x2afe670
    GameCore::Player::OffMapSpy & operator=(const GameCore::Player::OffMapSpy &);
private:
    unsigned int m_eUnitTypeHash;  // 0x0
    int m_iNameIndex;  // 0x4
    int m_iLevel;  // 0x8
    int m_iExperiencePoints;  // 0xc
    int m_iReturnTurn;  // 0x10
    unsigned int m_aiController;  // 0x14
    GameCore::PlotCoord m_kReturnLocation;  // 0x18
    GameCore::PlayerTypes m_eReturnCityOwner;  // 0x20
    xp2::Type<"Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1, 0> >"> m_ePromotions;  // 0x28
    GameCore::IDType m_iOldUnitID;  // 0x40
};

} // namespace xp2::GameCore::Player
