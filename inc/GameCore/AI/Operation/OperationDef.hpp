#pragma once

#include "Libraries.hpp"

class AutoVariableString;
namespace GameCore::AI::Operation { struct TeamDefinition; }

#include "GameCore/AI/AiTargetType.hpp"
#include "GameCore/AI/Control/ControlPriority.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::AI::Operation {

struct OperationDef {
    ::String::Basic OpName;
    ::String::Basic EnemyType;
    ::String::Basic TargetLuaScript;
    ::String::Basic ActiveEmergency;
    int NameHash;
    int OpType;
    GameCore::AI::AiTargetType TargetType;
    int TargetParameter;
    bool UpdateTeamPoints;
    ::String::Basic BehaviorTreeName;
    GameCore::AI::Control::ControlPriority Priority;
    ::Types::Vector<GameCore::AI::Operation::TeamDefinition, ::Types::LinearAlloc::Default<1, 0> > Teams;
    int MaxDistInRegion;
    int MaxDistInArea;
    int MaxDistInWorld;
    int MaxTargetStrength;
    int MaxTargetDefense;
    float MinOddsOfSuccess;
    bool SelfStart;
    bool MustBeAtWar;
    bool MustHaveNukes;
    int MustHaveMinUnits;
    // XP2 declaration 0x215cec0
    OperationDef();
    // XP2 declaration 0x215cf90
    OperationDef(const char * opName, int nameHash, GameCore::AI::AiTargetType targetType, const char * treeName);
    // XP2 declaration 0x215d080
    OperationDef(const GameCore::AI::Operation::OperationDef & rhs);
    // XP2 declaration 0x215cbc0
    AutoVariableString toString() const;
};

} // namespace GameCore::AI::Operation
