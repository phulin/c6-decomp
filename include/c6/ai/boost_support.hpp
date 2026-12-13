#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::BoostManager
namespace GameCore::AI {
class BoostManager {
public:
    // XP2 declaration 0x2043a50
    ~BoostManager();
    // XP2 declaration 0x2043ab0
    GameCore::AI::BoostManager & operator=(GameCore::AI::BoostManager &&);
    // XP2 declaration 0x1fc98a0
    BoostManager();
    // XP2 declaration 0x1fc9700
    void Initialize(GameCore::Player::Instance * player, uint allowedActiveBoosts);
    // XP2 declaration 0x1fc9940
    void Uninitialize();
    // XP2 declaration 0x1fc9970
    void AddPlayerAgenda(GameCore::AgendaTypes agenda);
    // XP2 declaration 0x1fca2b0
    void ManageBoosts(const Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1, 0> > & desiredTechs, const char * systemName);
    // XP2 declaration 0x1fc99c0
    void ManageBoosts(const Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1, 0> > & desiredCivics, const char * systemName);
    // XP2 declaration 0x1fc9820
    AutoVariableString toString() const;
private:
    // XP2 declaration 0x1fca490
    const GameCore::Definition::Boost * GetBoostPtr(GameCore::TechTypes tech);
    // XP2 declaration 0x1fc9ba0
    const GameCore::Definition::Boost * GetBoostPtr(GameCore::CivicTypes civic);
    using BoostPresentValue = std::__1::function<FixedPointT<8> (int)>;
    using TreeSystemName = std::__1::function<String::BasicT<String::BasicStringAlloc, ASCII> (int)>;
    // XP2 declaration 0x1fc9be0
    void ManageBoosts(const Types::Vector<const GameCore::Definition::Boost *, Types::LinearAlloc::Default<1, 0> > & desiredBoosts, GameCore::AI::BoostManager::BoostPresentValue valueFcn, GameCore::AI::BoostManager::TreeSystemName nameFcn);
    struct BoostManagement;
    GameCore::Player::Instance * m_player;  // offset 0x0
    Types::Vector<GameCore::AI::BoostManager::BoostManagement, Types::LinearAlloc::Default<1, 0> > m_managedBoosts;  // offset 0x8
    Types::Vector<GameCore::AI::BoostSupport, Types::LinearAlloc::Default<1, 0> > m_supportFunctions;  // offset 0x20
    uint m_allowedActiveBoosts;  // offset 0x38
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BoostManager::BoostManagement
namespace GameCore::AI {
struct BoostManager::BoostManagement {
public:
    GameCore::IDType BehaviorTreeControlId;  // offset 0x0
    int BoostUniquenessHash;  // offset 0x4
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BoostSupport
namespace GameCore::AI {
struct BoostSupport {
public:
    // XP2 declaration 0x1fce3d0
    BoostSupport(const GameCore::AI::BoostSupport &);
    // XP2 declaration 0x1fce4a0
    BoostSupport(GameCore::AI::BoostSupport &&);
    // XP2 declaration 0x1fce580
    ~BoostSupport();
    // XP2 declaration 0x21135b0
    GameCore::AI::BoostSupport & operator=(const GameCore::AI::BoostSupport &);
    String::Basic BehaviorTreeName;  // offset 0x0
    uint32 OperationNameHash;  // offset 0x8
    uint32 UniquenessHash;  // offset 0xc
    uint32 TestFunctionHash;  // offset 0x10
    GameCore::AI::BoostFunction BoostTestFunction;  // offset 0x20
    // XP2 declaration 0x21037b0
    BoostSupport();
    // No separate body
    void Reset();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BoostSupportFunctions
namespace GameCore::AI {
class BoostSupportFunctions {
public:
    // XP2 declaration 0x21018f0
    ~BoostSupportFunctions();
    // XP2 declaration 0x1fca5c0
    BoostSupportFunctions();
    // XP2 declaration 0x1fca5f0
    void Initialize();
    // XP2 declaration 0x1fca9f0
    void Uninitialize();
    // XP2 declaration 0x1fc98e0
    void SetUpFunctions(Types::Vector<GameCore::AI::BoostSupport, Types::LinearAlloc::Default<1, 0> > & boosts);
private:
    eastl::hash_map<unsigned int, std::__1::function<bool (const GameCore::Definition::Boost &, const GameCore::Player::Instance &)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false> m_techBoostFunctions;  // offset 0x0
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
}
#endif // XP2 scaffold
