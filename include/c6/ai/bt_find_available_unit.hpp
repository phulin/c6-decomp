#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::FindAvailableUnitNode
namespace GameCore::AI::BehaviorTree {
class FindAvailableUnitNode {
public:
    // XP2 declaration 0x26d5500
    static GameCore::AI::BehaviorTree::ACTION_STATE Update(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE currentState, bool runFromDeferred, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree);
    // XP2 declaration 0x26d5ba0
    static const char * Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::FindTargetsNode
namespace GameCore::AI::BehaviorTree {
class FindTargetsNode {
public:
    // XP2 declaration 0x26d5c80
    static GameCore::AI::BehaviorTree::ACTION_STATE Update(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE currentState, bool runFromDeferred, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree);
    // XP2 declaration 0x26d61e0
    static const char * Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::FindUnitsEvaluator
namespace GameCore::AI::BehaviorTree {
class FindUnitsEvaluator : public GameCore::AI::Control::UnitEvaluator {
public:
    // XP2 declaration 0x26d7280
    FindUnitsEvaluator(const GameCore::AI::BehaviorTree::UnitPriorityList & list, const GameCore::PlotCoord & location, bool getUpgradeable);
    // XP2 declaration 0x26d5220
    virtual bool ChooseUnitsFrom(Types::Vector<GameCore::Unit::Instance *, Types::LinearAlloc::Default<1, 0> > & availableUnits);  // virtual slot 0
private:
    const GameCore::AI::BehaviorTree::UnitPriorityList & m_list;  // offset 0x8
    const GameCore::PlotCoord & m_location;  // offset 0x10
    bool m_getUpgradeable;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::HasGreatPersonNode
namespace GameCore::AI::BehaviorTree {
class HasGreatPersonNode {
public:
    // XP2 declaration 0x26d6c70
    static GameCore::AI::BehaviorTree::ACTION_STATE Update(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE currentState, bool runFromDeferred, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree);
    // XP2 declaration 0x26d6de0
    static const char * Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::HasInquisitionNode
namespace GameCore::AI::BehaviorTree {
class HasInquisitionNode {
public:
    // XP2 declaration 0x26d68e0
    static GameCore::AI::BehaviorTree::ACTION_STATE Update(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE currentState, bool runFromDeferred, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree);
    // XP2 declaration 0x26d6900
    static const char * Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::HasValidTargetNode
namespace GameCore::AI::BehaviorTree {
class HasValidTargetNode {
public:
    // XP2 declaration 0x26d61f0
    static GameCore::AI::BehaviorTree::ACTION_STATE Update(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE currentState, bool runFromDeferred, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree);
    // XP2 declaration 0x26d6340
    static const char * Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::IsAtWarNode
namespace GameCore::AI::BehaviorTree {
class IsAtWarNode {
public:
    // XP2 declaration 0x26d6350
    static GameCore::AI::BehaviorTree::ACTION_STATE Update(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE currentState, bool runFromDeferred, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree);
    // XP2 declaration 0x26d6550
    static const char * Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::IsNearFalloutNode
namespace GameCore::AI::BehaviorTree {
class IsNearFalloutNode {
public:
    // XP2 declaration 0x26d6580
    static GameCore::AI::BehaviorTree::ACTION_STATE Update(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE currentState, bool runFromDeferred, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree);
    // XP2 declaration 0x26d6760
    static const char * Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::LaunchInquisitionNode
namespace GameCore::AI::BehaviorTree {
class LaunchInquisitionNode {
public:
    // XP2 declaration 0x26d6930
    static GameCore::AI::BehaviorTree::ACTION_STATE Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree);
    // XP2 declaration 0x26d6c50
    static const char * Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output);
    // XP2 declaration 0x26d6ab0
    static void Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::LuaScriptNode
namespace GameCore::AI::BehaviorTree {
class LuaScriptNode {
public:
    // XP2 declaration 0x26d6770
    static GameCore::AI::BehaviorTree::ACTION_STATE Update(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE currentState, bool runFromDeferred, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree);
    // XP2 declaration 0x26d68d0
    static const char * Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::NearestCityJob
namespace GameCore::AI::BehaviorTree {
class NearestCityJob : public Platform::Job {
public:
    // XP2 declaration 0x26d7460
    NearestCityJob(const GameCore::AI::BehaviorTree::NearestCityJob &);
    // XP2 declaration 0x26d76e0
    virtual ~NearestCityJob();  // virtual slot 0
    // XP2 declaration 0x26d8090
    NearestCityJob(GameCore::AI::BehaviorTree::NearestCityJob &&);
    // XP2 declaration 0x26d8130
    NearestCityJob();
    // XP2 declaration 0x26d7400
    void Initialize(const GameCore::Player::Instance & owner, GameCore::IDType unitId, GameCore::DistrictTypes goal);
    // XP2 declaration 0x26d7700
    virtual void Execute(const uint32 nThreadID);  // virtual slot 2
    // XP2 declaration 0x26d74c0
    GameCore::IDType GetUnit() const;
    // XP2 declaration 0x26d74d0
    GameCore::PlotCoord GetPlot() const;
    // XP2 declaration 0x26d7510
    bool GetNeedsGreatWorkBuilding() const;
    // XP2 declaration 0x26d7500
    GameCore::DistrictTypes GetNeededDistrict() const;
private:
    GameCore::PlayerTypes m_ownerId;  // offset 0x28
    GameCore::IDType m_unitId;  // offset 0x2c
    GameCore::DistrictTypes m_goalDistrict;  // offset 0x30
    GameCore::PlotCoord m_bestLocation;  // offset 0x34
    bool m_needsGreatWorkBuilding;  // offset 0x3c
    GameCore::DistrictTypes m_neededDistrict;  // offset 0x40
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::UseGreatPersonNode
namespace GameCore::AI::BehaviorTree {
class UseGreatPersonNode {
public:
    // XP2 declaration 0x26d6e50
    static GameCore::AI::BehaviorTree::ACTION_STATE Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree);
    // XP2 declaration 0x26d7030
    static const char * Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output);
    // XP2 declaration 0x26d6e60
    static void Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player);
};
}
#endif // XP2 scaffold
