#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { class DiplomaticTransition; }
namespace GameCore::Player { class Instance; }

namespace GameCore::AI {

class DiplomaticSupport {
public:
    using ConditionFunction = std::function<bool (const GameCore::Player::Instance &, const GameCore::Player::Instance &)>;
    using TransitionFunction = std::function<bool (GameCore::Player::Instance &, const GameCore::Player::Instance &)>;
private:
    eastl::hash_map<unsigned int, std::function<bool (const GameCore::Player::Instance &, const GameCore::Player::Instance &)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false> m_conditionFunctions;
    eastl::hash_map<unsigned int, std::function<bool (GameCore::Player::Instance &, const GameCore::Player::Instance &)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false> m_transitionFunctions;
public:
    // XP2 declaration 0x209ac00
    DiplomaticSupport() = default;
    // XP2 declaration 0x209ac70
    void Initialize();
    // XP2 declaration 0x209c910
    void Uninitialize();
    // XP2 declaration 0x209c930
    void SetupFunctions(GameCore::AI::DiplomaticTransition & state) const;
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
};

} // namespace GameCore::AI
