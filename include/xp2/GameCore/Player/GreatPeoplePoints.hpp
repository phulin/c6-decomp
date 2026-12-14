#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Player {

class GreatPeoplePoints {
public:
    // XP2 declaration 0x2b33f70
    ~GreatPeoplePoints();
private:
    xp2::Type<"FAutoArchiveClassContainer<GameCore::Player::GreatPeoplePoints>"> m_syncArchive;  // 0x0
    xp2::Type<"FAutoVariable<eastl::vector<FixedPointT<8>, eastl::allocator>, GameCore::Player::GreatPeoplePoints>"> m_axPointsTotal;  // 0x98
    xp2::Type<"FAutoVariable<Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::GreatPeoplePoints>"> m_axPointsEarnedThisTurn;  // 0xc8
    xp2::Type<"FAutoVariable<eastl::vector<FixedPointT<8>, eastl::allocator>, GameCore::Player::GreatPeoplePoints>"> m_axBonusPointsPerTurn;  // 0xf0
    xp2::Type<"FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::GreatPeoplePoints>"> m_aiBonusPointsPerTurnPercent;  // 0x120
    xp2::Type<"FAutoVariable<int, GameCore::Player::GreatPeoplePoints>"> m_iFreeGreatPersonPoints;  // 0x150
    xp2::Type<"FAutoVariable<int, GameCore::Player::GreatPeoplePoints>"> m_iPointsRefundPercent;  // 0x168
    xp2::Type<"FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::GreatPeoplePoints>"> m_aiPatronageDiscountPercent;  // 0x180
    xp2::Type<"FAutoVariable<eastl::vector<FixedPointT<8>, eastl::allocator>, GameCore::Player::GreatPeoplePoints>"> m_axYieldModifierPerEarnedGreatPerson;  // 0x1b0
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::Player::YieldChangePerEarnedGreatPersonClassOnResourceType, eastl::allocator>, GameCore::Player::GreatPeoplePoints>"> m_aYieldChangePerEarnedGreatPersonClass;  // 0x1e0
    xp2::Type<"FAutoVariable<bool, GameCore::Player::GreatPeoplePoints>"> m_bNoPatronageFaith;  // 0x210
    xp2::Type<"FAutoVariable<bool, GameCore::Player::GreatPeoplePoints>"> m_bNoPatronageGold;  // 0x228
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::Player::GreatPersonEarnedBoost, eastl::allocator>, GameCore::Player::GreatPeoplePoints>"> m_aGreatPersonBoostList;  // 0x240
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::GreatPersonClassTypes, eastl::allocator>, GameCore::Player::GreatPeoplePoints>"> m_aGreatPersonClassNoPoints;  // 0x270
    xp2::Type<"GameCore::ParentPtr<GameCore::Player::Instance>"> m_pPlayer;  // 0x2a0
};

} // namespace xp2::GameCore::Player
