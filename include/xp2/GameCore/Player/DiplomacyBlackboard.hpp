#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Player {

class DiplomacyBlackboard {
public:
    // XP2 declaration 0x2ac9b00
    ~DiplomacyBlackboard();
    // XP2 declaration 0x2ac9de0
    GameCore::Player::DiplomacyBlackboard & operator=(GameCore::Player::DiplomacyBlackboard &&);
    // XP2 declaration 0x2ada980
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    // XP2 declaration 0x2adb910
    void LogModifierActivation(GameCore::PlayerTypes ePlayer, GameCore::PlayerTypes eOpponent, String::Basic name, GameCore::FixedPoint value, GameCore::FixedPoint max, GameCore::FixedPoint accumulateAmount, int accumulateTurns, int cooldownTurns, GameCore::FixedPoint reduction);
    // XP2 declaration 0x2adbb90
    void LogModifierDeactivation(GameCore::PlayerTypes ePlayer, GameCore::PlayerTypes eOpponent, String::Basic name);
    // XP2 declaration 0x2adbe10
    void LogModifierUpdate(GameCore::PlayerTypes ePlayer, GameCore::PlayerTypes eOpponent, String::Basic name, GameCore::FixedPoint newValue);
    xp2::Type<"const uint"> DIPLOMATIC_MODIFIERS;
    xp2::Type<"GameCore::ParentPtr<GameCore::Player::Instance>"> m_pPlayer;  // 0x0
    xp2::Type<"eastl::map<long, Types::StaticArray<FixedPointT<8>, 64>, eastl::less<long>, eastl::allocator>"> m_fixedPointArrays;  // 0x8
    xp2::Type<"eastl::map<long, Types::StaticArray<unsigned int, 64>, eastl::less<long>, eastl::allocator>"> m_uintArrays;  // 0x38
    xp2::Type<"eastl::map<long, Types::StaticArray<bool, 64>, eastl::less<long>, eastl::allocator>"> m_boolArrays;  // 0x68
    xp2::Type<"Types::Vector<eastl::map<unsigned int, GameCore::Player::DiplomaticModifierTracker, eastl::less<unsigned int>, eastl::allocator>, Types::LinearAlloc::Default<1, 0> >"> m_diplomaticModifiers;  // 0x98
    GameCore::PlayerTypes m_warmongerScratchPlayer;  // 0xb0
    GameCore::FixedPoint m_warmongerScalingMultiplier;  // 0xb4
    GameCore::FixedPoint m_warmongerScratchValue;  // 0xb8
    xp2::Type<"Types::StaticArray<int, 64>"> m_aiBrokenPromises;  // 0xbc
    xp2::Type<"Types::StaticArray<int, 64>"> m_aiKeptPromises;  // 0x1bc
    xp2::Type<"Types::StaticArray<int, 64>"> m_aiNoPromises;  // 0x2bc
    xp2::Type<"Types::StaticArray<int, 64>"> m_aiBrokenPromiseTurn;  // 0x3bc
    xp2::Type<"Types::StaticArray<int, 64>"> m_aiBrokenPledges;  // 0x4bc
    xp2::Type<"Types::StaticArray<int, 64>"> m_aiKeptPledges;  // 0x5bc
    xp2::Type<"Types::StaticArray<int, 64>"> m_aiNoPledges;  // 0x6bc
    xp2::Type<"Types::StaticArray<int, 64>"> m_aiFirstImpressions;  // 0x7bc
    xp2::Type<"Types::StaticArray<int, 64>"> m_aiOneSidedTradeValue;  // 0x8bc
};

} // namespace xp2::GameCore::Player
