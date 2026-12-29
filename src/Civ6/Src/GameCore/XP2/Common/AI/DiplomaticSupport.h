#pragma once

#include <functional>
#include <EASTL/hash_map.h>
#include "CivTech/SDKSources/EASTL/EASTL/functional.h"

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
    DiplomaticSupport();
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

namespace GameCore::AI { struct GameModifierAnalysis; }
namespace GameCore::Player { class Instance; }

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::AI {

class CongressSupport {
    eastl::hash_map<unsigned int, std::function<bool (const GameCore::Player::Instance &, int, GameCore::AI::GameModifierAnalysis &)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false> m_selectorFunctions;
public:
    // XP2 declaration 0x209c9e0
    CongressSupport();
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
