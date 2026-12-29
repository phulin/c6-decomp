#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "au/GameCore/AI/Operation/OperationDef.cpp.h"

namespace GameCore::AI::Operation {

// Linux XP2 RVA 0x215cec0
OperationDef::OperationDef()
    : OpName(nullptr), NameHash(0), OpType(-1), TargetType(static_cast<decltype(TargetType)>(-1)), TargetParameter(0), UpdateTeamPoints(true),
      BehaviorTreeName(nullptr), Priority(static_cast<decltype(Priority)>(3)), MaxDistInRegion(0), MaxDistInArea(0), MaxDistInWorld(0),
      MaxTargetStrength(0), MaxTargetDefense(0), MinOddsOfSuccess(0), SelfStart(false) {}

// Linux XP2 RVA 0x215cf90
OperationDef::OperationDef(const char * opName, int nameHash, GameCore::AI::AiTargetType targetType, const char * treeName)
    : OpName(opName), NameHash(nameHash), OpType(-1), TargetType(targetType),
      TargetParameter(0), UpdateTeamPoints(true), BehaviorTreeName(treeName),
      Priority(static_cast<decltype(Priority)>(3)), MaxDistInRegion(0), MaxDistInArea(0), MaxDistInWorld(0),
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

// Linux XP2 RVA 0x215cb70
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::Operation::OperationDef & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
