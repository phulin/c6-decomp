#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Player/Component/IInstance.hpp"

namespace xp2::GameCore::Player {

class Congress : public GameCore::Player::Component::IInstance {
public:
    // XP2 declaration 0x2a65ae0
    static GameCore::Player::Congress * Create();
    // XP2 declaration 0x2a65b50
    Congress();
    // XP2 declaration 0x2a66320
    // XP2 declaration 0x2a66430
    virtual ~Congress();
    // XP2 declaration 0x2a66f70
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    unsigned int ms_uiComponentIndex;
    xp2::Type<"GameCore::ParentPtr<GameCore::Player::Instance>"> m_pPlayer;  // 0x18
    xp2::Type<"FAutoArchiveClassContainer<GameCore::Player::Congress>"> m_syncArchive;  // 0x20
    xp2::Type<"FAutoVariable<int, GameCore::Player::Congress>"> m_iPlayerFavor;  // 0xb8
    xp2::Type<"FAutoVariable<int, GameCore::Player::Congress>"> m_iLifetimeFavor;  // 0xd0
    xp2::Type<"FAutoVariable<int, GameCore::Player::Congress>"> m_iPlayerFavorEnteringCongress;  // 0xe8
    xp2::Type<"FAutoVariable<int, GameCore::Player::Congress>"> m_iExtraFavorPerTurn;  // 0x100
    xp2::Type<"FAutoVariable<int, GameCore::Player::Congress>"> m_iSuzerainFavorMultiplier;  // 0x118
    xp2::Type<"FAutoVariable<int, GameCore::Player::Congress>"> m_iAllianceFavorMultiplier;  // 0x130
    xp2::Type<"FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Congress>"> m_aiSuzerainFavorByType;  // 0x148
    xp2::Type<"FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Congress>"> m_aiInfluenceTokenFavorByType;  // 0x170
    xp2::Type<"FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Congress>"> m_aiTradeRouteFavorByType;  // 0x198
    xp2::Type<"FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Congress>"> m_iFavorFromGovernmentSlots;  // 0x1c0
    xp2::Type<"FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Congress>"> m_aiTradeRouteByTypeModifier;  // 0x1e8
    xp2::Type<"FAutoVariable<int, GameCore::Player::Congress>"> m_iEmergencyTargetFavorModifier;  // 0x210
    xp2::Type<"FAutoVariable<int, GameCore::Player::Congress>"> m_iEmergencyMemberFavorModifier;  // 0x228
    xp2::Type<"FAutoVariable<int, GameCore::Player::Congress>"> m_iGreatPersonFavorModifier;  // 0x240
    xp2::Type<"FAutoVariable<int, GameCore::Player::Congress>"> m_iBidCostModifier;  // 0x258
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::Player::ResolutionEffectRefund, eastl::allocator>, GameCore::Player::Congress>"> m_vResolutionEffectRefunds;  // 0x270
    xp2::Type<"FAutoVariable<bool, GameCore::Player::Congress>"> m_bWantsCongresstoMeet;  // 0x2a0
    xp2::Type<"FAutoVariable<int, GameCore::Player::Congress>"> m_iDiploVPLastTurn;  // 0x2b8
    int m_iLastTurnConsideredCongress;  // 0x2d0
    int m_iCongressStageCompleted;  // 0x2d4
};

} // namespace xp2::GameCore::Player
