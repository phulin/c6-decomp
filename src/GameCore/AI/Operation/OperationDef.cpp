#include "Types/Vector.inl"
#include "GameCore/AI/Operation/TeamRequirement.hpp"
#include "GameCore/AI/Operation/OperationDef.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/AI/Operation/TeamDefinition.hpp"

namespace GameCore::AI::Operation {

// Linux XP2 RVA 0x215cec0
OperationDef::OperationDef()
    : OpName(nullptr), NameHash(0), OpType(-1), TargetType{-1}, TargetParameter(0), UpdateTeamPoints(true),
      BehaviorTreeName(nullptr), Priority{3}, MaxDistInRegion(0), MaxDistInArea(0), MaxDistInWorld(0),
      MaxTargetStrength(0), MaxTargetDefense(0), MinOddsOfSuccess(0), SelfStart(false) {}

// Linux XP2 RVA 0x215cf90
OperationDef::OperationDef(const char * opName, int nameHash, GameCore::AI::AiTargetType targetType, const char * treeName)
    : OpName(opName), NameHash(nameHash), OpType(-1), TargetType(targetType),
      TargetParameter(0), UpdateTeamPoints(true), BehaviorTreeName(treeName),
      Priority{3}, MaxDistInRegion(0), MaxDistInArea(0), MaxDistInWorld(0),
      MaxTargetStrength(0), MaxTargetDefense(0), MinOddsOfSuccess(0), SelfStart(false) {}

// Linux XP2 RVA 0x215d080
OperationDef::OperationDef(const GameCore::AI::Operation::OperationDef & rhs)
    : OpName(rhs.OpName), NameHash(rhs.NameHash), OpType(rhs.OpType), TargetType(rhs.TargetType),
      TargetParameter(rhs.TargetParameter), UpdateTeamPoints(rhs.UpdateTeamPoints),
      BehaviorTreeName(rhs.BehaviorTreeName), Priority(rhs.Priority), Teams(rhs.Teams),
      MaxDistInRegion(rhs.MaxDistInRegion), MaxDistInArea(rhs.MaxDistInArea),
      MaxDistInWorld(rhs.MaxDistInWorld), MaxTargetStrength(rhs.MaxTargetStrength),
      MaxTargetDefense(rhs.MaxTargetDefense), MinOddsOfSuccess(rhs.MinOddsOfSuccess), SelfStart(rhs.SelfStart) {}

} // namespace GameCore::AI::Operation
