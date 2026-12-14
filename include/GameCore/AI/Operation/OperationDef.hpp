#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"
#include "GameCore/AI/Operation/TeamDefinition.hpp"
#include <vector>

namespace GameCore::AI::Operation {

class OperationDef {
public:
    // XP2 declaration 0x21591e0
    ~OperationDef();
    // XP2 declaration 0x215cbc0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x215cec0
    OperationDef();
    // XP2 declaration 0x215cf90
    OperationDef(const char * opName, int nameHash, GameCore::AI::AiTargetType targetType, const char * treeName);
    // XP2 declaration 0x215d080
    OperationDef(const GameCore::AI::Operation::OperationDef & rhs);
    // XP2 declaration 0x2169ab0
    GameCore::AI::Operation::OperationDef & operator=(const GameCore::AI::Operation::OperationDef &);
private:
    String::Basic OpName;  // 0x0
    String::Basic EnemyType;  // 0x8
    String::Basic TargetLuaScript;  // 0x10
    String::Basic ActiveEmergency;  // 0x18
    int NameHash;  // 0x20
    int OpType;  // 0x24
    GameCore::AI::AiTargetType TargetType;  // 0x28
    int TargetParameter;  // 0x2c
    bool UpdateTeamPoints;  // 0x30
    String::Basic BehaviorTreeName;  // 0x38
    GameCore::AI::Control::ControlPriority Priority;  // 0x40
    std::vector<GameCore::AI::Operation::TeamDefinition> Teams;  // 0x48
    int MaxDistInRegion;  // 0x60
    int MaxDistInArea;  // 0x64
    int MaxDistInWorld;  // 0x68
    int MaxTargetStrength;  // 0x6c
    int MaxTargetDefense;  // 0x70
    float MinOddsOfSuccess;  // 0x74
    bool SelfStart;  // 0x78
    bool MustBeAtWar;  // 0x79
    bool MustHaveNukes;  // 0x7a
    int MustHaveMinUnits;  // 0x7c
};

} // namespace GameCore::AI::Operation
