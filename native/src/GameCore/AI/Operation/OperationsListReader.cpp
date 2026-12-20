#include "GameCore/AI/Operation/OperationsListReader.hpp"
#include "GameCore/AI/Operation/OperationDef.hpp"
#include "GameCore/Definition/TargetType.hpp"
#include "Types/Vector.hpp"

namespace GameCore::AI::Operation {

// Linux XP2 RVA 0x2169380
const char * OperationsListReader::GetListSizeQuery() {
    return "SELECT COUNT(*) AS NumberOfNodes FROM AllowedOperations WHERE ListType = ?";
}

// Linux XP2 RVA 0x21693b0
const char * OperationsListReader::GetBaseListQuery() {
    return "SELECT BaseList FROM AiOperationLists WHERE ListType = ?";
}

// Linux XP2 RVA 0x21693c0
const char * OperationsListReader::GetValueQuery() {
    return "SELECT OP.OperationDef, OP.RemoveRef, DEF.TargetType, DEF.BehaviorTree, DEF.Priority, "
           "DEF.MaxTargetDistInRegion, DEF.MaxTargetDistInArea, DEF.MaxTargetDistInWorld, "
           "DEF.MaxTargetStrength, DEF.MaxTargetDefense, DEF.MinOddsOfSuccess, DEF.SelfStart, "
           "OPTYPE.Value, DEF.TargetParameter, DEF.AllowTargetUpdate, DEF.MustBeATWar, DEF.MustHaveNukes, "
           "DEF.MustHaveUnits, DEF.EnemyType, DEF.TargetLuaScript, DEF.ActiveEmergency "
           "FROM AllowedOperations OP INNER JOIN AiOperationDefs DEF ON OP.OperationDef = DEF.OperationName "
           "INNER JOIN TargetTypes TARGET ON DEF.TargetType = TARGET.TargetType "
           "LEFT JOIN AiOperationTypes OPTYPE ON DEF.OperationType = OPTYPE.OperationType "
           "WHERE OP.ListType = ? ORDER BY OP.rowid";
}

} // namespace GameCore::AI::Operation
