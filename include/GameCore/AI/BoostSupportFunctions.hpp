#pragma once

#include "XP2/Types.hpp"

#include "Types/Vector.hpp"
#include "GameCore/AI/BoostSupport.hpp"
#include <EASTL/hash_map.h>
#include <functional>

namespace GameCore::AI {

class BoostSupportFunctions {
public:
    void SetUpFunctions(::Types::Vector<BoostSupport, ::Types::LinearAlloc::Default<1, 0>>& boosts);
    BoostSupportFunctions();
    void Initialize();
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
    bool NoTechFor(const GameCore::Definition::Boost & boost, const GameCore::Player::Instance & player);
    // XP2 declaration 0x1fcaee0
    bool CannotDeployUnit(const GameCore::Definition::Boost & boost, const GameCore::Player::Instance & player);
    bool NoCampKnowledge(const GameCore::Definition::Boost & boost, const GameCore::Player::Instance & player);
    // XP2 declaration 0x1fcb000
    bool NoResourceToImprove(const GameCore::Definition::Boost & boost, const GameCore::Player::Instance & player);
    // XP2 declaration 0x1fcb120
    bool NoSpecificResource(const GameCore::Definition::Boost & boost, const GameCore::Player::Instance & player);
public:
    ~BoostSupportFunctions();
private:
    eastl::hash_map<unsigned int, std::function<bool(const GameCore::Definition::Boost &, const GameCore::Player::Instance &)>> m_techBoostFunctions;  // 0x0
};

} // namespace GameCore::AI
