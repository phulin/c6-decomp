#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI {

class DiplomaticSupport {
public:
    // XP2 declaration 0x209ac00
    DiplomaticSupport();
    // XP2 declaration 0x209ac70
    void Initialize();
private:
    // XP2 declaration 0x209b870
    bool AtWar(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent);
    // XP2 declaration 0x209b890
    bool AtPeace(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent);
    // XP2 declaration 0x209b8b0
    bool CanDenounce(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent);
    // XP2 declaration 0x209b980
    bool CanGoToWar(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent);
    // XP2 declaration 0x209bab0
    bool ReadyForWar(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent);
    // XP2 declaration 0x209bac0
    bool CanDeclareFriendship(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent);
    // XP2 declaration 0x209bc10
    bool CanOfferAlliance(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent);
    // XP2 declaration 0x209be50
    bool DeclaredFriend(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent);
    // XP2 declaration 0x209be80
    bool HasMaxInfluence(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent);
    // XP2 declaration 0x209beb0
    bool NotMaxInfluence(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent);
    // XP2 declaration 0x209bee0
    bool GoToWar(GameCore::Player::Instance & diplo, const GameCore::Player::Instance & opponent);
    // XP2 declaration 0x209c1e0
    bool MakePeace(GameCore::Player::Instance & diplo, const GameCore::Player::Instance & opponent);
    // XP2 declaration 0x209c220
    bool OnDenouncePlayer(GameCore::Player::Instance & diplo, const GameCore::Player::Instance & opponent);
    // XP2 declaration 0x209c4a0
    bool OnDeclareFriendship(GameCore::Player::Instance & diplo, const GameCore::Player::Instance & opponent);
    // XP2 declaration 0x209c580
    bool OnOfferAlliance(GameCore::Player::Instance & diplo, const GameCore::Player::Instance & opponent);
    // XP2 declaration 0x209c900
    bool OnWarDeclared(GameCore::Player::Instance & diplo, const GameCore::Player::Instance &);
public:
    // XP2 declaration 0x209c910
    void Uninitialize();
    // XP2 declaration 0x209c930
    void SetupFunctions(GameCore::AI::DiplomaticTransition & state) const;
    // XP2 declaration 0x21018d0
    ~DiplomaticSupport();
private:
    xp2::Type<"eastl::hash_map<unsigned int, std::__1::function<bool (const GameCore::Player::Instance &, const GameCore::Player::Instance &)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>"> m_conditionFunctions;  // 0x0
    xp2::Type<"eastl::hash_map<unsigned int, std::__1::function<bool (GameCore::Player::Instance &, const GameCore::Player::Instance &)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>"> m_transitionFunctions;  // 0x28
};

} // namespace xp2::GameCore::AI
