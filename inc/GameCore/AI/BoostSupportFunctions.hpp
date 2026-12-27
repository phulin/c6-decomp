#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { struct BoostSupport; }
namespace GameCore::Definition { class Boost; }
namespace GameCore::Player { class Instance; }

#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::AI {

class BoostSupportFunctions {
    eastl::hash_map<unsigned int, std::function<bool (const GameCore::Definition::Boost &, const GameCore::Player::Instance &)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false> m_techBoostFunctions;
public:
    // XP2 declaration 0x1fca5c0
    BoostSupportFunctions() = default;
    // XP2 declaration 0x1fca5f0
    void Initialize();
    // XP2 declaration 0x1fca9f0
    void Uninitialize();
    // XP2 declaration 0x1fc98e0
    void SetUpFunctions(::Types::Vector<GameCore::AI::BoostSupport, ::Types::LinearAlloc::Default<1, 0> > & boosts);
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
};

} // namespace GameCore::AI
