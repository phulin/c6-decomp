#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { struct GameModifierAnalysis; }
namespace GameCore::Player { class Instance; }

#include "uint.hpp"

namespace GameCore::AI {

class CongressSupport {
    eastl::hash_map<unsigned int, std::function<bool (const GameCore::Player::Instance &, int, GameCore::AI::GameModifierAnalysis &)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false> m_selectorFunctions;
public:
    // XP2 declaration 0x209c9e0
    CongressSupport() = default;
    // XP2 declaration 0x209ca10
    void Initialize();
    // XP2 declaration 0x209fdf0
    void Uninitialize();
    // XP2 declaration 0x209fe00
    bool FindTarget(uint hash, const GameCore::Player::Instance & owner, int option, GameCore::AI::GameModifierAnalysis & output) const;
private:
    // XP2 declaration 0x209d040
    bool BorderControlTarget(const GameCore::Player::Instance & owner, int option, GameCore::AI::GameModifierAnalysis & output);
    // XP2 declaration 0x209d160
    bool District(const GameCore::Player::Instance & owner, int option, GameCore::AI::GameModifierAnalysis & output);
    // XP2 declaration 0x209d4c0
    bool FeatureType(const GameCore::Player::Instance & owner, int option, GameCore::AI::GameModifierAnalysis & output);
    // XP2 declaration 0x209d700
    bool Government(const GameCore::Player::Instance & owner, int option, GameCore::AI::GameModifierAnalysis & output);
    // XP2 declaration 0x209d920
    bool GreatPersonClass(const GameCore::Player::Instance & owner, int option, GameCore::AI::GameModifierAnalysis & output);
    // XP2 declaration 0x209d9f0
    bool GreatPersonPatronage(const GameCore::Player::Instance & owner, int option, GameCore::AI::GameModifierAnalysis & output);
    // XP2 declaration 0x209dfc0
    bool GreatWorkObjectType(const GameCore::Player::Instance & owner, int option, GameCore::AI::GameModifierAnalysis & output);
    // XP2 declaration 0x209e220
    bool GrievancesType(const GameCore::Player::Instance & owner, int option, GameCore::AI::GameModifierAnalysis & output);
    // XP2 declaration 0x209e310
    bool MigrationTarget(const GameCore::Player::Instance & owner, int option, GameCore::AI::GameModifierAnalysis & output);
    // XP2 declaration 0x209e4f0
    bool MinorCivBonus(const GameCore::Player::Instance & owner, int option, GameCore::AI::GameModifierAnalysis & output);
    // XP2 declaration 0x209e890
    bool MostCommonLuxury(const GameCore::Player::Instance & owner, int option, GameCore::AI::GameModifierAnalysis & output);
    // XP2 declaration 0x209eae0
    bool PlayerOrDiploLeader(const GameCore::Player::Instance & owner, int option, GameCore::AI::GameModifierAnalysis & output);
    // XP2 declaration 0x209ec30
    bool Policy(const GameCore::Player::Instance & owner, int option, GameCore::AI::GameModifierAnalysis & output);
    // XP2 declaration 0x209ed00
    bool PowerBuilding(const GameCore::Player::Instance & owner, int option, GameCore::AI::GameModifierAnalysis & output);
    // XP2 declaration 0x209f000
    bool Project(const GameCore::Player::Instance & owner, int option, GameCore::AI::GameModifierAnalysis & output);
    // XP2 declaration 0x209f6d0
    bool ReligiousTarget(const GameCore::Player::Instance & owner, int option, GameCore::AI::GameModifierAnalysis & output);
    // XP2 declaration 0x209f7d0
    bool SpyOperation(const GameCore::Player::Instance & owner, int option, GameCore::AI::GameModifierAnalysis & output);
    // XP2 declaration 0x209f7f0
    bool TradingPartners(const GameCore::Player::Instance & owner, int option, GameCore::AI::GameModifierAnalysis & output);
    // XP2 declaration 0x209f950
    bool UnitBuildYield(const GameCore::Player::Instance & owner, int option, GameCore::AI::GameModifierAnalysis & output);
    // XP2 declaration 0x209fb50
    bool UnitPromotionClass(const GameCore::Player::Instance & owner, int option, GameCore::AI::GameModifierAnalysis & output);
    // XP2 declaration 0x209fea0
    int GetNumCitiesWithLoyaltyIssues(const GameCore::Player::Instance & owner) const;
    // XP2 declaration 0x209ff40
    int GetNumCitiesWithHousingRoom(const GameCore::Player::Instance & owner) const;
};

} // namespace GameCore::AI
