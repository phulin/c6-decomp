#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Player {

class Influence {
    // XP2 declaration 0x2b20220
    void InitializeLogging() const;
    // XP2 declaration 0x2b21550
    void LogTokenGiven(GameCore::PlayerTypes tokenSender, GameCore::PlayerTypes tokenReceiver, bool hadUnique) const;
    // XP2 declaration 0x2b24cc0
    void LogEvent(const char * sEvent, GameCore::PlayerTypes tokenSender, GameCore::PlayerTypes tokenReceiver) const;
    // XP2 declaration 0x2b24dc0
    void LogUnique(GameCore::PlayerTypes tokenSender, GameCore::PlayerTypes tokenReceiver, bool hadUnique) const;
public:
    // XP2 declaration 0x2b34030
    ~Influence();
private:
    xp2::Type<"const int"> GAME_INFLUENCE_LOGGING;
    xp2::Type<"FAutoArchiveClassContainer<GameCore::Player::Influence>"> m_syncArchive;  // 0x0
    xp2::Type<"FAutoVariable<bool, GameCore::Player::Influence>"> m_isInitialized;  // 0x98
    xp2::Type<"FAutoVariable<FixedPointT<8>, GameCore::Player::Influence>"> m_xPointsEarned;  // 0xb0
    xp2::Type<"FAutoVariable<FixedPointT<8>, GameCore::Player::Influence>"> m_xBasePointsPerTurn;  // 0xc8
    xp2::Type<"FAutoVariable<bool, GameCore::Player::Influence>"> m_bNotEarningPoints;  // 0xe0
    xp2::Type<"FAutoVariable<int, GameCore::Player::Influence>"> m_iPointsThreshold;  // 0xf8
    xp2::Type<"FAutoVariable<int, GameCore::Player::Influence>"> m_iTokensPerThreshold;  // 0x110
    xp2::Type<"FAutoVariable<int, GameCore::Player::Influence>"> m_iTokensToGive;  // 0x128
    xp2::Type<"FAutoVariable<int, GameCore::Player::Influence>"> m_iDuplicateFirstTokens;  // 0x140
    xp2::Type<"FAutoVariable<int, GameCore::Player::Influence>"> m_iTokensOnFirstToMeet;  // 0x158
    xp2::Type<"FAutoVariable<int, GameCore::Player::Influence>"> m_iTokensOnTradeRouteStarted;  // 0x170
    xp2::Type<"FAutoVariable<int, GameCore::Player::Influence>"> m_iDuplicateTokensWhenRivalGovernment;  // 0x188
    xp2::Type<"FAutoVariable<int, GameCore::Player::Influence>"> m_iDuplicateTokensWhenTradeRouteTo;  // 0x1a0
    xp2::Type<"FAutoVariable<int, GameCore::Player::Influence>"> m_iDuplicateTokensWhenSameReligion;  // 0x1b8
    xp2::Type<"FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Influence>"> m_aiTokensReceived;  // 0x1d0
    xp2::Type<"FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Influence>"> m_aiVirtualTokensReceived;  // 0x200
    xp2::Type<"FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Influence>"> m_aiTokensReceivedModifier;  // 0x230
    xp2::Type<"FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Influence>"> m_aiMaxTokensReceived;  // 0x260
    xp2::Type<"FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Influence>"> m_aiOpenBordersCount;  // 0x290
    xp2::Type<"FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Influence>"> m_aiLevyDiscountPercent;  // 0x2c0
    xp2::Type<"FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Influence>"> m_aiCopyLuxuriesCount;  // 0x2f0
    xp2::Type<"FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Influence>"> m_aiCopyStrategicsCount;  // 0x320
    xp2::Type<"FAutoVariable<eastl::vector<bool, eastl::allocator>, GameCore::Player::Influence>"> m_disallowTokensFrom;  // 0x350
    xp2::Type<"FAutoVariable<eastl::vector<FixedPointT<8>, eastl::allocator>, GameCore::Player::Influence>"> m_axYieldPerGivenToken;  // 0x380
    xp2::Type<"FAutoVariable<eastl::vector<FixedPointT<8>, eastl::allocator>, GameCore::Player::Influence>"> m_axYieldPerTributary;  // 0x3b0
    xp2::Type<"FAutoVariable<eastl::vector<FixedPointT<8>, eastl::allocator>, GameCore::Player::Influence>"> m_axYieldModifierPerTributary;  // 0x3e0
    xp2::Type<"FAutoVariable<GameCore::PlayerTypes, GameCore::Player::Influence>"> m_eSuzerain;  // 0x410
    xp2::Type<"FAutoVariable<int, GameCore::Player::Influence>"> m_iSuzerainChangedCount;  // 0x428
    xp2::Type<"FAutoVariable<int, GameCore::Player::Influence>"> m_iSuzerainUniqueBonusDisabledCount;  // 0x440
    xp2::Type<"FAutoVariable<int, GameCore::Player::Influence>"> m_iLevyTurnCounter;  // 0x458
    xp2::Type<"FAutoVariable<int, GameCore::Player::Influence>"> m_iSuzerainVisibilityCounter;  // 0x470
    xp2::Type<"FAutoVariable<int, GameCore::Player::Influence>"> m_iLevyDiscountPercent;  // 0x488
    xp2::Type<"GameCore::ParentPtr<GameCore::Player::Instance>"> m_pPlayer;  // 0x4a0
    bool m_bGivingTokensConsidered;  // 0x4a8
};

} // namespace xp2::GameCore::Player
