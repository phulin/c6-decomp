#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Player {

class Treasury {
public:
    // XP2 declaration 0x2b99a40
    ~Treasury();
private:
    xp2::Type<"FAutoArchiveClassContainer<GameCore::Player::Treasury>"> m_syncArchive;  // 0x0
    xp2::Type<"GameCore::ParentPtr<GameCore::Player::Instance>"> m_pPlayer;  // 0x98
    xp2::Type<"FAutoVariable<FixedPointT<8>, GameCore::Player::Treasury>"> m_xGoldBalance;  // 0xa0
    xp2::Type<"FAutoVariable<FixedPointT<8>, GameCore::Player::Treasury>"> m_xGoldRateChange;  // 0xb8
    xp2::Type<"FAutoVariable<FixedPointT<8>, GameCore::Player::Treasury>"> m_xCachedNetIncome;  // 0xd0
    xp2::Type<"FAutoVariable<FixedPointT<8>, GameCore::Player::Treasury>"> m_xGoldInterestPercent;  // 0xe8
    xp2::Type<"FAutoVariable<FixedPointT<8>, GameCore::Player::Treasury>"> m_xCachedNetIncomeExcludingTrade;  // 0x100
    xp2::Type<"FAutoVariable<int, GameCore::Player::Treasury>"> m_iBankruptcyAmenities;  // 0x118
    xp2::Type<"FAutoVariable<int, GameCore::Player::Treasury>"> m_iMaintDiscountPerUnit;  // 0x130
    xp2::Type<"FAutoVariable<int, GameCore::Player::Treasury>"> m_iUnitUpgradeDiscountPercent;  // 0x148
    xp2::Type<"FAutoVariable<int, GameCore::Player::Treasury>"> m_iMaintDiscountPerWMDModifier;  // 0x160
    xp2::Type<"FAutoVariable<int, GameCore::Player::Treasury>"> m_iLeviedUnitUpgradeDiscountPercent;  // 0x178
    xp2::Type<"FAutoVariable<Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Treasury>"> m_axGoldDispersalChange;  // 0x190
    xp2::Type<"FAutoVariable<Types::Vector<std::__1::pair<unsigned int, unsigned int>, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Treasury>"> m_aiGoldDiplomaticDeals;  // 0x1b8
};

} // namespace xp2::GameCore::Player
