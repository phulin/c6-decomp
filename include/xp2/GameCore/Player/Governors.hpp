#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Player/Component/IInstance.hpp"

namespace xp2::GameCore::Player {

class Governors : public GameCore::Player::Component::IInstance {
public:
    // XP2 declaration 0x242bd00
    void SetTargetGovernor(GameCore::GovernorTypes eGovernor);
    // XP2 declaration 0x242bd30
    void ChangeDiplomaticFavor(int iDelta);
    // XP2 declaration 0x2b09560
    static GameCore::Player::Governors * Create();
    // XP2 declaration 0x2b095d0
    Governors();
    // XP2 declaration 0x2b09880
    // XP2 declaration 0x2b09900
    virtual ~Governors();
    // XP2 declaration 0x2b0ae20
    void HandleLogging(String::Basic sEventType, GameCore::Governor::Instance * pkGovernor, GameCore::City::Instance * pkCity);
    // XP2 declaration 0x2b0b100
    const bool CanEverEarnPromotion(GameCore::GovernorTypes eGovernor, GameCore::GovernorPromotionTypes ePromotion) const;
    // XP2 declaration 0x2b0c910
    bool IsGovernorEstablished(GameCore::Governor::Instance * pkGovernor);
    // XP2 declaration 0x2b0ccb0
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    unsigned int ms_uiComponentIndex;
    xp2::Type<"const uint"> GOVERNORS_LOGGING;
    int iStartingGovernorCount;  // 0x14
    GameCore::Player::GovernorList m_aPlayerGovernors;  // 0x18
    int m_iMaxGovernorTitles;  // 0x60
    xp2::Type<"GameCore::ParentPtr<GameCore::Player::Instance>"> m_pPlayer;  // 0x68
    xp2::Type<"FAutoArchiveClassContainer<GameCore::Player::Governors>"> m_syncArchive;  // 0x70
    xp2::Type<"FAutoVariable<int, GameCore::Player::Governors>"> m_iGovernorPoints;  // 0x108
    xp2::Type<"FAutoVariable<int, GameCore::Player::Governors>"> m_iNeutralizedIndefinitely;  // 0x120
    xp2::Type<"FAutoVariable<bool, GameCore::Player::Governors>"> m_bTitleConsidered;  // 0x138
    xp2::Type<"FAutoVariable<GameCore::GovernorTypes, GameCore::Player::Governors>"> m_eFavoredGovernor;  // 0x150
    xp2::Type<"FAutoVariable<int, GameCore::Player::Governors>"> m_iDiplomaticFavor;  // 0x168
};

} // namespace xp2::GameCore::Player
