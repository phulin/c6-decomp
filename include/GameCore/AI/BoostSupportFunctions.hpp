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
    bool HasScout(const GameCore::Definition::Boost &, const GameCore::Player::Instance & player);
    bool HasTradeRoute(const GameCore::Definition::Boost &, const GameCore::Player::Instance & player);
    bool HasAnyUnit(const GameCore::Definition::Boost & boost, const GameCore::Player::Instance & player);
    bool HasUnit(const GameCore::Definition::Boost & boost, const GameCore::Player::Instance & player);
    bool NoTechFor(const GameCore::Definition::Boost & boost, const GameCore::Player::Instance & player);
    bool CannotDeployUnit(const GameCore::Definition::Boost & boost, const GameCore::Player::Instance & player);
    bool NoCampKnowledge(const GameCore::Definition::Boost & boost, const GameCore::Player::Instance & player);
    bool NoResourceToImprove(const GameCore::Definition::Boost & boost, const GameCore::Player::Instance & player);
    bool NoSpecificResource(const GameCore::Definition::Boost & boost, const GameCore::Player::Instance & player);
public:
    ~BoostSupportFunctions();
private:
    eastl::hash_map<unsigned int, std::function<bool(const GameCore::Definition::Boost &, const GameCore::Player::Instance &)>> m_techBoostFunctions;  // 0x0
};

} // namespace GameCore::AI
