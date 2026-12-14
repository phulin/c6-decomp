#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI {

class BoostSupportFunctions {
public:
    // XP2 declaration 0x1fc98e0
    // DWARF: void SetUpFunctions(Types::Vector<GameCore::AI::BoostSupport, Types::LinearAlloc::Default<1, 0> > & boosts);
    void SetUpFunctions(xp2::Type<"Types::Vector<GameCore::AI::BoostSupport, Types::LinearAlloc::Default<1, 0> >"> & boosts);
    // XP2 declaration 0x1fca5c0
    BoostSupportFunctions();
    // XP2 declaration 0x1fca5f0
    void Initialize();
    // XP2 declaration 0x1fca9f0
    void Uninitialize();
private:
    // XP2 declaration 0x1fcaa00
    bool HasScout(const GameCore::Definition::Boost &, const GameCore::Player::Instance & player);
    // XP2 declaration 0x1fcab20
    bool HasTradeRoute(const GameCore::Definition::Boost &, const GameCore::Player::Instance & player);
    // XP2 declaration 0x1fcab60
    bool HasAnyUnit(const GameCore::Definition::Boost & boost, const GameCore::Player::Instance & player);
    // XP2 declaration 0x1fcace0
    bool HasUnit(const GameCore::Definition::Boost & boost, const GameCore::Player::Instance & player);
    // XP2 declaration 0x1fcae90
    bool NoTechFor(const GameCore::Definition::Boost & boost, const GameCore::Player::Instance & player);
    // XP2 declaration 0x1fcaee0
    bool CannotDeployUnit(const GameCore::Definition::Boost & boost, const GameCore::Player::Instance & player);
    // XP2 declaration 0x1fcafe0
    bool NoCampKnowledge(const GameCore::Definition::Boost & boost, const GameCore::Player::Instance & player);
    // XP2 declaration 0x1fcb000
    bool NoResourceToImprove(const GameCore::Definition::Boost & boost, const GameCore::Player::Instance & player);
    // XP2 declaration 0x1fcb120
    bool NoSpecificResource(const GameCore::Definition::Boost & boost, const GameCore::Player::Instance & player);
public:
    // XP2 declaration 0x21018f0
    ~BoostSupportFunctions();
private:
    xp2::Type<"eastl::hash_map<unsigned int, std::__1::function<bool (const GameCore::Definition::Boost &, const GameCore::Player::Instance &)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>"> m_techBoostFunctions;  // 0x0
};

} // namespace xp2::GameCore::AI
